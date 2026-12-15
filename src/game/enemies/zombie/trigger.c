/* BOTH GAMES | game > enemies > zombie > trigger.c */
/* Zombie. Entrances and actions triggered by the room and its enemy sets. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "options.h"

typedef struct {
    u8 state; /* 0x00 */
    u8 unk1; /* 0x01 */
    u16 yaw; /* 0x02 */
    s32 pos[3]; /* 0x04 */
} RelocRecord; /* 0x10 */

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

typedef struct {
    u8 id[4];
} RouteMotions;

extern f32 D_00239E18;
extern f32 D_00239E70;
extern f32 D_00239E74;
extern RouteMotions D_0023AE18; /* The four motion IDs selected by the route action. */
extern u8 D_0023BF7C;
extern u32 D_0048AD90[];
extern Vec3 D_006E5680;
extern Row60 D_0071A05E[];
extern Row60 D_0071A071[];
extern Row60 D_0071A073[];

struct Character;
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, struct Character *actor);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(void *actor, u8 model);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void flvecRotY(f32 *v, f32 angle);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Enemy *t);
void Nav_GetNodePos(f32 *out, s32 node);
void turn_actor_toward_world_position_with_bounded_step_candidate(Enemy *t, f32 *pos, s16 step);
#ifdef VERSION_F2
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
#else
f32 func_00341860(f32 x);
#endif
void EvFlag_PutAsOurs(s32 id, s32 on);
void func_00678E60(Enemy *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Enemy *t);
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Enemy *t, s32 flag);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
    Enemy *t, s32 act, s32 step);

/* Step 3 in D_006E4B60 (D_007266B0 in File 2). Read the interaction pose again after the set's delay. */
#ifdef VERSION_F2
void func_0067E8D0(Enemy *t) {
#else
void func_0066F9B0(Enemy *t) {
#endif
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            1, D_0071A073[t->set].v, (struct Character *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        func_00678E60(t, VER(0x57, 0x32), 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->timer1 = (s16)D_0071A071[t->set].v * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 > 0) {
            return;
        }
        t->act[2]++;
        t->doorPending = 0;
        t->doorAction = 0;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            1, D_0071A073[t->set].v, (struct Character *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            return;
        }
        switch (t->doorAction) {
        case 1:
        case 3:
        case 5:
#ifdef VERSION_F2
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, t->doorModel);
#endif
            func_00678E60(t, VER(0x5B, 0), 0);
            activate_actor_animation_track_banks(t);
            return;
        case 2:
        case 4:
        case 6:
#ifdef VERSION_F2
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, t->doorModel);
#endif
            func_00678E60(t, VER(0x5C, 0), 0);
            activate_actor_animation_track_banks(t);
            return;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->noHitTimer = 0;
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        return;
    }
}

/* The set delays the entrance. The enemy's own timer controls when to set the event flag and leave the sequence. */
void run_triggered_motion_36_8_57_58_chain_then_publish_flag_and_exit(Enemy *t) {
    u8 flag;
    u32 word;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkC37 = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->timer1 = (s16)D_0071A071[t->set].v * 60 / D_0023BF7C;
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, VER(0x36, 0x14), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, VER(8, 3), 0);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, VER(0x57, 0x32), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = t->unkBAC[6] * 60 / D_0023BF7C;
            func_00678E60(t, VER(0x58, 0x33), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            flag = t->unkBAC[5];
            word = D_0048AD90[flag >> 5];
            if (!(word & (1U << (flag & 0x1F)))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            func_00678E60(t, VER(0x68, 0x37), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 6:
        t->unkC94 &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 4, 0xC);
        }
        break;
    }
}

static inline s32 EvFlagIsSet(s32 id) {
    u8 flag = id;
    u32 word = D_0048AD90[flag >> 5];

    return (word & (1U << (flag & 0x1F))) != 0;
}

/* Step 11 in D_006E4B60 (D_007266B0 in File 2). The set starts the countdown.
   Keep the motion at the configured speed until the delay expires. */
