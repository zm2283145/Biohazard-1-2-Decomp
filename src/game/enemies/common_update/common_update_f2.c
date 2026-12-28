/* FILE 2 ONLY | game > enemies > common update > common_update_f2.c */
/* What every enemy shares in File 2, and the messages about enemies that the machines of an online game send each
 * other.
 *
 * A message has a number (the Msg number at the end of a function's name). A function whose name starts with Write puts
 * what the other machines need into the shared message (and into the enemy set); one that starts with Apply reads it on
 * the other machine and puts the enemy in the condition it names. Where an enemy is in a room another machine runs,
 * only its enemy set is updated. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "vu0.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "enemy.h"
#include "item.h"
#include "sce.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "game.h"
#include "object.h"
#include "talkcond.h"
#include "thing.h"
#include "job.h"
#include "enemy_update.h"
#include "enemy_update_f2.h"

extern u8 gNpcPool[][0x1180];
extern ActorD gPlayers[];
extern u8 gFrameStep;
void Enemy_ForgetTargets();               /* match: no parameters listed, as Enemy_FollowPendingTargetF2 passes one
                                             more */
extern u8 D_49010C[];

extern EnemySet gEnemySets[];
extern f32 D_00239D30;
s32 func_00346C50(const f32 *a, const f32 *b);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 range);
s32 animation_event_crosses_frame_candidate_00543460(ActorD *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);

s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 a);
extern void (*D_0071EA20[])(ActorD *);
s32 is_locally_controlled_actor(ActorD *a);
void Char_StartMotion(DrawObjFull *t, s32 id, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *t, s32 a);

/* A message that places an actor in action 3: its position, heading, health and bytes. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 pad6[2];
    s16 yaw;            /* 0x08 */
    s16 hp;             /* 0x0A */
    s16 unkC;           /* 0x0C */
    u8 unkE[5];         /* 0x0E */
} PlaceMsg;

/* A message with an actor's health and bytes. */
typedef struct {
    s16 hp;             /* 0x00 */
    u8 unk2[7];         /* 0x02 */
    u8 pad9[0xC - 0x9];
    s16 setHp;          /* 0x0C */
} StateMsg;

/* A message that starts a step of action 1. */
typedef struct {
    s16 unk0;           /* 0x00 */
    u8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
} StepMsg;
extern s32 D_0023A7F4[];
extern u8 gEnemySetTimer[];             /* per enemy set: a counter */
extern u8 D_0071A004[];             /* (the message being written) */
ActorF2 *Enemy_FindActiveOfSet(EnemySet *set);   /* the set's actor, if it is in the room */

/* The short message record at gNetMsg: its four action bytes at 4 and two halfwords at 8. */
typedef struct {
    u8 pad00[4];
    u8 act[4]; /* 0x04 */
    s16 half[2]; /* 0x08 */
} ShortMsgD;

/* The halfwords of an actor from 0xC read as an array. */
typedef struct {
    u8 pad00[0xC];
    s16 pair[4]; /* 0x0C */
} ActorPairD;
extern ShortMsgD gNetMsg;
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_00760610[];
extern u8 D_00760618[];
u8 *append_low_order_integer_bits(s32 value, u8 *p, s8 bit, s32 width, s8 *outBit);
extern u8 D_00760607[];
u8 *decode_int_xyz(s32 *out, u8 *src, s32 mode, u8 *flag);

void Enemy_WriteActionTargetMsg47();
void Enemy_WriteDeadStartBytes(ActorF2 *a, EnemySet *set);

/* The actor's rows of ten halfwords from 0xC00, one row per packed group. */
typedef struct {
    u8 pad000[0xC00];
    s16 row[6][10]; /* 0xC00 */
} ActorRows;
u8 *read_low_order_integer_bits(s32 *value, u8 *p, s8 bit, s32 width, s8 *outBit);

