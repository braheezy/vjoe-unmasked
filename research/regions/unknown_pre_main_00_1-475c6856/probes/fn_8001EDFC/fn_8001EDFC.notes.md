# fn_8001EDFC admission probe

Observed: 564-byte contact/damage state callback paired with 0x8001EC2C
in controller registry 0x8021CFD8/0x8021CFDC. Uses contact +0x5E8, its
count +0x102 and record pointer +0xC0, masks, difficulty/gameplay flags,
pending health delta, damage amounts 100/50/10, state 2 and death state 6.
Plain standalone C, inferred layouts; fixed compiler, no promotion.

Exact result: c3c5c22f8cce4cd19df32e00f1b05126, all 564 bytes.
The preceding 564-byte attempt differed in 23 bytes. Initializing the player
pointer before the contact pointer and loading the hit flags before clearing
actor flags reproduced the original register allocation and instruction order.
No target bytes, masks, compiler flags or tool code were changed.
