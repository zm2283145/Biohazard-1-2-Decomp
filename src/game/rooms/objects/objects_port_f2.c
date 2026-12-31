/* FILE 2 ONLY | game > rooms > objects > objects_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* GAME.BIN (File 2 only): File 2's room objects players push or climb (boxes, cabinets).

   - Grid_Alloc, Grid_CreateActor, func_00688AE0: a new record, a new model, and setting up a room's objects.
   - RoomGrid_Rebuild and the four Grid_Is...Free tests: the grid of taken squares, and whether the squares beyond an
     object's side are free to push it into.
   - Standing on an object (Grid_AddStander, func_0068AA90, func_0068AF40, Grid_CanStepOn, Grid_GetHalfValue,
     func_0068B270) and pushing it (Grid_ReleaseMover, Grid_GetPushStatus, Grid_StartPush, Grid_PushWeightOk).

   Each object's record (gRoomObjects, 16 of them, 0x40 bytes) holds its square (0x16, 0x17), size in squares (0x1D
   wide, 0x1F deep), height (0x1E, in steps of 50 game units), the sides it can be pushed from (0x18), the push
   direction (0x1B), its player limits (0x24 most standing, 0x25 pushing needed, 0x26 most pushers) and one on/off mark
   for each player standing on it (0x19) and pushing it (0x27), with mark 1 << n for player n. Byte 0x1C is the side a
   helper pushes from and byte 0x28 has a mark for each player helping (Grid_ReleaseMover clears them). Bytes 0x2C to
   0x3F are its model and its four areas (unk2C to unk3C). RoomObjRec (actor_f2.h) still names them by offset.
   Flags: 1 placed, 2 moving, 4 its own size, 0x10 and 0x20 two marks that stop pushes, 0x40 held still.
   The grid of taken squares (D_007586C0) is 96 rows of three 32-bit words: square z of a row is mark z % 32
   ("& 0x1F") of word z / 32 (">> 5"); D_0039721C and D_0039721E are the grid's width and depth, in squares.

   Games: File 2 only.
   Versions: Japanese. */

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
#include "collection_f2.h"
#include "caterpillar_init_f1.h"
#include "game_items_decls.h"
#include "game_rooms_objects_f2_decls.h"
void func_00341EB0(void *a);

extern RoomObjRec gRoomObjects[];
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern u8 gRoomGrid[];
#define D_0039721C (*(s16 *)(gRoomGrid + 0xC))
#define D_0039721E (*(s16 *)(gRoomGrid + 0xE))
#else
#define D_0039721C (*(s16 *)0x39721C)
#define D_0039721E (*(s16 *)0x39721E)
#endif

/* An object's model, as func_00688950 reads it: where it stands and its floor's sub-kind. */
typedef struct {
    u8 pad0[0x200];
    Vec3 pos; /* 0x200 */
    u8 pad20C[0x241 - 0x20C];
    u8 sub[1]; /* 0x241 */
} RoomSlotView;

/* The room object record as func_00688950 reads it: in use, where it stands, its model. */
typedef struct {
    s8 used; /* 0x00 */
    u8 pad1[7];
    Vec3 pos; /* 0x08 */
    u8 pad14[0x2C - 0x14];
    RoomSlotView *slot; /* 0x2C */
} RoomGridView;
void RoomObj_GetPos(f32 *out, RoomGridView *o);
void Grid_RefreshAreas();

/* The four update functions a room object's model can run, one per kind (D_00726E30). */
typedef struct {
    void *fn[4];
} ItemUpdateTable;
extern s8 gRoomObjectsActive;
extern ItemUpdateTable D_00726E30;
void RoomObj_MakeThing(RoomObjRec *r);
void Grid_AddCollision(RoomObjRec *r);
void RoomGrid_Rebuild(void);

extern u32 D_0023BE14;

/* A new room object record for room: the first free one of records 1 to 15 (record 0 is never used), emptied, marked
   in use and numbered (unk2, the object's number for the scripts). Out: the record, or none (NULL) when 15 are in use
   (D_24B1AC counts the records in use). RoomObj_LoadPlacementsF2 calls it for each object of the scenario's placement
   file, as the scenario loads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
RoomObjRec *Grid_Alloc(s8 room, s8 unk2) {
    s32 i;
    RoomObjRec *r;

    if (D_24B1AC >= 15) {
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
            D_24B1AC++;
            return r;
        }
    }
    /* @bug: when the count is below 15 but no record is free, the function gives back no answer (the caller then
       reads whatever value was left over). */
}
#endif

