/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_saved_place_f1.c */
/* Queen leech (type 19), File 1: telling whether it can glide back to its saved place
   (QueenLeech_CanGlideToSavedPlace). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"

void Vec3_Sub();
s32 QueenLeech_HasSavedPlace(Thing *t);

/* An actor as the distance tests read it: the saved target and the yaw, distance and range worked out from it. */
typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad1[VER(0xCA4, 0xCA4) - VER(0x94, 0x94)];
    Vec3 target;
    Vec3 delta;
    u8 pad2[0xCBE - 0xCBC];
    s16 targetYaw;
    s16 turn;
    u8 pad3[0xCCA - 0xCC2];
    u8 band;
} NearView;

/* When the saved action is 1, works out the way and the turn to the saved place and whether it is far. Returns 1
   when it is less than 500 away.
   File 1 only. */
s32 QueenLeech_CanGlideToSavedPlace(Thing *t) {
    NearView *v = (NearView *)t;
    f32 d;

    if (QueenLeech_HasSavedPlace(t) != 0) {
        Vec3_Sub(&v->delta, &v->target, (Vec3 *)t->pos);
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