extern unsigned char func_00617530[];
extern unsigned char func_00618BA0[];
extern unsigned char func_00619C50[];
extern unsigned char func_0061A2F0[];
extern unsigned char func_0061B760[];
extern unsigned char func_0061BC80[];
extern unsigned char func_0061C440[];
extern unsigned char func_0061E030[];
extern unsigned char func_0061F8B0[];
void Char_HeldAndDragged();
void Char_HeldAndTakenAway();
void Char_HeldAtBoneF2();
void Char_HeldByDog();
void Char_HeldByLeechman();
void Char_HeldByZombie();
void Char_HeldInJaws();
void Char_HeldInLeapingJaws();
void Char_ReturnToStanding(Character *t);

/* Action 5, paired motions. */
void (*D_0071EA20[23])(ActorD *) = {
    (void (*)(ActorD *))func_00617530, (void (*)(ActorD *))Char_HeldByZombie, (void (*)(ActorD *))func_00618BA0,
    (void (*)(ActorD *))Char_ReturnToStanding, (void (*)(ActorD *))Char_HeldAtBoneF2,
    (void (*)(ActorD *))func_0061E030, (void (*)(ActorD *))func_0061A2F0, (void (*)(ActorD *))func_00619C50,
    (void (*)(ActorD *))Char_HeldByDog, (void (*)(ActorD *))Char_ReturnToStanding,
    (void (*)(ActorD *))Char_ReturnToStanding, (void (*)(ActorD *))Char_HeldByLeechman,
    (void (*)(ActorD *))Char_ReturnToStanding, (void (*)(ActorD *))Char_HeldAndDragged,
    (void (*)(ActorD *))func_0061B760, (void (*)(ActorD *))func_0061BC80, (void (*)(ActorD *))Char_ReturnToStanding,
    (void (*)(ActorD *))func_0061F8B0, (void (*)(ActorD *))func_0061C440, (void (*)(ActorD *))Char_HeldInJaws,
    (void (*)(ActorD *))Char_HeldInLeapingJaws, (void (*)(ActorD *))Char_ReturnToStanding,
    (void (*)(ActorD *))Char_HeldAndTakenAway,
};

