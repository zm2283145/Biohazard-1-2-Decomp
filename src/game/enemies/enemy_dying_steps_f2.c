// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_dying_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* The steps in which File 2's gamma hunter, licker, alpha hunter and a tentacle tip fall and lie dead. */

#include "common.h"
#include "enemy_dying_steps_f2.h"

/* Falls and lies: turned round first when it was on its other side; where the room is run it gets up again once its
   set's timer is off.
   Runs as entry 2 of the table that GammaHunter_Down reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void GammaHunter_StepFallAndLie(ActorF2 *o) {
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->hp = 0;
        if (o->motion == 0x25 || o->motion == 0x2A) {
            o->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion((Thing *)o, 0x2D, 0.0f);
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            GammaHunter_PlayMotion((Thing *)o, 0x2C, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 2:
        if (D_0071A074[o->set].v != 2) {
            if (gGame.playerNo == get_first_room_owner(o->room) && gEnemySetTimer[o->set] == 0xFF) {
                GammaHunter_StartAction(o, 4, 1);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        GammaHunter_PlayMotion((Thing *)o, 0x2C, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
    GammaHunter_AlignToFloor(o, 0);
}

/* Falls and lies: a dead one fades out, another gets up again once its set's timer is off.
   Runs as entry 2 of the table that Licker_RunDownAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Licker_StepFallAndLie(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->hp = 0;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40((Thing *)o, 0x2B, 0.0f);
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (D_0071A074[o->set].v == 1) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950((Thing *)o, 4, 8);
                return;
            }
            o->act[2]++;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40((Thing *)o, 0x2C, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 2:
        if (D_0071A074[o->set].v != 2) {
            if (gGame.playerNo == get_first_room_owner(o->room) && gEnemySetTimer[o->set] == 0xFF) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950((Thing *)o, 4, 1);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40((Thing *)o, 0x2C, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Licker_StepFallAndLie on its other side.
   Runs as entry 6 of the table that Licker_RunDownAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Licker_StepFallAndLieOtherSide(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->hp = 0;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40((Thing *)o, 0x2F, 0.0f);
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (D_0071A074[o->set].v == 1) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950((Thing *)o, 4, 8);
                return;
            }
            o->act[2]++;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40((Thing *)o, 0x30, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 2:
        if (D_0071A074[o->set].v != 2) {
            if (gGame.playerNo == get_first_room_owner(o->room) && gEnemySetTimer[o->set] == 0xFF) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950((Thing *)o, 4, 5);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40((Thing *)o, 0x30, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Falls forward or back, by the side it was hit from, and lies: dead, or until it gets up from that side.
   Runs as entry 6 of the table that AlphaHunter_RunHurtActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_StepFallAndLie(ActorF2 *o) {
    o->enemyFlags |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unkB37 == 0) {
            AlphaHunter_ChangeMotionF2(o, 0x1E);
            o->unkBBB = 2;
            o->timer2 = 0;
        } else {
            AlphaHunter_ChangeMotionF2(o, 0x1D);
            o->unkBBB = 1;
            o->timer2 = 1;
        }
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            if (o->unkBBB == 1) {
                AlphaHunter_ChangeMotionF2(o, 0x22);
            } else {
                AlphaHunter_ChangeMotionF2(o, 0x21);
            }
        } else if (o->floorKind == 1 && o->motionTracks > 100.0f) {
            AlphaHunter_LeanWithFloor(o, (s8)(o->timer2 & 1), 0);
        }
        break;
    case 2:
        o->moveFlags = 4;
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (D_0071A074[o->set].v == 1) {
                AlphaHunter_ChangeAction(o, 4, 4);
            } else if (o->unkBBB == 1) {
                AlphaHunter_ChangeAction(o, 4, 2);
            } else {
                AlphaHunter_ChangeAction(o, 4, 0);
            }
        }
        break;
    }
}

/* Darkens and shrinks for a second, then hides; whether for good is told to the others.
   Runs as entry 3 of the table that dispatch_variant_f_terminal_action_four reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void TentacleTip_StepShrinkAway(ActorF2 *o) {
    s32 n;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkCE6 = 0xFF;
        o->unkCE5 = 0xFF;
        o->unkCE4 = 0xFF;
        o->scaleX = o->scaleY = o->scaleZ = read_category_resource_float_at_bba_index(o);
        o->timer1 = o->timer3 = 60 / gFrameStep;
        o->hp = 0;
        if (o->unkBFC == 2) {
            spawn_linked_effects_72_73_74(o);
            request_spatial_actor_sound_bank12(o, 0xC, 0);
        }
        break;
    case 1:
        if (--o->timer1 <= 0) {
            if (D_0071A074[o->set].v == 1) {
                o->unkC48 = 1;
                D_0071A05A[o->set].v = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(o, 5, 0);
            } else {
                o->unkC48 = 3;
                D_0071A05A[o->set].v = 3;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(o, 5, 2);
            }
        } else {
            n = o->timer1 * 255 / o->timer3;
            o->unkCE6 = n;
            o->unkCE5 = n;
            o->unkCE4 = n;
            o->scaleY = (f32)o->timer1 / (f32)o->timer3;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(o, 0.0f);
}
