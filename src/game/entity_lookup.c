typedef struct EntityLookupRecord {
    unsigned char before_flags[0x8c];
    unsigned int flags;
    unsigned char before_id[0x7b8 - 0x90];
    unsigned short id;
    unsigned char tail[0x7c8 - 0x7ba];
} EntityLookupRecord;

extern unsigned char *lbl_803381B0;

EntityLookupRecord *fn_8011C894(int id)
{
    unsigned char *context = lbl_803381B0;
    EntityLookupRecord *start = *(EntityLookupRecord **)(context + 0x0c);
    EntityLookupRecord *current;

    for (current = start; current < start + *(int *)(context + 0x40); ++current) {
        if ((current->flags & 3) == 3 && current->id == id) {
            return current;
        }
    }
    return 0;
}
