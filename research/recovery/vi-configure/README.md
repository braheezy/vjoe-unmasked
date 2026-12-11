# VIConfigure at 0x801CE4D4

The MKDD release source reproduces the retail function with the assigned Dolphin SDK compiler, CodeWarrior GC/1.2.5n. The panic call in this game reports source line 1884. The donor reports line 1908.

From the project VM, run `python3 research/recovery/vi-configure/verify.py`. It reads the pinned MKDD snapshot, checks the source hash and writes its three probe objects under `build/GVJE08/vi-configure-proof/`. The script resolves all 89 relocations from named addresses and the existing SDK storage map, then compares every instruction against the original split. It uses no expected instruction bytes to fill operands.

| Source compiled | Bytes | Comparison |
| --- | ---: | --- |
| Complete donor VI translation unit, corrected panic line | 2,088 | Exact |
| VIConfigure, its inlined helpers, the earlier VISetRegs and getTiming definitions, and the original file-scope declarations | 2,088 | Exact |
| Same reduced source with the VISetRegs definition removed | 2,088 | Four different instructions at +0x04, +0x0C, +0x1C and +0x20 |

Both exact results have SHA-256 `cead25c528562b21d7f9a4679d1be0c482cdf00378542cca3dc6e6938d7ff99d`. The control reverses which register loads the initialized-data base and which loads the register-shadow base. VISetRegs is an earlier function in the SDK translation unit. VIConfigure does not call it.

The standalone C replacement compiles the predecessor functions into a separate `.vi_context` section and emits only VIConfigure in `.text`. Its file-scope version string uses the retail build date, September 5, 2002. The ordinary checker compares the entire initialized-data span, including alignment, the timing dispatcher instructions, its four address relocations and all 27 jump-table targets. The initialized-data owners are `lbl_8024E858` for the timing data, `jumptable_8024EA4C` at +0x1F4 and `lbl_8024EAB8` for diagnostic strings at +0x260.

The checker verifies both original BSS definitions. The register shadows occupy 0xF0 bytes at `lbl_80318D18`. The adjacent position structure occupies 0x58 bytes at `lbl_80318E08`. The relinker installs only the verified function instructions and continues using these original storage objects. The separate reproduction above binds the two known bases independently.

Changing a tap coefficient, a timing switch target or a register-shadow array extent makes storage validation fail. Changing only the panic line from 1884 to 1885 passes storage validation and produces one mismatched instruction byte. The native object test in `tools/test_vi_configure_pools.py` also checks that redirecting a single table relocation to another valid dispatcher instruction is rejected.
