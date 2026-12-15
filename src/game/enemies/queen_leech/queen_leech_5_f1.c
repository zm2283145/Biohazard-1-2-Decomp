/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_5_f1.c */
/* GAME.BIN (File 1 only): two actor distance tests and a script op that swings an actor's model. */

#include "common.h"
#include "thing.h"
#include "vu0.h"

void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
s32 test_saved_primary_cc2_equals_one(Thing *t);

/* An actor as the distance tests read it: the saved target and the yaw, distance and range worked out from it. */
typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad1[0xCA4 - 0x94];
    Vec3 target;
    Vec3 delta;
    u8 pad2[0xCBE - 0xCBC];
    s16 targetYaw;
    s16 turn;
    u8 pad3[0xCCA - 0xCC2];
    u8 band;
} NearView;

/* Works out the distance and turn to the actor's saved target and which of two ranges it is in; returns 0 when it
   is 500 or more away. */
s32 prepare_saved_state_displacement(Thing *t) {
    NearView *v = (NearView *)t;
    f32 d;

    if (test_saved_primary_cc2_equals_one(t) != 0) {
        func_00340560(&v->delta, &v->target, (Vec3 *)t->pos);
        d = flvecCalcLength(&v->delta);
        v->turn = v->targetYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->band = 0;
        } else {
            v->band = 1;
        }
        return 1;
    }
    return 0;
}