void func_006707D0(Enemy *t) {
    s32 id;
    u8 flag;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00678E60(t, VER(0x57, 0x32), 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, VER(0x58, 0x33), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, (u32)t->unkBAC[7] / 10.0f);
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->timer1 = (s16)D_0071A071[t->set].v * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 3:
        t->unkC94 &= ~8;
        tick_actor_animation_tracks_candidate(t, (u32)t->unkBAC[7] / 10.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            id = t->unkBAC[5];
            if (id != 0) {
                flag = id;
                if (!EvFlagIsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            func_00678E60(t, VER(0x68, 0x37), 0);
        }
        break;
    case 4:
        t->act[2]++;
        /* fall through */
    case 5:
        t->unkC94 &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 4, 0xC);
        }
        break;
    case 6:
        t->unkC94 &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 4, 0xC);
        }
        break;
    }
}

/* An existing event flag skips the approach. Otherwise the set triggers a walk to the chosen route node. */
#ifdef VERSION_F2
void f2_func_00680E20(Enemy *t) {
#else
void wait_hidden_then_approach_route_point_with_four_clip_choices_and_hide(Enemy *t) {
    f32 dx;
    f32 dz;
#endif
    RouteMotions motions = D_0023AE18;

    t->unk54A = 5;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (t->unkBAC[5] != 0 && EvFlagIsSet(t->unkBAC[5])) {
            t->act[2] = 2;
            break;
        }
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            Nav_GetNodePos((f32 *)t->unkC44, t->unkBAC[6]);
            func_00678E60(t, motions.id[t->unkBAC[7] & 3], 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
        tick_actor_animation_tracks_candidate(t, 1.0f);
#ifdef VERSION_F2
        if (func_00615C30((f32 *)t->unkC44, t->pos, 50.0f) != 0) {
#else
        dx = ((f32 *)t->unkC44)[0] - t->pos[0];
        dz = ((f32 *)t->unkC44)[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
#endif
            t->act[2]++;
        }
        break;
    case 2:
        t->visible = 0;
        break;
    }
}

/* The trigger makes the enemy appear. The event flag starts its fall, unless it was already set on entry. */
void func_00672850(Enemy *t) {
    Vec3 step = D_006E5680;

    t->unk54A = 5;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (EvFlagIsSet(t->unkBAC[5])) {
            t->act[2] = 4;
            break;
        }
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, VER(0x58, 0x33), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (EvFlagIsSet(t->unkBAC[5])) {
            t->act[2]++;
            func_00678E60(t, VER(0x68, 0x37), 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 2.5f);
        if (!(t->layers[0].unk0 < 54.0f)) {
            t->act[2]++;
            t->timer1 = t->unkBAC[VER(6, 7)] * 60 / D_0023BF7C;
            t->unkD0 = -8.0f;
        }
        break;
    case 3:
        t->pos[1] += t->unkD0;
        if (t->pos[1] <= (f32)-10000) {
            t->pos[1] = (f32)-10000;
        }
        t->unkD0 -= D_00239E70;
        if (t->unkD0 <= -300.0f) {
            t->unkD0 = -300.0f;
        }
        flvecRotY(&step.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += step.x;
        t->pos[2] += step.z;
        if (t->layers[0].unk0 < 90.0f) {
            tick_actor_animation_tracks_candidate(t, D_00239E74);
        }
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 0;
        }
        break;
    case 4:
        t->visible = 0;
        break;
    }
}

/* Wait for the event flag and the delay, then drop to the floor and play the landing motion. */
void func_00672D00(Enemy *t) {
    f32 floor;
    u8 kind;

    t->unk54A = 5;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (EvFlagIsSet(t->unkBAC[5])) {
            t->act[2] = 7;
            break;
        }
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, 0, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (EvFlagIsSet(t->unkBAC[5])) {
            t->act[2]++;
            t->timer1 = t->unkBAC[6] * 60 / D_0023BF7C;
            func_00678E60(t, VER(8, 3), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            func_00678E60(t, VER(0x24, 0x35), 0);
        }
        break;
    case 3:
        t->unkBA5 = 1;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 40.0f)) {
            t->act[2]++;
            t->unkD0 = -12.0f;
        }
        break;
    case 4:
        t->unkBA5 = 1;
        if (t->layers[0].unk0 < 50.0f) {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        t->pos[1] += t->unkD0;
        if (t->pos[1] <= floor) {
            t->act[2]++;
            t->pos[1] = floor;
        }
        t->unkD0 -= 4.5f;
        if (t->unkD0 <= -300.0f) {
            t->unkD0 = -300.0f;
        }
        break;
    case 5:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, VER(0x33, 0x13), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 7:
        t->visible = 0;
        break;
    }
}
