#include "include_asm.h"

typedef unsigned int u32;

extern u32* lbl_80337674;
extern void fn_801D0E9C(void*);

INCLUDE_ASM(movie_audio_callback)
{
#include "asm/nonmatchings/redhot/movie/movie_audio_callback.s"
}

INCLUDE_ASM(fn_800E5DC4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E5DC4.s"
}

void fn_800E5E2C(int arg0) {
    u32* base = lbl_80337674;

    if (arg0 == (int)(base + 3) && (base[3] & 2)) {
        fn_801D0E9C(*(void**)(arg0 + 0x14));
    }
}

INCLUDE_ASM(fn_800E5E6C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E5E6C.s"
}

INCLUDE_ASM(fn_800E5ED0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E5ED0.s"
}

INCLUDE_ASM(fn_800E649C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E649C.s"
}

INCLUDE_ASM(fn_800E6660)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6660.s"
}

INCLUDE_ASM(fn_800E666C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E666C.s"
}

INCLUDE_ASM(fn_800E6678)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6678.s"
}

INCLUDE_ASM(fn_800E667C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E667C.s"
}

INCLUDE_ASM(fn_800E6680)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6680.s"
}

INCLUDE_ASM(fn_800E6764)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6764.s"
}

INCLUDE_ASM(fn_800E67B8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E67B8.s"
}

INCLUDE_ASM(fn_800E67C4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E67C4.s"
}

INCLUDE_ASM(fn_800E67D0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E67D0.s"
}

INCLUDE_ASM(fn_800E67D4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E67D4.s"
}

INCLUDE_ASM(fn_800E67D8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E67D8.s"
}

INCLUDE_ASM(fn_800E6864)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6864.s"
}

INCLUDE_ASM(fn_800E6890)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6890.s"
}

INCLUDE_ASM(fn_800E689C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E689C.s"
}

INCLUDE_ASM(fn_800E68A8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E68A8.s"
}

INCLUDE_ASM(fn_800E68AC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E68AC.s"
}

INCLUDE_ASM(fn_800E68B0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E68B0.s"
}

INCLUDE_ASM(fn_800E693C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E693C.s"
}

INCLUDE_ASM(fn_800E6968)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6968.s"
}

INCLUDE_ASM(fn_800E6974)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6974.s"
}

INCLUDE_ASM(fn_800E6980)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6980.s"
}

INCLUDE_ASM(fn_800E6984)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6984.s"
}

INCLUDE_ASM(fn_800E6988)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6988.s"
}

INCLUDE_ASM(fn_800E6A14)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6A14.s"
}

INCLUDE_ASM(fn_800E6A40)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6A40.s"
}

INCLUDE_ASM(fn_800E6A4C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6A4C.s"
}

INCLUDE_ASM(fn_800E6A58)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6A58.s"
}

INCLUDE_ASM(fn_800E6A5C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6A5C.s"
}

INCLUDE_ASM(fn_800E6A60)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6A60.s"
}

INCLUDE_ASM(fn_800E6AEC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6AEC.s"
}

INCLUDE_ASM(fn_800E6B18)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6B18.s"
}

INCLUDE_ASM(fn_800E6B24)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6B24.s"
}

INCLUDE_ASM(fn_800E6B30)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6B30.s"
}

INCLUDE_ASM(fn_800E6B34)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6B34.s"
}

INCLUDE_ASM(fn_800E6B38)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6B38.s"
}

INCLUDE_ASM(fn_800E6BAC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6BAC.s"
}

INCLUDE_ASM(fn_800E6BD8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6BD8.s"
}

INCLUDE_ASM(fn_800E6BE4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6BE4.s"
}

INCLUDE_ASM(fn_800E6BF0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6BF0.s"
}

INCLUDE_ASM(fn_800E6BF4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6BF4.s"
}

INCLUDE_ASM(fn_800E6BF8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6BF8.s"
}

INCLUDE_ASM(fn_800E6C6C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6C6C.s"
}

INCLUDE_ASM(fn_800E6C98)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6C98.s"
}

INCLUDE_ASM(fn_800E6CA4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6CA4.s"
}

