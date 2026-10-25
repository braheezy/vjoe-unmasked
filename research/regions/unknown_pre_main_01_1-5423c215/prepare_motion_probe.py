"""Larger 06/0C/DA action-5 probe, supplementing dispatch and cleanup evidence."""
from pathlib import Path
import json
O=Path(__file__).resolve().parent
R=O.parents[2]
S=R/'scratch/unknown/pre_main_01_1'
data=json.loads((O/'artifacts/referenced-data.json').read_text())
def literal(a):
    v=next(d for d in data if int(d['address'],16)==a)['f32'][0]
    return repr(v)+'f'
header='''
typedef struct Actor {
    unsigned char pad0[0x64]; float y;
    unsigned char pad68[0x2A]; unsigned char stage;
    unsigned char pad93[0x71D]; float phase;
    unsigned char pad7b4[0x224]; float reset_timer;
    unsigned char pad9dc[0x10]; float timescale;
} Actor;
typedef struct Context { unsigned char pad[0x52484]; float frame; } Context;
extern Context *lbl_803381B0;
extern float func_801B5D1C(float);
extern void (*lbl_80216960[])(Actor *);
'''
source='''
#include "fn_80039050.h"

void fn_80039050(Actor *a) {
    float scaled = lbl_803381B0->frame * a->timescale;
    a->phase += scaled * @STEP@;
    while (a->phase >= @PI@) a->phase -= @TAU@;
    while (a->phase <= @NPI@) a->phase += @TAU@;
    a->y += func_801B5D1C(a->phase) * @AMPLITUDE@ * scaled;
    lbl_80216960[a->stage](a);
    a->reset_timer = @TIMER@;
}
'''
for key,a in [('STEP',0x801F8F80),('PI',0x801F8F84),('TAU',0x801F8F88),
              ('NPI',0x801F8F8C),('AMPLITUDE',0x801F8F90),('TIMER',0x801F8F94)]:
    source=source.replace('@'+key+'@',literal(a))
notes=('# fn_80039050 motion and dispatch probe\n\nComplete 276-byte controller action 5: frame-scaled '
       'phase, two wrapping loops, scalar trigonometric call, floating multiply/add, static substage '
       'dispatch and timer reset. Pin ProDG 3.9.3 -c -O3. Partial measured struct offsets; names '
       'are analytical. No inline assembly or masked operands.\n')
for suffix,s in [('h',header),('c',source),('notes.md',notes)]:
    p=S/('fn_80039050.'+suffix)
    if p.exists():raise ValueError('Preserve '+str(p))
    p.write_text(s.strip()+'\n')