/* Moves room object o's model to where the object stands: works out its middle (RoomObj_GetPos), keeps it in the record
   and the model, reads the floor sub-kind there, and moves the object's areas along (the code at 0x00689620, not in
   C yet). File 2's Grid_UpdatePos.
   What the player sees: the box sits exactly on its square.
   When the game runs it: as an object's model is made (RoomObj_MakeThing), when a push ends (Grid_ReleasePusher,
   Grid_ResetPush) and when a script places it (publish_room_grid_object_center).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00688950(RoomGridView *o) {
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
    Grid_RefreshAreas(o);
}
#endif

/* Sets up the room objects as the player's room loads: every record forgets its model, areas and push; each placed
   object (flag 1) of this room gets its model and walls (only while room objects are on); then the grid of taken
   squares is rebuilt.
   What the player sees: the room's boxes and cabinets are there as the room appears.
   When the game runs it: as each room finishes loading (Room_FinishLoading).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00688AE0(void) {
    s32 i;
    RoomObjRec *rec;

    func_005E8600();
    rec = gRoomObjects;
    for (i = 0; i < 16; i++, rec++) {
        if (rec->used == 0) {
            continue;
        }
        /* forget the old room's model and areas (bytes 0x2C to 0x3F), and any push: moving, its way, its pushers */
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
    RoomGrid_Rebuild();
    D_24B19C = 1; /* the room's objects are set up */
}
#endif

/* A new model for a room object: a free item object with id, the update function of its kind, model number model, at
   (0, 0, 0), not turned, full size (D_00726E30 is the list of the four update functions, one picked by the kind).
   Out: the model, or none (NULL) when none is free. RoomObj_MakeThing calls it as an object is made in the room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
ItemObj *Grid_CreateActor(s16 id, s32 kind, s32 model) {
    ItemUpdateTable table;
    ItemObj *o;

    table = D_00726E30;
    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->modelLoaded = 0;
    o->unk2 = 8; /* byte 2: 8 for a room object (what it marks is not worked out yet) */
    o->id = id;
    o->unk4 = 2; /* byte 4: 2 (not worked out yet) */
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
#endif

