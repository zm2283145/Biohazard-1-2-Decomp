/* FILE 2 ONLY | game > enemies > common update > common_update_f2.c */
/* What every enemy shares in File 2, and the messages about enemies that the machines of an online game send each
   other. In most pairs the first function writes the message (its bytes start at D_0071A004) and the second applies
   it to the enemy set and, when the set's enemy is in the room, to the enemy. */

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

extern u8 D_003E8230[][0x1180];
extern ActorD D_00476DD0[];
extern u8 D_00737A90[];
extern u8 D_24B1D0;
void func_006050D0();               /* match: no parameters listed, as start_actor_follow passes one more */
extern u8 D_49010C[];

extern EnemySet D_0071A030[];
extern f32 D_24928C;
s32 func_00346C50(const f32 *a, const f32 *b);
s32 func_00615C30(f32 *a, f32 *b, f32 range);
s32 animation_event_crosses_frame_candidate_00543460(ActorD *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);

s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 a);
extern void (*D_0071EA20[])(ActorD *);
s32 is_locally_controlled_actor(ActorD *a);
void Char_SaveStart(DrawObjFull *t);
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
extern u8 D_00386310[];             /* per enemy set: a counter */
extern u8 D_0071A004[];             /* (the message being written) */
ActorF2 *func_006EFE00(EnemySet *set);   /* the set's actor, if it is in the room */

/* The short message record at D_0071A000: its four action bytes at 4 and two halfwords at 8. */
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
extern ShortMsgD D_0071A000;
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_00760610[];
extern u8 D_00760618[];
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *append_low_order_integer_bits(s32 value, u8 *p, s8 bit, s32 width, s8 *outBit);
extern u8 D_00760607[];
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, u8 *flag);

void func_006EC7E0(Thing *t, EnemySet *set);
void func_006ECA70(Thing *t, EnemySet *set);
void func_006ECD30(Thing *t, EnemySet *set);
void func_006ED330(Thing *t, EnemySet *set);
void func_006EF170(ActorF2 *a, EnemySet *set);

/* The actor's rows of ten halfwords from 0xC00, one row per packed group. */
typedef struct {
    u8 pad000[0xC00];
    s16 row[6][10]; /* 0xC00 */
} ActorRows;
u8 *read_low_order_integer_bits(s32 *value, u8 *p, s8 bit, s32 width, s8 *outBit);
extern void (*jtbl_0074E790[])(Thing *t);

/* Once its set's flag 0x20 is raised, clears it and makes the player or NPC that number 0xC43 stands for the enemy's
   target, for as long as D_00737A90 gives its type (none: 0). Returns whether it did. */
s32 start_actor_follow(ActorD *a) {
    u8 *flags = &D_0071A075[a->unkBB0 * 0x60];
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
    func_006050D0(a, flags);
    a->unkC4E = speed * (s16)(0x3C / D_24B1D0);
    a->unkC50 = 0x12C / D_24B1D0;
    a->unkCB0 |= 0x20;
    owner = &D_00476DD0[a->unkC43];
    if (owner->type == 0) {
        a->target = &D_00476DD0[owner->unk6];
        a->unkC42 = 0;
    } else {
        a->target = D_003E8230[owner->unk6];
        a->unkC42 = 1;
    }
    a->unkC00[a->unkC42][a->unkC43] = 0x1FFF;
    return 1;
}

/* Tells whether the actor in action 2 has the flag its kind checks: byte 0xD00 for kind 0x1A, bit 0x2000 of 0xCB0
   otherwise. */
s32 func_00614DD0(ActorD *a) {
    if (a->act[0] != 2) {
        return 0;
    }
    switch (a->kind) {
    case 0x1A:
        return a->unkD00;
    }
    return (a->unkCB0 & 0x2000) != 0;
}