u8 D_00737A90[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* File 2's copy of Enemy_FollowPendingTarget.
   File 2 only. */
s32 Enemy_FollowPendingTargetF2(ActorD *a) {
    u8 *flags = &gEnemySetsDead[a->unkBB0 * 0x60];
    s16 speed;
    ActorD *owner;

    if (!(*flags & 0x20)) {
        return 0;
    }
    *flags &= ~0x20;
    speed = D_00737A90[a->kind];
    if (speed == 0) {
        return 0;
    }
    Enemy_ForgetTargets(a, flags);
    a->unkC4E = speed * (s16)(60 / gFrameStep);
    a->unkC50 = 300 / gFrameStep;
    a->unkCB0 |= 0x20;
    owner = &gPlayers[a->unkC43];
    if (owner->type == 0) {
        a->target = &gPlayers[owner->index];
        a->unkC42 = 0;
    } else {
        a->target = gNpcPool[owner->index];
        a->unkC42 = 1;
    }
    a->unkC00[a->unkC42][a->unkC43] = 0x1FFF;
    return 1;
}

/* Tells whether an enemy in action 2 has the flag its type tests. Nothing calls it, so the name is a guess.
   File 2 only. */
s32 Enemy_HasActionTwoFlag(ActorD *a) {
    if (a->act[0] != 2) {
        return 0;
    }
    switch (a->kind) {
    case 0x1A:
        return a->unkD00;
    }
    return (a->unkCB0 & 0x2000) != 0;
}

/* Starts the next step of one enemy with the position and angles of another, and writes the position to its enemy set.
   File 2 only. */
void Enemy_CopyPoseAndAdvanceStep(ActorD *src, ActorD *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->pos = *(Vec3 *)src->pos;
    *(Rot4 *)dst->rot = *(Rot4 *)src->rot;
    set = &gEnemySets[dst->unkBB0];
    /* @bug: the x coordinate is stored three times; y and z never reach the set. */
    set->pos[0] = (s32)dst->pos[0];
    set->pos[1] = (s32)dst->pos[0];
    set->pos[2] = (s32)dst->pos[0];
}

/* Sets the enemy's colour to full white at full opacity.
   File 2 only. */
void Enemy_SetFullColour(ActorF2 *a) {
    a->unkCE6 = 0xFF;
    a->unkCE5 = 0xFF;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
}

/* Counts a kill for a player when it is asked to and the enemy is not marked as exempt: adds one, up to 100, to the
   player's count, taking the killer from the second pair of arguments when the first says none.
   File 2 only. */
void Enemy_CountKillForPlayer(ActorD *rec, s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 kind;
    s32 slot;
    u8 *count;

    if (a != 0) {
        kind = d & 0xFF;
        if (rec->unk2B != 1) {
            slot = e & 0xFF;
            switch (kind) { /* match: a one-case switch branches to the case instead of around it */
            case 0xFF:
                kind = b & 0xFF;
                slot = c & 0xFF;
                break;
            }
            if (!(kind & 0xFF)) {
                count = &D_49010C[slot & 0xFF];
                if (++*count >= 100) {
                    *count = 100;
                }
            }
        }
    }
}

/* Clears the enemy's hidden step and its set's, and tells the other players: event 0x32, or with the flag set the
   nearest route point as its goal and event 0x1E.
   File 2 only. */
void func_00615D30(Thing *t, s32 flag) {
    t->unkC2B = 0;
    gEnemySets[t->set].hiddenStep = 0;
    if (flag == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos(t->unkC44, flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}

/* Moves an actor by an offset turned to face a point, unless it is already within the given range of that point.
   File 2 only. */
void move_actor_by_rotated_offset(ActorD *a, f32 range, f32 *target, f32 *offset) {
    f32 v[3];
    u16 yaw;

    if (Enemy_IsPointWithinRange(target, a->pos, range) == 0) {
        yaw = (s16)func_00346C50(a->pos, target);
        *(Vec3 *)v = *(Vec3 *)offset;
        flvecRotY(v, D_00239D30 * (s32)yaw / 65536.0f);
        a->pos[0] += v[0];
        a->pos[2] += v[2];
    }
}

/* Calls the function that takes a flag mask with 2 to the power of the given bit once the actor's motion has crossed
   the given frame.
   File 2 only. */
void Actor_TriggerOnMotionFrame(s32 frame, ActorD *a, s32 bit, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed)) {
        func_00595390(0, 0, 6, 0, (f32)(1 << bit));
    }
}

/* File 2's copy of Actor_RunActionFive.
   File 2 only. */
void Actor_RunActionFiveF2(ActorD *a) {
    a->unkBB8.word |= 0x04000000;
    a->unkBE8 = 0;
    a->unkBB8.word |= 0x400;
    a->unkBB8.word |= 0x8000;
    a->moveFlags |= 0x4000;
    if (a->act[2] == 0) {
        a->unkBBC.word |= 0x400000;
        a->contactFlags |= 1;
        a->unk544 &= ~1;
        a->unkBA8 = 0;
        if (is_locally_controlled_actor(a) == 1) {
            a->unkFBA = 0;
            a->unkFB8 = 0;
        }
    }
    D_0071EA20[a->act[1]](a);
}

/* Puts a character back to standing (action 1, motion 0x2050) and tells the other players.
   File 2 only. */
void Char_ReturnToStanding(DrawObjFull *t) {
    t->motionKind = 0;
    t->unk548 &= ~1;
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    Char_SaveStart(t);
    Char_StartMotion(t, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(t);
    serialize_actor_state_message_candidate(t, 1);
}

/* Message 4, write: puts the player who killed the enemy into the message, taken from the owner of the hit when there
   is one, else from the hitter.
   File 2 only. */
void Enemy_WriteKillCreditMsg4(ActorF2 *a) {
    u8 value;
    u8 player;

    player = a->hitterOwnerType;
    if (player != 0xFF) {
        value = a->hitterOwnerIndex;
    } else {
        player = a->hitterType;
        value = a->hitterIndex;
    }
    if (player == 0) {
        D_0071A004[0] = value;
    }
}

/* Message 8, apply: gives an enemy set the health the message carries and, if its enemy is here, the enemy too; that
   also clears the set's timer.
   File 2 only. */
ActorF2 *Enemy_ApplyHealthMsg8(EnemySet *set, s16 *msg) {
    ActorF2 *a;

    set->hp = *msg;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    gEnemySetTimer[a->unkBB0] = 0xFF;
    a->hp = *msg;
    return a;
}

/* Message 9, write: puts the set's timer and one set byte into the message.
   File 2 only. */
void Enemy_WriteSetTimerMsg9(ActorD *a, EnemySet *set) {
    set->unk21 = a->unkBB6;
    D_0071A004[0] = gEnemySetTimer[a->unkBB0];
    D_0071A005[0] = a->unkBB6;
}

/* Message 9, apply: sets the set's timer to the sender's plus one (at most 254) and takes the set byte.
   File 2 only. */
s32 Enemy_ApplySetTimerMsg9(EnemySet *set, u8 *msg) {
    gEnemySetTimer[set->index] = msg[0];
    gEnemySetTimer[set->index]++;
    if (gEnemySetTimer[set->index] == 0xFF) {
        gEnemySetTimer[set->index] = 0xFE;
    }
    set->unk21 = msg[1];
    return 0;
}

/* Writes the enemy's whole state: its position, heading and health go to its set, and with its action and timers to
   the message.
   File 2 only. */
void Enemy_WriteAllFieldsMsg(ActorF2 *a, EnemySet *set) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorAltF2 *alt = (ActorAltF2 *)a;
    /* match: the later reads go through this second pointer, which keeps the actor in its saved register from the
       start. */
    ActorF2 *self = (ActorF2 *)alt;

    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->posture = alt->unkBBB;
    set->hp = a->hp;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = self->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = ((ActorPairD *)self)->pair[j];
    }
    *(s16 *)D_0071A00C = self->rot[1];
    D_0071A00E[0] = self->hp;
    D_00760618[0] = set->dead;
    end = 0;
    next = encode_float_xyz(self->pos, D_00760610, 0, &end);
    append_low_order_integer_bits(alt->unkBBB, next, end, 4, &end);
}