INCLUDE_ASM(fn_800E6CB0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6CB0.s"
}

INCLUDE_ASM(fn_800E6CB4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6CB4.s"
}

INCLUDE_ASM(fn_800E6CB8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6CB8.s"
}

INCLUDE_ASM(fn_800E6D2C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6D2C.s"
}

INCLUDE_ASM(fn_800E6D58)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6D58.s"
}

INCLUDE_ASM(fn_800E6D64)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6D64.s"
}

INCLUDE_ASM(fn_800E6D70)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6D70.s"
}

INCLUDE_ASM(fn_800E6D74)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6D74.s"
}

INCLUDE_ASM(fn_800E6D78)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6D78.s"
}

INCLUDE_ASM(fn_800E6EAC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6EAC.s"
}

INCLUDE_ASM(fn_800E6F30)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6F30.s"
}

INCLUDE_ASM(fn_800E7014)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7014.s"
}

INCLUDE_ASM(fn_800E7080)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7080.s"
}

INCLUDE_ASM(fn_800E7120)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7120.s"
}

INCLUDE_ASM(fn_800E7168)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7168.s"
}

INCLUDE_ASM(fn_800E73B0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E73B0.s"
}

INCLUDE_ASM(fn_800E77E0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E77E0.s"
}

INCLUDE_ASM(fn_800E7838)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7838.s"
}

INCLUDE_ASM(fn_800E7858)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7858.s"
}

INCLUDE_ASM(fn_800E78F8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E78F8.s"
}

INCLUDE_ASM(fn_800E79CC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E79CC.s"
}

INCLUDE_ASM(fn_800E7A64)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7A64.s"
}

INCLUDE_ASM(fn_800E7ADC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7ADC.s"
}

INCLUDE_ASM(fn_800E7BE8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7BE8.s"
}

INCLUDE_ASM(fn_800E7CD8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7CD8.s"
}

INCLUDE_ASM(fn_800E7E04)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7E04.s"
}

INCLUDE_ASM(fn_800E7E6C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7E6C.s"
}

INCLUDE_ASM(fn_800E7F68)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7F68.s"
}

INCLUDE_ASM(fn_800E80D8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E80D8.s"
}

INCLUDE_ASM(fn_800E8310)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8310.s"
}

INCLUDE_ASM(fn_800E8354)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8354.s"
}

INCLUDE_ASM(fn_800E8398)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8398.s"
}

INCLUDE_ASM(fn_800E841C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E841C.s"
}

INCLUDE_ASM(fn_800E8424)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8424.s"
}

INCLUDE_ASM(fn_800E842C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E842C.s"
}

INCLUDE_ASM(fn_800E8564)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8564.s"
}

INCLUDE_ASM(fn_800E856C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E856C.s"
}

INCLUDE_ASM(fn_800E8578)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8578.s"
}

INCLUDE_ASM(fn_800E8584)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8584.s"
}

INCLUDE_ASM(fn_800E858C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E858C.s"
}

INCLUDE_ASM(fn_800E8690)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8690.s"
}

INCLUDE_ASM(fn_800E8700)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8700.s"
}

INCLUDE_ASM(fn_800E875C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E875C.s"
}

INCLUDE_ASM(fn_800E87B4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E87B4.s"
}

INCLUDE_ASM(dvd_read_callback)
{
#include "asm/nonmatchings/redhot/movie/dvd_read_callback.s"
}

INCLUDE_ASM(fn_800E89A0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E89A0.s"
}

INCLUDE_ASM(fn_800E8A10)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8A10.s"
}

INCLUDE_ASM(fn_800E8A34)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8A34.s"
}

INCLUDE_ASM(fn_800E8A94)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8A94.s"
}

INCLUDE_ASM(fn_800E8AA4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8AA4.s"
}

INCLUDE_ASM(fn_800E8AF4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8AF4.s"
}

INCLUDE_ASM(fn_800E8C98)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8C98.s"
}

INCLUDE_ASM(fn_800E8CF0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8CF0.s"
}

INCLUDE_ASM(fn_800E8D38)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8D38.s"
}

INCLUDE_ASM(fn_800E8D60)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8D60.s"
}
