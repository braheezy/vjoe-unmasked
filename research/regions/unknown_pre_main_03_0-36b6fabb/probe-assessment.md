# Probe assessment and ABI limits

These are standalone region probes under the original unit name. None was
promoted. `compiler-probes.json` records eight distinct exact functions and
1,408 total bytes, the compiler binary hash, source/header hashes and selected
scratch/archive receipts. Final source and header snapshots are in `probes/`;
full experiment histories remain in `scratch/unknown/pre_main_03_0/`.

Every counted probe was checked by the ordinary
`tools/decomp_function.py try unknown/pre_main_03_0 <function>` path with pinned
ProDG 3.9.3 `-c -O3`. It compiles, materializes supported relocations, maps only
original referenced exact literals and compares every linked instruction byte.
The receipt includes expected and actual hashes, lengths and oracle inputs.

| Function | Exact bytes | Context/ABI checks |
|---|---:|---|
| `fn_80060094` | 96 | Actor model pointer +0x84, link +0x834; effect allocator r3/r4/r5/r6 arguments and pointer return; conditional effect +0x98 write of 2.5. Sole observed caller is selector-15 action 8. |
| `fn_80060250` | 156 | Subtype widened before unsigned range subtraction; typed contact subobject at +0x5E8, signed +0x100/+0x102 halfwords and pointer +0xC0. Actor has full measured 0x1270 extent. Callee state writer consumes actor plus major/action in r3/r4/r5. |
| `fn_80064F54` | 324 | Fixed parent action and four two-argument child arrays. Original 0x80063ED4/0x80064BAC read parent r3/child r4. Timer comparisons use zero, not epsilon. Final service accepts actor pointer; its return is unused. |
| `fn_80065098` | 140 | Global target object is passed by address, not loaded as a pointer. An explicit local target binding retains the address across the first call. All callee arguments match original setup, including apparently unused arguments. |
| `fn_8006915C` | 192 | Static action dispatch; threshold is float epsilon at 0x801FBAAC, clamp result zero. Displacement is three floats. Original 0x800E9730 body/existing source confirm four argument classes: attachment pointer/identifier, vector pointer and two integers. |
| `fn_8006B878` | 108 | Typed contact/other record and retained pointer across a call. Context high flag and contact bit gate velocity 8.0. Both registry selectors 1D/2E use this response. Actor view retains full measured extent. |
| `fn_8006F674` | 228 | Final C returns a 12-byte Vec and accepts actor plus two by-value Vecs. It reproduces hidden result pointer r3, actor r4, copied vector parameters r5/r6, local rotation copy, matrix/vector calls and result stores. Actor prefix is padded to 0x1270; matrix is 3x4 floats. |
| `fn_8006FD88` | 164 | Context pointer, +0x52430 halfword and actor +0x15B gating; major +0x90 indexes static array; negative flag chooses actor removal, otherwise contact service. Three registry selectors share the pair. |

The by-value aggregate model for `fn_8006F674` is corroborated by original
callers `fn_8006E1C0` and `fn_8006EDB0`: each supplies a result area in r3 and
separate stack copies for the two vector values. The original helper returns
that result pointer in r3. Its matrix builder 0x800F89C4 and vector transform
0x801C8A50 operate on the supplied matrix/vector storage.

An alternative explicit four-pointer C spelling, returning the output pointer,
also matched these 228 bytes in scratch experiment
`03a797be2c2d44b981d9a500cce094c1`. That is ABI-equivalent evidence, not recovery
of an original formal declaration. The final probe uses the by-value aggregate
spelling and was checked again after giving its Actor the measured full extent;
its selected receipt is the one archived beside the final C/header. It is counted
once. Matching should choose a common declaration from all callers before
introducing shared headers, and should not mistake a hidden result pointer for
an actor method receiver or a C++ classification.

Other early attempts are deliberately excluded from exact counts:

- The initial attachment/contact probes used wrong literal values (2.0 rather
  than 2.5; 10.0 rather than 8.0). The literal mapper rejected both; no expected
  operands were substituted. The corrected constants came from original DOL
  bytes and `lfs` use.
- `fn_80065098` initially compiled to 136 versus 140 bytes without the retained
  local target address. The final binding matches 140 bytes.
- `fn_8006915C` initially used a zero threshold and compiled to 184 versus
  192 bytes. The original pool/loads establish epsilon; the corrected probe
  matches all 192 bytes.
- `fn_8006F674` initially omitted the separate rotation copy and aggregate
  return convention. Those shapes compiled to 204 and 224 bytes. The final
  aggregate source matches all 228 bytes; no compiler flag change was needed.

The partial field names and inferred formal declarations are research context,
not canonical ABI authority. Existing source declarations and other callers
must be composed and checked during normal matching/promotion. A function match
alone does not prove historical language, exact toolchain release, complete
record layout, source ownership or all callers' contracts.
