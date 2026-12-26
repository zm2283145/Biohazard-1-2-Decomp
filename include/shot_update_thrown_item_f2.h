#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > shot_update_thrown_item_f2.h */
#ifndef SHOT_UPDATE_THROWN_ITEM_F2_H
#define SHOT_UPDATE_THROWN_ITEM_F2_H

#include "common.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "shot.h"
#include "row_views_f2.h"

typedef struct {
    u8 unk0;
    u8 flags;           /* 0x01 */
    u8 what;            /* 0x02 */
    u8 who[4];          /* 0x03 */
} ShotTouch;

typedef struct {
    u8 unk0;
    u8 visible;         /* 0x01 */
    u8 unk2;
    u8 item;            /* 0x03 */
    u8 unk4[4];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x12 - 0xE];
    s16 life;           /* 0x12 */
    u8 unk14[0x28 - 0x14];
    void *owner;        /* 0x28 */
    u8 unk2C[0x38 - 0x2C];
    Vec3 pos;           /* 0x38 */
    u8 unk44[0x90 - 0x44];
    s16 rot[4];         /* 0x90 */
    s16 spin[4];        /* 0x98 */
    u8 unkA0[0xC0 - 0xA0];
    Vec3 vel;           /* 0xC0 */
    u8 unkCC[0x114 - 0xCC];
    ShotTouch touch;    /* 0x118 */
    u8 unk11B[0x160 - 0x11B];
    Vec3 side;          /* 0x164 */
} ItemShot;

typedef struct {
    u8 unk0[0x36];
    u16 id;             /* 0x36 */
    u8 unk38[0x200 - 0x38];
    Vec3 pos;           /* 0x200 */
    Vec3 vel;           /* 0x20C */
    u8 unk218[4];
    s16 rot[4];         /* 0x21C */
    s16 spin[4];        /* 0x224 */
    u8 unk22C[0x23C - 0x22C];
    u32 flags;          /* 0x23C */
} ThrownItem;

typedef struct {
    u8 unk0[0x1C];
    ThrownItem *obj;    /* 0x1C */
    u8 unk20[0x3C - 0x20];
} ItemRow;

typedef struct {
    u8 id;              /* 0x00 */
    u8 next;            /* 0x01 */
    u8 sound;           /* 0x02 */
} ThrownEnd;

extern ItemRow gRoomItems[];
extern ThrownEnd D_00717500[];
extern s8 D_00717501[][3];

Shot *create_shot();
void Light_SpawnFollowFlash();
f32 Coll_GetFloorHeight();
void route_packed_sound_byte();
void Sound_StartFromBank();

void Shot_UpdateThrownItem(ItemShot *w);

#endif
#endif
