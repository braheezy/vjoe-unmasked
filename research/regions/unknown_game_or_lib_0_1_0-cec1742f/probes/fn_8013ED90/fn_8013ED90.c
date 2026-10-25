#include "fn_8013ED90.h"
void fn_8013ED90(int mode) {
    Lookup *object;
    if (mode == 1) {
        object = fn_8011C894(0x120);
        object->flags |= 4u;
        object = fn_8011C894(0x121);
        object->flags |= 4u;
        object = fn_8011C894(0x122);
        object->flags |= 4u;
        object = fn_8011C894(0x123);
        object->flags |= 4u;
        object = fn_8011C894(0x124);
        object->flags |= 4u;
        object = fn_8011C894(0x125);
        object->flags |= 4u;
        object = fn_8011C894(0x126);
        object->flags |= 4u;
        object = fn_8011C894(0x127);
        object->flags |= 4u;
        object = fn_8011C894(0x128);
        object->flags |= 4u;
        object = fn_8011C894(0x129);
        object->flags |= 4u;
        object = fn_8011C894(0x12a);
        object->flags |= 4u;
        object = fn_8011C894(0x12b);
        object->flags |= 4u;
        object = fn_8011C894(0x12c);
        object->flags |= 4u;
    } else {
        object = fn_8011C894(0x120);
        object->flags &= ~4u;
        object = fn_8011C894(0x121);
        object->flags &= ~4u;
        object = fn_8011C894(0x122);
        object->flags &= ~4u;
        object = fn_8011C894(0x123);
        object->flags &= ~4u;
        object = fn_8011C894(0x124);
        object->flags &= ~4u;
        object = fn_8011C894(0x125);
        object->flags &= ~4u;
        object = fn_8011C894(0x126);
        object->flags &= ~4u;
        object = fn_8011C894(0x127);
        object->flags &= ~4u;
        object = fn_8011C894(0x128);
        object->flags &= ~4u;
        object = fn_8011C894(0x129);
        object->flags &= ~4u;
        object = fn_8011C894(0x12a);
        object->flags &= ~4u;
        object = fn_8011C894(0x12b);
        object->flags &= ~4u;
        object = fn_8011C894(0x12c);
        object->flags &= ~4u;
    }
}
