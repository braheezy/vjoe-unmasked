"""Initial standalone probe reconstructions; write only original-unit scratch."""
from pathlib import Path

R = Path(__file__).resolve().parents[3]
S = R / 'scratch/unknown/pre_main_01_1'
S.mkdir(parents=True, exist_ok=True)

def put(name, header, source):
    for suffix, text in [('h', header), ('c', '#include "'+name+'.h"\n\n'+source)]:
        p = S / (name+'.'+suffix)
        if p.exists():
            raise ValueError('Preserve existing probe: '+str(p))
        p.write_text(text.strip()+'\n')
    (S/(name+'.notes.md')).write_text(
        '# '+name+' region compiler probe\n\n'
        'Reconstructed ordinary C from original linked assembly. ProDG 3.9.3 -c -O3 fixed. '
        'Partial types preserve observed offsets; names are analytical, not recovered declarations. '
        'No inline assembly, instruction masking, promotion or compiler changes. '
        'Read result.json from the latest experiment for exact status.\n')

put('fn_80030F5C', '''
typedef struct Effect Effect;
typedef struct Actor { unsigned char pad[0x8B4]; Effect *links[32]; } Actor;
extern int fn_800C3358(Effect *, int);
extern void fn_8019CAC0(Effect *);
''', '''
void fn_80030F5C(Actor *a) {
    Effect **p = a->links;
    unsigned int i;
    for (i = 0; i < 32; i++, p++) {
        if (*p) {
            if (fn_800C3358(*p, 0x11C)) fn_8019CAC0(*p);
            *p = 0;
        }
    }
}
''')
put('fn_80031868', '''
typedef struct Actor {
    unsigned char pad[0x9B6]; unsigned short flags;
    unsigned char pad9b8[0x1C]; float gauge;
} Actor;
extern void fn_80032268(Actor *);
''', '''
void fn_80031868(Actor *a, float amount) {
    a->gauge -= amount;
    if (a->gauge <= 0.0f) {
        a->gauge = 0.0f;
        if (a->flags & 1) fn_80032268(a);
    } else if (a->gauge < 333.3333435058594f) {
        a->flags |= 1;
    }
}
''')
put('fn_80032EF8', '''
typedef struct Context { unsigned char pad[0xC9C]; float period; } Context;
extern Context *lbl_803381B0;
''', '''
float fn_80032EF8(float x) {
    float period = lbl_803381B0->period;
    float half = period * 0.5f;
    for (;;) {
        if (x > half) x -= period;
        else if (x < -half) x += period;
        else return x;
    }
}
''')
put('fn_80032F30', '''
typedef struct Actor { unsigned char pad[0x70]; float heading; } Actor;
extern float fn_80032CF8(Actor *);
''', '''
int fn_80032F30(Actor *a) {
    if (fn_80032CF8(a) > 0.0f) {
        if (a->heading < 1.5707963705062866f && a->heading > -1.5707963705062866f) return 1;
    } else {
        if (a->heading > 1.5707963705062866f || a->heading < -1.5707963705062866f) return 1;
    }
    return 0;
}
''')
put('fn_80033FA4', '''
typedef struct Actor { unsigned char pad[0x91]; unsigned char action; } Actor;
extern int fn_800A214C(Actor *, int);
extern void fn_80036EB8(Actor *);
extern void (*lbl_802168C0[])(Actor *);
''', '''
void fn_80033FA4(Actor *a) {
    if (!fn_800A214C(a, 0x14)) fn_80036EB8(a);
    lbl_802168C0[a->action](a);
}
''')
put('fn_80036B58', '''
typedef struct Effect { unsigned char pad[0x222]; unsigned short id; } Effect;
typedef struct Actor { unsigned char pad[0x8B4]; Effect *links[32]; } Actor;
extern void fn_8019CAC0(Effect *);
''', '''
void fn_80036B58(Actor *a) {
    Effect **p = a->links;
    unsigned int i;
    for (i = 0; i < 32; i++, p++) {
        if (*p) {
            if ((unsigned int)((*p)->id - 0x11E) <= 1) fn_8019CAC0(*p);
            *p = 0;
        }
    }
}
''')
put('fn_8003D574', '''
typedef struct Actor {
    unsigned char pad[0x6EA]; short contacts;
    unsigned char pad6ec[0x8C0]; short health;
} Actor;
typedef struct Context { unsigned char pad[0xAA4]; unsigned int flags; } Context;
extern Context *lbl_803381B0;
extern unsigned int fn_8019D630(void);
extern unsigned int fn_80129E1C(void *, unsigned int, unsigned int);
extern void fn_800A270C(Actor *, int);
extern void fn_800FE8C0(Actor *, int, int);
''', '''
void fn_8003D574(Actor *a) {
    if (a->contacts) {
        if (fn_8019D630() & 1) {
            switch ((int)(fn_8019D630() & 3)) {
            case 0: fn_80129E1C(a, 0x10, 0); break;
            case 1: fn_80129E1C(a, 0x11, 0); break;
            case 2: fn_80129E1C(a, 0x12, 0); break;
            default: fn_80129E1C(a, 0x10, 0); break;
            }
        }
        if (lbl_803381B0->flags & 0x49000000) fn_800A270C(a, 0xA);
        else fn_800A270C(a, 0x1E);
        if (a->health <= 0) fn_800FE8C0(a, 6, 0);
    }
}
''')
print('Prepared seven ordinary-C probes under', S.relative_to(R))
