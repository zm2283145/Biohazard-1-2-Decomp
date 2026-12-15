/* GAME.BIN: small actor tests (both games). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

/* The action and step bytes of an actor and the limit byte its action tests against. */
typedef struct {
    u8 pad0[8];
    u8 action; /* 0x08 */
    u8 step;   /* 0x09 */
    u8 padA[0x140 - 0xA];
    u8 limit; /* 0x140 */
} ActionView;

/* One row of the wait table: how many wait units the pick is worth and its weight in the roll. */
typedef struct {
    s8 mult;
    s8 weight;
} WaitRow;

/* The two timers set when a record is relocated. */
typedef struct {
    u8 pad0[0x14];
    s16 waitTime;    /* 0x14 */
    s16 refreshTime; /* 0x16 */
} TimerView;

extern WaitRow D_0023B0D0[4];
extern u8 D_0030659C[];
u16 func_001ADEF0(s32 n);


/* Tells whether an actor in action 3 is in step 0 or 1 and that step number is below its limit byte. */
s32 test_hit_response_below_limit(ActionView *o) {
    u8 v;

    if (o->action != 3) {
        return 0;
    }
    switch (o->step) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    default:
        return 0;
    }
    if (o->limit > v) {
        return 1;
    }
    return 0;
}

/* Rolls a percentage against the weighted wait table to set the record's wait time, then sets its resource refresh
   time. */
s32 roll_relocation_timers(s32 unused, TimerView *r) {
    s32 i;
    s32 roll = (s8)((s32)(func_001ADEF0(1) & 0xFFFF) % 100);

    for (i = 0; i < 4; i++) {
        roll = (s8)(roll - D_0023B0D0[i].weight);
        if (roll < 0) {
            r->waitTime = (s16)(D_0030659C[0] ? 0x1E : 0x3C) * D_0023B0D0[i].mult;
            break;
        }
    }
    r->refreshTime = D_0030659C[0] ? 0x4B0 : 0x960;
    return 0;
}

/* The actor's saved target, the vector to it and the turn error and near band the steering keeps. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw; /* 0x92 */
    u8 pad94[VER(0xCA4, 0xCBC) - 0x94];
    f32 saved[3]; /* 0xCA4 in File 1, 0xCBC in File 2 */
    f32 delta[3]; /* 0xCB0 in File 1 */
    u8 padCBC[2];
    s16 savedYaw;  /* 0xCBE in File 1 */
    s16 turnError; /* 0xCC0 in File 1 */
    u8 active;     /* 0xCC2 in File 1 */
    u8 kind;       /* 0xCC3 in File 1 */
    u8 padCC4[6];
    u8 band; /* 0xCCA in File 1 */
} SteerView;

void func_340560(f32 *a, f32 *b, f32 *c);
f32 flvecCalcLength(f32 *v);

/* Updates the turn error toward the saved target and whether it is in the near band (within 200) or the far band
   (within 500); tells whether the target is within 500. */
s32 update_saved_target_band(SteerView *o) {
    f32 d;
    s32 r = 0;

    if (o->active == 1) {
        switch (o->kind) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
#ifndef VERSION_F2
        case 2:
        case 3:
        case 7:
        case 8:
        case 15:
        case 16:
        case 22:
#endif
            func_340560(o->delta, o->saved, o->pos);
            d = flvecCalcLength(o->delta);
            o->turnError = o->savedYaw - o->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                o->band = 0;
            } else {
                o->band = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

extern s16 D_0023B380[4];
extern s32 D_0023B388[2];
typedef struct {
    u8 b[12];
} EffectRow;
extern EffectRow D_00708450[];
void spawn_yaw_effect5c_and_three_pairs_at_rotated_offsets_candidate(void *pos, s32 a, s32 b);
void Job_Clear(void *j);

/* Spawns the table effect for each of the job's five selected entries, then clears the job. */
void spawn_job_effects(u8 *job) {
    s32 i;
    s32 id;
    s32 k;

    for (i = 0; i < 5; i++) {
        id = *(s32 *)(i * 4 + (s32)job + 0x60);
        if (id != 0) {
            k = id - 1;
            spawn_yaw_effect5c_and_three_pairs_at_rotated_offsets_candidate(&D_00708450[k], D_0023B380[k], D_0023B388[k]);
        }
    }
    Job_Clear(job);
}

void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Sets one of four completion flags of the job's player by a random pick, then the common flag, and ends the job. */
void signal_category_nine_variant(u8 *job) {
    s16 pick = ((u16)func_001ADEF0(0) >> 6) % 4;

    if (pick == 0) {
        PlayerFlag_Put(0x26, 1, job[0x100]);
    }
    if (pick == 1) {
        PlayerFlag_Put(0x27, 1, job[0x100]);
    }
    if (pick == 2) {
        PlayerFlag_Put(0x28, 1, job[0x100]);
    }
    if (pick == 3) {
        PlayerFlag_Put(0x29, 1, job[0x100]);
    }
    PlayerFlag_Put(0x59, 1, job[0x100]);
    Job_Clear(job);
}

s32 func_0069A7B0(Thing *t);
void set_start_position(Thing *t);

/* Entry state of the 0x69A640 actor: sets its idle pose, then waits for the gate to open and for its counter to run
   out before starting the next action. */
void tick_wait_for_gate(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, s8, VER(0xC36, 0xC54)) = 0x1C;
    case 0:
        t->act[2] = 1;
        t->visible = 0;
        t->unk54A = 7;
        break;
    case 1:
        if (FIELD(t, s16, VER(0xCE4, 0xD00)) == 0 && func_0069A7B0(t) != 0) {
            set_start_position(t);
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}

/* Tells whether the actor's current frame lies in one of the windows of its action (0xA, the action may be
   interrupted) or outside them (0). */
s32 test_frame_in_open_window(Thing *t) {
    f32 f;

    switch (FIELD(t, u16, 0x1F2)) {
    case 0x6E:
        f = FIELD(t, f32, 0x1E4);
        if (f == 0.0f) {
            return 0xA;
        }
        if (f >= 112.0f && f <= 130.0f) {
            return 0xA;
        }
        if (f >= 190.0f && f <= 212.0f) {
            return 0xA;
        }
        if (f >= 368.0f && f <= 426.0f) {
            return 0xA;
        }
        return 0;
    case 0x73:
        f = FIELD(t, f32, 0x1E4);
        if (f >= 0.0f && f <= 14.0f) {
            return 0xA;
        }
        if (f >= 142.0f && f <= 196.0f) {
            return 0xA;
        }
        return 0;
    default:
        return 0xA;
    }
}
