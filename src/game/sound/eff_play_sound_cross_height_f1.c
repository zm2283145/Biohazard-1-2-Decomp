/* FILE 1 ONLY | game > sound > eff_play_sound_cross_height_f1.c */
/* Sound. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_motion_step.h"

extern Obj250L *D_0023BDDC;
extern u16 D_23AAE8[4];

/* Lowers a bound model slot along the keyed heights while the task is awake; at the last key it raises its event flag
   and sounds 0x82, a step later it writes the matrix back and ends. */
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
/* Follows an actor of the effect's kind and, every 30 frames while the actor is below height -199, plays one of two
   sounds at its position; ends when no such actor exists.
   File 1 only. */
void emit_random_sound_below_height(Obj250L *e) {
    Obj250L *target;
    f32 at[3];

    switch (e->act[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == D_23AAE8[e->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            e->act[0] = 2;
            break;
        }
        e->target = target;
        e->timer0 = 0;
        e->act[0]++;
    case 1:
        target = e->target;
        flmatGetTrans(at, (f32 *)target->mtx);
        at[0] += target->pos.x;
        at[1] += target->pos.y;
        at[2] += target->pos.z;
        if (e->timer0 == 0) {
            if (at[1] < -199.0f) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(at, 0x2E);
                } else {
                    request_bank2_sound_remapped(at, 0x2F);
                }
                e->timer0 = 30;
            }
        } else {
            e->timer0--;
        }
        break;
    case 2:
        Task_Free(e);
        break;
    }
}

/* Each group has a trigger height and a list of target IDs in MAIN. */
f32 D_007081F8[3] = { -300.0f, -290.0f, -300.0f };
u16 *D_00708208[3] = { D_0023B340, D_0023B348, D_0023B350 };

/* Tracks a target from D_0023BDDC and plays sound 0x2E or 0x2F when its y crosses down past D_007081F8[group].
   File 1 only. */
void Eff_PlaySoundCrossHeight(Obj250L *fxIn) {
    HeightCrossFx *e = (HeightCrossFx *)fxIn;
    Obj250L *target;
    u16 *ids;
    f32 at[3];

    switch (e->step) {
    case 0:
        ids = D_00708208[e->group];
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == ids[e->idx]) {
                break;
            }
        }
        if (target == NULL) {
            e->step = 2;
            break;
        }
        e->target = target;
        e->prevY = target->pos.y;
        e->step++;
        e->threshY = D_007081F8[e->group];
    case 1:
        target = e->target;
        flmatGetTrans(at, (f32 *)target->mtx);
        at[0] += target->pos.x;
        at[1] += target->pos.y;
        at[2] += target->pos.z;
        if (target->pos.y <= e->threshY && !(e->prevY <= e->threshY)) {
            if (random_number(1) & 1) {
                request_bank2_sound_remapped(at, 0x2E);
            } else {
                request_bank2_sound_remapped(at, 0x2F);
            }
        }
        e->prevY = target->pos.y;
        break;
    case 2:
        Task_Free(fxIn);
        break;
    }
}
