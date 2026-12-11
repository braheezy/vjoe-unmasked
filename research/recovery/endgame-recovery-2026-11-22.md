# Endgame recovery, November 22

## 1. GX runtime tail

Canonical replacement checks passed for fn_801F673C (28 bytes), fn_801F6758 (52), and fn_801F681C (236) under ProDG 3.9.3 -O3. Only those three addresses select that profile. Inventory sync found 178 integrated and 50 blocked in dolphin/gx.

Three neighboring saved candidates were checked under both profiles. ProDG versus MWCC yielded 61 versus 110 differing bytes for fn_801F678C, 67 versus 173 for fn_801F6908, and 139 versus 172 for fn_801F69E8. ProDG is the better starting point for those three. Their source still needs work.

## 2. Stage-event sequence 027

Recovered fn_8013E638 from attempt 12, experiment 4f8f65f874874b8ca5e0acbe760fb2e2. Both callers now see the effect constructor's delay argument after its three floats. The recovered caller passed all 1,184 bytes and the existing fn_8013F12C passed all 316 bytes. Inventory sync found eight integrated and zero blocked in this unit.

## 3. Near misses

Scores count differing relocated bytes plus absolute size difference. Each experiment started from the closest archived C and header except the clean-source monitor probes.

| Function | Archived difference | Targeted experiment and result |
| --- | --- | --- |
| fn_801283A4 | Two bytes, address register r12 versus r11 | Changing the table pointer constraint to r11 changed nine bytes. The allocation interacts with surrounding instructions. |
| fn_80026184 | Two bytes, two high-address loads in opposite order | Reducing the run of empty assembly statements to zero, one, two, or four repetitions gave six differences each. The receipt already depends on compiler-specific constraints. |
| fn_801739A8 | Two bytes, mask destination and following store use r4 versus r0 | Direct update, named temporary and volatile update each differed by eight bytes. |
| func_801B2D28 | Three bytes, andi. versus clrlwi. | Plain mask, shift and bitfield polling probes under ProDG each differed by 20 bytes. See the cross-compiler comparison below. |

## 4. Debug monitor

Screened all 24 remaining functions against compiled Wind Waker SDK functions using PowerPC opcode-sequence similarity. Eight had a lead of at least 0.65. None reached 0.90. The highest was an unrelated audio volume read scoring 0.889 against a five-instruction EXI polling loop. The MKDD OdemuExi2 DebuggerDriver and both DDH/GDEV EXI2 main.c paths are empty in the local clone.

The following compiler probe used the same ordinary volatile MMIO C for each compiler. Numbers count differing bytes, including length. CodeWarrior used the GX SDK flag set.

| Monitor address suffix | ProDG 3.9.3 | MWCC 1.2.5n | MWCC 1.3.2 | MWCC 2.6 |
| --- | ---: | ---: | ---: | ---: |
| 2D28 | 20 | 3 | 3 | 3 |
| 2D3C | 77 | 57 | 33 | 33 |
| 2D7C | 57 | 19 | 27 | 27 |
| 2DB0 | 73 | 51 | 39 | 39 |

Across 2D3C, 2D7C and 2DB0 the original saves the link register in r4. At 289C the caller explicitly keeps a return value in volatile r5 across a call to 2CEC. Investigate the monitor transport's register conventions across this call graph before pursuing isolated C rewrites. A common compiler or hand-written transport implementation remains a hypothesis. No functions were classified as retained assembly in this pass.

The function list, ranked donor leads, standalone compiler probes and per-version measurements are under scratch/endgame-monitor.

The highest-leverage group is 2E1C, 2E6C, 2EDC, 2FA8, 3018 and 3080. Their earlier archived checks agree on all bytes after the first four instructions. All six have 14 differing bytes. The saved 2E1C C explicitly clobbers r28 through r31 using empty inline assembly. Its closeness is diagnostic evidence, not a clean source match. Use one representative to investigate the compiler's frame-generation convention before spending any more time on the other five. Treat 2F44 separately because its save set also differs. Two other helpers, 0D5C and 1FD8, need caller-contract analysis. For example, 2010 calls 1FD8 four times, and 1FD8 reads r10 and writes r12, r0 and CR0. A normal C return signature would discard observable state.

Final verification passed in the factory VM. The native build validated 5,345 replacements, relinked the executable and passed the full diff. The two affected units were synchronized to the factory ledger.

### Focused follow-up on func_801B2E1C

The two callers (336C and 349C) discard the result and set up the next transfer's arguments after this call. The helper selects the EXI device, polls for a nonzero status, deselects/reselects and polls until the status differs from 255, then sends command 2. The body and its callees never write r28–r31. Saving those four registers is redundant for this function under the normal ABI.

Seven consecutive transport entries (2E1C through 3080) start with precisely the same four instructions, saving r28–r31 in a 24-byte frame. Their actual register needs differ: 2E1C uses none, 2F44 uses only r31, and 3080 uses all four. This supports a common fixed assembly wrapper; it does not establish historical authorship.

Plain C for 2E1C produced 72 bytes under ProDG 3.5, 3.7 and 3.9.3 at -O3, and under the SDK settings with MWCC 1.2.5n, 1.3.2 and 2.6. With a diagnostic empty clobber of r28–r31, ProDG emitted 80 bytes. Its four entry instructions have exactly the required operands but appear in the order 2,1,4,3 relative to the original. The remaining 64 bytes match after relocation. Disabling the second scheduling pass made no difference. The installed ProDG versions rejected -mno-sched-prolog. Reproduce with scratch/endgame-monitor/frame_probe.py in the VM. The best diagnostic remains 14 differing bytes. Further ordinary C retries have little evidentiary basis.

### Console-write path in the GX split

The saved fn_801F5554 UART backend (92 bytes) and fn_801F5600 descriptor wrapper (32 bytes) both matched ProDG 3.9.3 -O3, including relocations. The same candidates under SDK MWCC differed by 89 and 20 bytes respectively. The existing runtime stdio callers pass descriptor, buffer, and signed count to fn_801F5600. The UART initializer and writer signatures agree with their SDK definitions in dolphin/os_exi. Both replacements now use the existing sn-runtime-c profile.

Six adjacent math candidates were also tested with only the declarations their source references, removing a duplicate SDK OSContext definition from the diagnostic input. Neither compiler reproduced an exact function. The strongest size lead was fn_801F6288 under ProDG: 656 bytes, 334 differing. A compiler change alone is insufficient to recover those functions.

The intervening fn_801F55B0 matches all 80 bytes. A switch on the unsigned descriptor minus one groups descriptors 1 and 2 into the console path and preserves descriptor zero's error return in the default path. A switch on the original signed descriptor differed by 60 bytes despite the same observable behavior. This gives three consecutive verified ProDG I/O functions (204 bytes). The neighboring math code remains a separate compiler question.
