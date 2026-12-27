/* PAL FILE 1 ONLY | regional > game flow > play_phase_pal.c */
/* Pieces of the playing phase that SLES_515.89 has and the Japanese File 1 does not.

   The PAL disc of File 1 was built from later code than the Japanese one, and it runs at 50 frames a second: in some
   frames it runs the game phase a second time (GameTask_RunPhase, src/game/game_flow/room_change/game_task.c), and
   reads the pad again for that run with GameTask_ReadPadsAgain. File 2 has Map_OpenIfPadNotDualShock
   (src/game/game_flow/room_change/game_phase_playing_f2.c); there it asks pad0_is_dualshock2, which this disc does
   not have, so the test is written out here. */

#include "common.h"
#include "pad.h"
#include "ctrl.h"
#include "game.h"
#include "gamedecl.h"

extern Ctrl D_00306410[4];
extern Ctrl gCtrl[4];

s32 get_session_mode_byte(void);
u32 flConvertRtoS(f32 rad);
void apply_stick_dead_zone(s32 player, s32 which, PadStick *out);
void repeat_menu_directions(Ctrl *c);
void build_menu_input_snapshot(void);

/* Shifts the controller's button history and copies the new input into it, as update_player_ctrls does
   (src/engine/controllers_and_keyboard/ctrl.c), but with no button newly pressed or released: the frame's first
   run has acted on those. */
#define CTRL_UPDATE_AGAIN(c, in)                                            \
    (c).prev[2] = (c).prev[1];                                              \
    (c).prev[1] = (c).prev[0];                                              \
    (c).prev[0] = (c).cur;                                                  \
    (c).cur = (in).cur;                                                     \
    (c).pressed = 0;                                                        \
    (c).released = 0;                                                       \
    (c).rx = (in).right.x;                                                  \
    (c).ry = (in).right.y;                                                  \
    (c).lx = (in).left.x;                                                   \
    (c).ly = (in).left.y;                                                   \
    (c).rmag = (in).right.mag;                                              \
    (c).lmag = (in).left.mag;                                               \
    (c).rangle = (flConvertRtoS((in).right.rad) & 0xFFFF) - 0x4000;         \
    (c).langle = (flConvertRtoS((in).left.rad) & 0xFFFF) - 0x4000;

/* Updates the first player's controls from the pad for the frame's second run of the game phase, and the menu
   repeat of all four. The two apply_stick_dead_zone calls fill a local array that nothing reads, as in
   update_player_ctrls.
   PAL File 1 only. (The name is ours.) */
void GameTask_ReadPadsAgain(void) {
    PadStick sticks[2];

    CTRL_UPDATE_AGAIN(gCtrl[0], gPadInputPorts[0]);
    apply_stick_dead_zone(0, 0, &sticks[0]);
    apply_stick_dead_zone(0, 1, &sticks[1]);
    CTRL_UPDATE_AGAIN(D_00306410[0], D_0023BABC[0]);
    repeat_menu_directions(&gCtrl[0]);
    repeat_menu_directions(&gCtrl[1]);
    repeat_menu_directions(&gCtrl[2]);
    repeat_menu_directions(&gCtrl[3]);
    build_menu_input_snapshot();
}

/* Outside session mode 1, opens the map (which pauses the game) when the pad in port 0 is not a DualShock 2 (type
   1 with id byte 0x73).
   PAL File 1 only (File 2 has the same function). */
void Map_OpenIfPadNotDualShock(void) {
    if (get_session_mode_byte() != 1 && gGame.mapOpen == 0) {
        Input *p = gPadInputPorts;

        if (p->type != 1 || p->flags != 0x73) {
            gGame.mapOpen ^= 1;
        }
    }
}
