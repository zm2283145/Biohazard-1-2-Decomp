// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > rooms > objects > objects_14_f2.c */
#define UPSTREAM_F2_PORT 1
#include "common.h"
#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
typedef struct {
    f32 pos[3];         /* 0x000 */
    s32 unkC;           /* 0x00C */
    s32 unk10;          /* 0x010 */
    u8 a[0x480];        /* 0x014 */
    u8 b[0x480];        /* 0x494 */
    u32 flags[8];       /* 0x914: bit 0 on, bits 16-22 and 24-30 */
} RoomExtraDef;
typedef struct {
    f32 pos[3];         /* 0x000 */
    s16 unkC;           /* 0x00C */
    s16 unkE;           /* 0x00E */
    u8 a[0x480];        /* 0x010 */
    u8 b[0x480];        /* 0x490 */
    struct {
        u8 on;
        u8 x;
        u8 y;
        s8 unk3;
    } e[8];             /* 0x910 */
} RoomExtra;
typedef struct {
    s8 used;
    u8 room;            /* 0x01 */
    u8 unk2[2];
    u16 kind;           /* 0x04 */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u16 dir;            /* 0x14 */
    u8 unk16[0xA];
    s32 flags;          /* 0x20 */
    u8 unk24[0x1C];
} RoomExtraSlot;
extern u8 gRoomObjectsActive;
extern s8 D_24B1AC;
extern RoomExtraSlot gRoomObjects[16];
extern RoomExtra gRoomGrid;
void *memcpy(void *d, const void *s, u32 n);
void Grid_AddCollision(RoomExtraSlot *s);

