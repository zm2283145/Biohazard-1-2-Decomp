/* BOTH GAMES | game > enemies > thanatos > thanatos_pick_calm_action.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

s16 func_00346C50(const f32 *a, const f32 *b);
extern u8 gFrameStep;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
typedef struct {
    u8 v[0x60];
} Rec60;
extern Rec60 gEnemySets[];
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void Enemy_PickRoutePoint(Vec3 *out, s32 node, s32 scen);
void EnemySet_MoveThroughLinkAndTell(Thing *t, void *b, s32 c, s16 d);
void func_006C4410(void);
void Enemy_ForgetTargets(Thing *t);
void PlayerFlag_Put(s32 flag, s32 a, s32 b);

extern s16 gSharedLoopCounter;
extern u8 D_0023BFF8;
extern s16 D_0023B2F0[4];
extern DrawObjFull *D_0023BFF4;
extern u8 D_00707BE3[];
extern u8 D_00707C23[];

s32 Thanatos_WaitIfNotRoomOwner(Thing *t);
#ifdef VERSION_F2
u8 func_006D4B20(Thing *t);
void func_006D4F90(Thing *t);
#endif
s8 Thanatos_FindPlayerBehind(Thing *t);
s16 draw_signed_byte_row_value_divide_clock(u8 row);

/* Thanatos_PickCalmAction chooses a four-byte row with the low four
   bits of the random number. */
u8 D_00707BA0[16][4] = {
    {1}, {1}, {1}, {1}, {1}, {1}, {1}, {1}, {1}, {1}, {1}, {1}, {5}, {5, 2}, {5, 2}, {5, 2},
};

/* Thanatos_PickSpottedAction copies the last byte separately. */
u8 D_00707BE0[16][4] = {
    {6}, {6}, {6}, {6}, {6}, {6}, {6}, {6}, {6}, {6}, {6}, {6}, {6}, {5, 0, 0, 1}, {5, 0, 0, 1}, {5, 1, 0, 1},
};

/* Thanatos_PickAttack also stores the last byte separately. */
u8 D_00707C20[16][4] = {
    {2}, {2}, {2}, {2}, {2}, {2}, {2, 1}, {2, 1}, {2, 1}, {2, 3}, {2, 3}, {2, 3}, {2, 3}, {2, 3}, {2, 2}, {5, 0, 0, 1},
};

#ifdef VERSION_F2
u8 D_00750280[16][4] = {
    {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0},
    {2, 1, 0, 0}, {2, 1, 0, 0}, {2, 1, 0, 0}, {2, 1, 0, 0}, {2, 2, 0, 0}, {2, 2, 0, 0}, {2, 2, 0, 0}, {2, 2, 0, 0},
};
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

#ifdef VERSION_F2
/* Thanatos, type 43. */
ThingMotion6 D_00707E90[26] = {
    { 0, 0, 101 }, { 0, 0, 101 }, { 0, 0, 100 }, { 0, 0, 200 },
    { 0, 0, 201 }, { 0, 0, 202 }, { 0, 0, 313 }, { 0, 0, 204 },
    { 0, 0, 402 }, { 0, 0, 400 }, { 0, 0, 401 }, { 0, 0, 404 },
    { 0, 0, 403 }, { 0, 0, 405 }, { 0, 0, 310 }, { 0, 0, 311 },
    { 0, 0, 102 }, { 0, 0, 312 }, { 0, 0, 205 }, { 0, 0, 406 },
    { 1, 0, 301 }, { 0, 0, 330 }, { 1, 0, 300 }, { 2, 0, 203 },
    { 0, 0, 407 }, { 0, 0, 408 },
};
#else
/* Thanatos, types 43 and 44. */
ThingMotion6 D_00707E90[26] = {
    { 0, 0, 101 }, { 0, 0, 101 }, { 0, 0, 100 }, { 0, 0, 200 },
    { 0, 0, 201 }, { 0, 0, 202 }, { 0, 0, 313 }, { 0, 0, 204 },
    { 0, 0, 402 }, { 0, 0, 400 }, { 0, 0, 401 }, { 0, 0, 404 },
    { 0, 0, 403 }, { 0, 0, 405 }, { 0, 0, 310 }, { 0, 0, 311 },
    { 0, 0, 102 }, { 0, 0, 312 }, { 0, 0, 205 }, { 0, 0, 406 },
    { 1, 0, 301 }, { 0, 0, 330 }, { 1, 0, 300 }, { 2, 0, 203 },
    { 0, 0, 407 }, { 0, 0, 408 },
};
#endif

