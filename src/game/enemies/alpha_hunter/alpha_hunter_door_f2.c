// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_door_f2.c */
#include "common.h"
/* The alpha hunter, MA-124 (enemy type 22): coming into the room by a door. */

#ifdef VERSION_F2
#include "alpha_hunter_door_f2.h"

#define STAND_BEFORE_DOOR()                                                    \
    t->rot[1] = t->standHeading;                                               \
    back = D_0071CFA0;                                                         \
    flvecRotY(&back, 6.2831855f * (s32)(u16)t->rot[1] / 65536.0f);             \
    func_003404F0(t->standPos, t->standPos, (f32 *)&back);                          \
    *(Vec3 *)t->pos = *(Vec3 *)t->standPos

/* The hunter comes into the room by the door of its enemy set: it waits before it while the door is shut, opens it or
   works its switch, and walks through.
   File 2 only. */
/* match: the door's number is kept twice, as a byte for most calls and as an int for
   dispatch_interaction_update_mode_zero_through_five_adapter_candidate and
   resolve_interaction_pose_through_two_id_banks_candidate. */
void AlphaHunter_ComeThroughDoor(Thing *t) {
    u8 kind;
    u8 room;
    u8 bit;
    Vec3 ahead;
    Vec3 way;
    Vec3 back;
    Vec3 step;
    u8 door;
    s32 place;
    s32 status;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        place = door = D_0071A054[t->set].v;
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(door, &kind, &room, &bit) == 0) {
            return;
        }
        if (kind != 0) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, place, (DrawObjFull *)t);
            STAND_BEFORE_DOOR();
        } else {
            if (resolve_interaction_pose_through_two_id_banks_candidate(
                    place, (DrawObjFull *)t, (Vec3 *)t->standPos, &t->standHeading, 0) == 0) {
                return;
            }
            STAND_BEFORE_DOOR();
            ahead.x = 0.0f;
            ahead.y = 0.0f;
            ahead.z = 120.0f;
            Thing_RotateVector(t, (f32 *)&ahead, (f32 *)&way);
            ahead.x = t->pos[0] + way.x;
            ahead.y = t->pos[1] + way.y;
            ahead.z = t->pos[2] + way.z;
            t->doorPending = 0;
            t->doorAction = 0;
            Zone_Trigger(50.0f, (f32 *)&ahead, (DrawObjFull *)t, 4);
        }
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 0:
                return;
            case 7:
                t->act[2] = 11;
                return;
            case 26:
            case 41:
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)door)) {
                case 1:
                case 6:
                    t->act[2] = 11;
                    return;
                case 5:
                    t->act[2] = 3;
                    return;
                case 4:
                    t->act[2] = 5;
                    return;
                default:
                    t->act[2] = 7;
                    return;
                }
                return;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 39:
            case 40:
                t->act[2] = 7;
                return;
            }
        }
        break;
    case 1:
        t->act[2]++;
        t->timer1 = 50;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 1);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate((s32)t, D_0071A054[t->set].v);
        return;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        return;
    case 3:
        t->act[2]++;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        return;
    case 4:
        switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set].v)) {
        case 1:
        case 6:
            t->act[2] = 11;
            break;
        case 4:
            t->act[2] = 5;
            break;
        case 5:
            break;
        }
        break;
    case 5:
        t->act[2]++;
        t->timer1 = 30;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Actor_StartDoorModelProgram(t, t->doorModel);
        return;
    case 6:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 7:
        t->act[2]++;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->contactFlags &= ~1;
        return;
    case 8:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        t->doorPending = 0;
        t->doorAction = 0;
        place = door = D_0071A054[t->set].v;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, place, (DrawObjFull *)t);
        STAND_BEFORE_DOOR();
        status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)door);
        if (status == 1 || status == 6) {
            t->act[2]++;
            t->contactFlags |= 1;
            return;
        }
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 7:
                t->act[2]++;
                t->contactFlags |= 1;
                return;
            }
        }
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = 30;
            AlphaHunter_ChangeMotionF2(t, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        return;
    case 10:
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 11:
        t->act[2]++;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0x13);
        t->contactFlags &= ~1;
        return;
    case 12:
        if (*(f32 *)t->motionTracks <= 56.0f) {
            step = D_0071CFB0;
            flvecRotY(&step, 6.2831855f * (s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] += step.x;
            t->pos[2] += step.z;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            AlphaHunter_StartIdleOrRoam(t);
        }
        return;
    }
}

#endif
