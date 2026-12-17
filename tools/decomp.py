"""Host-side progress and verified output for task decomp."""
import argparse
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import threading
import time

ORIGINAL = Path("out/P-GVJE/sys/main.dol")
OUTPUT = Path("build/GVJE08/main.dol")
VM = [sys.executable, "tools/vm.py"]


def run(label, command, **kwargs):
    """Keep native and SSH progress visible even when Ninja is quiet."""
    start = time.monotonic()
    stop = threading.Event()
    lock = threading.Lock()
    interactive = sys.stderr.isatty() and os.getenv("TERM") != "dumb"
    clear = "\r\033[K" if interactive else ""

    def spinner():
        frame = 0
        while not stop.wait(0.15 if interactive else 15):
            elapsed = int(time.monotonic() - start)
            symbol = "⠋⠙⠹⠸⠼⠴⠦⠧⠇⠏"[frame % 10] if interactive else "…"
            with lock:
                print(f"{clear}{symbol} {label} · {elapsed}s", end="" if interactive else "\n",
                      file=sys.stderr, flush=True)
            frame += 1

    print(label + "…", file=sys.stderr, flush=True)
    worker = threading.Thread(target=spinner)
    worker.start()
    try:
        # Keep binary transfers separate from diagnostics.
        if "stdout" in kwargs:
            subprocess.run(command, check=True, **kwargs)
        else:
            with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT) as proc:
                for line in proc.stdout:
                    if line.strip() == b"ninja: no work to do.":
                        continue
                    with lock:
                        print(clear + line.decode(errors="replace").rstrip(), file=sys.stderr, flush=True)
                if proc.wait():
                    raise subprocess.CalledProcessError(proc.returncode, command)
    finally:
        stop.set()
        worker.join()
        if interactive:
            print(clear, end="", file=sys.stderr, flush=True)


def report(original, rebuilt):
    before = original.read_bytes()
    after = rebuilt.read_bytes()
    for label, path, data in [("Original", original, before), ("Rebuilt", rebuilt, after)]:
        print(f"\n{label}  {path.absolute()}\n  SHA-1   {hashlib.sha1(data).hexdigest()}")
    if before != after:
        raise SystemExit("ERROR: The rebuilt executable differs from the original.")
    print(f"\n✓ Byte-for-byte match ({len(after):,} bytes)")


def collect(original, output):
    # The VM's /work/build is a separate disk. Publish only a verified transfer.
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        candidate = Path(tmp) / output.name
        with candidate.open("wb") as stream:
            run("Copying main.dol from the VM", VM + ["exec", "--", "cat", str(OUTPUT)], stdout=stream)
        if candidate.read_bytes() != original.read_bytes():
            raise SystemExit("VM transfer failed verification. The local output was left untouched.")
        candidate.replace(output)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--vm", action="store_true")
    args = parser.parse_args()
    os.chdir(Path(__file__).resolve().parents[1])
    if args.vm:
        run("Preparing the Linux VM", VM + ["up"])
    command = VM + ["exec", "--", "python3"] if args.vm else [sys.executable]
    run("Building GVJE08", command + ["tools/build.py", "decomp"])
    if args.vm:
        collect(ORIGINAL, OUTPUT)
    report(ORIGINAL, OUTPUT)


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        sys.exit(error.returncode)