/* Starts the next step of dst with the position and angles of src, and writes the position to its enemy set. */
void copy_actor_pose_to_snapshot(ActorD *src, ActorD *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->pos = *(Vec3 *)src->pos;
    *(Rot4 *)dst->rot = *(Rot4 *)src->rot;
    set = &D_0071A030[dst->unkBB0];
    /* @bug: the x coordinate is stored three times; y and z never reach the set. */
    set->pos[0] = (s32)dst->pos[0];
    set->pos[1] = (s32)dst->pos[0];
    set->pos[2] = (s32)dst->pos[0];
}

/* The first of the four players listed at 0xBCE that is in play, without status 0x40 or 0x100, or 0. */
u8 func_00615170(ActorD *a) {
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = a->unkBCE[i];

        if (D_00476DD0[id].active != 0 && !(D_00476DD0[id].unkBB8.word & 0x140)) {
            return id;
        }
    }
    return 0;
}

/* Sets the actor's four bytes at 0xCE4 to 0xFF. */
void func_00615C90(ActorF2 *a) {
    a->unkCE6 = 0xFF;
    a->unkCE5 = 0xFF;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
}

/* Adds one, up to 100, to the per-slot counter at D_49010C when `a` is set, the actor's byte at 0x2B is not 1 and the
   attacker kind is 0 (the second pair of arguments when its kind is 0xFF). */
void func_00615CB0(ActorD *rec, s32 a, s32 b, s32 c, s32 d, s32 e) {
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
                if (++*count >= 0x64) {
                    *count = 0x64;
                }
            }
        }
    }
}

/* Clears the byte unkC2B the enemy and its set keep and tells the other players: event 0x32, or with flag its nearest
   route point and event 0x1E. */
void func_00615D30(Thing *t, s32 flag) {
    t->unkC2B = 0;
    D_0071A030[t->set].unk2A = 0;
    if (flag == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos(t->unkC44, flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}

/* Unless the actor is within `range` of the target on the ground plane, moves it by the offset turned to face the
   target. */
void move_actor_by_rotated_offset(ActorD *a, f32 range, f32 *target, f32 *offset) {
    f32 v[3];
    u16 yaw;

    if (func_00615C30(target, a->pos, range) == 0) {
        yaw = (s16)func_00346C50(a->pos, target);
        *(Vec3 *)v = *(Vec3 *)offset;
        flvecRotY(v, D_24928C * (s32)yaw / 65536.0f);
        a->pos[0] += v[0];
        a->pos[2] += v[2];
    }
}

/* Runs func_00595390 with 2 to the power `bit` once the actor's animation event crosses `frame`. */
void func_00617370(s32 frame, ActorD *a, s32 bit, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed)) {
        func_00595390(0, 0, 6, 0, (f32)(1 << bit));
    }
}

/* Action handler of a player or NPC: sets its status flags and runs the step (D_0071EA20). Its first frame also
   clears the turn it was making and, when it is played here, the bytes at 0xFBA and 0xFB8. */
void func_006173E0(ActorD *a) {
    a->unkBB8.word |= 0x04000000;
    a->unkBE8 = 0;
    a->unkBB8.word |= 0x400;
    a->unkBB8.word |= 0x8000;
    a->unk546 |= 0x4000;
    if (a->act[2] == 0) {
        a->unkBBC.word |= 0x400000;
        a->unk115 |= 1;
        a->unk544 &= ~1;
        a->unkBA8 = 0;
        if (is_locally_controlled_actor(a) == 1) {
            a->unkFBA = 0;
            a->unkFB8 = 0;
        }
    }
    D_0071EA20[a->act[1]](a);
}

