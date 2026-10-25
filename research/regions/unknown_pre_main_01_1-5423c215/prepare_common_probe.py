"""Reconstruct complete common action 12 as a standalone compiler probe."""
from pathlib import Path
R = Path(__file__).resolve().parents[3]
S = R/'scratch/unknown/pre_main_01_1'
name = 'fn_8003FCAC'
header = '''
typedef struct Vec { float x, y, z; } Vec;
typedef struct Actor {
    unsigned char pad0[0x60]; Vec position;
    unsigned char pad6c[4]; float heading;
    unsigned char pad74[0x10]; void *model;
    unsigned char pad88[8]; unsigned char major, action, stage, substage, kind;
    unsigned char pad95[0xE7]; unsigned int model_flags;
    unsigned char pad180[0x654]; unsigned char special;
} Actor;
typedef struct Context { unsigned char pad[0x52484]; float frame; } Context;
extern Context *lbl_803381B0;
extern Actor lbl_802C6280;
extern int fn_800E348C(Actor *, unsigned int, unsigned int, int, unsigned int);
extern int fn_800E36CC(Actor *);
extern Actor *fn_8019D610(void *, unsigned int);
extern float fn_800E90A4(const Vec *, const Vec *);
extern float fn_800E9358(const Vec *, const Vec *, float, float);
extern void fn_8005D564(Actor *, int, int);
extern void fn_80018CF0(Actor *, int, int);
extern void fn_800FE8D8(Actor *, int, int, int, int);
'''
source = '''
#include "fn_8003FCAC.h"

void fn_8003FCAC(Actor *a) {
    float frame = lbl_803381B0->frame;
    Actor *player = &lbl_802C6280;
    Vec point;
    Actor *bone;
    switch (a->stage) {
    case 0:
        fn_800E348C(a, 0x45, 0, 1, 8);
        a->stage++;
    case 1:
        fn_800E36CC(a);
        bone = fn_8019D610(player->model, 1);
        point.x = bone->position.x + player->position.x;
        point.y = bone->position.y + player->position.y;
        point.z = bone->position.z + player->position.z;
        if (fn_800E90A4(&a->position, &point) <= 96100.0f) a->stage++;
        break;
    case 2:
        fn_800E348C(a, 0x46, 0, 1, 8);
        a->model_flags &= ~0x01000000;
        a->model_flags |= 0x00800000;
        a->model_flags &= ~0x00400000;
        a->stage++;
        a->model_flags &= ~0x4000;
        a->model_flags |= 0x8000;
    case 3:
        a->heading += fn_800E9358(&a->position, &player->position, a->heading, frame * 0.10471975803375244f);
        while (a->heading >= 3.1415927410125732f) a->heading -= 6.2831854820251465f;
        while (a->heading <= -3.1415927410125732f) a->heading += 6.2831854820251465f;
        if (fn_800E36CC(a)) a->stage++;
        break;
    case 4:
        fn_800E348C(a, 0x47, 0, 1, 4);
        if (a->kind == 0x14) fn_8005D564(a, 0, 0);
        else {
            fn_80018CF0(a, 2, 0);
            a->model_flags |= 0x4000;
            a->model_flags &= ~0x8000;
        }
        a->special = 1;
        a->stage++;
    case 5:
        if (fn_800E36CC(a)) fn_800FE8D8(a, 1, 1, 3, 0);
        break;
    }
}
'''
for suffix, content in [('h',header),('c',source),('notes.md',
    '# Common action 12 compiler probe\n\nComplete 668-byte staged target-distance/heading/animation handler. '
    'Global action table slot 12 is at 0x8021408C. Measured types/offsets only; not canonical source. '
    'ProDG 3.9.3 -c -O3 fixed. Actual animation, vector/heading and state-change callees inspected. '
    'No inline assembly or masked operands. See experiment receipt for match status.\n')]:
    p=S/(name+'.'+suffix)
    if p.exists(): raise ValueError('Preserve existing '+str(p))
    p.write_text(content.strip()+'\n')
print('Prepared common-action probe')
