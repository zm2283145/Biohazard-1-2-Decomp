/* FILE 2 ONLY | game > player > player_21_f2.c */
/* GAME.BIN, File 2: action handlers of enemies that fall, fade out, wait or start an attack, between 0x654000 and
   0x6F8000. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"

extern EnemySet D_0071A030[];
extern f32 D_249198;
extern u8 D_24B1D0;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void func_006F7030(ActorF2 *a, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *a, s32 cmd, s32 slot, s32 val);
void func_006590A0(ActorF2 *a, s32 x, s32 y);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_006F6E50(ActorF2 *a);
void func_006F6CE0(ActorF2 *a);

/* Action handler of a fall: step 0 starts motion 0x1A and takes the fall's acceleration from D_249198; steps 1 and 2
   add the fall speed (0xD1C) to the actor's height, down to the floor at 0xD28. Step 1 starts motion 7 when the
   animation ends and step 2 goes to action 1 step 8 once the speed reaches 1. */
void func_006F4440(ActorF2 *a) {
    f32 lim;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkD0 = D_249198;
        a->unkCC = 0;
        a->unkD4 = 0;
        func_006F7500(a, 0x1A, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        a->pos[1] = a->pos[1] + a->unkD1C;
        a->unkD1C = a->unkD1C + a->unkD0;
        lim = a->unkD20[2];
        if (a->pos[1] <= lim) {
            a->pos[1] = lim;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
            func_006F7500(a, 7, 20.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        a->pos[1] = a->pos[1] + a->unkD1C;
        a->unkD1C = a->unkD1C + a->unkD0;
        lim = a->unkD20[2];
        if (a->pos[1] <= lim) {
            a->pos[1] = lim;
        }
        if (!(a->unkD1C < 1.0f)) {
            func_006F7030(a, 1, 8);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Fade-out action handler: step 0 clears the health and sets a timer of 60 ticks (over D_24B1D0), step 1 fades the
   actor's alpha while it runs and then sets its set's byte 0x2A to 4 and goes to action 5 step 3, or, unless byte 0xC55
   is set and the variant byte at 5 is 1, to 1 and step 0. */
void func_00657BE0(ActorF2 *a) {
    s16 left;
    s32 time;
    s32 slot;

    a->unk32 = 0xFF;
    a->unk546 |= 4;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        time = 0x3C / D_24B1D0;
        a->unk12 = time;
        a->unkE = time;
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            if (a->unkC55 != 0 && a->unk5 == 1) {
                a->unkC48 = 4;
                slot = a->unkBB0;
                D_0071A030[slot].unk2A = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 4);
                func_006590A0(a, 5, 3);
            } else {
                ((ActorAltF2 *)a)->unkBBB = 0;
                a->unkC48 = 1;
                slot = a->unkBB0;
                D_0071A030[slot].unk2A = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 1);
                func_006590A0(a, 5, 0);
            }
        } else {
            a->unkCE7 = (a->unkE * 0xFF) / a->unk12;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* The idle steps of func_006F3350 (f_actions1.c) with motion 5 or 0x1B at random. */
void func_006F3760(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (random_number(1) & 1) {
            func_006F7500(a, 5, 0.0f);
        } else {
            func_006F7500(a, 0x1B, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (a->unk12 != 0) {
            func_006F6E50(a);
            break;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            func_006F6CE0(a);
            break;
        }
        if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        if (a->unk12 != 0) {
            func_006F6E50(a);
        } else {
            left = a->unkC - 1;
            a->unkC = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    func_006F6E50(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}
