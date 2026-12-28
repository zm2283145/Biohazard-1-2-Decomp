// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_door_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* The alpha hunter, MA-124 (enemy type 22): coming into the room by a door.

   When the game runs it: every frame the hunter is in action 7 (coming in), step 3. Timers count frames, 30 a
   second in play. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "alpha_hunter_door_f2.h"
#include "alpha_hunter_door_f2_names.h"

/* Puts the hunter a little back from the spot in front of the door, facing it. */
#define STAND_BEFORE_DOOR()                                                    \
    t->rot[1] = t->standHeading;                                               \
    back = gHunterDoorWaitOffset;                                                         \
    flvecRotY(&back, 6.2831855f * (s32)(u16)t->rot[1] / 65536.0f);             \
    func_003404F0(t->standPos, t->standPos, (f32 *)&back);                          \
    *(Vec3 *)t->pos = *(Vec3 *)t->standPos

void AlphaHunter_AppearAtStoredPlace();
void AlphaHunter_ComeThroughDoor();
void AlphaHunter_ComeThroughDoorB(Enemy *t);
void AlphaHunter_EntranceStep2F2();

void (*D_0071CFC0[4])() = {
    AlphaHunter_ComeThroughDoorB,
    AlphaHunter_AppearAtStoredPlace,
    AlphaHunter_EntranceStep2F2,
    AlphaHunter_ComeThroughDoor,
};

/* The hidden and appearance steps copy just XYZ before rotating these. */
Vec3 gHunterDoorWaitOffset = { 0.0f, 0.0f, -25.0f };

Vec3 gHunterDoorStep = { 0.0f, 0.0f, 4.0f };

/* Action 7 (coming in), step 3, in File 2: the hunter comes into the room by the door of its enemy set. What the
   player sees: the hunter waiting at a door, the door opening, and the hunter walking through. All the while walls do
   not stop it, it keeps the floor, nothing can hit it and its motion's move is unscaled (move switches 0xF), and
   players' aim and partners skip it. The door asks for an action (a number the room's door zone gives when it is
   triggered); the switch on the door has a state (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate). What each number stands for in the game is not
   known yet beyond what it leads to here.

   Pieces:
     0      stand before the door (for an entry that is not a door, at its pose place, and trigger the zone 120 game
            units ahead); then by the door's action: 0 wait; 7 walk in (piece 11); 26 or 41, by the switch's state:
            1 or 6 walk in, 5 piece 3, 4 piece 5, else piece 7; 1-6, 39 or 40 piece 7
     1, 2   (another step sends it here) set the switch up from the zone, walk (motion 1) for 50 frames (1.7
            seconds), then idle or roam
     3, 4   stand (motion 0) until the switch's state is 1 or 6 (walk in) or 4 (piece 5)
     5, 6   stand for 30 frames (1 second) while the door's model plays its opening, then walk in
     7, 8   stand and take part in hits and collision; each frame start the door again, until the switch's state is 1
            or 6 or the door asks for action 7; then out of hits and collision again, piece 9
     9, 10  when the motion ends, stand for 30 frames (1 second), then walk in
     11, 12 walk through (motion 0x13), moving forward a fixed step a frame (gHunterDoorStep) until frame 56 of the
            motion, taking part in hits and collision; at its end idle or roam

   Code note: the door's number is kept twice, as a small number for most calls and as a full-size one for
   dispatch_interaction_update_mode_zero_through_five_adapter_candidate and resolve_interaction_pose_through_two_id_banks_candidate, as the original does, so it rebuilds exactly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        t->visible = 1; /* drawn */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        place = door = D_0071A054[t->set].v;
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(door, &kind, &room, &bit) == 0) {
            return;
        }
        if (kind != 0) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, place, (DrawObjFull *)t);
            STAND_BEFORE_DOOR();
        } else {
            if (resolve_interaction_pose_through_two_id_banks_candidate(place, (DrawObjFull *)t, (Vec3 *)t->standPos, &t->standHeading, 0) == 0) {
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
        t->act[2]++; /* on to the next piece */
        t->timer1 = 50;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 1);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate((s32)t, D_0071A054[t->set].v);
        return;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        return;
    case 3:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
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
        t->act[2]++; /* on to the next piece */
        t->timer1 = 30;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        Actor_StartDoorModelProgram(t, t->doorModel);
        return;
    case 6:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 7:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->contactFlags &= ~1;
        return;
    case 8:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->doorPending = 0;
        t->doorAction = 0;
        place = door = D_0071A054[t->set].v;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, place, (DrawObjFull *)t);
        STAND_BEFORE_DOOR();
        status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)door);
        if (status == 1 || status == 6) {
            t->act[2]++; /* on to the next piece */
            t->contactFlags |= 1;
            return;
        }
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 7:
                t->act[2]++; /* on to the next piece */
                t->contactFlags |= 1;
                return;
            }
        }
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 30;
            AlphaHunter_ChangeMotionF2(t, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        return;
    case 10:
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 11:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0x13);
        t->contactFlags &= ~1;
        return;
    case 12:
        if (*(f32 *)t->motionTracks <= 56.0f) {
            step = gHunterDoorStep;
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

/* As AlphaHunter_ComeThroughDoor, for a door that is always one of this room.
   Runs as entry 0 of the table that AlphaHunter_RunEntryAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_ComeThroughDoorB(Thing *t) {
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
        t->doorPending = 0;
        t->doorAction = 0;
        place = door = D_0071A054[t->set].v;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, place, (DrawObjFull *)t);
        STAND_BEFORE_DOOR();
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
            step = gHunterDoorStep;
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

/* The action in which it comes into the room: runs the step, without a glide.
   Runs as entry 7 of the table that AlphaHunter_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_RunEntryAction(Thing *t) {
    ((ActorF2 *)t)->unkC4A = 0;
    D_0071CFC0[t->act[1]](t);
}
