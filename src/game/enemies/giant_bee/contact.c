/* BOTH GAMES | game > enemies > giant bee > contact.c */
/* Giant bee. Select a contact action and return to the floor. */

#include "common.h"
#include "ver.h"
#include "enemy.h"

void activate_actor_animation_track_banks(Enemy *t);
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Enemy *t, s32 motion, f32 start);
void save_actor_6c_state_and_initialize_requested_action_candidate(Enemy *t, s32 a, s32 b);

#ifdef VERSION_F2
#define D_0048AD94 D_0048FFF4
#endif

extern u32 D_0048AD94[];

typedef struct {
    u8 pad0[VER(0xD28, 0xD40)];
    f32 floorY;
    f32 ceilingY;
    Vec3 localOfs;
    u8 padD3C[0xD58 - 0xD3C];
    s16 wobbleTimer;
} OffsetView;

u16 random_number(s32 n);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Enemy *t, s32 range, s32 a, f32 far);

#ifdef VERSION_F2
void func_006A9F50(Enemy *t) {
#else
void select_actor_6c_contact_action_from_route_and_response_policy_candidate(Enemy *t) {
#endif
    Enemy *target = t->target;
    s8 response;

    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        t->act[0] = 1;
        t->act[1] = 0x10;
    } else {
        response = select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x10000, 24, 400.0f);
        switch (response) {
        case 3:
        case 4:
            /* File 1 also checks the target's action. File 2 uses the flags alone. */
#ifdef VERSION_F2
            if (FIELD(target, u32, 0xBB8) & 0x8DC8) {
#else
            if ((FIELD(target, u32, 0xBA0) & 0x2000178) || target->act[0] == 5) {
#endif
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 2;
                if (random_number(1) & 1) {
                    t->act[1] = 0;
                } else {
                    t->act[1] = 1;
                }
            }
            break;
        case 1:
        case 2:
        default:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
                t->act[0] = 1;
                t->act[1] = 0xF;
            } else {
                t->act[0] = 1;
                t->act[1] = 4;
            }
            break;
        }
    }
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    t->unkC36 = 1;
}

#ifdef VERSION_F2
#define D_00239E5C D_2492F8
void func_006A8960(Enemy *t);
void func_006A89E0(Enemy *t);
#endif

extern f32 D_00239E5C;

/* At frame 18, descend to the floor or take the short delay if no floor was found.
   File 2 also samples the floor for a landing sound. */
#ifdef VERSION_F2
void func_006A8750(Enemy *t) {
#else
void run_actor_6c_six_phase_floor_descent_or_short_delay_reaction_candidate(Enemy *t) {
#endif
    OffsetView *v = (OffsetView *)t;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x10, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            if (t->unk174 == 0xFF) {
                t->act[2] = 4;
                t->timer1 = 2;
            } else {
                t->act[2]++;
            }
#ifdef VERSION_F2
            func_006A8960(t);
#endif
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_00239E5C + v->floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_00239E5C + v->floorY;
            t->unkBA3 = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
        }
#ifdef VERSION_F2
        func_006A89E0(t);
#else
        if (!(v->floorY < t->pos[1])) {
            t->pos[1] = v->floorY;
        }
#endif
        break;
    case 3:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xE, 16.0f);
        }
#ifdef VERSION_F2
        func_006A89E0(t);
#endif
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
#ifdef VERSION_F2
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
#else
            save_actor_6c_state(t);
#endif
        }
        break;
    }
}
