/* FILE 1 ONLY | game > enemies > zombie > entrance_f1.c */
/* Zombie. Two entrance sequences. */

#include "common.h"
#include "ver.h"
#include "enemy.h"

s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
void func_006050D0(Enemy *t);
extern u8 D_0023BF7C;
void activate_actor_animation_track_banks(Enemy *t);

typedef struct {
    Vec3 pos;
    u8 pad[4];
} SpawnSpot;

extern SpawnSpot D_006E3F30[];
extern f32 D_00239E78;
extern f32 D_00239CCC;
extern u8 D_0071A075[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
u16 random_number(s32 n);
f32 read_category_resource_float_at_bba_index(Enemy *t);
void func_00678E60(Enemy *t, s32 motion, s8 mode);
void func_00679370(Enemy *t, s32 motion, s8 mode);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
    Enemy *t, s32 act, s32 step);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Enemy *t, s32 flag);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Enemy *t);

/* Shrink out of sight, then restore the enemy at one of four positions before showing it again. */
void func_0066EC90(Enemy *t) {
    f32 scale;
    SpawnSpot *spot;

    D_0071A075[t->set * 0x60] &= 0xF7;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 5;
        func_00678E60(t, 0x32, 0);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        break;
    case 1:
        t->act[2] = 5;
        func_00678E60(t, 0x33, 0);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        break;
    case 5:
        t->scale[1] -= D_00239E78;
        if (t->scale[1] <= D_00239CCC) {
            t->act[2]++;
            t->visible = 0;
            t->hp = t->maxHp;
            scale = read_category_resource_float_at_bba_index(t);
            t->scale[2] = scale;
            t->scale[1] = scale;
            t->scale[0] = scale;
            spot = &D_006E3F30[random_number(1) & 3];
            *(Vec3 *)t->pos = spot->pos;
            t->timer0 = 2;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 6:
        if (--t->timer0 < 0) {
            t->visible = 1;
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 1, 0);
        }
        break;
    }
}

/* Hold the first frame until the set's delay runs out, then finish the motion and turn around. */
void func_00670230(Enemy *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x209;
    /* File 1 repeats the setup before testing the step. */
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 4;
        func_00678E60(t, 0x3B, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_0071A05E[t->set * 0x60] != 0) {
            t->act[2]++;
            t->timer1 = (s16)D_0071A071[t->set * 0x60] * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            func_00679370(t, 0, 0);
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    }
}
