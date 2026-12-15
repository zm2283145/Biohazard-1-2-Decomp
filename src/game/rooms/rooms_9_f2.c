// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > rooms > rooms_9_f2.c */
/* Rooms. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "enemy.h"

extern s32 D_00387650[];
extern u8 D_003065CD[];
extern s8 D_00717E38[][2];
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color);
extern EnemySet D_0071A030[];

/* Draws the confirmation cursor rectangle once, on the left or right choice, with a width taken from the room's
   table. */
void func_00575030(void) {
    u8 *e = (u8 *)D_00387650[1];

    if (e != NULL && D_00387650[0] != 0) {
        if (FIELD(e, s16, 0xC) == 0) {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, D_00717E38[D_003065CD[0]][0], 1, 0xC0C00000);
        } else {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, D_00717E38[D_003065CD[0]][1], 1, 0xC0C00000);
        }
        D_00387650[0] = 0;
    }
}

/* Sets byte 0x2E of the room's enemy set whose scene flag is `id` and whose variant is `variant`. */
void func_0057D6F0(u8 id, u8 variant, s8 value) {
    s16 i;
    EnemySet *e = D_0071A030;

    for (i = 0; i < D_0048BF60.unkBE; i++, e++) {
        if (e->flag == id && e->unk2D == variant) {
            e->unk2E = value;
            return;
        }
    }
}
