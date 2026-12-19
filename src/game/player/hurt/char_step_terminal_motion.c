/* BOTH GAMES | game > player > hurt > char_step_terminal_motion.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "hurt_terminal_step.h"
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* Starts terminal death motion 0x1043 or 0x1044 from torso orientation (or sub-step 1..2) and ticks its tracks.
   Both games. */
void Char_StepTerminalMotion(Character *o) {
    o->moveFlags |= 0x1C;
    o->noHitTimer = 0xFF;
    if (o->flags & 4) {
        o->flags &= ~4;
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        o->unk548 |= 1;
        o->tilt = 1.0f;
        o->tiltStep = 0.0f;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->status |= VER(0x160, 0x1C0);
            o->unk_D10 = 1;
            o->hp = 0;
            Char_SaveStart((DrawObjFull *)o);
        case 1:
            o->act[2]++;
            or_primary_animation_track_flags_82((DrawObjFull *)o);
            switch (o->act[3]) {
            case 1:
                Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                break;
            case 2:
                Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                break;
            default:
                if ((u16)(func_00346C50(o->pos, ((TerminalModelView *)o->model)->bone21->trans) - o->rot[1] + 0x4000) <
                    0x8000) {
                    Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                    o->act[3] = 1;
                } else {
                    Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                    o->act[3] = 2;
                }
                break;
            }
            activate_actor_animation_track_banks((DrawObjFull *)o);
            break;
        case 2:
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
            break;
        }
    }
}
