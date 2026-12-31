/* FILE 2 ONLY | game > rooms > objects > objects_2_f2.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "actor_f2.h"
#include "enemy.h"
#include "job.h"
#include "object.h"

void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
#ifdef NON_MATCHING
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
#endif
#ifdef NON_MATCHING

extern f32 D_006E5820[8];
extern f32 D_006E5840[4];
extern f32 D_006E5850[4];

/* A room object as the quad builder reads it (File 2 layout), named by offset. */
typedef struct RoomObjView {
    s8 active; /* 0x00 */
    u8 pad01[0x14 - 0x1];
    u16 unk14; /* 0x14: quarter turns of its yaw */
    u8 pad16[0x1D - 0x16];
    s8 unk1D; /* 0x1D: width in cells */
    u8 pad1E;
    s8 unk1F; /* 0x1F: depth in cells */
} RoomObjView;

void RoomObj_GetPos(f32 *out, RoomObjView *obj);
#endif

/* One of the room's grid objects (0x3C bytes each, 32 of them). */
typedef struct {
    s8 used;            /* 0x00 */
    u8 room;            /* 0x01 */
    u8 pad2[0x1A - 2];
    u8 sides;           /* 0x1A: which sides it is reached from */
    u8 unk1B;
    s8 push;            /* 0x1C: how long it has been pushed */
    u8 move;            /* 0x1D: the way it is pushed */
    u8 unk1E;           /* 0x1E: the way it is claimed from the second input */
    u8 pad1F[0x20 - 0x1F];
    s32 flags;          /* 0x20 */
    u8 pad24[0x2C - 0x24];
    void *obj;          /* 0x2C: its thing */
    u8 pad30[0x40 - 0x30];
} GridObjF2;
extern u16 gOptionsRoom[];

GridObjF2 *RoomObj_FindById(s8 id);
void RoomObj_MakeThing(GridObjF2 *o);
void RoomObj_AddAllCollision(void);
extern u32 D_24AFCC;
extern u8 gPlayers[];
extern RoomObjRec gRoomObjects[];
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern u8 gRoomGrid[];
#define D_0039721C (*(s16 *)(gRoomGrid + 0xC))
#define D_0039721E (*(s16 *)(gRoomGrid + 0xE))
#else
#define D_0039721C (*(s16 *)0x39721C)
#define D_0039721E (*(s16 *)0x39721E)
#endif
extern u32 gRoomGridMask[][3];
/* match: no prototype, one caller passes one argument and another two. */
s32 func_0068BDF0();
s32 world_position_to_grid_cell(s32 *out, f32 *pos);

/* The bit of cell z in its word of the grid.
   File 2 only. */
static inline s32 CellBit(s32 z) {
    return 1 << (z & 0x1F);
}

/* Empties the occupant mask of every room object record in use.
   File 2 only. */
static inline void Rooms_ClearOccupants(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gRoomObjects[i].used != 0) {
            gRoomObjects[i].unk19 = 0;
        }
    }
}

/* The message func_0068BB30 answers: the number of the bit to clear. */
typedef struct {
    u8 pad0[3];
    u8 bit; /* 0x03 */
} BitMsg;
void func_00688950(RoomObjRec *r);

#ifdef NON_MATCHING

/* OTHER | 74 words off (144 vs 136) | confidence medium | next: the original uses the EE multiply-add (adda.s / madd.s) for the ten-times terms; the C form has the same value but not the same rounding of the product.
   Builds the two offset quads (four corners each, as integer x and z pairs) around a room grid object: the corner offsets are scaled by the object's
   size in 50-unit cells, turned by its yaw and added to its position plus the offset tables.
   File 2 only. */
void build_room_grid_object_pair_of_offset_quads_candidate(RoomObjView *obj, s32 (*quadA)[2], s32 (*quadB)[2]) {
    f32 corner[8];
    f32 tableC[4];
    f32 tableB[4];
    f32 pos[3];
    f32 offset[3];
    f32 mat[16];
    f32 scaleX;
    f32 scaleZ;
    s32 i;

    for (i = 0; i < 8; i++) {
        corner[i] = D_006E5820[i];
    }
    for (i = 0; i < 4; i++) {
        tableC[i] = D_006E5840[i];
        tableB[i] = D_006E5850[i];
    }
    if (obj == NULL) {
        return;
    }
    if (obj->active == 0) {
        return;
    }
    scaleX = 50.0f * (f32)obj->unk1D;
    scaleZ = 50.0f * (f32)obj->unk1F;
    RoomObj_GetPos(pos, obj);
    for (i = 0; i < 4; i++) {
        func_00340310(0, obj->unk14 << 14, 0, mat);
        offset[0] = scaleX * corner[i * 2];
        offset[1] = 0.0f;
        offset[2] = scaleZ * corner[i * 2 + 1];
        flvecApplyMat33_2(offset, mat);
        quadA[i][0] = pos[0] + offset[0] + 10.0f * corner[i * 2];
        quadA[i][1] = pos[2] + offset[2] + tableC[i];
        quadB[i][0] = pos[0] + offset[0] + tableB[i];
        quadB[i][1] = pos[2] + offset[2] + 10.0f * corner[i * 2 + 1];
    }
}
#endif

/* Marks the grid object with the given id as placed and, when it belongs to the current room and has no thing yet,
   makes its thing; then rebuilds the collision.
   File 2 only. */
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s8 id) {
    GridObjF2 *o;

    o = RoomObj_FindById(id);
    if (o == NULL || o->used == 0) {
        return;
    }
    o->flags |= 1;
    if (o->room == gOptionsRoom[0] && o->obj == NULL) {
        RoomObj_MakeThing(o);
    }
    RoomObj_AddAllCollision();
}

