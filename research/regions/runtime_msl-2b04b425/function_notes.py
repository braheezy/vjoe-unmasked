#!/usr/bin/env python3
"""Curated semantic annotations; generate the local complete function map.
Labels below are reconstructed responsibilities/standard-compatible behaviors,
not canonical renames or claims of original filenames. See report for limits.
"""
from pathlib import Path
import json
HERE=Path(__file__).resolve().parent
NOTES='''
02AC|Write three actor presentation floats, guarded against null
02C4|Initialize actor presentation parameters, relative offsets and flag 0x40000
0340|Protected aligned/byte memory copy; monitor r31 context fault flag +0x6EC
03B8|Fault-recovery copy exit: clear +0x6EC, return zero
03C8|Monitor asynchronous interrupt hook; inspect saved PC/opcode and mark stop context
04B8|Enable monitor interrupt mode and optional host/DVD interception
051C|Startup monitor initialization; select seven-callback transport table and patch hooks
076C|Set monitor context flag +0x6D4
0780|Read host packet, validate command byte, dispatch twenty-entry command table
086C|Report communication error and halt/spin
0894|Empty monitor dispatch target; signature not recoverable from blr
0898|Echo packet header and send acknowledgement/status header
08D8|Write bytes into saved monitor context at remote-selected offset
0918|Read bytes from saved monitor context into reply payload
0968|Write target memory from packet and synchronize caches
0A04|Read target memory into packet, bounded length and protected-copy failure fill
0AF4|Return monitor status/flag fields in reply
0B3C|Walk low-memory linked module records and serialize bounded module list
0BDC|Walk/serialize saved OS thread/context records for debugger reply
0D34|Decode command payload fields; body otherwise inert
0D5C|Read DVD interface status and leave MMIO base for caller
0D74|Poll DVD interface status bits, then acknowledge
0D88|Issue DVD inquiry and serialize low-memory/disc information in reply
0E4C|Query/toggle DVD interception state and return compact status
0ED4|Restore monitor machine context and return with rfi
0FAC|Buffered console-output trap service then advance saved instruction pointer
105C|Flush buffered monitor console-output trap and resume
1088|Measure/copy string or interior-length entry; send monitor output packet
10EC|Restore HID/DABR/CTR/XER/SRR machine state from monitor context
1130|Restore scalar/paired floating state and reconcile saved OS context
12F0|Save scalar/paired floating state and reconcile OS floating context
14B0|Capture special registers, BAT/segment/HID/DMA state in monitor context
1A9C|Install/patch exception vectors and synchronize instruction/data caches
1C30|Exception entry selecting monitor event code 4
1C48|Exception trampoline through SRR0/rfi to protected-copy fault handler
1CBC|Save general registers and branch to common monitor exception dispatcher
1D74|Read host-interception mode flag +0x6D0
1D84|Restore OSContext scalar/paired floating registers when valid
1EAC|Save OSContext scalar/paired floating registers and validity flag
1FD8|Decode access-width/sign mask for load/store instruction emulation
2010|Decode PPC primary/extended opcodes and effective memory access for watchpoints
23B0|Debugger/file-service command dispatcher with communication-error paths
25B0|Patch twelve file-service veneer first words to command-number trap encodings
2674|Report unavailable non-debug file-server function and spin
2700|Initialize low-level EXI host link, verify SNDL handshake and register interrupt
2854|Mask/register host EXI interrupt callbacks
289C|Host EXI link resynchronization/handshake sequence
2924|EXI host receive-transfer protocol, cache preparation and packet completion
2AE0|EXI host transmit-transfer protocol and cache preparation
2C78|Empty transport callback slot; ABI unresolved
2C7C|Empty transport callback slot; ABI unresolved
2C80|Acknowledge host interrupt and invoke registered callback/flag
2CD4|Select/configure EXI host peripheral
2CEC|Deselect EXI host peripheral
2D00|Toggle EXI peripheral selection with short hardware delay
2D28|Wait for EXI transfer-control busy bit to clear
2D3C|Read one EXI byte through immediate transfer
2D7C|Write one EXI byte through immediate transfer
2DB0|Read one EXI word through immediate transfer
2DEC|Write one EXI word through immediate transfer
2E1C|Build EXI host read/status request
2E6C|Read host data buffer via EXI request sequence
2EDC|Write host data buffer via EXI request sequence
2F44|Build EXI host write/status request
2FA8|Read host protocol payload/status sequence
3018|Write host protocol payload/status sequence
3080|Finish host word/byte transfer and deselect link
3124|Convert double to unsigned 32-bit using 2^31 split
316C|Tail veneer to unsigned 64-bit logical right shift
3170|Tail veneer to signed 64-bit division
3174|Tail veneer to 64-bit left shift
3178|Tail veneer to signed 64-bit remainder
317C|Tail veneer to signed 64-bit arithmetic right shift
3180|Tail veneer to unsigned 64-bit division
3184|Tail veneer to unsigned 64-bit remainder
3188|EABI variadic argument extraction; GPR/FPR/save/overflow areas and extra type-4 alignment
327C|Return -1, used as monitor protocol fallback
3284|Poll/prepare host transfer status and packet length
3310|Initialize host transfer cursor/count state
336C|Issue host receive request and establish transfer state
33F8|Monitor transport poll/receive-state router
349C|Continue host packet-read transfer and advance state
353C|Drain/complete pending EXI transfer in 0x400-byte chunks
36C0|Read bytes through selected host backend, handling pending transfer state
3768|Write bytes through selected host backend, handling pending transfer state
3840|Flush/complete monitor host transfer state
3894|Monitor transport interrupt callback; service pending state/read data
3908|Packet receive/read loop with explicit host-state globals
3A44|Configure SDK interrupt mask/callback for host transport
3AB4|Clear DABR and synchronize
3AD4|Arm DABR on DVD MMIO address 0xCC00601E and synchronize
3AF8|Begin DVD emulation request by disabling/rearming address breakpoint
3B80|Finish/emulate DVD reply register update and restore breakpoint
3BC4|Validate aligned DVD transfer progress and return synthesized status/error
3C44|Check emulated DVD transfer address range
3C64|DVD DABR exception wrapper; preserve OSContext and return via monitor trampoline
3D04|Zero-argument-register setup entry into DVD interception handler
3D18|Decode trapped DVD MMIO command, route host-backed inquiry/read/status operations
3F8C|Enable special host/DVD mode for -0x8000 selector
3FAC|Install DVD DABR exception handler and initialize emulation state
4028|Query/toggle DVD emulation flags and encode status response
40E4|asin-compatible binary64 core; 13 selected constants match fdlibm donor
4340|atan2-compatible binary64 quadrant/NaN/signed-zero handling
45C0|pow-compatible binary64 core; exponent parity, log approximation and exp reconstruction
4DD8|sqrt-compatible binary64 bit-by-bit root and IEEE exceptional cases
503C|atan-compatible binary64 interval reductions and rational coefficients
527C|cos-compatible binary64 wrapper with quadrant dispatch
535C|fabs-compatible binary64 sign-bit clearing
5398|sin-compatible binary64 wrapper with quadrant dispatch
5478|acos-compatible binary32 core; +1 gives zero, -1 gives pi, polynomial/half-angle cases
56C8|atan2-compatible binary32 quadrant/signed-zero handling
5900|sqrt-compatible binary32 bit-by-bit root
5A0C|atan-compatible binary32 reductions/polynomial
5C1C|cos-compatible binary32 wrapper with quadrant dispatch
5CF8|fabs-compatible binary32 sign-bit clearing
5D1C|sin-compatible binary32 wrapper with quadrant dispatch
5DF8|scalbn-compatible binary64 exponent adjustment and overflow/subnormal cases
5F4C|Binary64 reduced cosine kernel; six coefficients match fdlibm donor
6040|Binary64 reduced sine kernel; six coefficients match fdlibm donor
60EC|Binary64 pi/2 argument reduction; seven constants match fdlibm donor
6450|Binary32 reduced cosine kernel
6538|Binary32 reduced sine kernel
65E4|Binary32 pi/2 argument reduction
6934|copysign-compatible binary64 sign transfer
698C|Large binary64 pi/2 reduction; 24-bit chunks and recomputation/carry paths
7218|floor-compatible binary64 exponent/fraction masking with negative rounding
7384|Large binary32 pi/2 reduction; eight-bit chunks and recomputation/carry paths
7C10|floor-compatible binary32 exponent/fraction masking
7CE8|scalbn-compatible binary32 exponent adjustment
7E04|copysign-compatible binary32 sign transfer
7E38|printf-compatible variadic stdout wrapper using reentrancy root
7EE4|sprintf-compatible variadic string-stream wrapper
7FBC|exit-compatible reverse atexit callback walk, cleanup callback and terminal trap call
803C|qsort-compatible comparator sort; small insertion path, pivot partition and recursion
89C8|memcpy-compatible forward byte/word copy, returns destination
8A6C|memset-compatible byte/word fill, preserves destination return value
8B00|strcmp-compatible aligned zero-byte detection then byte difference
8BA8|strcpy-compatible word/byte copy through NUL, returns destination
8C2C|strlen-compatible aligned word zero-byte detection then byte scan
8C98|Round a decimal digit string and propagate carry; reports overflow
8CF4|Reverse a NUL-terminated character string in place
8D40|Signed integer-to-base digit string using alphabet table and reverse helper
8DBC|Float-to-text conversion with Inf/-Inf/NaN/Ind cases and decimal scaling
9294|Buffered formatter output backend, callback flush path
936C|Select floating-point or integer-only formatter by scanning conversion letters
9444|Full formatter engine: flags/width/precision, float/integer/string, padding and output
A884|Integer-formatter buffered output backend, parallel to 0x801B9294
A95C|Integer-only formatter engine sharing conversion/padding structure
BC50|Return locale numeric-format data pointer
BC5C|localeconv-compatible wrapper using reentrancy root
BC80|Multibyte-to-wide decoding; single byte, Shift-JIS, EUC-JP and JIS state
BF9C|memchr-compatible bounded byte search with aligned word detector
C05C|Walk sentinel constructor list backwards and call functions
C0EC|Run constructor-list walker once; GCC __main-like responsibility
C124|64-bit left shift across two words
C164|Signed 64-bit arithmetic right shift across two words
C1A4|Signed 64-bit division with sign normalization and unsigned long-division core
C728|Unsigned 64-bit logical right shift across two words
C768|Signed 64-bit remainder with sign normalization
CC9C|Unsigned 64-bit division using normalization/leading-zero table and quotient correction
D180|Unsigned 64-bit remainder using normalized multiword division
D618|PPCMfmsr; prior raw donor-byte equality rechecked
D620|PPCMtmsr; prior raw donor-byte equality rechecked
D628|PPCMfhid0; prior raw donor-byte equality rechecked
D630|PPCMthid0; prior raw donor-byte equality rechecked
D638|PPCMfl2cr; prior raw donor-byte equality rechecked
D640|PPCMtl2cr; prior raw donor-byte equality rechecked
D648|PPCMtdec; prior raw donor-byte equality rechecked
D650|PPCSync syscall primitive; prior raw donor-byte equality rechecked
D658|PPCHalt; prior raw donor-byte equality rechecked
D66C|PPCMtmmcr0; prior raw donor-byte equality rechecked
D674|PPCMtmmcr1; prior raw donor-byte equality rechecked
D67C|PPCMtpmc1; prior raw donor-byte equality rechecked
D684|PPCMtpmc2; prior raw donor-byte equality rechecked
D68C|PPCMtpmc3; prior raw donor-byte equality rechecked
D694|PPCMtpmc4; prior raw donor-byte equality rechecked
D69C|PPCMffpscr; prior raw donor-byte equality rechecked
D6BC|PPCMtfpscr; prior raw donor-byte equality rechecked
D6E4|PPCMfhid2; prior raw donor-byte equality rechecked
D6EC|PPCMthid2; prior raw donor-byte equality rechecked
D6F4|PPCMtwpar; prior raw donor-byte equality rechecked
D6FC|PPCDisableSpeculation; prior resolved-call donor-byte equality rechecked by hash
D724|PPCSetFpNonIEEEMode; prior raw donor-byte equality rechecked
D72C|__OSFPRInit-compatible scalar/paired register initialization
D854|OSGetConsoleType-compatible BootInfo/default lookup
D87C|ClearArena-compatible reset/arena preservation initialization
D9A4|InquiryCallback-compatible DVD device-code completion callback
'''
def notes():
 result={0x801b0000+int(a,16):d for a,d in (l.split('|',1) for l in NOTES.strip().splitlines())}
 for a in range(0x801b26a0,0x801b2700,4):
  result[a]=('File-service veneer: branch to unavailable diagnostic; startup replaces first word with command '+str(16+(a-0x801b26a0)//8)) if (a-0x801b26a0)%8==0 else 'Empty file-service companion return; do not infer no-argument signature'
 return result

def run():
 fs=json.loads((HERE/'artifacts/functions.json').read_text());p=json.loads((HERE/'proposal.json').read_text());n=notes()
 missing=[f['name'] for f in fs if f['address'] not in n]
 if missing:raise ValueError(missing)
 lines=['# Complete original-function map','','Generated by `function_notes.py` from canonical sized functions and curated observations. No canonical renames. Standard-compatible names describe semantics; provenance/ABI/compiler limits are in report.md. Every row is factory-deferred.','','| Original symbol / start | End (exclusive) | Bytes | Proposed unit | Reconstructed responsibility |','|---|---|---:|---|---|']
 for f in fs:
  s=next(s for s in p['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
  lines.append(f"| [`{f['name']}` / `0x{f['address']:08X}`]({f['name']}.s) | `0x{f['end']:08X}` | {f['size']} | `{s['unit']}` | {n[f['address']]} |")
 lines+=['','The canonical symbol `func_801BC720` has no size; it is an additional label, not one of the 211 sized functions. Its preserved eight-byte interval is an invalid zero instruction followed by `blr`, reached by exit-like call at 0x801B8038. See uncatalogued.json for all non-function bytes.','']
 (HERE/'artifacts/function-map.md').write_text('\n'.join(lines))
 print('Annotated',len(fs),'sized functions; missing',len(missing))
if __name__=='__main__':run()
