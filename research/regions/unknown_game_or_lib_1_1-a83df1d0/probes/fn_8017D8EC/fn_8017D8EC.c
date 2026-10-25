#include "fn_8017D8EC.h"
void fn_8017D8EC(void *unused, int enabled) {
    EntityLookupRecord *record;
    if (enabled == 1) {
        record = fn_8011C894(3); record->flags |= 4;
        record = fn_8011C894(4); record->flags |= 4;
        record = fn_8011C894(5); record->flags |= 4;
        record = fn_8011C894(0x31); record->flags |= 4;
    } else {
        record = fn_8011C894(3); record->flags &= ~4u;
        record = fn_8011C894(4); record->flags &= ~4u;
        record = fn_8011C894(5); record->flags &= ~4u;
        record = fn_8011C894(0x31); record->flags &= ~4u;
    }
}