/* A character may start a push if the slot accepts another person and the cell is clear.
   File 2 only. */
s32 Grid_CanStartPush(s32 id, f32 *pos, s32 slot) {
    s32 cell[2];
    s32 x;
    s32 z;
    RoomObjRec *r;

    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if ((s8)func_0068BDF0(r, slot) > r->unk24) {
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if (world_position_to_grid_cell(cell, pos) != 0) {
        z = cell[1];
        x = cell[0];
        if (gRoomGridMask[x][z >> 5] & CellBit(z)) {
            return 0;
        }
    }
    return 1;
}

/* Half of byte 0x1E of the room object record at 0xCC0, when the record is in use and its byte 0x19 is set; otherwise
   0.
   File 2 only. */
s8 func_0068AED0(ActorF2 *a) {
    s32 id = ((ActorAltF2 *)a)->unkCC0;
    RoomObjRec *r;

    if (id < 0) {
        return 0;
    }
    r = &gRoomObjects[id & 0x1F];
    if (r->used == 0 || r->unk19 == 0) {
        return 0;
    }
    return r->value / 2;
}

/* Returns the number of the room object record of the current room that covers the grid cell (x, y), or -1 when there is none or the cell lies outside the grid.
   File 2 only. */
s8 Grid_FindOccupant(s8 x, s8 y) {
    s32 i;
    RoomObjRec *r;
    s8 x0;
    s32 y0; /* match: a wide local, extended again where it is compared */
    s8 x1;
    s8 y1;

    if (x < 0 || x >= D_0039721C || y < 0 || y >= D_0039721E) {
        return -1;
    }
    r = gRoomObjects;
    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0 && (r->flags & 1) && r->room == gOptionsRoom[0]) {
            x0 = r->unk16;
            x1 = x0 + r->unk1D - 1;
            y0 = r->unk17;
            y1 = y0 + r->unk1F - 1;
            if (x >= x0 && x <= x1 && y >= (s8)y0 && y <= y1) {
                return i;
            }
        }
    }
    return -1;
}

/* Clears one player's bit in a room object record, then releases the object when flag 2 is set or no bits are left.
   File 2 only. */
void func_0068BB30(u8 id, BitMsg *msg) {
    RoomObjRec *r = &gRoomObjects[id & 0x1F];

    if (r == NULL || r->used == 0) {
        return;
    }
    r->unk27 &= ~(1 << msg->bit);
    if ((r->flags & 2) || r->unk27 == 0) {
        r->flags &= ~2;
        func_00688950(r);
    }
}

/* Returns byte 5 of a room object's record, 0 when it is not in use.
   File 2 only. */
u8 func_0068C420(u8 i) {
    RoomObjRec *r = &gRoomObjects[i];

    if (r->used == 0) {
        return 0;
    }
    return r->pad4[1];
}

/* Puts a room object in use back at rest: clears flags 0x82 and its counters, hands it to func_00688950 when it is in
   the room we see, and builds the collision of all objects again.
   File 2 only. */
void func_0068C460(u8 i) {
    RoomObjRec *r = &gRoomObjects[i];

    if (r->used != 0) {
        r->flags &= ~0x82;
        r->unk1B = 0;
        r->unk1C = 0;
        r->unk27 = 0;
        r->unk28 = 0;
        if ((r->flags & 1) && r->room == gOptions.room) {
            func_00688950(r);
        }
        RoomObj_AddAllCollision();
    }
}

/* Rebuilds the room objects' mask of which actors stand in them: clears it on every used record, then sets one bit per flagged actor in the record named by the actor's byte at 0xCC0.
   File 2 only. */
void func_0068C4F0(void) {
    RoomObjRec *r;
    u8 *p = gPlayers;
    s32 n;
    u32 count;
    u32 j;

    Rooms_ClearOccupants();
    count = D_24AFCC;
    for (j = 0; j < count; j++, p += 0x1100) {
        if (((ActorF2 *)p)->active != 0 && (((ActorF2 *)p)->unkBB8 & 0x01000000)) {
            n = ((ActorAltF2 *)p)->unkCC0;
            if (n > 0) {
                r = &gRoomObjects[n & 0x1F];
                r->unk19 |= 1 << j;
            }
        }
    }
}

/* Clears flags 0x82 and the counters of every room object whose room no player is in.
   File 2 only. */
void func_0068C5B0(void) {
    s32 i;
    u32 j;
    RoomObjRec *r = gRoomObjects;

    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0) {
            for (j = 0; j < D_24AFCC; j++) {
                if (r->room == ((ActorF2 *)(gPlayers + j * 0x1100))->room) {
                    break;
                }
            }
            if (j == D_24AFCC) {
                r->flags &= ~0x82;
                r->unk1B = 0;
                r->unk1C = 0;
                r->unk27 = 0;
                r->unk28 = 0;
            }
        }
    }
}

/* Checks the next grid cell against the padded wall mask, then against the things in the room.
   File 2 only. */
s32 Grid_CanPushFromCell(f32 *pos, s32 dir) {
    s32 cell[2];
    s8 x;
    s8 z;
    s32 ok;

    if ((s8)world_position_to_grid_cell(cell, pos) != 0) {
        x = cell[0] + 1;
        z = cell[1] + 1;
        switch ((u8)dir) {
        case 2:
            x++;
            break;
        case 1:
            z++;
            break;
        case 8:
            x--;
            break;
        case 4:
            z--;
            break;
        }
        if (gRoomGridMask[x][z >> 5] & CellBit(z)) {
            ok = 0;
        } else {
            ok = Grid_FindOccupant(x - 1, z - 1) < 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}
