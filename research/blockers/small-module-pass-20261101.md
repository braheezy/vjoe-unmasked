# Small blocked-module pass — 2026-11-01

Selected live modules with one or two blocked functions, preserving concurrent
factory/dedicated reservations. Compiler profiles and byte comparison rules remain
unchanged. Detailed audit directory in the build VM:
`/work/build/GVJE08/harness/dashboard/runs/manual-small-blocked-20261101/`.

## Disc loader transfer dispatch

`game/disc_loader_and_loading_display/fn_8000B110` has a 576-byte exact candidate.
The original dispatch table at `0x8020E700` contains `fn_8000AD18` and
`fn_8000ADC4`. Both now use a compatible `void (void *, void *, unsigned int)`
interface in the proposal. The ARAM helper converts its destination to an integer
only when calling the ARAM request API. No function-pointer casts are used.
The source search found no other direct C references to either transfer helper.

Composed-C checking also caught an unsigned length/offset declaration of
`fn_801C9870` in the recovered scratch input. The proposal reuses the established
signed `int` declaration. Final scratch experiment
`72babfddea0a4d2fbe2fe7db083bdbc7` matches all 576 bytes; all 32 registered unit
replacements, including both transfer helpers and the new function, pass in
`refine.log`. Earlier experiment `3c09c816c0aa4da6b2bea7b88639b421` predates
this declaration correction and must not be cited as final-source evidence.

The composed baseline and final proposal both report the existing local
`TextGroup` tag conflict for `lbl_80213FD8`; the final proposal introduces no
additional diagnostic. The project's isolated extraction checks pass.
Independent read-only review approved the final patch. Canonical integration
applied cleanly, and the complete build validated 3,623 registered replacements
and reproduced original DOL SHA1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The compiler cache reused 3,621
objects and compiled two. `verified.json` records the final checksum and
integration result. The shared blocker
`types/game/disc-loader-transfer-dispatch` is resolved with this evidence.

## Linked actor motion

`game/linked_actor_motion_75_90_9e/fn_8008B094` freshly reproduces its 724-byte,
three-differing-byte baseline. Twelve probes tested a two-float aggregate for
duration/numerator: struct versus array, both initialization orders, and division
immediately after setup, after target staging, or just before inverse storage.
The first initialization order produces 740 bytes / 228 differences; the reverse
produces 732 bytes / 218 differences. None improves the baseline.

The original candidate is restored. Attempt 3 preserves the new ordinary compiler
experiments and notes in its canonical checkpoint, with `motion-probes.json`
indexing measurements. The function remains blocked and its reservation is
released. A next hypothesis is a named inline scalar quotient helper to change
the division's expansion scope while preserving float arithmetic, constant
contents, and the external ABI. This hypothesis is untested.