#ifdef VERSION_F1
/* Sets the turn rate (0x9A) and the frame count (0xC) needed to face point p.
   File 1 only. */
void Thanatos_SetTurnToPoint(Thing *t, Vec3 *p, s16 rate) {
    Vec3 v = *p;
    u32 d;
    u32 cur;
    s32 step;

    d = (u16)func_00346C50(t->pos, &v.x);
    cur = (u16)t->rot[1];
    if (d < cur) {
        d += 0x10000;
    }
    d -= cur;
    /* @bug: turning back takes 0x10000 - d, not d - 0x8000, so the count is right only for a quarter turn. */
    if (d > 0x8000) {
        step = rate * gFrameStep;
        t->unk9A = -step;
        t->timer0 = (d - 0x8000) / step;
    } else {
        step = rate * gFrameStep;
        t->unk9A = step;
        t->timer0 = d / step;
    }
}

/* Maps the frame of motion 0xC8 (low byte, bits 0x7E, so the 0x8C case never comes up) to 0x18, 0x1A, 0x28 or 0x2A; 0
   for other frames or when the target is within 300 units, 1 in another motion.
   File 1 only. */
s32 func_006C21E0(Thing *t) {
    if (t->targetDist <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].motion == 0xC8) {
        switch ((u8)((u8)(u32)t->layers[0].frame & 0x7E)) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* Advances the record route of this actor's slot, samples its first route point and updates the actor's record
   position from the resolved descriptor with a random 0 to 7 variant.
   File 1 only. */
void func_006C31B0(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&gEnemySets[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&gEnemySets[t->set], seq);
    }
    Enemy_PickRoutePoint(&pt, a, (s8)t->scenario);
    EnemySet_MoveThroughLinkAndTell(t, b, 0x23, random_number(1) & 7);
}

#endif

/* The float the slide keeps the root motion's z in: at 0xD60 in File 1, 0xD7C in File 2. */
#define SLIDE_SAVED_Z(t) (*(f32 *)VER_LABEL(&(t)->unkD60, &(t)->f2_unkD7C))

extern u8 D_0023BFE0;
extern f32 D_0023BFEC;
extern f32 D_0023BFE8;
extern f32 D_0023BFE4;
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

/* One step (act[3]) of moving onto a spot over a number of frames: step 0 sets the forward speed so the walk covers
   the distance to the spot in `frames` frames (frames / gFrameStep ticks) and a turn per tick that reaches heading
   `yaw` the short way round, and faces the spot; step 1 counts down, then puts the actor at goalPos facing `yaw`.
   Returns 1 when done, 0 while moving.
   Both games. */
s32 Thanatos_SlideToSpot(Thing *t, Vec3 *to, u16 yaw, u16 frames) {
    Vec3 p = *to;
    s16 ang[4];
    u32 y;
    u32 cur;
    u32 d;
    s32 n;

    switch (t->act[3]) {
    case 0:
        D_0023BFE0 = 1;
        t->act[3]++;
        D_0023BFEC = t->pos[0] - p.x;
        D_0023BFE8 = t->pos[2] - p.z;
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        n = frames / gFrameStep;
        t->rootMove[2] = D_0023BFE4 / (f32)n;
        SLIDE_SAVED_Z(t) = t->rootMove[2];
        t->timer0 = n;
        y = yaw;
        cur = (u16)t->rot[1];
        if (cur < y) {
            d = y - cur;
        } else {
            d = cur - y;
        }
        if (d > 0x8000) {
            d = 0x10000 - d;
        }
        if (y < cur) {
            y += 0x10000;
        }
        y -= cur;
        if (y > 0x8000) {
            t->spin[1] = -(d / n);
        } else {
            t->spin[1] = d / n;
        }
        Geom_PitchAndHeadingTo(ang, t->pos, &p.x);
        t->unk96 = ang[1];
        break;
    case 1:
        D_0023BFE0 = 1;
        if (--t->timer0 <= 0) {
            t->act[3]++;
            *(Vec3 *)t->pos = t->goalPosVec;
            t->rot[1] = yaw;
            return 1;
        }
        t->rootMove[2] = SLIDE_SAVED_Z(t);
        t->rot[1] += t->spin[1];
        break;
    default:
        return 1;
    }
    return 0;
}

