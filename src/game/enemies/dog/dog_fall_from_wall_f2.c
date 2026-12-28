// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_fall_from_wall_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's dogs: running the attack action, and its first step, a leap that is over when the dog comes down. */

#include "common.h"
#include "dog_fall_from_wall_f2.h"

void Dog_BiteHeldTarget();
void Dog_StepLeap();
void Dog_StepTurnAndLunge();

void (*jtbl_0071C5C0[4])() = {
    Dog_LeapAndFallStepF2,
    Dog_StepTurnAndLunge,
    Dog_BiteHeldTarget,
    Dog_StepLeap,
};

Vec3 D_006DA978 __attribute__((aligned(8))) = { 0.0f, 0.0f, -130.0f };

/* Action 2: at its start the dog is shown in full colour with its shadow, then the step runs.
   Runs as entry 2 of the table that Dog_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Dog_RunAttackActionF2(ActorF2 *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->unkCE6 = 0xFF;
        t->unkCE5 = 0xFF;
        t->unkCE4 = 0xFF;
        t->unkCE7 = 0xFF;
        t->shadowDef = D_00249CB0[0];
    }
    jtbl_0071C5C0[t->act[1]](t);
}

/* Leaps; when it touches a character or something is in its way in the air it turns round and falls to the floor
   there, else it lands where the leap ends.
   Runs as entry 0 of the table that Dog_RunAttackActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Dog_LeapAndFallStepF2(ActorF2 *t) {
    Vec3 back;
    ActorF2 *by;
    DogFall *d = (DogFall *)t;
    f32 floor;
    f32 boneY;
    f32 height;

    height = 122.0f * t->scaleY;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->contactFlags &= ~1;
        Dog_ChangeMotion((Thing *)t, 0x10, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 8, 1);
        d->lowestFloor = t->floorY;
        break;
    case 1:
        if (t->floorKind != FLOOR_KIND_NONE) {
            floor = t->floorY;
        } else {
            floor = d->lowestFloor;
        }
        boneY = ((DogModel *)t->model)->bone[2][3][1];
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 10;
        } else if (!(boneY - floor <= height) && t->rot[0] == 0 && t->floorKind != 1) {
            if (Enemy_HasTouchedCharacter(t)) {
                back = D_006DA978;
                t->act[2] = 2;
                t->contactFlags |= 1;
                if (((Thing *)t)->parts[38] != 0xFF) {
                    by = Char_Get(((Thing *)t)->parts[37], ((Thing *)t)->parts[38]);
                } else {
                    by = Char_Get(((Thing *)t)->parts[35], ((Thing *)t)->parts[36]);
                }
                if (by != NULL) {
                    flvecRotY(&back.x, D_00239D30 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
                    t->pos[0] = by->pos[0] + back.x;
                    t->pos[1] = boneY;
                    t->pos[2] = by->pos[2] + back.z;
                }
                t->rot[1] += -0x8000;
                d->fallStep = (height - (t->pos[1] - floor)) / 36.0f * gFrameStep;
                if (d->fallStep > 0.0f) {
                    d->fallStep = 0.0f;
                }
                t->unkC9E = 1;
                t->moveFlags |= 4;
                Dog_ChangeMotion((Thing *)t, 10, 0.0f);
            } else if (Dog_IsPathBlockedF2((ActorD *)t, 120.0f)) {
                t->act[2] = 3;
                t->contactFlags |= 1;
                t->rot[1] += -0x8000;
                t->pos[1] = boneY;
                d->fallStep = (height - (t->pos[1] - floor)) / 36.0f * gFrameStep;
                if (d->fallStep > 0.0f) {
                    d->fallStep = 0.0f;
                }
                t->unkC9E = 1;
                Dog_ChangeMotion((Thing *)t, 10, 0.0f);
            }
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    case 2:
        t->moveFlags |= 4;
    case 3:
        t->pos[1] += d->fallStep;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 4;
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->floorY;
        Dog_ChangeMotion((Thing *)t, 0x11, 0.0f);
        break;
    case 5:
        floor = t->floorY;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->pos[1] = floor;
            Dog_StartAction(t, 1, 4);
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    case 10:
        t->act[2]++;
        Dog_ChangeMotion((Thing *)t, 0x11, 0.0f);
        break;
    case 11:
        floor = t->floorY;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->pos[1] = floor;
            t->contactFlags |= 1;
            Dog_StartAction(t, 1, 4);
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    }
}
