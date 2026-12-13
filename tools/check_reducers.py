#!/usr/bin/env python3
"""Compare the two SN reducers and their wrappers on emulated PowerPC 750s."""
import argparse
from contextlib import contextmanager
import hashlib
import itertools
import math
from pathlib import Path
import random
import select
import struct
import subprocess

ROOT = Path(__file__).resolve().parents[1]
RECORD = 80
ENTRY = 0x10000
DATA = 0x50000


class Guest:
    """GDB remote packets over the local emulator's standard streams."""

    def __init__(self, proc):
        self.proc = proc

    def read(self):
        if not select.select([self.proc.stdout], [], [], 30)[0]:
            raise TimeoutError("QEMU guest stopped responding")
        value = self.proc.stdout.read(1)
        if not value:
            raise RuntimeError(self.proc.stderr.read(2048).decode(errors="replace") or "QEMU exited")
        return value

    def cmd(self, message):
        data = message.encode()
        self.proc.stdin.write(b"$" + data + b"#%02x" % (sum(data) & 255))
        if self.read() != b"+" or self.read() != b"$":
            raise RuntimeError("Missing QEMU acknowledgement")
        answer = bytearray()
        while (c := self.read()) != b"#":
            answer.extend(c)
        if int(self.read() + self.read(), 16) != sum(answer) & 255:
            raise ValueError("Invalid packet checksum")
        self.proc.stdin.write(b"+")
        return answer.decode()

    def put(self, address, data):
        for pos in range(0, len(data), 384):
            chunk = data[pos:pos + 384]
            if self.cmd(f"M{address + pos:x},{len(chunk):x}:" + chunk.hex()) != "OK":
                raise RuntimeError("Guest memory write failed")

    def get(self, address, size):
        return b"".join(bytes.fromhex(self.cmd(f"m{address + i:x},{min(size-i,384):x}"))
                        for i in range(0, size, 384))


@contextmanager
def emulator():
    args = ["qemu-system-ppc", "-M", "g3beige", "-cpu", "750", "-accel", "tcg",
            "-m", "32M", "-S", "-display", "none", "-monitor", "none",
            "-nodefaults", "-serial", "none", "-net", "none", "-gdb", "stdio"]
    with subprocess.Popen(args, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                          bufsize=0) as proc:
        try:
            yield Guest(proc)
        finally:
            proc.terminate()
            try:
                proc.wait(timeout=3)
            except subprocess.TimeoutExpired:
                proc.kill()


def load(guest, dol):
    offsets = struct.unpack_from(">54I", dol)
    for offset, address, size in zip(offsets[:18], offsets[18:36], offsets[36:]):
        address &= 0x7fffffff
        for low, high in ((0x1b5300, 0x1b7f00), (0x337000, 0x33a100)):
            start, end = max(address, low), min(address + size, high)
            if start < end:
                guest.put(start, dol[offset + start - address:offset + end - address])


