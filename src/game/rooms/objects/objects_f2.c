/* FILE 2 ONLY | game > rooms > objects > objects_f2.c */
#define UPSTREAM_F2_PORT 1
#include "common.h"
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "options.h"
#include "thing.h"
#include "game.h"

extern RoomObjRec gRoomObjects[];
extern s8 D_0023BF54;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern u8 gRoomGrid[];
#define D_0039721C (*(s16 *)(gRoomGrid + 0xC))
#define D_0039721E (*(s16 *)(gRoomGrid + 0xE))
#else
#define D_0039721C (*(s16 *)0x39721C)
#define D_0039721E (*(s16 *)0x39721E)
#endif
extern u32 D_007586C0[][3];
void *memset(void *p, s32 c, u32 n);

typedef struct {
    u8 pad0[0x200];
    Vec3 pos; /* 0x200 */
    u8 pad20C[0x241 - 0x20C];
    u8 sub[1]; /* 0x241 */
} RoomSlotView;

typedef struct {
    s8 used; /* 0x00 */
    u8 pad1[7];
    Vec3 pos; /* 0x08 */
    u8 pad14[0x2C - 0x14];
    RoomSlotView *slot; /* 0x2C */
} RoomObjView;
void RoomObj_GetPos(f32 *out, RoomObjView *o);
void func_00689620(RoomObjView *o);

/* The update functions of the item objects, by kind. */
typedef struct {
    void *fn[4];
} ItemUpdateTable;
extern s8 gRoomObjectsActive;
extern s8 gRoomObjectsPlaced;
extern s8 D_0024B19C;
void RoomObj_MakeThing(RoomObjRec *r);
void Grid_AddCollision(RoomObjRec *r);
void func_006899A0(void);
ItemObj *ItemObj_Alloc(s32 at);
void func_00341EB0(ActorF2 *a);
extern u32 D_00395EB0[];
void *memcpy(void *dst, const void *src, u32 n);

extern u32 D_24AFCC;
extern DrawObjFull gPlayers[];
s32 func_0068BDF0(RoomObjRec *r, s32 who);

void func_00689F20();

ItemUpdateTable D_00726E30 = {
    {(void *)func_00689F20, (void *)func_00689F20, (void *)func_00689F20, (void *)func_00689F20},
};

/* Claims the first free record of the room object table (slot 0 is never used) for the given room; returns it, or NULL
   when 15 are already in use.
   File 2 only. */
RoomObjRec *func_00688890(s8 room, s8 unk2) {
    s32 i;
    RoomObjRec *r;

    if (D_0023BF54 >= 15) {
        return NULL;
    }
    for (i = 1; i < 16; i++) {
        r = &gRoomObjects[i];
        if (r->used == 0) {
            memset(r, 0, sizeof(RoomObjRec));
            r->used = 1;
            r->room = room;
            r->unk2 = unk2;
            r->index = i;
            D_0023BF54++;
            return r;
        }
    }
    /* @bug: nothing is returned when the count is below 15 but no record is free. */
}

/* Updates a room object record: gets its position (RoomObj_GetPos), copies it into the record and into the record's slot,
   queries the floor under it and refreshes the collision proxies (func_00689620).
   File 2 only. */
void func_00688950(RoomObjView *o) {
    Vec3 pos;

    if (o == NULL || o->used == 0) {
        return;
    }
    RoomObj_GetPos(&pos.x, o);
    o->pos = pos;
    if (o->slot != NULL) {
        o->slot->pos = pos;
        query_floor_height_and_return_class_with_local_scratch_candidate(&o->pos.x, o->slot->sub, 0xFF);
    }
    func_00689620(o);
}

/* Puts the room objects of the current room in place: clears the links and counters of every record in use, makes the
   object and collision of those that belong to this room and are switched on, then rebuilds the grid.
   File 2 only. */
void func_00688AE0(void) {
    s32 i;
    RoomObjRec *rec;

    func_005E8600();
    rec = gRoomObjects;
    for (i = 0; i < 16; i++, rec++) {
        if (rec->used == 0) {
            continue;
        }
        rec->unk2C = 0;
        rec->unk30 = 0;
        rec->unk34 = 0;
        rec->unk38 = 0;
        rec->unk3C = 0;
        rec->flags &= ~2;
        rec->unk1B = 0;
        rec->unk27 = 0;
        if (gRoomObjectsActive != 0 && (rec->flags & 1) && rec->room == gOptions.room) {
            RoomObj_MakeThing(rec);
            Grid_AddCollision(rec);
            gRoomObjectsPlaced++;
        }
    }
    func_006899A0();
    D_0024B19C = 1;
}

/* Takes a free item object and sets it up with the given item id and model, the update function for its kind, no turn,
   scale 1 and position 0; NULL when none is free.
   File 2 only. */
