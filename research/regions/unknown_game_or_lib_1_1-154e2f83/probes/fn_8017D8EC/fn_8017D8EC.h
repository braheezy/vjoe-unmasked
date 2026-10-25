typedef unsigned int u32;
typedef struct EntityLookupRecord {
 unsigned char before_flags[0x8c]; u32 flags;
 unsigned char before_id[0x7b8-0x90]; unsigned short id;
 unsigned char tail[0x7c8-0x7ba];
} EntityLookupRecord;
extern EntityLookupRecord *fn_8011C894(int selector);
