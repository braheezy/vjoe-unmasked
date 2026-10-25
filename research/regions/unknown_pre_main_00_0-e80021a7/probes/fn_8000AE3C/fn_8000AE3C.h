typedef struct Request { volatile unsigned int flags; unsigned char pad[0x5c-4]; int count; } Request;
typedef struct DiscInfo { unsigned char pad[0x2c]; Request *request; } DiscInfo;
