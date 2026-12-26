#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > map_doors_draw.h */
#ifndef MAP_DOORS_DRAW_H
#define MAP_DOORS_DRAW_H

#include "common.h"
#include "sprite2d.h"

/* A door in the list of its room (get_or_mark_marker_group). */
typedef struct {
    s16 x;              /* 0x00: its place on the floor; -1, -1 for none */
    s16 y;              /* 0x02 */
    u8 kind;            /* 0x04: how it lies, in bits 4-7: 0 across, 1 down, 2, 3, 5 and 6 at an angle, 4 across and
                           twice as wide, 7 across and shown only when known */
    u8 id;              /* 0x05: the same in the lists of both its rooms */
    u8 marked;          /* 0x06 */
    u8 unk7;
} MapDoor;

extern s32 D_00720AB8[];

s32 Sprite2D_DrawRectScreen(Rect2D *r);
s32 emit_flat_screen_triangle(FlatTri2D *t);
void *get_or_mark_marker_group(s32 index, s32 *countOut);
void flvecRotZ(f32 *vec, f32 angle);
#include "capcom/render_state.h" /* flSetRenderState */

#endif

#else
/* BOTH GAMES | include > map_doors_draw.h */
#ifndef MAP_DOORS_DRAW_H
#define MAP_DOORS_DRAW_H

#include "common.h"
#include "sprite2d.h"

/* A door in the list of its room (get_or_mark_marker_group). */
typedef struct {
    s16 x;              /* 0x00: its place on the floor; -1, -1 for none */
    s16 y;              /* 0x02 */
    u8 kind;            /* 0x04: how it lies, in bits 4-7: 0 across, 1 down, 2, 3, 5 and 6 at an angle, 4 across and
                           twice as wide, 7 across and shown only when known */
    u8 id;              /* 0x05: the same in the lists of both its rooms */
    u8 marked;          /* 0x06 */
    u8 unk7;
} MapDoor;

extern s32 D_00720AB8[];

s32 Sprite2D_DrawRectScreen(Rect2D *r);
s32 emit_flat_screen_triangle(FlatTri2D *t);
void *get_or_mark_marker_group(s32 index, s32 *countOut);
void flvecRotZ(f32 *vec, f32 angle);
void flSetRenderState(s32 cmd, u32 arg);

#endif

#endif