ItemObj *func_00688EF0(s16 id, s32 kind, s32 model) {
    ItemUpdateTable table;
    ItemObj *o;

    table = D_00726E30;
    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->modelLoaded = 0;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 2;
    o->update = table.fn[(u8)kind];
    o->draw = func_00341EB0;
    o->model = (u8)model;
    o->flags = 0;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    return o;
}

/* Rebuilds the table of blocked grid cells: copies the base table, then sets the cells under every room object of the
   current room that has flag 1.
   File 2 only. */
void func_006899A0(void) {
    s32 i;
    s32 col;
    s32 row;
    s32 colEnd;
    s32 row0;
    s32 rowEnd;
    RoomObjRec *r;

    memcpy(D_007586C0, D_00395EB0, 0x480);
    r = gRoomObjects;
    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0 && (r->flags & 1) && r->room == gOptions.room) {
            col = r->unk16;
            colEnd = col + r->unk1D;
            row0 = r->unk17;
            rowEnd = row0 + r->unk1F;
            for (; col < colEnd; col++) {
                for (row = row0; row < rowEnd; row++) {
                    D_007586C0[col][row >> 5] |= 1 << (row & 0x1F);
                }
            }
        }
    }
}

/* Sets one of the low four bits of unk19 in a room object that is in use.
   File 2 only. */
void func_0068AA40(u8 idx, u8 bit) {
    RoomObjRec *e = &gRoomObjects[idx & 0x1F];

    if (e->used != 0) {
        e->unk19 |= (u8)(1 << (bit & 3));
    }
}

/* Clears one of the low four bits of unk19 in a room object that is in use.
   File 2 only. */
void func_0068AA90(u8 idx, u8 bit) {
    RoomObjRec *e = &gRoomObjects[idx & 0x1F];

    if (e->used != 0) {
        e->unk19 &= (u8)~(1 << (bit & 3));
    }
}

/* Whether a player can step on the room object: it is in use, not flagged 2 or 0x40, has 0 at 0x1C and 0x28 and holds
   no more players than its limit (0x24).
   File 2 only. */
