/* BOTH GAMES | game > enemies > dog > dog_2.c */
/* Cerberus, the zombie dog (enemy type 2), File 1: its set-up (action 0), chase, ledge fall, ambush rest and return
   steps, and its movement and wall tests. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "dog.h"
#include "enemy_update.h"

/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    Vec3 vel;                /* 0xC0: how far it moved this frame */
    u8 padCC[VER(0xB99, 0xB99) - VER(0xCC, 0xCC)];
    u8 unkB99;               /* 0xB99: part of the key of the place it comes back at */
    u8 padB9A[0xCE8 - 0xB9A];
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD0C - 0xCFD];
    f32 unkD0C[3];           /* 0xD0C */
} Dog;

typedef struct {
    f32 speed;
    f32 runSpeed;
    f32 unk8;
} SpeedRow;

/* A scene relocation record: where an enemy comes back. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

extern u8 gFrameStep; /* frames per game frame */
extern void *D_0023AC98[];
extern void *D_0023AC9C[];
extern Vec4f *D_0023ACA0[];
extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(Thing *t);
void Char_FindFloor(Thing *t, f32 *p, s32 want);
void Dog_StartStepTimers(Thing *t);
s32 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, s32 mask, s32 flags, s32 *hit);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
u16 random_number(s32 n);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
s16 func_00346C50(f32 *from, f32 *to);
s32 get_first_room_owner(u16 slot);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void *memset(void *p, s32 c, u32 n);
s16 S16_ClampAbs(s16 v, s16 limit);
void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_StartDown(Thing *t);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
s32 Thing_IsPlayerHidden(Thing *t, s8 player);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

#ifndef VERSION_F2
Vec3 D_006DA9B0 = { 0.0f, 0.0f, 60.0f };
#endif

#ifndef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;

typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F1;
#endif

#ifndef VERSION_F2
CategoryMot12F1 D_006DA9D0[1] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
};

