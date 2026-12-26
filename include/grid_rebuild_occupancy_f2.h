/* FILE 2 ONLY | include > grid_rebuild_occupancy_f2.h */
#ifndef GRID_REBUILD_OCCUPANCY_F2_H
#define GRID_REBUILD_OCCUPANCY_F2_H

#include "common.h"
#include "object.h"
#include "enemy.h"

/* The corners and the middles of a square of cells, from its middle. */
typedef struct {
    f32 v[9][2];
} GridFootprint;

extern GridFootprint D_00726EC0;
extern u32 D_007586C0[][3];
extern f32 D_00397214[];
extern u32 D_0023BE14;
extern DrawObjFull gPlayers[];
extern DrawObjFull *gNpcList;
extern Enemy *gEnemyList;

void RoomGrid_Rebuild(void);
s32 world_position_to_grid_cell(s32 *out, f32 *pos);

void Grid_RebuildOccupancyF2(void);

#endif
