/* FILE 1 ONLY | game > rooms > objects > objects_9_f1.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"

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
    u8 pad1F[0x24 - 0x1F];
    s32 flags;          /* 0x24 */
    void *obj;          /* 0x28: its thing */
    u8 pad2C[0x3C - 0x2C];
} GridObj3C;

extern GridObj3C gRoomObjects[];
extern u16 gOptionsRoom[];

GridObj3C *RoomObj_FindById(s8 id);
void RoomObj_MakeThing(GridObj3C *o);
void RoomObj_AddAllCollision(void);
s32 is_session_submode_1_or_2(void);

extern DrawObjFull gPlayers[];

/* The front of every actor record (players, NPCs, things): in use, visible, and where it stands. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 pad2[0x38 - 2];
    f32 pos[3];         /* 0x38 */
} Occupant;

typedef struct {
    f32 v[8][2];
} FootprintOffsets;

extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the room grid's cells in use this frame: a bit per row cell */
extern u32 D_00711080[96][3];           /* the room grid's cells the room itself takes */
extern f32 D_00395EA4[];                /* the room's floor height */
extern u8 gNpcPool[10][NPC_SIZE];
extern u8 gEnemyPool[50][ENEMY_SIZE];
s32 RoomObj_GetCell(s32 *xy, f32 *pos);
void *memcpy(void *dst, const void *src, u32 n);

/* match: a macro, not a function: the original writes the marking out for each list. It works on the caller's
   offsets, k, cell, probe, pz and row. */
/* Marks the grid cells under an actor's footprint, when it stands near the floor. */
#define MARK_OCCUPIED_CELLS(actor)                                                                                  \
    do {                                                                                                            \
        Occupant *o = (Occupant *)(actor);                                                                          \
        f32 *x;                                                                                                     \
        f32 *z;                                                                                                     \
                                                                                                                    \
        if (o->active != 0 && o->visible != 0 && (s32)(1.0f + (o->pos[1] - D_00395EA4[0])) / 50 == 0) {             \
            for (k = 0, x = &o->pos[0], z = &o->pos[2]; k < 8; k++) {                                               \
                probe[0] = *x + offsets.v[k][0];                                                                    \
                *pz = *z + offsets.v[k][1];                                                                         \
                if (RoomObj_GetCell(cell, probe) != 0) {                                                            \
                    D_00710C00[cell[0]][*row >> 5] |= 1 << (*row & 0x1F);                                           \
                }                                                                                                   \
            }                                                                                                       \
        }                                                                                                           \
    } while (0)

FootprintOffsets D_006E5880 = {
    {
        {49.5f, -49.5f},
        {49.5f, 0.0f},
        {49.5f, 49.5f},
        {0.0f, 49.5f},
        {-49.5f, 49.5f},
        {-49.5f, 0.0f},
        {-49.5f, -49.5f},
        {0.0f, -49.5f},
    },
};

/* Marks the grid object with the given id as placed and, when it belongs to the current room and has no thing yet,
   makes its thing; then rebuilds the collision.
   File 1 only. */
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s8 id) {
    GridObj3C *o;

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

/* Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing
   stands on.
   File 1 only. */
void rebuild_room_grid_combined_object_and_actor_occupancy_candidate(void) {
    FootprintOffsets offsets = D_006E5880;
    s32 i;
    s32 k;
    s32 cell[2];
    f32 probe[3];
    f32 *pz;
    s32 *row;

    memcpy(D_00710C00, D_00711080, 0x480);
    /* match: pointers to probe z and the cell column, set with the first loop's counter */
    for (i = 0, pz = &probe[2], row = &cell[1]; i < 8; i++) {
        MARK_OCCUPIED_CELLS(&gPlayers[i]);
    }
    for (i = 0; i < 10; i++) {
        MARK_OCCUPIED_CELLS(gNpcPool[i]);
    }
    for (i = 0; i < 50; i++) {
        MARK_OCCUPIED_CELLS(gEnemyPool[i]);
    }
}

/* Claims the object's secondary direction for the heading angle when the session mode allows it and the object is
   free (neither flag 0x10 nor 0x20): returns 1 when the claim is held.
   File 1 only. */
s8 claim_room_grid_object_secondary_direction_when_input_gate_allows_candidate(u8 id, u16 angle) {
    GridObj3C *o;
    s8 r;
    u8 m;

    r = 0;
    if (is_session_submode_1_or_2() == 0) {
        return 0;
    }
    o = &gRoomObjects[id & 0x1F];
    if (o->used == 0) {
        return 0;
    }
    if (o->flags & 0x30) {
        return 0;
    }
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (m != 0) {
        if (o->unk1E == 0) {
            o->unk1E = m;
            r = 1;
        }
        if (o->unk1E == m) {
            r = 1;
        }
    }
    return r;
}

/* Counts one more frame of a push on the object's primary direction for the heading angle (quarter turns, rounded),
   latching the direction on the first frame.
   File 1 only. */
void accumulate_room_grid_object_primary_direction_request_candidate(u8 id, u16 angle) {
    GridObj3C *o;
    u8 m;

    o = &gRoomObjects[id & 0x1F];
    if (o == NULL || o->used == 0) {
        return;
    }
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (o->move == 0) {
        o->move = m;
    }
    if (o->move == m) {
        o->push++;
    }
}

/* Lets the object's push count run down by one frame; when it reaches zero (or flag 2 is set) clears flag 2 and the
   latched direction.
   File 1 only. */
void decay_room_grid_object_request_and_clear_transition_direction_candidate(u8 id) {
    GridObj3C *o;

    o = &gRoomObjects[id & 0x1F];
    if (o == NULL || o->used == 0) {
        return;
    }
    if (o->push > 0) {
        o->push--;
    }
    if ((o->flags & 2) || o->push == 0) {
        o->flags &= ~2;
        o->move = 0;
    }
}
