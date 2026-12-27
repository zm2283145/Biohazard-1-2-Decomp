// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_rebuild_occupancy_f2.c */
#define UPSTREAM_F2_PORT 1
/* Which cells of the room's grid are taken, for File 2. */

#include "common.h"
#include "grid_rebuild_occupancy_f2.h"

/* Marks the cells under the nine points around someone who stands on the ground floor.
   File 2 only. */
#define MARK_CELLS(o, floorY, taken) \
    if ((s32)(1.0f + ((o)->pos[1] - (floorY))) / 50 == 0) { \
        for (k = 0; k < 9; k++) { \
            at[0] = (o)->pos[0] + around.v[k][0]; \
            at[2] = (o)->pos[2] + around.v[k][1]; \
            if (world_position_to_grid_cell(cell, at)) { \
                (taken)[cell[0]][cell[1] >> 5] |= 1 << (cell[1] & 0x1F); \
            } \
        } \
    }

GridFootprint D_00726EC0 = {
    {
        {48.5f, -48.5f},
        {48.5f, 0.0f},
        {48.5f, 48.5f},
        {0.0f, 48.5f},
        {-48.5f, 48.5f},
        {-48.5f, 0.0f},
        {-48.5f, -48.5f},
        {0.0f, -48.5f},
        {0.0f, 0.0f},
    },
};

/* Marks afresh the cells of the grid that players, NPCs and enemies stand on, by floor.
   Runs when Grid_IsSideFree calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Grid_RebuildOccupancyF2(void) {
    GridFootprint around = D_00726EC0;
    s32 cell[2];
    f32 at[3];
    u32 i;
    s32 k;
    DrawObjFull *p;
    DrawObjFull *n;
    Enemy *e;

    RoomGrid_Rebuild();
    for (i = 0, p = gPlayers; i < D_0023BE14; i++, p++) {
        if (p->active != 0 && p->visible != 0 && (p->status & 0x3C0) == 0) {
            MARK_CELLS(p, D_00397214[0], D_007586C0)
        }
    }
    n = gNpcList;
    while (n != NULL) {
        if (n->active != 0 && n->visible != 0) {
            if (n->status & 0x3C0) {
                n = n->next;
                continue;
            }
            MARK_CELLS(n, D_00397214[0], D_007586C0)
        }
        n = n->next;
    }
    e = gEnemyList;
    while (e != NULL) {
        if (e->active != 0 && e->visible != 0) {
            if (e->hp <= 0 || (gEnemySets[e->set].unk45 & 1)) {
                e = (Enemy *)e->next;
                continue;
            }
            MARK_CELLS(e, D_00397214[0], D_007586C0)
        }
        e = (Enemy *)e->next;
    }
}
