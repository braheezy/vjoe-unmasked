/* Research only: inferred offsets from fn_8011C894. Not registered source. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct EntityProbe {
    unsigned char before_flags[0x8c];
    u32 flags;
    unsigned char before_id[0x7b8 - 0x90];
    u16 id;
    unsigned char tail[0x7c8 - 0x7ba];
} EntityProbe;
typedef struct ContextProbe {
    unsigned char before_entities[0x0c];
    EntityProbe* entities;
    unsigned char before_count[0x40 - 0x10];
    u32 count;
} ContextProbe;
extern ContextProbe* lbl_803381B0;

EntityProbe* fn_8011C894(u32 id) {
    ContextProbe* context = lbl_803381B0;
    EntityProbe* current = context->entities;
    EntityProbe* end = current + context->count;
    for (; current < end; ++current) {
        if ((current->flags & 3) == 3 && current->id == id) {
            return current;
        }
    }
    return 0;
}
