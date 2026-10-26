#pragma once
typedef struct Vec3 { float x,y,z; } Vec3;
typedef struct Actor { unsigned char pad[0x19C]; Vec3 position; } Actor;
extern Actor lbl_802C6280;
extern float fn_800E90EC(const Vec3 *, const Vec3 *);
extern float fn_800E90A4(const Vec3 *, const Vec3 *);
extern float func_801B5900(float);