#ifdef VERSION_F1
/* Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls func_006C4410 and Enemy_ForgetTargets when it
   ends;
   runs the actor's animation and sets player flag 0x50 every frame.
   File 1 only. */
void Thanatos_PauseAfterEntryStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer0 = 0xB4 / gFrameStep;
        break;
    case 1:
        if (--t->timer0 <= 0) {
            func_006C4410();
            Enemy_ForgetTargets(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
    PlayerFlag_Put(0x50, 1, 0);
}
#endif

/* Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's
   state check refuses. File 2 uses its own check and its own look behind.
   Both games. */
void Thanatos_PickCalmAction(Thing *t) {
    s32 i;

    /* File 2 asks its own check, which answers the other way round, and looks behind with its own routine */
    if (VER_LABEL(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        VER_LABEL(Thanatos_FindPlayerBehind, func_006D4F90)(t);
        D_0023BFF8 = random_number(1) & 0xF;
        /* match: the index is copied in the condition; using the counter itself loads it again */
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 4; gSharedLoopCounter++) {
            t->act[i] = D_00707BA0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}

/* As Thanatos_PickCalmAction for a three-step row: also copies the row's fourth byte into the actor and clears the
   last step.
   File 2 uses its own check first, as in Thanatos_PickCalmAction.
   Both games. */
void Thanatos_PickSpottedAction(Thing *t) {
    s32 i;

    if (VER_LABEL(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        D_0023BFF8 = random_number(1) & 0xF;
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 3; gSharedLoopCounter++) {
            t->act[i] = D_00707BE0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkD65 = D_00707BE3[D_0023BFF8 * 4];
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}

/* As Thanatos_PickSpottedAction, also timing its next move from the actor's step row; for a player in danger
   (condition 2) step 2
   becomes step 1.
   File 2 uses its own check first, as in Thanatos_PickCalmAction.
   Both games. */
void Thanatos_PickAttack(Thing *t) {
    s32 i;

    if (VER_LABEL(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        D_0023BFF8 = random_number(1) & 0xF;
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 3; gSharedLoopCounter++) {
            t->act[i] = D_00707C20[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->unkD65 = D_00707C23[D_0023BFF8 * 4];
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->timer3 = draw_signed_byte_row_value_divide_clock(t->unkC88);
        if (D_0023BFF4->condition == 2 && t->act[1] == 2) {
            t->act[1] = 1;
        }
    }
}

#ifdef VERSION_F2
/* The second copy's own data. */
u8 func_00708350(Thing *t);
extern u8 D_0024B2F0;
extern s16 D_0024B2F8;
extern s16 D_0024A5D0[4];
extern u8 D_00750280[][4];
extern u8 D_00750283[];

/* File 2's second copy of Thanatos_PickAttack (0x00708780): it takes step 3 while unkD48 counts, keeps the
   table's byte at 0xD6B, and does not change step 2 for a target in condition 2.
   File 2 only. */
void Thanatos_PickAttackSecondCopy(Thing *t) {
    s32 i;

    if (func_00708350(t) != 0) { /* its own copy of the check */
        D_0024B2F0 = random_number(1) & 0xF;
        for (D_0024B2F8 = 0; (i = D_0024B2F8) < 3; D_0024B2F8++) {
            t->act[i] = D_00750280[D_0024B2F0][i];
        }
        if (t->unkD48 != 0) {
            t->act[1] = 3;
        }
        t->act[2] = 0xFF;
        FIELD(t, u8, 0xD6B) = D_00750283[D_0024B2F0 * 4];
        t->timer1 = D_0024A5D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->timer3 = draw_signed_byte_row_value_divide_clock(t->unkC88);
    }
}
#endif
