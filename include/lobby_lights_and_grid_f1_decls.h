/* BOTH GAMES | include > lobby_lights_and_grid_f1_decls.h */
#ifndef LOBBY_LIGHTS_AND_GRID_F1_DECLS_H
#define LOBBY_LIGHTS_AND_GRID_F1_DECLS_H

#include "common.h"

/* One of the 3D lobby's eight lights (0x38 bytes; the pool at the lobby work's 0x15370). The game's room lights
   (lights.c's RoomLight) have the same layout. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1[3];
    f32 color[11];      /* 0x04: the colour, then what the renderer's light takes (its position from +0x24) */
    f32 range;          /* 0x30: its falloff (0: off) */
    f32 unk34;
} LobbyLight;

/* A scene's grid header (load_scene_grid_header_and_fixed_bitmap): the origin, the size in cells and one bit per
   cell, 96 columns of 3 words. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 w;
    s16 h;
    u32 blocked[96][3];             /* 0x10 */
} NetGridMap;

s32 xz_to_grid_coords(s32 *cell, f32 *pos, NetGridMap *g);
s8 AvatarGrid_CheckPosition(s32 *cell, f32 *pos, NetGridMap *g);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void flvecNormalize(void *v);
extern u8 D_0023C048;

/* The two "no light picked" indexes (-1, -1) that LobbyLights_PickTwo starts from, kept in the main program's small
   data. */
typedef struct {
    s16 both;
} LightPickNone;
extern LightPickNone D_0023B588;

#endif
