/* BOTH GAMES | game > enemies > g mutant > shared_actions.c */
/* G-Mutant (type 29): route walking and multi-step stagger sequence shared by both games. */

#include "g_mutant.h"


/* Walks along its route nodes, advancing to the next node within 40 units and turning toward
   its current waypoint until the pattern timer expires. */
void GMutant_WalkAlongRoute(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = Nav_NeighbourToward((f32 *)t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        if (t->unkC9B == -1) {
            func_00658520(t);
            return;
        }
#ifdef VERSION_F2
        t->unkE = D_249D38[random_number(1) & 3];
#else
        t->unkE = D_0023AD00[random_number(1) & 3];
#endif
        t->unkE /= D_0023BF7C;
        t->unkC36 = 0xE;
    case 0:
        t->act[2] = 1;
        if (t->act[1] == 1 || t->act[1] == 2) {
            for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
                t->layers[D_0023BF30].unk10[0xB] = 0;
            }
        }
        switch (t->act[1]) {
        case 1:
            if (g->motionTag != 0x6E) {
                func_00658760(t, 2, 0, 0.0f, 10.0f);
            }
            return;
        case 2:
            if (g->motionTag != 0x73) {
                func_00658760(t, 3, 0, 0.0f, 10.0f);
            }
            return;
        default:
            tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_0023BF20);
            break;
        }
        break;
    case 1:
        if (t->act[1] == 1) {
            func_006567C0(t, 2);
        } else {
            func_006567C0(t, 3);
        }
        dx = ((f32 *)t->unkC44)[0] - t->pos[0];
        dz = ((f32 *)t->unkC44)[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 40.0f) {
            t->unkC9A = t->unkC9B;
            if (func_00655FD0(t) != 0) {
                t->unkC9B = Nav_NeighbourToward((f32 *)t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
                if (t->unkC9B == -1) {
                    func_00658520(t);
                    return;
                }
                t->unkC36 = 0x44;
            }
        }
#ifdef VERSION_F2
        if (g->narrowTurn != 0) {
            t->rot[1] = t->rot[1] + func_00613E30(t, (SeePos *)t->unkC44, t->unkBDA, 0xE38, 0);
        } else {
            t->rot[1] = t->rot[1] + func_00613E30(t, (SeePos *)t->unkC44, t->unkBDA, 0x6AA4, g->turnSide);
        }
#else
        if (g->narrowTurn != 0) {
            t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                t, (SeePos *)t->unkC44, t->unkBDA, 0xE38, 0);
        } else {
            t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                t, (SeePos *)t->unkC44, t->unkBDA, 0x6AA4, g->turnSide);
        }
#endif
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_0023BF20);
        break;
    }
    if (--*(s16 *)t->unkC <= 0) {
        select_actor_state_one_pattern_with_health_weighted_rejection(t);
    }
}

/* Steps through the stagger motion pairs in D_006E0670 until sentinel 0x7FFF, holding on step 2 for a
   difficulty-scaled timer before resuming. */
void GMutant_StaggerSequence(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u16 mot;
    u16 blend;
    s32 next;

    switch (t->act[2]) {
    case 0xFF:
        *(s16 *)t->unk10 =
            sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = Thing_GetHeldObject(t);
        g->partner = D_0023BF24;
        if (t->act[2] == 0) {
            func_00659BF0(t);
        }
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        g->motionSeq = D_006E0670;
        mot = *g->motionSeq++;
        blend = *g->motionSeq++;
        func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            mot = *g->motionSeq++;
            t->act[2]++;
            blend = *g->motionSeq++;
            func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    case 2:
        D_0023BF2C = tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0 && D_0023BF2C > 0) {
            t->act[2]++;
            mot = *g->motionSeq++;
            if (t->unkC94 & 0x20) {
                g->cueValue = 50;
                g->burstTicks = 20 / D_0023BF7C;
            }
            blend = *g->motionSeq++;
            func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    default:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            next = *g->motionSeq++;
            if (next == 0x7FFF) {
                func_00658520(t);
                return;
            }
            t->act[2]++;
            blend = *g->motionSeq++;
            func_00658760(t, next, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    }
}
