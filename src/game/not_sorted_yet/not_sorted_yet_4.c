/* BOTH GAMES | game > not sorted yet > not_sorted_yet_4.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "shot.h"
#include "actor_step.h"
#include "cam_height_step.h"
s32 is_locally_controlled_actor(Character *o);

extern u8 D_003AEF75[];
void EvFlag_PutAsOurs(s32 id, s32 on);

#ifdef VERSION_F2
extern u8 *D_006FC680[]; /* a sound bank id for each scenario */
#endif

/* Steps a shutter or breakable lock zone hit by a player, updating its lock durability, flags, and stand pose.
   File 2 picks the shutter sound by the scenario.
   Both games. */
void Zone_StepShutterHit(ShutterZone *z) {
    DrawObjFull *o = z->who;

    if (o->type != 0) {
        return;
    }
    switch (z->kind) {
    case 2:
        o->doorAction = 0x2A;
        z->lock = 200;
        clear_gameplay_ui_owner_gate_and_close_candidate();
        o->doorPending = 1;
        break;
    case 6:
        if (z->lock != 0) {
            z->lock -= (s16)Lockpick_RollProgress(z->power, o->usedSlot);
            if (z->lock <= 0) {
                o->doorAction = 0x2C;
                if (is_locally_controlled_actor(o) != 0) {
                    TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                }
                if (z->flagScope == 0) {
                    EvFlag_PutAsOurs(z->flagId, 1);
                } else if (z->flagScope == 1) {
                    if (is_session_offline() == 1) {
                        PlayerFlag_Put(z->flagId, 1, o->kind);
                    } else {
                        PlayerFlag_Put(z->flagId, 1, 0);
                    }
                }
                o->doorPending = 1;
            } else {
                o->doorAction = 0x2B;
                o->doorPending = 0;
#ifdef VERSION_F2
                /* File 2 picks the sound bank by the scenario */
                request_bank1_sound_no_owner(&z->standPos.x, *D_006FC680[gOptionsScenario[0]] | 5);
#else
                request_bank1_sound_no_owner(&z->standPos.x, 0xD);
#endif
            }
        }
        break;
    }
    o->standHeading = z->standHeading;
    *(ShutterStandPos *)o->standPos = z->standPos;
    o->doorPending = 1;
}

/* Steps a keyframed vertical camera offset on gCameraPos[1] and [4] while camera override mode 5 is active.
   File 1 only. */
void Task_StepCamHeightCurve(void *taskIn) {
    CamHeightTask *t = (CamHeightTask *)taskIn;
    CamHeightKey *k;
    f32 delta;

    if (D_003AEF75[0] != 5) {
        Task_Free(t);
        return;
    }
    switch (t->step) {
    case 0:
        if (--t->age >= 0) {
            break;
        }
        t->frame = 0;
        t->keyIdx = 0;
        t->age = 0;
        t->step++;
    case 1:
        k = &D_0023A91C[t->bank][t->keyIdx];
        delta = ((k[1].val - k[0].val) * (f32)(t->frame - k[0].frame)) / (f32)(k[1].frame - k[0].frame);
        delta += k[0].val;
        delta *= t->scale;
        gCameraPos[1] += delta;
        gCameraPos[4] += delta;
        t->frame++;
        if (t->maxAge != -1) {
            t->age++;
            if (t->age >= t->maxAge) {
                Task_Free(t);
                break;
            }
        }
        if (k[1].frame < t->frame) {
            t->keyIdx++;
            if (k[2].frame == -1) {
                t->frame = 0;
                t->keyIdx = 0;
            }
        }
        break;
    }
}
