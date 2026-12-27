/* FILE 2 ONLY | game > rooms > objects > objects_11_f2.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "ver.h"
#include "script.h"
extern u8 gOptionsWorkMemory[];
extern u8 D_003065A7[];

extern s8 D_0024B19C;
extern s8 D_0024B1A0;
extern s8 gRoomObjectsPlaced;
extern s8 gRoomObjectsActive;
extern s8 D_0023BF54;
extern RoomObjRec gRoomObjects[0x10];
extern u8 gRoomGrid[0x930];
void *memset(void *dst, s32 c, u32 n);
extern u16 gOptionsScenario[];
s32 sprintf(char *dst, const char *fmt, ...);

/* One placement of the room's .sto file (File 2: 20 bytes). */
typedef struct {
    u8 room;        /* 0x00 */
    u8 unk1;        /* 0x01 */
    u8 type;        /* 0x02: not read here */
    s8 unk3;        /* 0x03 */
    s8 unk4;        /* 0x04 */
    u8 unk5;        /* 0x05 */
    u8 unk6;        /* 0x06 */
    s8 size[3];     /* 0x07 */
    s8 unkA;        /* 0x0A */
    s8 unkB;        /* 0x0B */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 unkE;        /* 0x0E */
    u8 unkF;        /* 0x0F */
    u32 flags;      /* 0x10 */
} StoSpotF2;

/* The room object record as the placements fill it in. */
typedef struct {
    u8 pad0[4];
    u8 unk4;        /* 0x04 */
    u8 unk5;        /* 0x05 */
    u8 unk6;        /* 0x06 */
    u8 pad7[0x14 - 7];
    s16 unk14;      /* 0x14 */
    s8 unk16;       /* 0x16 */
    s8 unk17;       /* 0x17 */
    u8 unk18;       /* 0x18 */
    u8 pad19[0x1D - 0x19];
    s8 size[3];     /* 0x1D */
    u32 flags;      /* 0x20 */
    s8 unk24;       /* 0x24 */
    s8 unk25;       /* 0x25 */
    u8 unk26;       /* 0x26 */
    u8 pad27[2];
    s8 unk29;       /* 0x29 */
    s8 unk2A;       /* 0x2A */
} RoomObjView;

char D_00753B68[] = "r%03d.sto";
void func_00688840(void);
RoomObjView *func_00688890(u8 room, u8 unk2);

/* A room object as File 2 lays it out. */
typedef struct RoomObjF2 {
    u8 pad00[3];
    u8 unk3; /* 0x03 */
    u8 type; /* 0x04 */
    u8 pad05;
    u8 index; /* 0x06 */
    u8 pad07[0x14 - 0x07];
    u16 unk14; /* 0x14 */
    u8 pad16[0x20 - 0x16];
    u32 flags; /* 0x20 */
    u8 pad24[0x2C - 0x24];
    void *thing; /* 0x2C */
} RoomObjF2;
extern u8 D_475080[];
ItemObj *func_00688EF0(s32 a, u8 type, u8 index);
s32 resolve_resource_byte_id_table32(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, void *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00688950(RoomObjF2 *r);
extern s32 D_24AFCC;
extern DrawObjFull gPlayers[];

char D_00753B38[] = "%s/r%03d.sto";

char D_00753B50[24] = "data/rom/scene/obj_set";

/* Clears the room object records, the room's grid data (gRoomGrid) and the five counters that go with them.
   File 2 only. */
void func_00688840(void) {
    memset(gRoomObjects, 0, sizeof(gRoomObjects));
    memset(gRoomGrid, 0, sizeof(gRoomGrid));
    D_0023BF54 = 0;
    gRoomObjectsActive = 0;
    gRoomObjectsPlaced = 0;
    D_0024B1A0 = 0;
    D_0024B19C = 0;
}

/* Loads the room's placements (r%03d.sto, format 3: {3, n, n spots of 0x14 bytes}) and makes a room object of each, up to
   the 15 the table holds.
   File 2 only. */
void RoomObj_LoadPlacementsF2(void) {
    char name[0x40];
    s32 *buf;
    RoomObjView *r;
    s32 i;
    s32 n;
    StoSpotF2 *spot;

    func_00688840();
    buf = *(s32 **)gOptionsWorkMemory;
    if (*(s8 *)D_003065A7 == 0) {
        sprintf(name, D_00753B38, D_00753B50, *(u16 *)&gOptionsScenario);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) <= 0) {
            return;
        }
    } else {
        sprintf(name, D_00753B68, gOptionsScenario[0]);
        if (read_room_file(name, buf) == 0) {
            return;
        }
    }
    n = buf[1];
    spot = (StoSpotF2 *)(buf + 2);
    if (buf[0] != 3 || (i = 0, n == 0)) { /* match: i is cleared between the two tests */
        return;
    }
    for (i = 0; i < n; i++, spot++) {
        r = func_00688890(spot->room, spot->unk1);
        if (r == NULL) {
            return;
        }
        r->unk4 = spot->unkD;
        r->unk5 = spot->unkE;
        r->unk6 = spot->unkF;
        r->unk29 = r->unk16 = spot->unk3;
        r->unk2A = r->unk17 = spot->unk4;
        r->unk14 = spot->unk5 & 3;
        r->unk18 = spot->unk6 & 0xF;
        r->flags = spot->flags | 1;
        r->unk24 = spot->unkA;
        r->unk25 = spot->unkB;
        r->unk26 = spot->unkC;
        r->size[0] = spot->size[0];
        r->size[1] = spot->size[1];
        r->size[2] = spot->size[2];
        if (r->unk6 != 0xFF) {
            r->flags |= 8;
        }
    }
}