CategoryMot8F1 D_006DA9E0[70] = {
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
#endif

#ifndef VERSION_F2
f32 D_006DA9C0[4] = {
    0.0f, 0.0f, 0.0f, 50.0f,
};
#endif

/* Returns its argument; it exists only so the compiler adds the vertical and depth positions in the original order.
   File 1 only. */
/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds. */
static inline f32 IdF32(f32 v) {
    return v;
}

#ifdef VERSION_F1
/* Action 0: sets a new dog up and starts the action its set asks for: hidden or asleep (action 5), down (action 4,
   step 1) or up and about (action 1).
   File 1 only. */
void Dog_Setup(Thing *t) {
    Dog *dog = (Dog *)t;

    func_340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023AC98[0];
    t->hitShape = D_0023AC9C[0];
    t->unkC70 = *D_0023ACA0[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->enemyFlags |= 0x201;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 4;
    t->lookBone = 0x11;
    dog->unkCE8 = 0;
    dog->unkCFC = 0;
    Dog_StraightenUpperBody(t);
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
    } else if (gEnemySets[t->set].dead & 3) {
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        Dog_StartStepTimers(t);
    }
    t->tellOthers = 1;
    Dog_StartSetupMotion(t);
}

/* Action 1, step 4: runs at its target, turning a little each frame. Picks its next action when the timer runs out,
   when the target is close, ahead and not hidden, or when it is more than 800 units away.
   File 1 only. */
void Dog_ChaseStep(Thing *t) {
    Thing *target = t->target;
    s32 frames;

    if (target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            Dog_ChangeMotion(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            frames = t->timer1 - 1;
            t->timer1 = frames;
            if ((s16)frames < 0) {
                Dog_ChooseNextAction(t);
            } else if (!(Thing_IsPlayerHidden(t, target->kind) & 0xFF) && t->targetAngle < 0x2000
                    && t->targetAngle > -0x2000 &&
                       t->targetDist < 300.0f) {
                Dog_ChooseNextAction(t);
            } else if (!(t->targetDist <= 800.0f)) {
                Dog_ChooseNextAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
            break;
        }
        Dog_UpdateHeadTrack(t, 1);
    }
}

#ifdef VERSION_F1
/* Action 1, step 5: rushes toward the target in motion 8, steering around walls or turning around when the target is
   behind it, and chooses the next action once close and facing it.
   File 1 only. */
void Dog_RushTargetStep(DogRushView *t) {
    s16 turnStep;
    Thing *target = t->e.target;
    s8 wall;

    if (target == NULL) {
        return;
    }
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        if (t->e.motion == 0xF || t->e.motion == 0xE) {
            t->e.rot[1] += -0x8000;
        }
        Dog_ChangeMotion((Thing *)t, 8, 0.0f);
        activate_actor_animation_track_banks((Thing *)t);
        t->seqByte = (u32)t->trackEndFrame;
        t->e.timer0 = 60 / gFrameStep;
        break;
    case 1:
        tick_actor_animation_tracks_candidate((Thing *)t, gEnemySpeeds[t->e.speedRow].runSpeed);
        if (--t->e.timer0 > 0) {
            break;
        }
        if (--t->e.timer1 < 0) {
            Dog_ChooseNextAction((Thing *)t);
            break;
        }
        if (!(Thing_IsPlayerHidden((Thing *)t, target->kind) & 0xFF) &&
            !(t->e.targetAngle >= 0x2000 || t->e.targetAngle <= -0x2000) &&
            t->e.targetDist < 500.0f) {
            Dog_ChooseNextAction((Thing *)t);
            break;
        }
        if (t->e.targetAngle >= 0x4001 || t->e.targetAngle < -0x4000) {
            if (t->e.targetDist > 300.0f) {
                if (t->e.targetAngle >= 0x6001 || t->e.targetAngle < -0x6000) {
                    t->e.act[2] = 4;
                    Dog_StartTurnToTarget((Thing *)t);
                    break;
                }
                t->e.act[2] = 3;
                Dog_StartTurnToTargetSide((Thing *)t);
                break;
            }
        }
        wall = Dog_StartWallTurn((Thing *)t, &turnStep);
        if (wall != 0) {
            if (wall == 2) {
                if (t->e.interest[t->e.targetIsNpc][t->e.targetIndex] < 0xFA) {
                    Dog_PickIdleStep((Thing *)t);
                    break;
                }
                t->e.act[2] = 5;
                t->turnRate = turnStep;
                break;
            }
            if (t->e.targetAngle >= 0x6001 || t->e.targetAngle < -0x6000) {
                t->e.act[2] = 4;
                Dog_StartTurnToTarget((Thing *)t);
                break;
            }
            if (t->e.targetAngle >= 0x4001 || t->e.targetAngle < -0x4000) {
                t->e.act[2] = 3;
                Dog_StartTurnToTargetSide((Thing *)t);
                break;
            }
        } else {
            t->e.rot[1] += S16_ClampAbs(t->e.targetAngle, t->e.turnSpeed2);
        }
        break;
    case 3:
        t->e.rot[1] += t->turnRate;
        if (!(t->e.targetAngle >= 0x1000 || t->e.targetAngle <= -0x1000)) {
            t->e.act[2] = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            activate_actor_animation_track_banks((Thing *)t);
        } else {
            tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((Thing *)t, gEnemySpeeds[t->e.speedRow].runSpeed) > 0) {
            t->e.act[2] = 1;
            t->e.rot[1] += -0x8000;
            t->pushActive = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            activate_actor_animation_track_banks((Thing *)t);
        }
        break;
    case 5:
        t->e.rot[1] += t->turnRate;
        if (--t->e.timer3 < 0) {
            t->e.act[2] = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            activate_actor_animation_track_banks((Thing *)t);
        } else {
            tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
        }
        break;
    }
    Dog_UpdateHeadTrack((Thing *)t, 1);
}
#endif

/* Action 3, step 5: falls over an edge in the target's direction, if there is one: rolls down along the floor with
   motion 0x24 until the floor ahead is level or a wall stops it, then comes to rest with motion 0x25 and goes to
   action 4.
   File 1 only. */
void Dog_TumbleOffLedgeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (Dog_IsDropAheadTowardTarget(t) == 0) {
            Dog_StartDown(t);
            break;
        }
        if (t->motion == 0x23) {
            t->rot[1] += 0x4000;
        }
        Dog_ChangeMotion(t, 0x24, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->noFloor = 1;
        Char_FindFloor(t, t->pos, 0xFF);
        t->pos[1] = t->floorY;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1 &&
            (Dog_ClassifyFloorAhead(t) == 0 ||
             Dog_IsPathBlocked(t, 60.0f) != 0)) {
            t->act[2]++;
            t->unkC82 = 1;
            Dog_ChangeMotion(t, 0x25, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Action 5, step 4: rests, with motions 0x14 and 0x15 in turn, until its set may start. The machine that runs the room
   then has it get up with motion 0x12 and go to action 1.
   File 1 only. */
void Dog_AmbushRestStep(Thing *t) {
    f32 blend;
    s32 frames;

    t->moveFlags |= 5;
    t->noFloor = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 2;
        t->visible = 1;
        Dog_ChangeMotion(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer3 = random_number(1) & 3;
        t->act[3] = 0;
        break;
    case 1:
        t->act[2]++;
        t->act[3] ^= 1;
        if (t->act[3] != 0) {
            blend = 0.0f;
            t->timer1 = 1;
        } else {
            blend = 30.0f;
            t->timer1 = random_number(1) & 3;
        }
        Dog_ChangeMotion(t, t->act[3] + 0x14, blend);
        activate_actor_animation_track_banks(t);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            frames = t->timer1 - 1;
            t->timer1 = frames;
            if ((s16)frames <= 0) {
                t->act[2]--;
            }
        }
        if (gGame.playerNo == get_first_room_owner(t->scenario) && t->act[3] == 0
                && gEnemySets[t->set].released != 0) {
            t->act[2]++;
            Dog_ChangeMotion(t, 0x12, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            Dog_StartAction(t, 1, 0);
        }
        break;
    }
}

/* Action 5, step 5: stays hidden after it died, with its health back, until its set's timer has run out; then it comes
   back at the room's place for it, resting (action 5, step 3), or where it was, in action 1.
   File 1 only. */
void Dog_HiddenReturnStep(Thing *t) {
    Dog *dog = (Dog *)t;
    RelocRecord *record;
    s8 step;

    t->moveFlags |= 5;
    t->noFloor = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        break;
    case 1:
        if (gEnemySetTimer[t->set] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(
                t->scenario, dog->unkB99, t->params[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                Dog_StartAction(t, 5, 3);
            } else {
                Dog_StartAction(t, 1, 0);
            }
            if (t->act[0] == 5) {
                step = t->act[1] + 1;
                t->unkC2B = step;
                gEnemySets[t->set].hiddenStep = step;
            } else {
                t->unkC2B = 0;
                gEnemySets[t->set].hiddenStep = 0;
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Moves the dog by what its motion moves it this frame, turned and scaled as the dog is.
   File 1 only. */
void Dog_MoveByMotionStep(Thing *t) {
    Dog *dog = (Dog *)t;
    f32 rot[16];
    f32 scale[16];

    flmatInit(rot);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_340310(0, t->rot[1], 0, rot);
    } else {
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
    }
    if (t->act[0] == 5 && t->act[1] == 3) {
        flmatMakeScale(scale, t->unkC40, 1.0f, t->unkC40);
        flmatMul33_2(rot, scale);
    } else if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(&dog->vel.x, t->rootMove, rot);
    dog->vel.x *= t->moveScale;
    dog->vel.y *= t->moveScale;
    dog->vel.z *= t->moveScale;
    t->pos[0] += dog->vel.x;
    t->pos[1] = IdF32(t->pos[1] + dog->vel.y);
    t->pos[2] = IdF32(t->pos[2] + dog->vel.z);
}

/* Tells whether a wall is within the given distance of the dog in the direction it moves.
   File 1 only. */
s32 Dog_IsPathBlocked(Thing *t, f32 length) {
    Dog *dog = (Dog *)t;
    Vec3 end;
    Vec3 dir;
    s32 hit;
    f32 len;

    if (length == 0.0f) {
        return 0;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && t->act[2] == 5) {
        dir.x = dog->unkD0C[0];
        dir.y = 0.0f;
        dir.z = dog->unkD0C[2];
    } else if (t->act[0] == 3 && t->act[1] == 5 && t->act[2] == 1) {
        dir.x = dog->vel.x;
        dir.y = 0.0f;
        dir.z = dog->vel.z;
    } else {
        dir = dog->vel;
    }
    len = flvecCalcLength(&dir.x);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&dir.x, &dir.x, length / len);
    func_003404F0(&end.x, &dir.x, t->pos);
    return Coll_IsBlockedOnGrid0(t->pos, &end.x, 0x20FFFF, 0, &hit) != 0;
}

/* Looks 120 units ahead for a wall. When there is one, returns for how many frames to turn and gives the turn per
   frame, away from the wall; returns 0 when the way is clear.
   File 1 only. */
s16 Dog_CountWallTurnFrames(Thing *t, s16 *turnStep) {
    Dog *dog = (Dog *)t;
    s16 steps = 0;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 diff;
    s16 wallAngle;
    s16 speed;
    f32 len;

    len = flvecCalcLength(&dog->vel.x);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&step.x, &dog->vel.x, 120.0f / len);
    func_003404F0(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        wallAngle = func_00346C50(&normal.x, &origin.x);
        diff = func_00346C50(t->pos, &hit.x) - wallAngle;
        speed = gFrameStep * 0x50;
        if (diff < 0) {
            steps = (diff + 0x4000) / speed + 10;
            *turnStep = -speed;
        } else {
            steps = (0x4000 - diff) / speed + 10;
            *turnStep = speed;
        }
    }
    return steps;
}

/* Looks 150 units ahead for a wall. When there is one and the target is in front, starts a turn away from the wall
   (motion 0xA or 9) and returns 2; with the target behind it returns 1; 0 when the way is clear.
   File 1 only. */
s32 Dog_StartWallTurn(Thing *t, s16 *turnStep) {
    Dog *dog = (Dog *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 wallAngle;
    s16 diff;
    s16 speed;
    f32 len;

    len = flvecCalcLength(&dog->vel.x);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&step.x, &dog->vel.x, 150.0f / len);
    func_003404F0(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        if (t->targetAngle < 0x4000 && t->targetAngle > -0x4000) {
            wallAngle = func_00346C50(&normal.x, &origin.x);
            diff = func_00346C50(t->pos, &hit.x) - wallAngle;
            speed = gFrameStep * 0x139;
            if (diff < 0) {
                Dog_ChangeMotion(t, 0xA, 0.0f);
                t->timer3 = (diff + 0x4000) / speed + 10;
                *turnStep = -speed;
            } else {
                Dog_ChangeMotion(t, 9, 0.0f);
                t->timer3 = (0x4000 - diff) / speed + 10;
                *turnStep = speed;
            }
            activate_actor_animation_track_banks(t);
            return 2;
        }
        return 1;
    }
    return 0;
}
#endif

s32 Thing_PickTarget(Thing *t, s32 range);

/* Action 1, step 1: walks with motion 5 (half the wait and then the rest, each lengthened by the motion's unk8 when
   it was not already playing). It idles once the wait is over at frame 70, chases a target in range, turns away from a
   wall ahead (step 3), and halfway through the wait turns 180 frames left or right (step 4).
   File 1 only. */
#ifdef VERSION_F1
/* match: the motion length is added as a short. */
void Dog_MoveStep1(Thing *t) {
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 5, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->motion != 5) {
            t->timer2 = t->timer1 / 2;
            t->timer1 += (s16)t->motionTracks[0].unk8;
            t->timer2 += (s16)t->motionTracks[0].unk8;
        } else {
            t->timer2 = t->timer1 / 2;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        if (--t->timer1 < 0 && t->motionTracks[0].frame == 70.0f) {
            Dog_PickIdleStep(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            Dog_StartMoveStep3(t);
        } else {
            t->timer3 = Dog_CountWallTurnFrames(t, &turn);
            if (t->timer3 > 0) {
                t->act[2] = 3;
                t->unk9A = turn;
            } else if (t->timer1 == t->timer2) {
                t->act[2] = 4;
            t->timer3 = 180 / gFrameStep;
            if (t->timer2 & 1) {
                t->unk9A = gFrameStep * 80;
            } else {
                t->unk9A = gFrameStep * -80;
            }
            }
        }
        break;
    case 3:
    case 4:
        if (--t->timer3 < 0) {
            t->act[2] = 1;
        } else {
            t->rot[1] += t->unk9A;
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
    if (t->act[2] == 3 || t->act[2] == 4) {
        if (t->unk9A > 0) {
            Dog_UpdateHeadTrack(t, 2);
        } else if (t->unk9A < 0) {
            Dog_UpdateHeadTrack(t, 3);
        } else {
            Dog_UpdateHeadTrack(t, 0);
        }
    } else {
        Dog_UpdateHeadTrack(t, 0);
    }
}
#endif

/* The head-track members of the dog. */
typedef struct {
    u8 pad0[VER(0xD02, 0xD1A)];
    s16 trackTimer;     /* 0xD02 / 0xD1A */
    s16 stepX;          /* 0xD04 */
    s16 stepY;          /* 0xD06 */
    s16 curX;           /* 0xD08 */
    s16 curY;           /* 0xD0A */
} DogTrackView;

extern f32 kTwoPi;
#define CONV(x) (u16)(s16)(s32)(0.5f + 65536.0f * (x) / 6.2831855f)
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);

/* Clamps the head-track angles to about 34 degrees, steps the current angles toward them over the remaining
   frames, then turns neck bone 16 by half of them and head bone 17 by all of them on top of their posed rotations.
   Both games. */
/* match: 2 pi as a literal here, not kTwoPi, for the original's float registers. */
void Dog_StepHeadTrack(Thing *t, s16 *angles) {
    DogTrackView *v = (DogTrackView *)t;
    FlBone **bones;

    if (angles[1] >= 0x1800) {
        angles[1] = 0x17FF;
    }
    if (angles[1] < -0x17FF) {
        angles[1] = -0x17FF;
    }
    if (angles[0] >= 0x1800) {
        angles[0] = 0x17FF;
    }
    if (angles[0] < -0x17FF) {
        angles[0] = -0x17FF;
    }
    if (v->trackTimer == 0) {
        v->trackTimer = 1;
    }
    v->stepX = (angles[0] - v->curX) / v->trackTimer;
    v->stepY = (angles[1] - v->curY) / v->trackTimer;
    v->trackTimer--;
    v->curX += v->stepX;
    v->curY += v->stepY;
    angles[0] = v->curX;
    angles[1] = v->curY;
    angles[0] = 0;
    bones = (FlBone **)((Slot1468 *)t->model)->blockTable;
    func_00340310(angles[0] / 2 + CONV(bones[16]->cur[1][0]), angles[1] / 2 + CONV(bones[16]->cur[1][1]),
                  CONV(bones[16]->cur[1][2]), (Mat44 *)bones[16]->local);
    flCalcTransSISub(bones[16], (f32 *)bones[5], bones[5]->cur[0][0], bones[5]->cur[0][1], bones[5]->cur[0][2]);
    func_00340310(angles[0] + CONV(bones[17]->cur[1][0]), angles[1] + CONV(bones[17]->cur[1][1]),
                  CONV(bones[17]->cur[1][2]), (Mat44 *)bones[17]->local);
    flCalcTransSISub(bones[17], (f32 *)bones[16], bones[16]->cur[0][0], bones[16]->cur[0][1], bones[16]->cur[0][2]);
}
#undef CONV

extern Vec3 D_006DA9B0;
extern f32 kTinyX;
f32 Coll_GetFloorHeight(f32 *pos, u8 *kind, s32 mask);

#ifdef VERSION_F1
/* Pitches rot[0] to the floor's slope 60 units ahead while the dog moves. On a floor of kind 1 (here or ahead)
   it always measures the slope; otherwise only for a height difference over 5 and under 99, and it levels out
   for any other.
   File 1 only. */
void Dog_PitchToSlope(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DA9B0;
    u8 kind;
    u8 kindAhead;
    f32 here;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

    if (t->noFloor == 1 && t->act[0] != 2) {
        return;
    }
    if (flvecCalcLength(t->vel) <= 0.0f) {
        return;
    }
    here = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&ahead.x, &ofs.x, t->pos);
    ahead.y = Coll_GetFloorHeight(&ahead.x, &kindAhead, 0xFF);
    if (kind == 0xFF || kindAhead == 0xFF) {
        return;
    }
    if (ahead.y > here) {
        diff = ahead.y - here;
    } else {
        diff = here - ahead.y;
    }
    if (kind == 1 || kindAhead == 1) {
        pt.y = ahead.y;
        pt.x = ahead.x;
        pt.z = ahead.z;
        base.x = t->pos[0];
        base.y = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        base.z = t->pos[2];
    } else if (diff > 5.0f && diff < 99.0f) {
        pt = ahead;
        base = *(Vec3 *)t->pos;
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    horiz = flvecCalcDistance(&base.x, &flat.x);
    hyp = flvecCalcDistance(&base.x, &pt.x);
    if (hyp == 0.0f) {
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    } else {
        t->rot[0] = (s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    }
}
#endif
