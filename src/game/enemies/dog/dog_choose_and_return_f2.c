// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_choose_and_return_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's dogs: how one chooses its next action, and how it jumps back into the room. */

#include "common.h"
#include "enums/floor_kind.h"
#include "dog_choose_and_return_f2.h"
#include "enums/act_dog.h"

f32 D_006DA9A0[4] = { 150.0f, 100.0f, 200.0f, 300.0f };

/* Sets how the enemy's set stands, here and for the others.
   File 2 only. */
static inline void EnemySet_SetStepAndTell(ActorF2 *o, u8 n) {
    o->unkC48 = n;
    D_0071A05A[o->set].v = n;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
}

/* Chooses its next action by how far its target is and how it stands to it: a bite, a leap, a run, or a walk round one
   who is out of the game.
   Runs when Dog_ChooseNextAction calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Dog_ChooseAction(ActorF2 *o) {
    f32 up;
    s16 turn;
    ActorF2 *who = o->target;

    up = flAbs(o->pos[1] - who->pos[1]);
    turn = (u16)Enemy_GetRawPlayerAngle((Actor *)o, who->kind) - who->rot[1];

    if (!(o->targetDist < 300.0f) && test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x2AA8, 0x11, 500.0f) != 0) {
        o->act[0] = 2;
        o->act[1] = 0;
    } else if (test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x8000, 0x11, 200.0f) != 0) {
        o->act[0] = 2;
        if (o->kind == 0x41) {
            o->act[1] = 3;
        } else if (test_actor_and_related_flag176_bit_zero_candidate(o) != 0 && o->rot[0] == 0 && up < 10.0f && turn < 0x4000 &&
                   turn > -0x4000) {
            o->act[1] = 1;
        } else {
            o->act[1] = 0;
        }
    } else if (o->targetDist > 300.0f) {
        o->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
        o->act[1] = 4;
    } else if (o->targetDist > 200.0f) {
        o->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
        o->act[1] = 3;
    } else if (who->unkBB8 & 0x8DC8) {
        o->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
        o->act[1] = 6;
        o->act[3] = random_number(1) & 1;
    } else {
        o->act[0] = 2;
        if (o->kind == 0x41) {
            o->act[1] = 3;
        } else if (test_actor_and_related_flag176_bit_zero_candidate(o) != 0 && up < 10.0f && o->rot[0] == 0 && turn < 0x4000 &&
                   turn > -0x4000) {
            o->act[1] = 1;
        } else {
            o->act[1] = 0;
        }
    }
    if (o->kind == 0x41 && o->act[0] == 2 && o->act[1] == 1) {
        o->act[1] = 3;
    }
}

/* Comes back with full health: jumps in, falls to the floor and goes on with its step 4.
   Runs as entry 3 of the table that Dog_RunHiddenActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Dog_DropInStepF2(ActorF2 *o) {
    f32 h;
    f32 rate;
    FourFloatsAligned speed;
    f32 floor;

    o->moveFlags |= 5;
    o->noFloor = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        o->motion = -1;
        Dog_ChangeMotion((Thing *)o, 0x10, 18.0f);
        o->hp = o->maxHp;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 8);
        o->unkC4C = 0;
        gEnemySetsDead[o->set].v = 0;
        speed = *(FourFloatsAligned *)D_006DA9A0;
        o->unkC5C = speed.v[o->unkBCA & 3] / 400.0f;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 0x11, 0.0f);
        if (o->floorKind != FLOOR_KIND_NONE) {
            h = o->pos[1] - o->floorY;
            if (h <= 0.0f) {
                h = 0.001f;
            }
            Dog_StartJumpTimer((Thing *)o, h, 0.0f);
        } else {
            o->unkD20[2] = 0.0f;
            o->unkD0 = 0.0f;
            o->timer1 = 14;
        }
        if (o->timer1 < 14) {
            o->timer1 = 14;
        }
        break;
    case 3:
        floor = o->floorY;
        rate = 14.0f / o->timer1;
        o->unkD20[2] -= o->unkD0;
        o->pos[1] += o->unkD20[2];
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, rate) > 0) {
            o->pos[1] = floor;
            Dog_StartAction(o, 1, 4);
            EnemySet_SetStepAndTell(o, 0);
        }
        break;
    }
    if (o->floorKind != FLOOR_KIND_NONE) {
        if (o->pos[1] < o->floorY) {
            o->pos[1] = o->floorY;
            o->unkD0 = 0.0f;
            ((DrawObjFull *)o)->rootMove[1] = 0.0f;
            o->unkD20[2] = 0.0f;
            o->noFloor = 0;
        }
    }
}
