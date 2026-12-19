/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_door_and_stagger.c */
/* The alpha hunter, MA-124 (enemy type 22), both games: appearing at its stored place (entrance action) and
   staggering from a hit (hurt step 1). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "alpha_hunter.h"

/* File 2 names these callees by its own addresses. */
#ifdef VERSION_F2
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 \
    select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define AlphaHunter_ChangeMotionNoBlend \
    AlphaHunter_ChangeMotionNoBlendF2
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
extern EnemySet gEnemySets[];
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, DrawObjFull *player);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
s32 Thing_PickTarget(); /* match: no prototype, as tick_spin_in_place leaves the range out */
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);

/* Appears at its stored place and heading, plays motion 1 for 30 frames, then idles or roams.
   Both games. */
void AlphaHunter_AppearAtStoredPlace(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            2, (u8)(gEnemySets[t->set].unk23[1] - 0x10), (DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = FIELD(t, Vec3, 0xABC);
        t->timer1 = 0x1E;
        AlphaHunter_ChangeMotionNoBlend(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}

/* Staggers back or forward from a hit (motion 0xB or 0xA), noting whether a wall is within 150 that way, then picks
   the next action.
   Both games. */
void AlphaHunter_StaggerFromHit(Thing *t) {
    f32 normal[3];
    f32 hit[3];
    s32 motion;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->hitWhere != 0) {
            motion = 0xB;
            if (AlphaHunter_ProbeForWall((DrawObjFull *)t, normal, hit, 0, 150.0f)) {
                t->timer2 = 1;
            } else {
                t->timer2 = 0;
            }
        } else {
            motion = 0xA;
            if (AlphaHunter_ProbeForWall((DrawObjFull *)t, normal, hit, -0x8000, 150.0f)) {
                t->timer2 = 2;
            } else {
                t->timer2 = 0;
            }
        }
        AlphaHunter_ChangeMotion(t, motion);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}