/* Message 20, apply: moves a set's enemy to the x position in the message and puts it in action 2, step 3.
   File 2 only. */
void Enemy_ApplyPlaceXMsg20(EnemySet *set, s16 *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a != NULL) {
        a->pos[0] = *msg;
        a->act[0] = 2;
        a->act[1] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->unkC55 = 1;
        a->contactFlags |= 1;
    }
}

/* Message 28, write: puts the enemy's position and heading in its set, and its step, timer and one byte in the
   message.
   File 2 only. */
void Enemy_WriteMoveStepMsg28(ActorF2 *a, EnemySet *set) {
    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    *(u8 *)D_0071A006 = a->act[1];
    *(s16 *)D_0071A004 = a->timer1;
    D_00760607[0] = a->unkCFF;
}

/* Message 28, apply: puts a set's enemy in the step of action 1 that the message names, with its timer and byte.
   Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyMoveStepMsg28(EnemySet *set, StepMsg *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a == NULL) {
        return NULL;
    }
    a->act[0] = 1;
    a->act[1] = msg->step;
    a->act[2] = 0;
    a->act[3] = 0;
    a->timer1 = msg->unk0;
    a->unkCFF = msg->unk3;
    return a;
}

/* Message 29, apply: puts a set's enemy in action 3 with the position, heading, health and hit bytes of the message.
   Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyHurtStartMsg29(EnemySet *set, PlaceMsg *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a == NULL) {
        return NULL;
    }
    a->contactFlags |= 1;
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->yaw;
    a->unkCFC = msg->unkC;
    a->hp = msg->hp;
    a->hitterType = msg->unkE[0];
    a->hitterIndex = msg->unkE[1];
    a->hitterOwnerType = msg->unkE[2];
    a->hitterOwnerIndex = msg->unkE[3];
    a->hitKind = msg->unkE[4];
    a->act[0] = 3;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    return a;
}

/* Message 30, apply: gives a set the packed position of the message and its hidden step.
   File 2 only. */
