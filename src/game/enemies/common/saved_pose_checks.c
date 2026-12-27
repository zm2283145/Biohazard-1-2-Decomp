/* BOTH GAMES | game > enemies > common > saved_pose_checks.c */
/* How an enemy catches up with its saved pose. Each enemy type has a "check" (Crow_CheckSavedPose and its like, run
   through the per-type table gEnemyPoseChecks) that decides whether the pose saved in the
   enemy (SavedTargetThing: a position, a heading and the action and step it was saved in) is close enough to move to.
   It also keeps the way there, the turn needed and, for some types, whether the place is more than 200 units away.
   A second per-type table (gEnemySlideStarts) holds the "enter" function that starts the step used to move there.
   The saved pose is probably the one another player sent (the dog's code moves an enemy to it over 20 ticks and then
   restores its action; src/game/enemies/dog/dog_4.c), but nothing here reads the network, so that is a guess.
   Only the types that have a function here are listed; the table slot of each is in its comment. */

#include "common.h"
#include "ver.h"
#include "enemy_types.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

/* The enemy starts the action 1 step `step` without saving where it starts. */
#define ENTER_ACTION_ONE(o, step) \
    (o)->act[0] = 1;              \
    (o)->act[1] = (step);         \
    (o)->act[2] = 0;              \
    (o)->act[3] = 0

/* Crow, table slot 5: whether the saved pose is less than 500 units away and the saved step is 8, 9, 12 or 13. Keeps
   the way and the turn there.
   Both games. */
s32 Crow_CheckSavedPose(DrawObjFull *o) {
    SavedTargetThing *v = (SavedTargetThing *)o;
    s32 result = 0;
    f32 dist;

    if (v->hasSaved == 1) {
        u8 kind = v->savedKind;

        if (kind != 13 && kind != 12 && kind != 9 && kind != 8) {
            return 0;
        }
        Vec3_Sub(v->toTarget, v->savedPos, o->pos);
        dist = flvecCalcLength(v->toTarget);
        v->turnError = v->savedYaw - o->unk92;
        if (dist >= 500.0f) {
            return 0;
        }
        result = 1;
    }
    return result;
}

#ifdef VERSION_F2
/* Gamma hunter (ENEMY_GAMMA_HUNTER), table slot 23: whether the saved action is 1 with one of steps 0 to 6 and the
   saved pose is between 10 and 500 units away. Keeps the way, the turn and whether it is more than 200 away.
   File 2 only. */
s32 GammaHunter_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Enemy type 16 (not named yet), table slot 16: the same check as GammaHunter_CheckSavedPose.
   File 2 only. */
s32 Enemy16_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Enemy type 32 (not named yet), table slot 32: like GammaHunter_CheckSavedPose, but for steps 0 to 7, 9, 11 to 14 and
   17, and it does not note whether the place is more than 200 away.
   File 2 only. */
s32 Enemy32_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                t->farBand = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* The dog (ENEMY_DOG, table slot 2; slot 65 uses it too): like GammaHunter_CheckSavedPose, for steps 0 to 7.
   File 2 only. */
s32 Dog_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Enemy type 30 (src/game/enemies/type_30), table slot 30: the same check as Dog_CheckSavedPose.
   File 2 only. */
s32 Enemy30_CheckSavedPose(SavedTargetThing *t) {
    s32 r = 0;
    f32 d;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
#ifdef VERSION_F2   /* File 2 never accepts a pose of kind 0 */
            break;
#endif
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    t->farBand = 0;
                } else {
                    t->farBand = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}
#else
/* Gamma hunter (ENEMY_GAMMA_HUNTER), table slot 23: whether the saved action is 1 with one of steps 0 to 7 and the
   saved pose is less than 500 units away. Keeps the way, the turn and whether it is more than 200 away.
   File 1 only. */
s32 GammaHunter_CheckSavedPose(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Gamma hunter, table slot 23 of gEnemySlideStarts: enters action 1, step 8.
   File 1 only. */
void GammaHunter_EnterStep8(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

/* Crow, table slot 5 of gEnemySlideStarts: enters action 1, step 0xD.
   File 1 only. */
void Crow_EnterStepD(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD);
}

/* Tentacle tip (ENEMY_TENTACLE_TIP), table slot 55: like GammaHunter_CheckSavedPose, for steps 0 to 8.
   File 1 only. */
s32 TentacleTip_CheckSavedPose(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Tentacle tip, table slot 55 of gEnemySlideStarts: enters action 1, step 9.
   File 1 only. */
void TentacleTip_EnterStep9(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 9);
}
#endif