s32 func_0068AAE0(s32 id, s32 who) {
    RoomObjRec *r;

    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if ((s8)func_0068BDF0(r, who) > r->unk24) {
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if (r->unk1C != 0) {
        return 0;
    }
    return r->unk28 == 0;
}

/* Returns half of the room object's value at 0x1E when it is in use, not flagged 2 or 0x40 and can take the player too
   (limit at 0x24), otherwise 0.
   File 2 only. */
s8 func_0068AE00(s32 id, ActorF2 *a) {
    s8 half;
    RoomObjRec *r;

    half = 0;
    r = &gRoomObjects[(u8)id & 0x1F];
    if (r == NULL || r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if ((s8)func_0068BDF0(r, a->kind) <= r->unk24) {
        half = r->value / 2;
    }
    return half;
}

/* Moves a character's bit in the room objects' masks (0x19): sets it on the object it enters and clears it on the one
   it leaves, when they differ and are in use.
   File 2 only. */
void func_0068AF40(s8 enter, s8 leave, s32 who) {
    RoomObjRec *r;

    if (enter != leave) {
        if (enter >= 0) {
            r = &gRoomObjects[enter & 0x1F];
            if (r == NULL || r->used == 0) {
                return;
            }
            r->unk19 |= 1 << ((u8)who & 3);
        }
        if (leave >= 0) {
            r = &gRoomObjects[leave & 0x1F];
            if (r == NULL || r->used == 0) {
                return;
            }
            r->unk19 &= ~(1 << ((u8)who & 3));
        }
    }
}

/* Returns 50 units times a room object's value, or 0 when the object is not in use or has flag 4.
   File 2 only. */
f32 func_0068B270(u8 idx) {
    RoomObjRec *e = &gRoomObjects[idx & 0x1F];

    if (e->used == 0) {
        return 0.0f;
    }
    if (e->flags & 4) {
        return 0.0f;
    }
    return 50.0f * (f32)e->value;
}

/* Returns 1 when the grid column after the room object is inside the grid and free in every row it covers, otherwise
   0.
   File 2 only. */
s32 func_0068B420(RoomObjRec *r) {
    s32 row;
    s32 col;
    s32 last;
    s32 rows;
    u32 *bits;

    col = r->unk16 + r->unk1D;
    row = r->unk17;
    last = row + (r->unk1F - 1);
    if (col >= D_0039721C) {
        return 0;
    }
    rows = D_0039721E;
    bits = D_007586C0[col];
    for (; row <= last; row++) {
        if (row < 0 || row >= rows) {
            return 0;
        }
        if (bits[row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Returns 1 when the grid column before the room object is inside the grid and free in every row it covers, otherwise
   0.
   File 2 only. */
s32 f2_func_0068B4E0(RoomObjRec *r) {
    s32 col;
    s32 row;
    s32 last;
    s32 rows;
    u32 *bits;

    col = r->unk16 - 1;
    row = r->unk17;
    last = row + (r->unk1F - 1);
    if (col < 0) {
        return 0;
    }
    rows = D_0039721E;
    bits = D_007586C0[col];
    for (; row <= last; row++) {
        if (row < 0 || row >= rows) {
            return 0;
        }
        if (bits[row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Returns 1 when the grid row after the room object is inside the grid and free in every column it covers, otherwise
   0.
   File 2 only. */
s32 func_0068B590(RoomObjRec *r) {
    s32 col;
    s32 row;
    s32 last;
    s32 cols;

    col = r->unk16;
    last = col + (r->unk1D - 1);
    row = r->unk17 + r->unk1F;
    if (row >= D_0039721E) {
        return 0;
    }
    cols = D_0039721C;
    for (; col <= last; col++) {
        if (col < 0 || col >= cols) {
            return 0;
        }
        if (D_007586C0[col][row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Returns 1 when the grid row before the room object is inside the grid and free in every column it covers, otherwise
   0.
   File 2 only. */
s32 func_0068B650(RoomObjRec *r) {
    s32 col;
    s32 row;
    s32 last;
    s32 cols;

    col = r->unk16;
    last = col + (r->unk1D - 1);
    row = r->unk17 - 1;
    if (row < 0) {
        return 0;
    }
    cols = D_0039721C;
    for (; col <= last; col++) {
        if (col < 0 || col >= cols) {
            return 0;
        }
        if (D_007586C0[col][row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Clears a bit of unk28 in a room object that is in use, and its unk1C once no bit is left.
   File 2 only. */
void func_0068B880(u8 idx, u8 bit) {
    RoomObjRec *e = &gRoomObjects[idx & 0x1F];

    if (e->used != 0) {
        e->unk28 &= (u8)~(1 << bit);
        if (e->unk28 == 0) {
            e->unk1C = 0;
        }
    }
}
#ifdef NON_MATCHING

/* Tells how a room object record can be used by the given actor: 1 when it is free or flagged 0x10, 2 to 6 by its flags, the side the actor faces and the slot tests, 0 when usable.
   Draft, 14 words off: registers at the start and the layout of the side test.
   File 2 only. */
s32 func_0068B920(s32 id, ActorF2 *a) {
    s32 result;
    RoomObjRec *rec;
    s32 heading;
    u8 sides;

    rec = &gRoomObjects[(u8)id & 0x1F];
    result = 1;
    if (rec->used == 0) {
        return result;
    }
    if (rec->flags & 0x10) {
        return result;
    }
    if (rec->flags & 2) {
        return 4;
    }
    if (rec->flags & 0x20) {
        return 3;
    }
    heading = (u16)a->rot[1] + 0x2000;
    sides = (1 << (heading / 0x4000 & 3)) & rec->unk18;
    if (func_0068B2E0(id, sides) != 0) {
        result = 0;
        if (rec->unk27 != 0) {
            if (rec->unk1B == 0 || rec->unk1B == sides) {
                result = 0;
            } else {
                return 2;
            }
        }
        if (func_0068BD80(rec, (s8)a->kind) == 0) {
            return 6;
        }
        if (func_0068BCE0(rec, (s8)a->kind) == 0) {
            return 5;
        }
    }
    return result;
}
#endif

/* Records the direction an actor faces toward the room object with the given id: keeps the facing quarter, if the
   object allows it, as its push direction (0x1B) and sets the actor's bit in its mask (0x27), unless others already
   push it another way.
   File 2 only. */
void func_0068BA70(s32 id, ActorF2 *a) {
    RoomObjRec *r;
    u8 dir;

    if (a == NULL || (r = &gRoomObjects[(u8)id & 0x1F]) == NULL || r->used == 0) {
        return;
    }
    dir = (1 << (((u16)a->rot[1] + 0x2000) / 0x4000 & 3)) & r->unk18;
    if (r->unk27 == 0 || r->unk1B == 0 || r->unk1B == dir) {
        r->unk1B = dir;
        r->unk27 |= 1 << a->kind;
    }
}

/* Whether the right number of players push the room object (its mask at 0x27): at least unk25, with character 1
   counting as two, and at most unk26 heads.
   File 2 only. */
s32 func_0068BC10(s32 id) {
    u32 i;
    s32 count;
    s32 weight;
    RoomObjRec *r;

    count = 0;
    r = &gRoomObjects[(u8)id & 0x1F];
    weight = 0;
    if (r->used == 0) {
        return 0;
    }
    for (i = 0; i < D_24AFCC; i++) {
        if (r->unk27 & (1 << i)) {
            count++;
            weight += gPlayers[i].character == 1 ? 2 : 1;
        }
    }
    if (weight >= r->unk25 && count <= r->unk26) {
        return 1;
    }
    return 0;
}