/* Rebuilds the grid of taken squares (D_007586C0, 96 rows of 96 marks): the room's own (D_00395EB0: the squares walls
   and fixed furniture take), then the squares under every placed object (flag 1) of the player's room.
   When the game runs it: as the room's objects are set up (func_00688AE0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void RoomGrid_Rebuild(void) {
    s32 i;
    s32 col;
    s32 row;
    s32 colEnd;
    s32 row0;
    s32 rowEnd;
    RoomObjRec *r;

    memcpy(D_007586C0, D_00395EB0, 0x480); /* 96 rows x 12 bytes */
    r = gRoomObjects;
    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0 && (r->flags & 1) && r->room == gOptions.room) {
            /* its squares: from its corner (unk16 the column, unk17 the row), unk1D wide by unk1F deep */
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
#endif

/* Player bit (0 to 3) now stands on room object idx: its mark in the standers (byte 0x19) is set.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Grid_AddStander(u8 idx, u8 bit) {
    RoomObjRec *e = &gRoomObjects[idx & 0x1F];

    if (e->used != 0) {
        e->unk19 |= (u8)(1 << (bit & 3));
    }
}
#endif

/* Player bit (0 to 3) no longer stands on room object idx: its mark in the standers (byte 0x19) is cleared.
   When the game runs it: as the players are updated each frame (Players_Update), when a player leaves an object.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0068AA90(u8 idx, u8 bit) {
    RoomObjRec *e = &gRoomObjects[idx & 0x1F];

    if (e->used != 0) {
        e->unk19 &= (u8)~(1 << (bit & 3));
    }
}
#endif

/* May a player climb onto room object id (who: that player's number)? Out: 1 when the object is in use, is not moving
   (flag 2) or held still (flag 0x40), has no helper pushing it (bytes 0x1C and 0x28 are 0), and the players on it,
   counting this one, are no more than byte 0x24 allows; else 0.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Grid_CanStepOn(s32 id, s32 who) {
    RoomObjRec *r;

    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if ((s8)Grid_CountStandingPlayers(r, who) > r->unk24) {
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
#endif

/* How far player a climbs to get onto room object id: half the object's height (byte 0x1E, in steps of 50 game
   units). 0 stops the climb: the object is not in use, is moving (flag 2), is held still (flag 0x40), or has as many
   players on it as byte 0x24 allows. File 2's twin of File 1's Grid_EntryHalfHeight; runs when a player asks to
   climb on (Char_CheckActionButton, action_checks.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s8 Grid_GetHalfValue(s32 id, ActorF2 *a) {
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
    if ((s8)Grid_CountStandingPlayers(r, a->kind) <= r->unk24) {
        half = r->value / 2;
    }
    return half;
}
#endif

/* Player who has moved from room object leave to room object enter (-1: none): its mark in the standers (byte 0x19)
   is set on the new one and cleared on the old. Nothing when they are the same; it stops at an object not in use.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
#endif

/* The height of room object idx's top, in game units (byte 0x1E times 50). 0 when it is not in use or has its own size
   (flag 4).
   When the game runs it: as players and NPCs are updated each frame (Players_Update, func_00651340) and when a struck
   character lands (Char_StepStruckF2), to know the height of the object under them.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Can room object r be pushed one square towards +x (across the room)? Out: 1 when the column of squares just past its
   +x side (unk16 + unk1D) is on the grid and free along its whole depth (rows unk17 to unk17 + unk1F - 1), else 0.
   When the game runs it: when a push that way is checked (Grid_IsSideFree, test_grid_slot_edge_free_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Grid_IsRightFree(RoomObjRec *r) {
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
#endif

/* Can room object r be pushed one square towards -x? As Grid_IsRightFree, for the column just before its first column
   (unk16 - 1), along its whole depth (rows unk17 onwards, unk1F of them).
   When the game runs it: when a push that way is checked (Grid_IsSideFree).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Can room object r be pushed one square towards +z (the room's front to back)? As Grid_IsRightFree, for the row of
   squares just past its +z side (unk17 + unk1F), along its whole width (columns unk16 onwards, unk1D of them).
   When the game runs it: when a push that way is checked (Grid_IsSideFree).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Grid_IsFrontFree(RoomObjRec *r) {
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
#endif

/* Can room object r be pushed one square towards -z? As Grid_IsRightFree, for the row just before its first row
   (unk17 - 1), along its whole width (columns unk16 onwards, unk1D of them).
   When the game runs it: when a push that way is checked (Grid_IsSideFree).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Grid_IsBackFree(RoomObjRec *r) {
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
#endif

/* Player bit lets go of helping to push room object idx: its mark in byte 0x28 (the helpers) is cleared, and once no
   helper is left byte 0x1C (the side they push from) is cleared too.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Grid_ReleaseMover(u8 idx, u8 bit) {
    RoomObjRec *e = &gRoomObjects[idx & 0x1F];

    if (e->used != 0) {
        e->unk28 &= (u8)~(1 << bit);
        if (e->unk28 == 0) {
            e->unk1C = 0;
        }
    }
}
#endif

/* May player a push room object id from the side it faces? Out: 0 yes; 1 not (not in use, mark 0x10, or the side is
   not free: Grid_IsSideFree, as File 1's copy says); 4 it is moving (flag 2); 3 mark 0x20 (a second mark that stops
   pushes); 2 others push it another way; 6 too many pushers; 5 not enough pushing.
   What the player sees: the character pushes, or lets go, as the answer says.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Grid_GetPushStatus(s32 id, ActorF2 *a) {
    s32 result;
    RoomObjRec *rec;
    s32 heading;
    u8 sides;

    result = 1;
    rec = &gRoomObjects[(u8)id & 0x1F];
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
    /* the side the player faces, rounded to the nearest quarter turn (0x4000): one of four marks (1, 2, 4, 8), kept
       only for a side it can be pushed from (unk18, the sides) */
    heading = (u16)a->rot[1] + 0x2000;
    sides = (1 << (heading / 0x4000 & 3)) & rec->unk18;
    if (Grid_IsSideFree(id, sides) != 0) {
        if (rec->unk27 == 0 || rec->unk1B == 0 || rec->unk1B == sides) {
            result = 0;
        } else {
            return 2;
        }
        if (Grid_PusherCountWithinMax(rec, (s8)a->kind) == 0) {
            return 6;
        }
        if (Grid_EnoughPushersWeighted(rec, (s8)a->kind) == 0) {
            return 5;
        }
    }
    return result;
}

/* Player a starts pushing room object id: the side it faces (rounded to a quarter turn, only a side the object can be
   pushed from) becomes the push direction (byte 0x1B), and the player's mark joins the pushers (byte 0x27). Nothing
   when others already push it another way.
   What the player sees: the player joins the push of the box.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Grid_StartPush(s32 id, ActorF2 *a) {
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
#endif

/* Are the right players pushing room object id for it to move? Out: 1 when the pushers (the marks of byte 0x27) add up
   to its need (byte 0x25; Mark counts as two) and are no more than byte 0x26 allows, else 0.
   What the player sees: a heavy box only moves with enough hands on it; Mark counts double.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Grid_PushWeightOk(s32 id) {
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
    for (i = 0; i < D_0023BE14; i++) {
        if (r->unk27 & (1 << i)) {
            count++;
            weight += gPlayers[i].character == 1 ? 2 : 1; /* character 1 is Mark */
        }
    }
    if (weight >= r->unk25 && count <= r->unk26) {
        return 1;
    }
    return 0;
}
#endif
