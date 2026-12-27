/* BOTH GAMES | game > enemies > scissortail > reactions.c */
/* Knockback, wall-launch, and falling death reactions shared by both games for the scissortail (type 36). */

#include "scissortail.h"

#pragma opt_propagation off /* match: loads 20 and 7.0f in the original register order before dividing by frame rate. */

Vec3 D_006DE710 __attribute__((aligned(8))) = { 0.0f, 60.0f, -12.0f };

/* Launches off its wall normal in motion 0x22, tilts downward into motion 0x23, and falls vertically onto floorY
   before entering action 4.
   Both games. */
void Scissortail_LaunchOffWall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x22);
        {
            s32 frames = 20;
            f32 k = 7.0f;

            t->timer0 = frames / gFrameStep;
            Vec3_Scale(t->forward, scis->surfaceNormal, k * (u32)gFrameStep);
        }
        t->accel[1] = 1.0f;
        t->forward[1] = 0.0f;
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, t->forward);
        if (--t->timer0 > 0) {
            scis->surfaceNormal[1] -= D_00239D7C;
            flvecNormalize(scis->surfaceNormal);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(scis->alignment, scis->surfaceNormal, 1);
        } else if (t->timer0 == 0) {
            t->forward[2] = 0.0f;
            t->forward[0] = 0.0f;
            scis->surfaceNormal[1] = -2.0f;
            flvecNormalize(scis->surfaceNormal);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(scis->alignment, scis->surfaceNormal, 1);
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 1;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x23);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->unkC40 = t->pos[1] - scis->floorY;
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->unkBA3 = 0;
            Char_BounceHeadingOffWall(t, scis->surfaceNormal);
            derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(
                t, t->unkC40, t->forward[1]);
        }
        break;
    case 2:
        t->noFloor = 1;
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (--t->timer1 < 0) {
            t->pos[1] = scis->floorY;
            Scissortail_SetAction(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}
#pragma opt_propagation reset

/* Knocked away from t->partner in motion 0x24: steps horizontally at 10 units per frame for 9 frames, then drops
   straight to floorY and enters action 4.
   Both games. */
void Scissortail_KnockbackAndFall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    Thing *src = t->partner;
    Vec3 dir;
    f32 len;

    if (src == NULL) {
        return;
    }
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)src->kind);
        PointToPoint(&dir.x, t->pos, src->pos);
        dir.y = 0.0f;
        len = flvecCalcLength(&dir.x);
        if (len != 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, 10.0f / len);
        } else {
            dir.z = 0.0f;
            dir.x = 0.0f;
        }
        *(Vec3 *)t->forward = dir;
        t->timer0 = 10;
        t->unkC40 = t->pos[1] - scis->floorY;
        if (t->unkC40 <= 0.0f) {
            t->unkC40 = D_00239E14;
        }
        derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(t, t->unkC40, 0.0f);
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x24);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        if (--t->timer0 > 0) {
            func_003404F0(t->pos, t->pos, t->forward);
        } else {
            t->pos[1] += t->forward[1];
        }
        if (--t->timer1 < 0) {
            t->pos[1] = scis->floorY;
            Scissortail_SetAction(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Offsets the scissortail from t->partner along D_006DE710, travels 150 units away over its fall duration in motion
   0x24, and enters action 4 on landing.
   Both games. */
void Scissortail_StepBackAndFall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    Vec3 dir;
    Vec3 ofs = D_006DE710;
    Thing *src = t->partner;
    f32 len;

    if (src == NULL) {
        return;
    }
    t->noFloor = 1;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)src->kind);
#ifdef VERSION_F2
        flvecRotY(&ofs.x, D_00239D30 * (s32)(u16)t->rot[1] / 65536.0f);
#else
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
#endif
        func_003404F0(t->pos, t->pos, &ofs.x);
        PointToPoint(&dir.x, t->pos, src->pos);
        t->unkC40 = t->pos[1] - scis->floorY;
        if (t->unkC40 <= 0.0f) {
            t->unkC40 = D_00239E14;
        }
        derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(t, t->unkC40, 0.0f);
        dir.y = 0.0f;
        len = flvecCalcLength(&dir.x);
        if (len != 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, (150.0f / t->timer1) / len);
            t->forward[0] = dir.x;
            t->forward[2] = dir.z;
        } else {
            t->forward[2] = 0.0f;
            t->forward[0] = 0.0f;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x24);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, t->forward);
        if (--t->timer1 < 0) {
            t->pos[1] = scis->floorY;
            Scissortail_SetAction(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Plays surface-turn or flip motions and restores the queued step and alignment quaternion.
   Both games. */
// src: BEHAVIOUR (surface alignment turn)
void Scissortail_StepSurfaceTurn(Thing *t) {
    ScissortailWork *sw = (ScissortailWork *)t;

    t->noFloor = 1;
    t->moveFlags |= 5;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xA);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xB);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xA);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            map_signed_response_kind_to_motion8_9_or_zero_and_activate(t, (s8)t->act[1]);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(
                sw->alignment, sw->surfaceNormal, (s8)t->posture);
            memset(t->rootMove, 0, sizeof(t->rootMove));
            snap_actor_to_support((DrawObjFull *)t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            map_signed_response_kind_to_motion8_9_or_zero_and_activate(t, (s8)t->act[1]);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(
                sw->alignment, sw->surfaceNormal, (s8)t->posture);
            memset(t->rootMove, 0, sizeof(t->rootMove));
            t->tellOthers = 7;
        }
        break;
    case 0xA:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xD);
        break;
    case 0xB:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xF);
        break;
    case 0xC:
        t->act[2] = 5;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xD);
        break;
    case 0x14:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xC);
        break;
    case 0x15:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xE);
        break;
    case 0x16:
        t->act[2] = 5;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xC);
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}
