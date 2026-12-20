/* FILE 1 ONLY | game > enemies > thanatos > thanatos_6_f1.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"

extern u8 gFrameStep;
extern Thing *D_0023BFF4;
extern void (*D_0023B290[2])(Thing *);
extern void (*D_00707AF8[])(Thing *);
extern s8 D_0023B2EE[8];
extern s8 D_0023B310[8];
extern s16 gSharedLoopCounter;
extern DrawObjFull gPlayers[];       /* the players */

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_006C4410(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 Thing_PickTarget(Thing *t, s32 range);
void Thanatos_PickSpottedAction(Thing *t);
void Vec3_Sub();
s32 test_actor_6f18a0_target_class_is_one(Thing *t);

/* Action 1, step 1: turns round with motion 7, then waits for a target (action 5).
   File 1 only. */
void Thanatos_TurnAndWaitStep(Thing *t) {
    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            t->timer0 = 2 / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

/* Starts action 7 (sub-step 0xFF) at the place and heading it has saved (0xD14, 0xD4C). In rooms 0x50 and 0x56 a table
   picks step 0 or 1; elsewhere it is step 0.
   File 1 only. */
void func_006C0840(Thing *t) {
    t->act[0] = 7;
    t->act[1] = 0;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    switch (t->scenario) {
    case 0x50:
        if (D_0023B2EE[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_0023B310[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xD14);
    t->rot[1] = FIELD(t, s16, 0xD4C);
}

/* Whether its route point (unkC44) is the place saved at 0xD14.
   File 1 only. */
u8 Thanatos_IsRouteSetToSavedPlace(Thing *t) {
    if (FIELD(t, f32, 0xD14) != ((f32 *)t->unkC44)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xD18) != ((f32 *)t->unkC44)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xD1C) == ((f32 *)t->unkC44)[2];
}

/* Whether its route point (unkC44) is where to stand for the door it is heading for (0xABC).
   File 1 only. */
u8 Thanatos_IsRouteSetToDoor(Thing *t) {
    if (t->standPos[0] != ((f32 *)t->unkC44)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xAC0) != ((f32 *)t->unkC44)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xAC4) == ((f32 *)t->unkC44)[2];
}

/* Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step.
   File 1 only. */
void Thanatos_Wait(Thing *t) {
    if (Thing_PickTarget(t, 0xFA) != 0) {
        Thanatos_PickSpottedAction(t);
        return;
    }
    t->parts[33] |= 1;
    D_00707AF8[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

#ifdef NON_MATCHING   /* 5 of 89 instructions differ: the original leaves the delay slot of the second room test empty
                         and fills that of the "behind" test */
/* Where to stand for a door, and the rest of the block. */
typedef struct {
    u8 pad0[0xABC];
    f32 unkABC[3]; /* 0xABC */
    f32 unkAC8[2]; /* 0xAC8 */
    f32 unkAD0[2]; /* 0xAD0 */
} V6C0BE0;

s32 Enemy_IsRunByThisMachine(Thing *t);
s8 Thanatos_GetRoomFloorBand(u16 scenario, f32 *pos);
s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos);

/* Compares where it stands with the door it is heading for, by Thanatos_GetRoomFloorBand's number for a place in the room. 0 when
   it is not ours to run, is in room 0x56, knows a player (over 250) or has no door to go to; 1 for the same number (and
   in any room but 0x50), 2 when the door's is higher, 3 when it is lower.
   File 1 only. */
s32 func_006C0BE0(Thing *t) {
    V6C0BE0 *v = (V6C0BE0 *)t;
    s16 i;
    s8 mine;
    s8 theirs;
    s32 result;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    if (t->scenario == 0x56) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->interest[0][i] > 0xFA) {
            return 0;
        }
    }
    if (Enemy_FindNextRouteDoorPose(t, v->unkAD0, v->unkAC8, v->unkABC) == 0) {
        return 0;
    }
    if (t->scenario == 0x56 || t->scenario == 0x50) {
    } else {
        return 1;
    }
    mine = Thanatos_GetRoomFloorBand(t->scenario, t->pos);
    theirs = Thanatos_GetRoomFloorBand(t->scenario, v->unkABC);
    if (mine == -1 || theirs == -1) {
        return 0;
    }
    if (mine == theirs) {
        return 1;
    }
    if (mine < theirs) {
        return 2;
    }
    result = 0;
    if (theirs < mine) {
        result = 3;
    }
    return result;
}
#endif

/* Action 7: runs the function of its current step, or picks another action when it has no target.
   File 1 only. */
void func_006C23B0(Thing *t) {
    Thing *target = t->target;

    D_0023BFF4 = target;
    if (target == NULL) {
        func_006C4410(t);
        return;
    }
    D_0023B290[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Its jump: how far it moves each frame (0xD58). */
typedef struct {
    u8 pad0[0xD58];
    f32 jump[3];        /* 0xD58 */
} ThanatosJumpView;
#define JUMP(t) (((ThanatosJumpView *)(t))->jump)
/* match: the moves read the jump through a raw offset from 0xD54, the step before it. */
#define JUMP_RAW(t) ((f32 *)((u8 *)(t) + 0xD54))

extern s16 D_00707EE8[];
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void *Effect_SpawnWithCounter(s32 id, void *m, f32 *ofs, s32 counter);

/* A jump step (act[2] 0xFF, 0 to 5): starts motion 0xE, and in room 0x50 or 0x56 leaps forward (15 or 8 units a
   frame, 24 or 20 up, slowed by 4 or 3 a frame) until it lands on its floor, plays motion 0xF and puts effect 0x81
   on its matrix, then hands over to func_006C4410 when the motion says so. Nothing in the game points at it.
   File 1 only. */
void Thanatos_JumpInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_00707EE8[0] != (u16)t->layers[0].motion) {
            func_006C4300(t, 0xE, 0, 0.0f, 20.0f);
        }
        in.x = 0.0f;
        in.y = 0.0f;
        switch (t->room) {
        case 0x50:
            in.z = 15.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 24.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -4.0f;
            t->accel[2] = -0.0f;
            break;
        case 0x56:
            in.z = 8.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 20.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -3.0f;
            t->accel[2] = -0.0f;
            break;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[0] += JUMP_RAW(t)[1];
        JUMP(t)[0] += t->accel[0];
        t->pos[2] += JUMP_RAW(t)[3];
        JUMP(t)[2] += t->accel[2];
        if (JUMP(t)[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[2] += JUMP_RAW(t)[3];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            func_006C4300(t, 0xF, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 4:
        t->act[2]++;
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_006C4410(t);
        }
        break;
    }
}

/* Which of the four players it would notice within 500 behind it (turned half round for the test), or -1.
   File 1 only. */
s8 Thanatos_FindPlayerBehind(Thing *t) {
    DrawObjFull *p = gPlayers;

    t->rot[1] ^= 0x8000;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return gSharedLoopCounter;
        }
        p++;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}

/* When the saved action is 1, 5 or 6, works out the way and the turn to the saved place, and whether it is more than
   200 away. Returns 1 when it is less than 500 away.
   File 1 only. */
s32 test_actor_6f18a0_cached_target_range(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (test_actor_6f18a0_target_class_is_one(t) != 0) {
        Vec3_Sub((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)v->toTarget);
        v->turnError = v->savedYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}
