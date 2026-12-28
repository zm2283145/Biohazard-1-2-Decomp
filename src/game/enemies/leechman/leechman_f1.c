/* FILE 1 ONLY | game > enemies > leechman > leechman_f1.c */
/* Leechman (type 27), File 1: Leechman_Update (one frame: it calls the action from D_006D6F20), Leechman_Init, and the
 * idle, walking, emerging and leaving-the-room steps. The steps of all actions are listed in leechman_steps_f1.c. */

#include "common.h"
#include "ver.h"
#include "enemy_knock.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "vu0.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Angles;

/* The leechman's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[VER(0xCD8, 0xCD8)];
    u8 slots[0x10];          /* 0xCD8 */
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD2C - 0xCFD];
    s16 wait;                /* 0xD2C: frames before it leaves its room */
    u8 padD2E[0xD32 - 0xD2E];
    s8 unkD32;               /* 0xD32: the player it remembers (-1: none) */
    u8 unkD33;               /* 0xD33 */
} Leechman;

typedef struct {
    f32 speed;
    u8 pad4[8];
} SpeedRow;

typedef struct {
    s16 frames[3];
} ReenterDelays;

extern f32 kTwoPi; /* 2 pi */
extern ReenterDelays D_0023A8A8; /* the waits, picked by what the point check returns */
extern void *D_0023B00C[];
extern void *D_0023B010[];
extern Vec4f *D_0023B014[];
extern s8 D_0023BE14; /* how many players are in the game */
extern u8 gFrameStep; /* frames per game frame */
extern DrawObjFull gPlayers[]; /* the players */
extern void (*D_006D6F20[])(Thing *t); /* its actions */
extern f32 D_006E6D10[];
extern SpeedRow gEnemySpeeds[];
extern s8 gRoomLeechmanPointCounts[]; /* per room: how many points it has for a leechman to come out at */
extern u8 D_006FC02B[];
extern s32 D_006FC0AC[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(void *o);
s8 Room_StartPairCurveOnce(s8 room, s8 point);
void Char_RotatedDisplacement(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void Leechman_ChooseIdleStep(void *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 Leechman_GetSpawnPoint(f32 *out, u8 room, s8 index);
void *create_callback_task(void *owner, void *fn);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(void *t);
u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(u8 group, s32 content);
void func_00340310(s16 x, s16 y, s16 z, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(f32 *from, f32 *to);
void Leechman_SpawnLeechEffects(Thing *t);
void Enemy_RunKnockbacks();
void Leechman_SetStepTimers(Thing *t);
s32 Leechman_TakeHit(Thing *t);
s32 get_first_room_owner(u16 room);
s32 is_session_offline(void);
s32 is_session_submode_1_or_2(void);
void *memset(void *p, s32 c, u32 n);
s32 Leechman_IsFacingDoor(DrawObjFull *o);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
s32 Leechman_FindTargetOrItem(void *o);
s8 Leechman_IsRoomClosed(u8 group, u16 room);
s32 resolve_resource_byte_id_table16_00551650(u8 id);
s8 Leechman_GetRememberedPlayer(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);
void Leechman_StartAction(Thing *t, s32 act, s32 step);
void Leechman_SetStartMotion(Thing *t);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);
void Leechman_PlayMotion(void *o, s32 motion, f32 start);
void Leechman_NoticeTarget(void *o);
void Thing_UpdateTargetRelation(Thing *t, void *target);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed); /* > 0: the motion has ended */
void Leechman_TrackFlaggedPlayers(Thing *t);
void Leechman_UpdatePulses(DrawObjFull *o);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);

Vec3 D_006D7030 = { 0.0f, 0.0f, 50.0f };

void Leechman_Attack();
void Leechman_Down();
void Leechman_Hidden();
void Leechman_Hurt();
void Leechman_Init(Enemy *t);
void Leechman_RunAction1();

/* Actions. */
void (*D_006D6F20[6])(Enemy *t) = {
    (void (*)(Enemy *t))Leechman_Init, (void (*)(Enemy *t))Leechman_RunAction1, (void (*)(Enemy *t))Leechman_Attack,
    (void (*)(Enemy *t))Leechman_Hurt, (void (*)(Enemy *t))Leechman_Down, (void (*)(Enemy *t))Leechman_Hidden,
};

KnockDef D_006D6FC8[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;

CategoryMot12F1 D_006FBC20[38] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 120, 120 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 121, 121 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 122, 122 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 123, 123 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 124, 124 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 125, 125 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 126, 126 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 130, 130 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 131, 131 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 211, 211 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 204, 204 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 205, 205 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 206, 206 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 207, 207 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 208, 208 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 209, 209 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 210, 210 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 127, 127 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 128, 128 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 129, 129 },
};

