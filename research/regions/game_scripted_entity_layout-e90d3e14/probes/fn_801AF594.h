#ifndef SCRIPTED_ENTITY_LAYOUT_PROBE_H
#define SCRIPTED_ENTITY_LAYOUT_PROBE_H
/* Compiler-synthesized zero initialization calls libc memset. Bind that
 * name to the audited original implementation, without emitted instructions. */
extern void *memset(void *, int, unsigned int) __attribute__((alias("memset_like")));
extern int fn_80129D10(int, int);
extern void *fn_800C5228(int, int, float *, int);
extern void func_801B02C4(void *);
extern void func_801B02AC(void *, float, float, float);
typedef struct ResourceTable { int v[7]; } ResourceTable;
typedef struct ParameterTable { float v[8]; } ParameterTable;
extern const ResourceTable lbl_8020DFD8[], lbl_8020DFF4[], lbl_8020E010[];
extern const ParameterTable lbl_8020E02C[], lbl_8020E04C[], lbl_8020E06C[];
extern const ParameterTable lbl_8020E08C[], lbl_8020E0AC[], lbl_8020E0CC[];
#endif