/* Puts a character back to standing (action 1, substate 0, motion 0x2050) and tells the others. */
void func_006174B0(DrawObjFull *t) {
    t->unk54F = 0;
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

/* Writes byte 0x14B of the actor into its message when byte 0x14A is 0; with 0x14A unset (0xFF), 0x149 and 0x148. */
void func_006E9A60(ActorF2 *a) {
    u8 value;
    u8 player;

    player = a->unk14A;
    if (player != 0xFF) {
        value = a->unk14B;
    } else {
        player = a->unk148;
        value = a->unk149;
    }
    if (player == 0) {
        D_0071A004[0] = value;
    }
}

/* Gives an enemy set the health of a message and, if its actor is here, the actor too; that resets the set's counter.
   Returns the actor or NULL. */
ActorF2 *func_006EA2E0(EnemySet *set, s16 *msg) {
    ActorF2 *a;

    set->hp = *msg;
    a = func_006EFE00(set);
    if (a == NULL) {
        return NULL;
    }
    D_00386310[a->unkBB0] = 0xFF;
    a->unk540 = *msg;
    return a;
}

/* Writes the actor's set counter and its byte 0xBB6 into its message; the set keeps the byte as well. */
void func_006EA340(ActorD *a, EnemySet *set) {
    set->unk21 = a->unkBB6;
    D_0071A004[0] = D_00386310[a->unkBB0];
    D_0071A005[0] = a->unkBB6;
}

/* Applies that message: the set's counter becomes one more than the sender's (at most 0xFE) and it takes the byte. */
s32 func_006EA380(EnemySet *set, u8 *msg) {
    D_00386310[set->index] = msg[0];
    D_00386310[set->index]++;
    if (D_00386310[set->index] == 0xFF) {
        D_00386310[set->index] = 0xFE;
    }
    set->unk21 = msg[1];
    return 0;
}

/* Writes the enemy's whole state: its position, heading, health and byte 0xBBB to its set, and those with its action
   and timers to the message. The position goes into D_00760610 packed, with byte 0xBBB after it. */
void func_006EA3E0(ActorF2 *a, EnemySet *set) {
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
    set->unk20 = alt->unkBBB;
    set->hp = a->unk540;
    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = self->act[i];
    }
    for (j = 0; j < 2; j++) {
        D_0071A000.half[j] = ((ActorPairD *)self)->pair[j];
    }
    *(s16 *)D_0071A00C = self->rot[1];
    D_0071A00E[0] = self->unk540;
    D_00760618[0] = set->unk45;
    end = 0;
    next = encode_float_xyz(self->pos, D_00760610, 0, &end);
    append_low_order_integer_bits(alt->unkBBB, next, end, 4, &end);
}

/* Moves a set's actor to the x position of a message, in action 2, step 3, with bit 0 of its byte 0x115 set. */
void func_006EAFE0(EnemySet *set, s16 *msg) {
    ActorF2 *a = func_006EFE00(set);

    if (a != NULL) {
        a->pos[0] = *msg;
        a->act[0] = 2;
        a->act[1] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->unkC55 = 1;
        a->unk115 |= 1;
    }
}

/* Writes the enemy's position and heading to its set, and its step, timer and byte 0xCFF to the message. */
void func_006EB390(ActorF2 *a, EnemySet *set) {
    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    *(u8 *)D_0071A006 = a->act[1];
    *(s16 *)D_0071A004 = a->unkE;
    D_00760607[0] = a->unkCFF;
}

/* Puts a set's actor in the step of action 1 a message names, with its timer and byte 0xCFF. Returns it or NULL. */
ActorF2 *func_006EB400(EnemySet *set, StepMsg *msg) {
    ActorF2 *a = func_006EFE00(set);

    if (a == NULL) {
        return NULL;
    }
    a->act[0] = 1;
    a->act[1] = msg->step;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkE = msg->unk0;
    a->unkCFF = msg->unk3;
    return a;
}

/* Puts a set's actor in action 3 with the position, heading, health and bytes of a message. Returns it or NULL. */
ActorF2 *func_006EB560(EnemySet *set, PlaceMsg *msg) {
    ActorF2 *a = func_006EFE00(set);

    if (a == NULL) {
        return NULL;
    }
    a->unk115 |= 1;
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->yaw;
    a->unkCFC = msg->unkC;
    a->unk540 = msg->hp;
    a->unk148 = msg->unkE[0];
    a->unk149 = msg->unkE[1];
    a->unk14A = msg->unkE[2];
    a->unk14B = msg->unkE[3];
    a->unk141 = msg->unkE[4];
    a->act[0] = 3;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    return a;
}