/* Action 1, step 3: walks along the room's route points until its wait ends, it finds a target or an item to go
   for, or it runs into what step 13 is for.
   File 1 only. */
void Leechman_WalkAlongRouteStep(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 3) {
            Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
        } else {
            Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        }
        break;
    case 1:
        Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, (f32 *)t->unkC44) - t->rot[1], 0xB6);
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames < 0) {
            Leechman_ChooseIdleStep(t);
        } else if (Leechman_FindTargetOrItem(t) != 0) {
            Leechman_NoticeTarget(t);
        } else if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 0xD);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Runs the leechman for one frame: remembers where it was, answers a hit, hides it when it is in another room than
   its set says, runs its action, moves it by its motion and tells the other players what changed.
   File 1 only. */
void Leechman_Update(Thing *t) {
    Leechman *leech = (Leechman *)t;
    s32 r;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Angles *)t->prevRot = *(Angles *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (*(s16 *)t->unkC > 0) {
        (*(s16 *)t->unkC)--;
    }
    if (t->hitPending != 0) {
        r = Leechman_TakeHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                Leechman_SetStepTimers(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    if (t->scenario != gEnemySets[t->set].room && t->act[0] != 5 && t->act[1] != 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[3] = 0;
        t->act[2] = 0;
    }
    D_006D6F20[t->act[0]](t);
    if (t->unkC82 == 0) {
        Char_RotatedDisplacement(t);
    }
    Leechman_TrackFlaggedPlayers(t);
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006D6FC8, leech->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    send_once_actor_event_from_four_scenario_tables_candidate(t, 3);
    /* match: the original tests the result and does nothing with it. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}

/* In scenario 0x1C, room 0x20, on the machine that runs the room: tells whether the leechman walks into the room's
   door.
   File 1 only. */
s32 Leechman_IsFacingDoor(DrawObjFull *o) {
    Vec3 p = D_006D7030;

    if (gOptions.scenario != 0x1C || o->room != 0x20) {
        return 0;
    }
    if (gGame.playerNo != get_first_room_owner(o->room)) {
        return 0;
    }
    flvecRotY(&p.x, kTwoPi * (s32)(u16)o->unk92 / 65536.0f);
    func_003404F0(&p.x, &p.x, o->pos);
    o->doorModel = 0;
    o->doorAction = 0;
    o->doorPending = 0;
    Zone_Trigger(20.0f, &p.x, o, 4);
    if (o->doorPending == 0) {
        return 0;
    }
    return (u8)o->doorModel == (resolve_resource_byte_id_table16_00551650(1) & 0xFF);
}

/* Tells whether the leechman should leave its room (action 1, step 11). Only the machine that runs the room
   decides; it returns 0 at once for some leechmen.
   File 1 only. */
s32 Leechman_ShouldLeaveRoom(Thing *t) {
    s32 i;
    s32 found = 0;
    DrawObjFull *p = gPlayers;
    s32 hit;
    s32 room;

    if (t->always == 0) {
        return 0;
    }
    if (gGame.playerNo != get_first_room_owner(t->scenario)) {
        return 0;
    }
    if (t->motion == 5) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == t->scenario) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return 1;
    }
    hit = 0;
    for (room = 1; room < 35; room++) {
        if (gRoomLeechmanPointCounts[room] != 0 && Leechman_IsRoomClosed(t->sceneFlag, room) == 0 &&
            find_unowned_flagged_resource_id_by_group_and_content_candidate(room, 0x3200) != 0) {
            hit = 1;
            if (room == t->scenario) {
                hit = 2;
                break;
            }
        }
    }
    if (hit == 1) {
        return 1;
    }
    if (Leechman_GetRememberedPlayer(t) != 0) {
        return 1;
    }
    return ((Leechman *)t)->wait < 0;
}

/* Action 5, step 3: comes out in a room: hidden above one of the room's points for a while, then appears with one
   motion and idles.
   File 1 only. */
void Leechman_EmergeAtSpawnPoint(Thing *t) {
    Leechman *leech = (Leechman *)t;
    ReenterDelays delays;
    s8 point;
    u8 room;

    t->moveFlags |= 0xD;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkC82 = 1;
        if (gRoomLeechmanPointCounts[t->scenario] > 0) {
            room = t->scenario;
            delays = D_0023A8A8;
            point = t->params[0];
            Leechman_GetSpawnPoint(t->pos, room, point);
            t->pos[1] += 221.0f;
            t->timer1 = delays.frames[Room_StartPairCurveOnce(
                (s8)t->scenario, point)];
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        leech->wait = 3600 / gFrameStep;
        if (leech->unkD33 == 0) {
            Leechman_SpawnLeechEffects(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->visible = 1;
            Leechman_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}

/* Action 0. Sets a new leechman up and starts the action its set asks for: hidden or in another room (action 5),
   down (action 4) or up and about (action 1).
   File 1 only. */
void Leechman_Init(Thing *t) {
    Leechman *leech = (Leechman *)t;
    Vec4f *src;
    u8 c;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023B00C[0];
    t->hitShape = D_0023B010[0];
    src = D_0023B014[0];
    t->unkC70 = *src;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->enemyFlags |= 0x201;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0xB;
    t->lookBone = 0x15;
    leech->unkCE8 = 0;
    leech->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    t->unkBD0 = 150.0f;
    t->sightRange = 150.0f;
    t->unkC90 = 0x10000;
    t->sightAngle = 0x10000;
    t->turnSpeed = 0x2D8;
    t->turnSpeed2 = 0x71C;
    t->unkC37 = 0;
    leech->wait = 3600 / gFrameStep;
    leech->unkD32 = -1;
    if (t->def < 8) {
        t->gravity = D_006E6D10[t->def];
    } else {
        t->gravity = 0;
    }
    c = t->set;
    if (gEnemySets[c].room != gOptions.room) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
    } else if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
    } else {
        if (gEnemySets[c].dead & 3) {
            t->act[0] = 4;
            t->act[1] = t->unkB9E;
            t->act[2] = 5;
            t->act[3] = 0;
            if (t->act[1] != 0 && t->act[1] != 2 && t->act[1] != 4 && t->act[1] != 6) {
                t->act[1] = 0;
            }
            Leechman_SetStepTimers(t);
            t->tellOthers = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            Leechman_SetStepTimers(t);
            t->tellOthers = 1;
        }
    }
    Leechman_SetStartMotion(t);
    if (leech->unkD33 == 0) {
        Leechman_SpawnLeechEffects(t);
    }
    create_callback_task(t, Leechman_UpdatePulses);
    if (is_session_offline() == 1) {
        D_006FC02B[0] = 0;
        D_006FC0AC[0] = 0;
    }
}

/* Action 1, step 0: stands still until its wait ends or it finds a target or an item to go for; from some entry
   points it plays one of two other motions first.
   File 1 only. */
void Leechman_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                Leechman_ChooseIdleStep(t);
            }
        } else if (Leechman_FindTargetOrItem(t) != 0) {
            Leechman_NoticeTarget(t);
        }
        break;
    case 5:
        t->act[2]++;
        Leechman_PlayMotion(t, 10, 0.0f);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 10:
        t->act[2]++;
        Leechman_PlayMotion(t, 11, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}
