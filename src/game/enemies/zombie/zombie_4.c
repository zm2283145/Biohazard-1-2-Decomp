/* BOTH GAMES | game > enemies > zombie > zombie_4.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ThingSpeed;

extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;

extern I60 D_0071A040[];
extern I60 D_0071A048[];
extern Vec3 D_006E5548;
extern f32 D_00239E18;
extern EnemySet D_0071A030[];
extern Vec3 D_006E5568;
extern u32 D_0048AD90[];
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

/* Returns bit n of a flag array. */
static inline u32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}
extern u8 D_0023BF7C;
s8 func_00679430(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
extern Vec3 D_006E56B8;
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);

/* Ticks the actor's animation, turns it toward its target and routes it on when it faces the target close by or
   has lost its flag. */
void tick_direct_target_chase_entry(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    Thing *target;
    u8 idx;

    idx = t->unkBA1;
    r = tick_actor_animation_tracks_candidate(t, FIELD(t, f32, VER(0xC40, 0xC5C)) * D_006F4DC0[idx].mult);
    target = t->target;
    FIELD(t, Vec3, VER(0xC44, 0xC60)) = *(Vec3 *)target->pos;
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->unkBDA);
    lim = (u32)t->unkC8C >> 1;
    err = t->unkBD8;
    if (err >= -lim && err <= lim && t->unkBD4 < 100.0f) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (r == 1) {
        t->act[2]++;
        func_00678E60(t, FIELD(t, s16, VER(0xD62, 0xD7A)), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Moves the actor along its offset while its motion plays and, at frame 18, starts the next motion at its saved
   position. */
void step_roster_approach(Thing *t) {
    Vec3 v;

    t->unk32 = 0xFF;
    t->pos[0] = t->pos[0] + t->unkCC;
    t->pos[2] = t->pos[2] + FIELD(t, f32, 0xD4);
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(t->layers[0].unk0 < 18.0f)) {
        t->act[2]++;
        FIELD(t, s8, VER(0xB1E, 0xB36)) = 0;
        t->parts[33] &= 0xFE;
        func_00678E60(t, VER(0x6B, 0x3A), 0);
        activate_actor_animation_track_banks(t);
        v = D_006E5548;
        flvecRotY(&v.x, D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
    }
}

/* Keeps the actor at a fixed offset, turned to its heading, from its enemy set's place and plays its entry animation,
   then starts its next motion. */
void func_0066CC60(Thing *t) {
    Vec3 v;

    v = D_006E5568;
    flvecRotY(&v.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + D_0071A030[t->set].pos[0];
    t->pos[2] = v.z + D_0071A030[t->set].pos[2];
    if (t->unkB1E == 6) {
        t->act[2] = 5;
        func_00678E60(t, VER(0x23, 0x3E), 0);
        t->unk32 = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 5;
        func_00678E60(t, VER(0x70, 0x3C), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Plays the motion func_00679430 picks until byte 0x2E of the actor's enemy set is set, waits the set's seconds, then
   routes the actor on. */
void choose_initial_motion(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00678E60(t, func_00679430(t), 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    }
}

/* Rotates a 40-unit sideways offset by the actor's interaction facing and makes it the actor's speed. */
void rotate_local_forty_unit_x_offset(Thing *t) {
    Vec3 off = D_006E56B8;

    flvecRotY(&off.x, D_00239E18 * (f32)(s32)FIELD(t, u16, 0xAC8) / 65536.0f);
    *(Vec3 *)&t->unkCC = off;
}

/* Turns the actor toward its interaction facing and, when it is there, puts it on its interaction point and moves to
   the next phase. */
void turn_to_interaction_yaw(Thing *t) {
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - t->rot[1],
                                                                   VER(0x80, 0x800)) != 0) {
        t->act[2]++;
        *(Vec3 *)t->pos = FIELD(t, Vec3, VER(0xD48, 0xD60));
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Saves the actor's action and moves it to action 1, substate 0x18 or action 2, substate 7, by its event flag. */
void choose_actor_category_six_control(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!FlagTest(D_0048AD90, t->unkBAC[3])) {
        t->act[0] = 1;
        t->act[1] = 0x18;
    } else {
        t->act[0] = 2;
        t->act[1] = 7;
    }
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}
