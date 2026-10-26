typedef unsigned char u8;
typedef unsigned int u32;
typedef struct AnimSnapshot {u32 words[16];} AnimSnapshot;
typedef struct HistoryRecord {
 AnimSnapshot anim;
 float x,y,z; u32 unk4c;
 float facing; u8 tail[0x10];
} HistoryRecord;
typedef struct PlayerHistory {
 u8 pad0[0x60]; float x,y,z; u32 unk6c; float facing;
 u8 pad74[0xcc-0x74]; AnimSnapshot anim;
 u8 pad10c[0x112c-0x10c]; HistoryRecord history[60];
} PlayerHistory;