/* Gives a set the packed position of a message and its byte unk2A. */
s32 func_006EB6B0(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->unk2A = src[7];
    return 0;
}

/* Writes the enemy's position, heading and byte unkBA3 to its set, then the message. */
void func_006EC020(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    set->unk20 = t->unkBA3;
    func_006EC7E0(t, set);
}

/* Writes the enemy's position, heading and byte unkBA3 to its set, then the message. */
void func_006EC250(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    set->unk20 = t->unkBA3;
    func_006ECA70(t, set);
}

/* Writes the enemy's position and heading to its set, then the message. */
void func_006EC4A0(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    func_006ECD30(t, set);
}

/* Writes the enemy's position and heading to its set, then the message. */
void func_006ED170(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    func_006ED330(t, set);
}

/* Writes the actor's number and its byte 0xC48 into its message; the set keeps the byte at 0x2A. */
void func_006ED570(ActorD *a, EnemySet *set) {
    D_0071A004[0] = a->unk6;
    D_0071A005[0] = a->unkC48;
    set->unk2A = D_0071A005[0];
}

/* Writes the actor's number and byte 0x39 of its own set into its message; the given set keeps the byte. */
void func_006ED6E0(ActorD *a, EnemySet *set) {
    D_0071A004[0] = a->unk6;
    D_0071A005[0] = D_0071A030[a->unkBB0].unk39;
    set->unk39 = D_0071A005[0];
}

/* Applies that message: the set takes its byte unk39. */
s32 func_006ED730(EnemySet *set, u8 *msg) {
    set->unk39 = msg[1];
    return 0;
}

/* Gives a set the packed position of a message and clears its byte unk39. */
s32 func_006ED7B0(EnemySet *set, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    set->pos[0] = pos[0];
    set->pos[1] = pos[1];
    set->pos[2] = pos[2];
    set->unk39 = 0;
    return 0;
}

/* Puts a set's actor in action 2 as dead (health -1, for the set too). Returns it or NULL. */
ActorF2 *func_006ED810(EnemySet *set) {
    ActorF2 *a;

    set->hp = -1;
    a = func_006EFE00(set);
    if (a == NULL) {
        return NULL;
    }
    a->act[0] = 2;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unk1D8 = D_0023A7F4[0];
    a->unk540 = -1;
    return a;
}

/* Writes the actor's bytes 0xCB7 and 0xCB6 into its message. */
void func_006ED940(ActorF2 *a) {
    D_0071A004[0] = a->unkCB7;
    D_0071A005[0] = a->unkCB6;
}

/* Applies that message to a set's actor. Returns it or NULL. */
ActorF2 *func_006ED960(EnemySet *set, u8 *msg) {
    ActorF2 *a = func_006EFE00(set);

    if (a == NULL) {
        return NULL;
    }
    a->unkCB7 = msg[0];
    a->unkCB6 = msg[1];
    return a;
}

/* Writes byte 0x40 of the actor's set into its message. */
void func_006ED9B0(ActorF2 *a) {
    D_0071A004[0] = D_0071A030[a->unkBB0].unk3B[5];
}

/* Applies that message to a set. */
s32 func_006ED9E0(EnemySet *set, u8 *msg) {
    set->unk3B[5] = *msg;
    return 0;
}

/* Gives a set and its actor the health of a message, and the actor its bytes and byte 0xD6D. Returns the actor or
   NULL. */
ActorF2 *func_006EE520(EnemySet *set, StateMsg *msg) {
    ActorF2 *a;

    set->hp = msg->setHp;
    a = func_006EFE00(set);
    if (a == NULL) {
        return NULL;
    }
    a->unkD6D = 1;
    a->unk540 = msg->hp;
    a->unk148 = msg->unk2[0];
    a->unk149 = msg->unk2[1];
    a->unk14A = msg->unk2[2];
    a->unk14B = msg->unk2[3];
    a->unk141 = msg->unk2[4];
    a->unk13E = msg->unk2[6];
    a->unkB37 = msg->unk2[5];
    return a;
}