s32 Enemy_ApplyGoalMsg30(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_int_xyz(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->hiddenStep = src[7];
    return 0;
}

/* Message 40, write: puts the enemy's position, heading and posture in its set, then writes the message.
   File 2 only. */
void Enemy_WritePlaceByteFullMsg40(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    set->posture = t->posture;
    func_006EC7E0(t, set);
}

/* Message 41, write: puts the enemy's position, heading and posture in its set, then writes the message.
   File 2 only. */
void Enemy_WritePlaceByteFullMsg41(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    set->posture = t->posture;
    func_006ECA70(t, set);
}

/* Message 42, write: puts the enemy's position and heading in its set, then writes the message.
   File 2 only. */
void Enemy_WritePlaceFullMsg42(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    func_006ECD30(t, set);
}

/* Message 46, write: puts the enemy's position and heading in its set, then writes message 47.
   File 2 only. */
void Enemy_WritePlaceFullMsg46(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    Enemy_WriteActionTargetMsg47(t, set);
}

/* Message 50, write: puts the enemy's number and one byte in the message; the set keeps the byte as its hidden step.
   File 2 only. */
void Enemy_WriteNumberByteMsg50(ActorD *a, EnemySet *set) {
    D_0071A004[0] = a->index;
    D_0071A005[0] = a->unkC48;
    set->hiddenStep = D_0071A005[0];
}

/* Message 52, write: puts the enemy's number and one byte of its set in the message; the given set keeps the byte.
   File 2 only. */
void Enemy_WriteSetByteMsg52(ActorD *a, EnemySet *set) {
    D_0071A004[0] = a->index;
    D_0071A005[0] = gEnemySets[a->unkBB0].unk39;
    set->unk39 = D_0071A005[0];
}

/* Message 52, apply: gives the set the byte of the message.
   File 2 only. */
s32 Enemy_ApplySetByteMsg52(EnemySet *set, u8 *msg) {
    set->unk39 = msg[1];
    return 0;
}

/* Message 53, apply: gives a set the packed position of the message and clears its byte.
   File 2 only. */
s32 Enemy_ApplyPlaceMsg53(EnemySet *set, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    set->pos[0] = pos[0];
    set->pos[1] = pos[1];
    set->pos[2] = pos[2];
    set->unk39 = 0;
    return 0;
}

/* Message 54, apply: puts a set's enemy in action 2 with no health left (health -1, the set's too). Other death
   messages use action 4. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyDeathMsg54(EnemySet *set) {
    ActorF2 *a;

    set->hp = -1;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->act[0] = 2;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->hitShape = D_0023A7F4[0];
    a->hp = -1;
    return a;
}

/* Message 56, write: puts the enemy's route node and one more route byte in the message.
   File 2 only. */
void Enemy_WriteRouteBytesMsg56(ActorF2 *a) {
    D_0071A004[0] = a->unkCB7;
    D_0071A005[0] = a->unkCB6;
}

/* Message 56, apply: gives a set's enemy the two route bytes of the message. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyRouteBytesMsg56(EnemySet *set, u8 *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a == NULL) {
        return NULL;
    }
    a->unkCB7 = msg[0];
    a->unkCB6 = msg[1];
    return a;
}

/* Message 57, write: puts one byte of the enemy's set in the message.
   File 2 only. */
void Enemy_WriteSetFlagsMsg57(ActorF2 *a) {
    D_0071A004[0] = gEnemySets[a->unkBB0].unk3B[5];
}

/* Message 57, apply: gives the set the byte of the message.
   File 2 only. */
s32 Enemy_ApplySetFlagsMsg57(EnemySet *set, u8 *msg) {
    set->unk3B[5] = *msg;
    return 0;
}

/* Message 63, apply: gives a set and its enemy the health of the message, and the enemy the bytes of the hit. Returns
   the enemy or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyHitBytesMsg63(EnemySet *set, StateMsg *msg) {
    ActorF2 *a;

    set->hp = msg->setHp;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->unkD6D = 1;
    a->hp = msg->hp;
    a->hitterType = msg->unk2[0];
    a->hitterIndex = msg->unk2[1];
    a->hitterOwnerType = msg->unk2[2];
    a->hitterOwnerIndex = msg->unk2[3];
    a->hitKind = msg->unk2[4];
    a->hitMotion = msg->unk2[6];
    a->unkB37 = msg->unk2[5];
    return a;
}

/* Message 66, write: puts the enemy's position, heading and health in its set, which is marked dead, and one byte in
   the message.
   File 2 only. */
void Enemy_WriteDeadMsg66(ActorF2 *a, EnemySet *set) {
    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->hp = a->hp;
    set->dead |= 1;
    D_0071A004[0] = a->unkD00;
}

/* Message 66, apply: puts a set's enemy in action 4 with no health left, with the byte of the message, and marks the
   set dead. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyDeadMsg66(EnemySet *set, u8 *msg) {
    ActorF2 *a;

    set->hp = -1;
    set->dead = 1;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->noHitTimer = 0xFF;
    a->contactFlags |= 1;
    a->unkD00 = *msg;
    a->act[0] = 4;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->hp = -1;
    return a;
}

/* Does what Enemy_ApplyHitBytesMsg63 does, for another enemy type, with one member different.
   File 2 only. */
ActorF2 *Enemy_ApplyHitBytesSameAsMsg63(EnemySet *set, StateMsg *msg) {
    ActorF2 *a;

    set->hp = msg->hp;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->padD44[0] = 1;
    a->hp = msg->hp;
    a->hitterType = msg->unk2[0];
    a->hitterIndex = msg->unk2[1];
    a->hitterOwnerType = msg->unk2[2];
    a->hitterOwnerIndex = msg->unk2[3];
    a->hitKind = msg->unk2[4];
    a->hitMotion = msg->unk2[6];
    a->unkB37 = msg->unk2[5];
    return a;
}

/* Puts a set's enemy in action 4 with no health left, at the set's position, with the step and hit bytes from the
   message, and marks the set dead. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyDeadStartToSet(EnemySet *set, u8 *msg) {
    ActorF2 *a;

    set->hp = -1;
    set->dead = 1;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->noHitTimer = 0xFF;
    a->contactFlags |= 1;
    a->act[0] = 4;
    a->act[1] = msg[0];
    a->act[2] = 0;
    a->act[3] = 0;
    a->pos[0] = set->pos[0];
    a->pos[1] = set->pos[1];
    a->pos[2] = set->pos[2];
    a->unkB37 = msg[7];
    a->hitStrength = msg[1];
    a->hitterType = msg[2];
    a->hitterIndex = msg[3];
    a->hitterOwnerType = msg[4];
    a->hitterOwnerIndex = msg[5];
    a->hitKind = msg[6];
    a->hitMotion = msg[8];
    a->hp = -1;
    return a;
}

/* Message 76, apply: gives a set the packed position of the message and its hidden step; byte for byte the same as
   Enemy_ApplyGoalMsg30.
   File 2 only. */
s32 Enemy_ApplyGoalMsg76(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_int_xyz(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->hiddenStep = src[7];
    return 0;
}

/* Message 89, write: writes what Enemy_WriteDeadStartBytes writes, the place, step and hit bytes of a dead enemy.
   File 2 only. */
void Enemy_WriteDeadStartMsg89(ActorF2 *a, EnemySet *set) {
    Enemy_WriteDeadStartBytes(a, set);
}

/* Message 90, apply: gives a set the packed position of the message and its hidden step; byte for byte the same as
   Enemy_ApplyGoalMsg30.
   File 2 only. */
s32 Enemy_ApplyGoalStepMsg90(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_int_xyz(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->hiddenStep = src[7];
    return 0;
}

/* Packs rows of the enemy's interest table, a given number of 13-bit values, into the bit stream and returns where the
   stream ends.
   File 2 only. */
u8 *Enemy_PackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
    ActorRows *rows = (ActorRows *)a;
    s8 cur = bit;
    u16 i;

    for (i = 0; i < count; i++) {
        p = append_low_order_integer_bits(rows->row[group][i], p, cur, 13, &cur);
    }
    *end = cur;
    return p;
}

/* Reads a given number of 13-bit values from the bit stream into one row of the enemy's interest table and returns
   where the stream ends.
   File 2 only. */
u8 *Enemy_UnpackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
    ActorRows *rows = (ActorRows *)a;
    s8 cur = bit;
    s32 value;
    u16 i;

    for (i = 0; i < count; i++) {
        p = read_low_order_integer_bits(&value, p, cur, 13, &cur);
        rows->row[group][i] = value;
    }
    *end = cur;
    return p;
}

/* Reject a saved pose for types that do not slide.
   File 2 only. */
s32 Enemy_ZeroHandlerC(Thing *t) {
    return 0;
}

/* Do nothing for types without a slide.
   File 2 only. */
void Enemy_EmptyHandlerD(Thing *t) {
}

extern u8 D_00760619[];
extern u8 D_0076061A[];

/* Writes the enemy's whole state as Enemy_WriteAllFieldsMsg does, with byte 0xD93 in the set's byte 0x39 in place of
   its posture, and the set's bytes 0x43, 0x45 (dead) and 0x39 in the message.
   File 2 only. */
void func_006EB720(ActorF2 *a, EnemySet *set) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorAltF2 *alt = (ActorAltF2 *)a;
    /* match: the later reads go through this second pointer, as in Enemy_WriteAllFieldsMsg. */
    ActorF2 *self = (ActorF2 *)alt;

    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->hp = a->hp;
    set->unk39 = a->unkD93;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = self->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = ((ActorPairD *)self)->pair[j];
    }
    *(s16 *)D_0071A00C = self->rot[1];
    D_0071A00E[0] = self->hp;
    D_00760618[0] = set->unk43a;
    D_00760619[0] = set->dead;
    D_0076061A[0] = set->unk39;
    end = 0;
    next = encode_float_xyz(self->pos, D_00760610, 0, &end);
    append_low_order_integer_bits(alt->unkBBB, next, end, 4, &end);
}

/* The same as func_006EB720 without the set's byte 0x39 in the message.
   File 2 only. */
void func_006EB9E0(ActorF2 *a, EnemySet *set) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorAltF2 *alt = (ActorAltF2 *)a;
    /* match: the later reads go through this second pointer, as in Enemy_WriteAllFieldsMsg. */
    ActorF2 *self = (ActorF2 *)alt;

    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->hp = a->hp;
    set->unk39 = a->unkD93;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = self->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = ((ActorPairD *)self)->pair[j];
    }
    *(s16 *)D_0071A00C = self->rot[1];
    D_0071A00E[0] = self->hp;
    D_00760618[0] = set->unk43a;
    D_00760619[0] = set->dead;
    end = 0;
    next = encode_float_xyz(self->pos, D_00760610, 0, &end);
    append_low_order_integer_bits(alt->unkBBB, next, end, 4, &end);
}
