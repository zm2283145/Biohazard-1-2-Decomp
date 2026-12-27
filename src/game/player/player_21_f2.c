/* FILE 2 ONLY | game > player > player_21_f2.c */
/* GAME.BIN, File 2: action handlers of enemies that fall, fade out, wait or start an attack, between 0x654000 and
   0x6F8000. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"

extern EnemySet gEnemySets[];
extern f32 D_00239D4C;
extern u8 gFrameStep;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void Enemy_EnterActionStep();
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *a, s32 cmd, s32 slot, s32 val);
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_006F6E50(ActorF2 *a);
void func_006F6CE0(ActorF2 *a);

/* Action handler of a fall: step 0 starts motion 0x1A and takes the fall's acceleration from D_00239D4C; steps 1 and 2
   add the fall speed (0xD1C) to the actor's height, down to the floor at 0xD28. Step 1 starts motion 7 when the
   animation ends and step 2 goes to action 1 step 8 once the speed reaches 1.
   File 2 only. */
void func_006F4440(ActorF2 *a) {
    f32 lim;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkD0 = D_00239D4C;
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
            Enemy_EnterActionStep(a, 1, 8);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Fade-out action handler: step 0 clears the health and sets a timer of 60 ticks (over gFrameStep), step 1 fades the
   actor's alpha while it runs and then sets its set's byte 0x2A to 4 and goes to action 5 step 3, or, unless byte 0xC55
   is set and the variant byte at 5 is 1, to 1 and step 0.
   File 2 only. */
void func_00657BE0(ActorF2 *a) {
    s16 left;
    s32 time;
    s32 slot;

    a->noHitTimer = 0xFF;
    a->moveFlags |= 4;
    a->enemyFlags |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->hp = 0;
        time = 0x3C / gFrameStep;
        a->timer3 = time;
        a->timer1 = time;
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            if (a->unkC55 != 0 && a->unk5 == 1) {
                a->unkC48 = 4;
                slot = a->unkBB0;
                gEnemySets[slot].hiddenStep = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 4);
                Enemy_ChangeAction(a, 5, 3);
            } else {
                ((ActorAltF2 *)a)->unkBBB = 0;
                a->unkC48 = 1;
                slot = a->unkBB0;
                gEnemySets[slot].hiddenStep = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 1);
                Enemy_ChangeAction(a, 5, 0);
            }
        } else {
            a->unkCE7 = (a->timer1 * 0xFF) / a->timer3;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* The idle steps of func_006F3350 (f_actions1.c) with motion 5 or 0x1B at random.
   File 2 only. */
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
        if (a->timer3 != 0) {
            func_006F6E50(a);
            break;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            func_006F6CE0(a);
            break;
        }
        if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        if (a->timer3 != 0) {
            func_006F6E50(a);
        } else {
            left = a->timer0 - 1;
            a->timer0 = left;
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
