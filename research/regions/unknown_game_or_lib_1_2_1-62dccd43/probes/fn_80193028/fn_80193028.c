#include "fn_80193028.h"
void fn_80193028(Vec3 *position, Vec3 *center, Vec3 *extent, int bit) {
 if (position->y < center->y + extent->y && position->y > center->y - extent->y
     && position->z < center->z + extent->z && position->z > center->z - extent->z) {
  lbl_803381B0->trigger_bits[bit >> 5] |= 0x80000000U >> (bit & 31);
 }
}