def cases(single, direct):
    fmt = ">f" if single else ">d"
    radix = 1 << (8 if single else 24)
    rng = random.Random(984 if single else 2401)
    extra = random.Random(67175 + int(single))
    exponents = ([0, 1, 3, 7, 8, 9, 15, 23, 24, 25, 32, 64, 120] if single else
                 [0, 1, 3, 7, 20, 23, 24, 25, 31, 32, 48, 52, 53, 128, 512, 1000])
    # Generate the wrapper inputs first to preserve the original random sequences.
    values = [math.ldexp(sign * (1 + rng.random()), e)
              for e in exponents for _ in range(12) for sign in (1, -1)]
    values += [math.ldexp(sign * a, e)
               for e in range(128 if single else 1024) for sign in (1, -1)
               for a in (1, 1 + extra.random(), 2 - 2.0 ** (-23 if single else -52))]
    if not direct:
        for value in values:
            yield struct.pack(fmt, value).ljust(64, b"\xa5")
        return

    def record(parts, exponent, precision):
        row = bytearray(b"\xa5" * 64)
        for j in range(3):
            struct.pack_into(fmt, row, j * struct.calcsize(fmt), parts[j] if j < len(parts) else 0)
        struct.pack_into(">iii", row, 24, exponent, len(parts), precision)
        return bytes(row)

    levels = 3 if single else 4
    for count, precision, _ in itertools.product((1, 2, 3), range(levels), range(35)):
        exponent = rng.randrange(-2, 102 if single else 980)
        yield record([rng.randrange(1, radix) for _ in range(count)], exponent, precision)
    for i in range(2048):
        exponent = extra.randrange(-2, 121 if single else 1001)
        parts = [extra.choice([1, radix - 1, radix // 2, extra.randrange(1, radix)])
                 for _ in range(1 + i % 3)]
        yield record(parts, exponent, (i // 3) % levels)


def run(dol, single, direct, rows):
    kernel = 0x1b7384 if single else 0x1b698c
    wrapper = 0x1b65e4 if single else 0x1b60ec
    # Enable floating point, set SP and r13, and use r14/r15 as record pointer/count.
    code = [0x38602000, 0x7c600124, 0x4c00012c, 0x3c200018, 0x3da00034,
            0x39adf660, 0x3dc00005, 0x39e00000 | len(rows)]
    loop = ENTRY + 4 * len(code)
    # Seed FPSCR and CR, then supply either the chunk vector or scalar argument.
    code += [0xc80e0040, 0xfdfe058e, 0x818e0048, 0x7d838120]
    if direct:
        table = 0x338cd8 if single else 0x338ac8
        code += [0x386e0000, 0x388e0028, 0x80ae0018, 0x80ce001c, 0x80ee0020,
                 0x3d000000 | (table >> 16), 0x61080000 | (table & 65535)]
    else:
        code += [0x386e0028, 0xc02e0000 if single else 0xc82e0000]
    displacement = (kernel if direct else wrapper) - (ENTRY + 4 * len(code))
    # Save quotient, FPSCR and CR after each call. The callee wrote its output at +40.
    code += [0x48000001 | displacement, 0x906e0024, 0xfc00048e, 0xd80e0040,
             0x7d800026, 0x918e0048, 0x39ce0050, 0x35efffff]
    code += [0x40820000 | ((loop - ENTRY - 4 * len(code)) & 65535), 0x48000000]
    end = ENTRY + 4 * (len(code) - 1)
    with emulator() as guest:
        load(guest, dol)
        guest.put(ENTRY, b"".join(struct.pack(">I", word) for word in code))
        guest.put(DATA, b"".join(rows))
        if guest.cmd(f"Z0,{end:x},4") != "OK" or not guest.cmd("c10000").startswith(("T05", "S05")):
            raise RuntimeError("Guest did not stop at the test breakpoint")
        block = guest.get(DATA, RECORD * len(rows))
    if len(block) != RECORD * len(rows):
        raise ValueError("Incomplete guest output")
    return [block[i+36:i+64] + block[i+68:i+76] for i in range(0, len(block), RECORD)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rebuilt", type=Path, help="Linked GVJE08 DOL to compare to the disc")
    args = parser.parse_args()
    original = (ROOT / "out/P-GVJE/sys/main.dol").read_bytes()
    expected = (ROOT / "config/GVJE08/build.sha1").read_text().split()[0]
    if hashlib.sha1(original).hexdigest() != expected:
        parser.error("Unexpected original DOL")
    candidate = args.rebuilt.read_bytes()
    for single, direct in itertools.product((False, True), repeat=2):
        rows = [row + struct.pack(">QII", mode, ((4*k + mode)*1933 % 4096) << 12, 0)
                for k, row in enumerate(cases(single, direct)) for mode in range(4)]
        label = ("float" if single else "double") + (" kernel" if direct else " wrapper")
        for start in range(0, len(rows), 4096):
            part = rows[start:start + 4096]
            reference = run(original, single, direct, part)
            actual = run(candidate, single, direct, part)
            if len(set(v[:28] for v in reference)) <= 30 or {v[31] & 3 for v in reference} != set(range(4)):
                raise RuntimeError(f"Insufficient variation in {label}")
            for i, (a, b, seed) in enumerate(zip(reference, actual, part)):
                if a[:32] != b[:32] or any((int.from_bytes(v[32:], "big") ^
                                            int.from_bytes(seed[72:76], "big")) & 0xfff000
                                           for v in (a, b)):
                    raise ValueError(f"{label} mismatch at case {start + i}")
        print(label, len(rows), "passed", flush=True)


if __name__ == "__main__":
    main()
