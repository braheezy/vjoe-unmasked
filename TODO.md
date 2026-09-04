# TODO

## Current Status

- The split-asm relink baseline is stable and the full Docker DOL diff passes.
- The function replacement pipeline is operational: ProDG-compiled C is
  patched into split objects and verified against the original DOL.
- `config/GVJE08/functions.json` contains 148 registered replacements: 63 in
  `redhot/movie` and 85 in `redhot/mvpl_sub`.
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
- `ninja -v function-check`, the complete `redhot/mvpl_sub` replacement-byte
  check, and `ninja -v docker-diff` pass with the current manifest.
- On Apple Silicon, ProDG/wibo requires an x86_64 Docker daemon. The current
  local setup uses a separate `vjoe-gc` Colima profile; set `DOCKER_HOST` to
  that profile's Docker socket for compiler and Docker verification commands.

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
ninja -v function-check
task replacement-bytes UNIT=redhot/mvpl_sub
ninja -v docker-diff
```

Use the replacement-byte check as the inner loop and the full Docker DOL diff
as the batch-level confirmation. Keep coarse ownership conservative, and only
refine splits or add data ownership when strings, references, or SDK evidence
support it.
