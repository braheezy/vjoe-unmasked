# Early progress at 192 replacements

Historical record. The candidate list and outstanding issues below have been superseded.


## Current Status

- The split-asm relink baseline is stable and the full native DOL diff passes.
- The function replacement pipeline is operational: ProDG-compiled C is
  patched into split objects and verified against the original DOL.
- The last fully verified baseline contains 192 registered replacements: 6 in `redhot/main_or_core`, 5 in `redhot/main_sub`, 87 in `redhot/movie`, 94 in `redhot/mvpl_sub`. See the dashboard for subsequent batch progress.
- Factory matching, review, and serial integration now overlap. Different
  functions in the same source unit can run concurrently, and canonical
  replacement compiles reuse verified cached objects. The 192-function warm
  relink reused every object and took 18 seconds; unchanged builds skip relinking.
- Compiler-local literal relocations are supported. Five preserved `movie`
  candidates passed review, exact canonical byte checks, and the full native DOL
  comparison after recovery; the three shared relocation blockers are resolved.
- Game C matching is pinned to ProDG 3.9.3 with `-O3` in `config/GVJE08/compiler.json`.
- The first verified batch added these eight `redhot/mvpl_sub` leaves:
  `fn_800EBF7C`, `fn_800EC1CC`, `fn_800EC30C`, `fn_800EC344`,
  `fn_800EC6F4`, `fn_800EC864`, `fn_800ECB1C`, and `fn_800ECC90`.
- The next verified batches added `fn_800ED198`, `fn_800EE260`,
  `fn_800EE2CC`, `fn_800EE310`, `fn_800EE360`, `fn_800EECA4`,
  `fn_800EECF4`, `fn_800EF1F4`, `fn_800EF254`, `fn_800EF488`,
  `fn_800EF540`, and `fn_800EFB98`.
- The latest verified flag batch added `fn_800EC204` and `fn_800ECB54`.
- The latest leaf batch added `fn_800EBD30` and `fn_800EED54`.
- The latest vector-helper batch added `fn_800E90A4`.
- The latest angle-wrapper batch added `fn_800E9358` and `fn_800E93A0`.
- `task vm-exec -- ninja -f build/build.ninja function-check`, the complete `redhot/mvpl_sub` replacement-byte
  check, and `task vm-build` pass with the current manifest.
- On Apple Silicon, factory work and ProDG/wibo run in the x86_64 Lima VM.
  Use `task vm-up`, then `task decomp-preflight`. Compiler checks and DOL
  verification execute directly in the guest.

## Immediate Decomp Work

1. Continue through the simple `redhot/mvpl_sub` leaf functions. The next
   candidate is `fn_800EAD94` (0x4C), followed by the remaining small leaves
   reported by `task candidates UNIT=redhot/mvpl_sub`.
2. Keep `fn_800EC8E8` and `fn_800EA56C` parked for a scheduling-focused pass;
   their logic is understood, but their current ProDG codegen does not match.
3. After the next `mvpl_sub` leaf batches, prove the same replacement loop in
   `redhot/main_sub`, then `redhot/main_or_core`, starting with tiny leaves.
4. Sample `redhot/snd_seq2` separately before assuming ProDG because its
   embedded source path identifies it as C++.
5. Return to the remaining larger `redhot/movie` state and handler functions
   after the current `mvpl_sub` leaf frontier is exhausted.

## Working Loop

```sh
task candidates UNIT=redhot/mvpl_sub
task try UNIT=redhot/mvpl_sub FUNC=fn_XXXXXXXX
task promote UNIT=redhot/mvpl_sub FUNC=fn_XXXXXXXX
task vm-exec -- ninja -f build/build.ninja function-check
task replacement-bytes UNIT=redhot/mvpl_sub
task vm-build
```

Use the replacement-byte check as the inner loop and the full native DOL diff
as the batch-level confirmation. Keep coarse ownership conservative, and only
refine splits or add data ownership when strings, references, or SDK evidence
support it.
