// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > rooms > objects > objects_8_f2.c */
/* GAME.BIN, File 2: item use, two target-following steps and the room object grid lookup. */
#include "common.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
extern s8 gRoomObjectsActive;
extern f32 gRoomGrid[];
#undef D_00397218
#define D_00397218 ((f32 *)(((u8 *)gRoomGrid) + 0x8))
#undef D_0039721C
#define D_0039721C ((s16 *)(((u8 *)gRoomGrid) + 0xC))
#undef D_0039721E
#define D_0039721E ((s16 *)(((u8 *)gRoomGrid) + 0xE))

/* Turns a world position into a cell of the grid (50 units wide, from the origin gRoomGrid, D_00397218), stores
   the cell in out when given, and returns 1 when the cell lies inside the grid; 0 when there is no position, no grid
   or the cell is outside.
   File 2 only. */
s32 world_position_to_grid_cell(s32 *out, f32 *pos) {
    f32 col;
    f32 row;

    if (pos == NULL) {
        return 0;
    }
    if (gRoomObjectsActive == 0) {
        return 0;
    }
    col = (pos[0] - gRoomGrid[0]) / 50.0f;
    row = (pos[2] - D_00397218[0]) / 50.0f;
    if (out != NULL) {
        out[0] = col;
        out[1] = row;
    }
    if (col < 0.0f || col >= D_0039721C[0] || row < 0.0f || row >= D_0039721E[0]) {
        return 0;
    }
    return 1;
}
