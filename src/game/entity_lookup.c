typedef struct EntityLookupRecord {
    unsigned char before_flags[0x8c];
    unsigned int flags;
    unsigned char before_id[0x7b8 - 0x90];
    unsigned short id;
    unsigned char tail[0x7c8 - 0x7ba];
} EntityLookupRecord;

extern unsigned char *lbl_803381B0;

EntityLookupRecord *findActiveEntityById(int entity_id)
{
    unsigned char *context = lbl_803381B0;
    EntityLookupRecord *entities = *(EntityLookupRecord **)(context + 0x0c);
    EntityLookupRecord *entity;

    for (entity = entities; entity < entities + *(int *)(context + 0x40); ++entity) {
        if ((entity->flags & 3) == 3 && entity->id == entity_id) {
            return entity;
        }
    }
    return 0;
}