/* Makes room object r's thing, turned and set up.
   File 2 only. */
ItemObj *RoomObj_MakeThing(RoomObjF2 *r) {
    ItemObj *o;
    u8 k;

    if (r->flags & 4) {
        return NULL;
    }
    o = func_00688EF0(0, r->type, r->index);
    if (o == NULL) {
        return NULL;
    }
    r->thing = o;
    o->rot[1] = r->unk14 << 14;
    o->flags = r->flags;
    o->index = r->unk3;
    if ((o->flags & 8) && o->model != 0xFF) {
        o->modelLoaded = 0;
        k = resolve_resource_byte_id_table32(o->model);
        D_475080[k] = 1;
        if (k != 0xFF) {
            bind_model_slot_to_external_pose_and_copy_current_pose(k, o->mat);
        }
    }
    func_00340310(0, o->rot[1], 0, o->mat);
    func_00688950(r);
    return o;
}

/* Whether the players pushing the room object (its mask at 0x27 plus the given player), character 1 counting as two,
   are at least as many as it needs (0x25).
   File 2 only. */
s32 func_0068BCE0(RoomObjRec *rec, s32 slot) {
    s32 i;
    s32 total = 0;
    u32 mask;

    if (rec == NULL || rec->used == 0) {
        return 0;
    }
    mask = rec->unk27 | (1 << (s8)slot);
    for (i = 0; i < D_24AFCC; i++) {
        if (mask & (1 << i)) {
            total += (gPlayers[i].character == 1) ? 2 : 1;
        }
    }
    return total >= rec->unk25;
}

/* Whether the room object has room for the players pushing it (its mask at 0x27 plus the given player, at most
   0x26).
   File 2 only. */
s32 func_0068BD80(RoomObjRec *rec, s32 slot) {
    s32 i;
    s32 count = 0;
    u32 mask;

    if (rec == NULL || rec->used == 0) {
        return 0;
    }
    mask = rec->unk27 | (1 << (s8)slot);
    for (i = 0; i < D_24AFCC; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    return rec->unk26 >= count;
}

/* Counts the players on the room object (its mask at 0x19 plus the given player).
   File 2 only. */
s32 func_0068BDF0(RoomObjRec *rec, s32 slot) {
    s32 i;
    s32 count = 0;
    u32 mask;

    if (rec == NULL || rec->used == 0) {
        return 0;
    }
    mask = rec->unk19 | (1 << (u8)slot);
    for (i = 0; i < D_24AFCC; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    return (s8)count;
}
