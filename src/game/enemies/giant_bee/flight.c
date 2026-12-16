/* BOTH GAMES | game > enemies > giant bee > flight.c */
/* Giant bee (type 6): shared swoop, hover-and-go and diving sting actions. */

#include "vu0.h"
#include "giant_bee.h"

/* Action 1, step 11. Swoops toward its target, bobs in place, then arcs forward into step 4 or 14. */
void GiantBee_SwoopAndBob(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 off;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->spin[1] = t->timer0;
        t->timer2 = 16;
        t->accel[2] = 20.0f / (f32)t->timer2;
        bee->swoop = D_006FC1F8;
        t->accel[1] = -((f32)((random_number(1) % 5) * 2 + 10) / 10.0f);
        bee->swoopTimer = 6;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        /* fallthrough */
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        turn_actor_6c_toward_fixed_point_for_variant_one_or_cached_bearing_candidate(t);
        integrate_actor_6c_rotated_oscillating_local_displacement_candidate(t);
        if (--t->timer2 <= 0) {
            t->act[2]++;
            t->timer2 = 8;
            t->accel[2] = bee->swoop.z / (f32)t->timer2;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        turn_actor_6c_toward_fixed_point_for_variant_one_or_cached_bearing_candidate(t);
        integrate_actor_6c_rotated_oscillating_local_displacement_candidate(t);
        if (t->floorKind != 0xFF) {
            if (t->pos[1] < bee->floorY) {
                t->pos[1] = bee->floorY;
            }
        }
        if (--t->timer2 <= 0) {
            t->act[2]++;
            func_006998C0(t, 0, t->unk_4);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        turn_actor_6c_toward_fixed_point_for_variant_one_or_cached_bearing_candidate(t);
        func_006998C0(t, 1, t->unk_4);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer2 = 60;
            t->accel[2] = 0.0f;
            t->accel[1] = 90.0f / (f32)t->timer2;
            t->spin[1] = t->rot[1];
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        turn_actor_6c_toward_fixed_point_for_variant_one_or_cached_bearing_candidate(t);
        func_006998C0(t, 1, t->unk_4);
        t->accel[2] += t->accel[1];
        if (!(t->accel[2] < 90.0f)) {
            t->accel[2] = 90.0f;
        }
        func_003405D0(&off.x, &D_006FC1F8.x, func_003400C0((s16)(65536.0f * t->accel[2] / 360.0f + 0.5f) & 0xFFFF));
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->spin[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        if (--t->timer2 <= 0) {
            if (t->unk_4 == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0xE);
            } else {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
            }
        }
        break;
    }
}

/* Action 1, step 15. Brakes to a hover, waits out timer1, then accelerates back into step 11. */
void GiantBee_GlideStopAndGo(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 off;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->spin[1] = t->timer0;
        t->timer2 = 30;
        bee->swoop = D_006FC1F8;
        t->accel[2] = D_006FC200[0] / (f32)t->timer2;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        /* fallthrough */
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        bee->swoop.z -= t->accel[2];
        if (bee->swoop.z <= 0.0f) {
            bee->swoop.z = 0.0f;
        }
        off = bee->swoop;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->spin[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        if (--t->timer2 <= 0) {
            t->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer2 = 30;
            bee->swoop.z = 0.0f;
            t->spin[1] = t->rot[1];
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!((bee->swoop.z += t->accel[2]) < D_006FC200[0])) {
            bee->swoop.z = D_006FC200[0];
        }
        off = bee->swoop;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->spin[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        if (--t->timer2 <= 0) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0xB);
        }
        break;
    }
}

/* Action 2, step 1. Rises briefly while aiming, then dives forward for 40 frames with contact 0x81. */
void GiantBee_StingDive(Thing *t) {
    Thing *target = t->target;
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 off;

    t->posture = 3;
    t->noFloor = 1;
    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 15;
        t->accel[1] = 2.0f;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 8, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        t->pos[1] += t->accel[1];
        t->rot[1] += S16_ClampAbs(t->targetAngle, 0x800);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            bee->swoop.x = 0.0f;
            bee->swoop.y = 0.0f;
            bee->swoop.z = 0.0f;
            t->accel[0] = 0.0f;
            t->accel[1] = D_00239E48;
            t->accel[2] = D_00239D4C;
            bee->swoopTimer = 40;
            t->timer0 = 40;
            t->timer1 = bee->swoopTimer / 2;
            t->timer2 = bee->swoopTimer / 4;
            t->contactFlags &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x81, 1);
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x18, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        t->moveFlags |= 4;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(&bee->swoop.x, &bee->swoop.x, t->accel);
        if (bee->swoop.z <= D_006FC200[0]) {
            bee->swoop.z = D_006FC200[0];
        }
        off = bee->swoop;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[1] += off.y;
        t->pos[2] += off.z;
        if (--t->timer1 <= 0) {
            t->timer1 = bee->swoopTimer / 2;
            t->accel[0] = -t->accel[0];
            t->accel[2] = -t->accel[2];
        }
        if (--t->timer2 <= 0) {
            t->timer2 = bee->swoopTimer / 2;
            t->accel[1] = -t->accel[1];
        }
        if (--t->timer0 <= 0) {
            t->contactFlags |= 1;
            select_actor_6c_primary_one_variant_default_four_or_e_candidate(t);
        }
        break;
    }
}

