// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_choose_and_return_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's dogs: how one chooses its next action, and how it jumps back into the room. */

#include "common.h"
#include "enums/floor_kind.h"
#include "dog_choose_and_return_f2.h"
#include "enums/act_dog.h"

f32 D_006DA9A0[4] = { 150.0f, 100.0f, 200.0f, 300.0f };

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F2;

typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;

CategoryMot12F2 D_0071C730[16] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 107, 107 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 108, 108 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 109, 109 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 111, 111 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 112, 112 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 113, 113 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 114, 114 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 115, 115 },
};

CategoryMot8F2 D_0071C7F0[76] = {
    { 2, { 0, 0, 0 }, 0, 0 },
    { 100, { 0, 100, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -55, { 0, 201, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 44, { 1, 44, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -112, { 1, 144, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 401, 401 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -110, { 1, 146, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 403, 403 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -108, { 1, 148, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 405, 405 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -106, { 1, 150, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 407, 407 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -104, { 1, 152, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 409, 409 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -102, { 1, 154, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 411, 411 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 54, { 1, 54, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 313, 313 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 56, { 1, 56, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 46, { 1, 46, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 101, { 0, 101, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 48, { 1, 48, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -53, { 0, 203, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 412, 412 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -99, { 1, 157, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 103, { 0, 103, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 414, 414 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -97, { 1, 159, 1 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 1, { 0, 28, 0 }, -234, 2823 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 160, 64 }, 0, 16768 },
    { 23, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 192 }, 0, 16576 },
    { 0, { 0, 20, 66 }, 13, 0 },
    { 0, { 0, 0, 0 }, 0, -15776 },
    { 0, { 0, 32, 193 }, 0, 16928 },
    { 12, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 128, 191 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 200, 65 }, 0, 16968 },
    { 0, { 0, 0, 0 }, 0, 17116 },
    { 0, { 0, 200, 65 }, 0, 17026 },
};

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
