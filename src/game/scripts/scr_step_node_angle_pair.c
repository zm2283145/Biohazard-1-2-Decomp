// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scr_step_node_angle_pair.c */
/* GAME.BIN: the room script (r%03d.evb): its header is 0x20 offsets, made pointers when it is
   loaded; entries 0x10-0x17 are tables of offsets ending with 0. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"
#include "script_node_angle.h"

/* The interpreter: runs thread t until an instruction yields (0x0A, 0x0D) or it sleeps. Each
   instruction is a word: the opcode in the low 24 bits, log2 of its length in words above. */
typedef s32 (*ScriptOp)(u32 *args);

/* Scr_StepNodeAnglePair: room script command step node angle pair.
   Steps up to two scripted bone-angle interpolation slots at 0xCD8/0xCF0 and applies them to model matrices.
   Both games. */
void Scr_StepNodeAnglePair(DrawObjFull *actor) {
    NodeAngleActor *a = (NodeAngleActor *)actor;
    s8 i;

    for (i = 0; i < 2; i++) {
        switch (a->slots[i].step) {
        case 0:
            return;
        case 1:
            if (--a->slots[i].timer == 0) {
                a->slots[i].step++;
            }
            break;
        case 2:
            a->slots[i].step++;
            a->slots[i].rx = D_0023B3E0;
            a->slots[i].ry = D_0023B3E2;
            a->slots[i].vx = -(a->slots[i].rx / D_0023B3E4);
            a->slots[i].vy = -(a->slots[i].ry / D_0023B3E4);
            a->slots[i].vx *= (s16)gFrameStep;
            a->slots[i].vy *= (s16)gFrameStep;
            a->slots[i].timer = D_0023B3E4 / gFrameStep;
            break;
        case 3:
            a->slots[i].rx += a->slots[i].vx;
            a->slots[i].ry += a->slots[i].vy;
            if (--a->slots[i].timer <= 0) {
                a->slots[i].step = 0;
                a->slots[i].rx = 0;
                a->slots[i].ry = 0;
            }
            break;
        }
        apply_three_signed_angles_to_selected_model_node_matrix40(actor, a->slots[i].bone, &a->slots[i].rx);
    }
}