/* Writes the enemy's position, heading and health to its set, which is marked dead (bit 0 of unk45), and its byte
   0xD00 to the message. */
void func_006EEA70(ActorF2 *a, EnemySet *set) {
    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->hp = a->unk540;
    set->unk45 |= 1;
    D_0071A004[0] = a->unkD00;
}

/* Puts a set's actor in action 4 as dead (health -1, for the set too), with byte 0xD00 from the message, and sets the
   set's byte 0x45. Returns it or NULL. */
ActorF2 *func_006EEAE0(EnemySet *set, u8 *msg) {
    ActorF2 *a;

    set->hp = -1;
    set->unk45 = 1;
    a = func_006EFE00(set);
    if (a == NULL) {
        return NULL;
    }
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->unkD00 = *msg;
    a->act[0] = 4;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unk540 = -1;
    return a;
}

/* Gives a set and its actor the health of a message, and the actor its bytes and byte 0xD44. Returns the actor or
   NULL. */
ActorF2 *func_006EF0F0(EnemySet *set, StateMsg *msg) {
    ActorF2 *a;

    set->hp = msg->hp;
    a = func_006EFE00(set);
    if (a == NULL) {
        return NULL;
    }
    a->padD44[0] = 1;
    a->unk540 = msg->hp;
    a->unk148 = msg->unk2[0];
    a->unk149 = msg->unk2[1];
    a->unk14A = msg->unk2[2];
    a->unk14B = msg->unk2[3];
    a->unk141 = msg->unk2[4];
    a->unk13E = msg->unk2[6];
    a->unkB37 = msg->unk2[5];
    return a;
}

/* Puts a set's actor in action 4 as dead (health -1, for the set too) at the set's position, with its step and bytes
   from the message, and sets the set's byte 0x45. Returns it or NULL. */
ActorF2 *func_006EF240(EnemySet *set, u8 *msg) {
    ActorF2 *a;

    set->hp = -1;
    set->unk45 = 1;
    a = func_006EFE00(set);
    if (a == NULL) {
        return NULL;
    }
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->act[0] = 4;
    a->act[1] = msg[0];
    a->act[2] = 0;
    a->act[3] = 0;
    a->pos[0] = set->pos[0];
    a->pos[1] = set->pos[1];
    a->pos[2] = set->pos[2];
    a->unkB37 = msg[7];
    a->unk140 = msg[1];
    a->unk148 = msg[2];
    a->unk149 = msg[3];
    a->unk14A = msg[4];
    a->unk14B = msg[5];
    a->unk141 = msg[6];
    a->unk13E = msg[8];
    a->unk540 = -1;
    return a;
}

/* Gives a set the packed position of a message and its byte unk2A. */
s32 func_006EF770(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->unk2A = src[7];
    return 0;
}

/* Writes the message func_006EF170 writes: a dead actor's place, step and bytes. */
void func_006EFC10(ActorF2 *a, EnemySet *set) {
    func_006EF170(a, set);
}

/* Gives a set the packed position of a message and its byte unk2A. */
s32 func_006EFD90(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->unk2A = src[7];
    return 0;
}

/* Packs count 13-bit values of one of the actor's rows into the byte stream from the given bit and returns the end of
   the stream. */
u8 *func_006F0310(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
    ActorRows *rows = (ActorRows *)a;
    s8 cur = bit;
    u16 i;

    for (i = 0; i < count; i++) {
        p = append_low_order_integer_bits(rows->row[group][i], p, cur, 13, &cur);
    }
    *end = cur;
    return p;
}

/* Reads count 13-bit values from the byte stream into one of the actor's rows and returns the end of the stream. */
u8 *func_006F03B0(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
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

/* Returns 0. */
s32 func_006F0460(void) {
    return 0;
}

/* Empty function. */
void func_006F0470(void) {
}

/* Runs the handler jtbl_0074E790 holds for t's type. */
void dispatch_actor_snapshot_pose_policy(Thing *t) {
    jtbl_0074E790[t->kind](t);
}
