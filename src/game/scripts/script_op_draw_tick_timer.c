/* BOTH GAMES | game > scripts > script_op_draw_tick_timer.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "script.h"
#include "zonerec.h"
#include "object.h"
#include "enemy.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "actor_step.h"
#include "actor_motion_step.h"

/* Draws the eight-digit MM:SS:CC countdown timer for the selected timer slot using texture 0x2500.
   Both games. */
s32 ScriptOp_DrawTickTimer(s32 *args) {
    u32 tex;
    s32 ticks;
    s32 mins;
    s32 secs;
    s32 csecs;

    if (D_0048BF7E[0] != 0) {
        return 0;
    }
    tex = rescache_lookup_current(0x2500);
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
    flReloadTexture(1, &tex);
    flSetRenderState(4, tex);
    SetFilterMode(0);
    ticks = D_0048BF18[args[2]];
    mins = ticks / 1800;
    secs = (ticks % 1800) / 30;
    csecs = ((ticks % 30) * 100) / 30;
    if (mins > 99) {
        mins = 99;
    }
    if (mins < 0) {
        mins = 0;
    }
    if (secs > 59) {
        secs = 59;
    }
    if (secs < 0) {
        secs = 0;
    }
    if (csecs > 99) {
        csecs = 99;
    }
    if (csecs < 0) {
        csecs = 0;
    }
    emit_table_selected_timer_digit(0, mins / 10);
    emit_table_selected_timer_digit(1, mins % 10);
    emit_table_selected_timer_digit(2, 10);
    emit_table_selected_timer_digit(3, secs / 10);
    emit_table_selected_timer_digit(4, secs % 10);
    emit_table_selected_timer_digit(5, 10);
    emit_table_selected_timer_digit(6, csecs / 10);
    emit_table_selected_timer_digit(7, csecs % 10);
    flSetRenderState(0x6C, 0);
    return 0;
}
