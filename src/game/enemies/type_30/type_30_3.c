/* BOTH GAMES | game > enemies > type 30 > type_30_3.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "vu0.h"

/* The pose and action an enemy glides to (as Thing has them for File 1). */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;
extern EnemySet D_0071A030[];
void func_3404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
void func_006050D0(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 a, s32 b);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

typedef struct {
    s8 v[4];
} Bytes4;
extern u8 D_0023BF7C;
extern Bytes4 D_0023AB38;
u16 random_number(s32 n);
void func_005DD730(Thing *t);

/* The members of an oscillating-turn actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x10];
    s16 timer;
    u8 pad12[0x9A - 0x12];
    s16 bias;
    u8 pad9C[VER(0xC37, 0xC55) - 0x9C];
    u8 swing;
} TurnView;

static inline s32 IdS32(s32 v) {
    return v;
}
s16 S16_ClampAbs(s16 v, s16 limit);

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 3 (4 when it is more than 200
   away), then takes over the action and timers sent with it. */
void func_005DB7E0(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 4);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_3404F0(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->unkE = l->savedE;
        }
        break;
    }
}

/* Shrinks a dead enemy away over a second (its height scale runs to 0), then moves it to action 5. */
void tick_shrink_timer(Thing *t) {
    s16 frames;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        frames = 60 / D_0023BF7C;
        t->unk12 = frames;
        t->unkE = frames;
        break;
    case 1:
        if (--t->unkE <= 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->unkE / (f32)t->unk12;
        }
        break;
    }
}

/* As tick_shrink_timer, without clearing its health. */
void tick_fade_timer(Thing *t) {
    s16 frames;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        frames = 60 / D_0023BF7C;
        t->unk12 = frames;
        t->unkE = frames;
        break;
    case 1:
        if (--t->unkE <= 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->unkE / (f32)t->unk12;
        }
        break;
    }
}

/* An enemy hidden without health until its state byte is set again; when its timer then ends it goes for a target
   within 250 or stands. */
void func_005DD110(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->unkBA5 = 1;
        t->unkC82 = 1;
        t->unk32 = 0xFF;
        t->unkC94 |= 0x301;
        switch (t->act[1]) {
        case 0:
            t->act[1]++;
            t->visible = 0;
            t->hp = 0;
            func_006050D0(t);
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            D_0071A030[t->set].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            break;
        case 1:
            if (FIELD(t, u8, VER(0xC2B, 0xC48)) != 0) {
                t->act[1]++;
            }
            break;
        case 2:
            if (--t->unkE < 0) {
                if (Thing_PickTarget(t, 0xFA) != 0 && target != NULL && !(target->unkBA0 & 0x2000000)) {
                    save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 2, 2);
                } else {
                    save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 0);
                }
            }
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/type_30_f2.c. */
/* Remembers the current action, picks the next step (a table entry, or 1 or 3 in step 2), and restarts the action. */
void pick_random_step(Thing *t) {
    Bytes4 steps = D_0023AB38;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
#ifdef VERSION_F2
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] == 2) {
        if (random_number(1) & 1) {
            t->act[1] = 1;
        } else {
            t->act[1] = 3;
        }
    } else {
        t->act[1] = steps.v[random_number(1) & 3];
    }
    func_005DD730(t);
#else
    if (t->act[1] == 2) {
        if (random_number(1) & 1) {
            t->unkBA0 = 1;
        } else {
            t->unkBA0 = 3;
        }
    } else {
        t->unkBA0 = steps.v[random_number(1) & 3];
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005DD730(t);
#endif
    t->unkC36 = 1;
}

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/type_30_f2.c. */
/* Turns the actor towards a yaw relative to its heading, with a bias that swings to the other side every two seconds;
   the step of both follows from the limit. */
void update_swinging_turn(DrawObjFull *o, s32 yaw, s32 limit) {
    TurnView *v = (TurnView *)o;
    s16 step;
    s16 target;
    s32 count;

    step = (s16)limit / 120 * D_0023BF7C - 1;
    count = v->timer - 1;
    v->timer = count;
    if ((s16)count < 0) {
        v->swing ^= 1;
        v->timer = 120 / D_0023BF7C;
    }
    /* match: the identity inline makes the heading load after the yaw offset. */
    target = (s16)yaw + IdS32(o->unk92);
    v->bias += (v->swing & 1) ? step : -step;
    o->unk92 += S16_ClampAbs(target + v->bias - o->unk92, step);
}
