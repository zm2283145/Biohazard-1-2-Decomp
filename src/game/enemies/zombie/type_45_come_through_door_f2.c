// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > type_45_come_through_door_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 45: coming in through a door. */

#include "common.h"
#include "type_45_come_through_door_f2.h"

/* Puts the enemy a little back from the spot in front of the door, facing it.
   File 2 only. */
#define STAND_BEFORE_DOOR(by)                                                  \
    t->rot[1] = t->standHeading;                                               \
    back = (by);                                                               \
    flvecRotY(&back, 6.2831855f * (s32)(u16)t->rot[1] / 65536.0f);             \
    func_003404F0(t->standPos, t->standPos, (f32 *)&back);                          \
    *(Vec3 *)t->pos = *(Vec3 *)t->standPos

/* Comes into the room through its door, or at the place the room has for it.
   Runs as entry 2 of the table that dispatch_step_5E7790 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_ComeThroughDoor(Thing *t) {
    u8 kind;
    u8 room;
    u8 bit;
    Vec3 back;
    Vec3 way;
    u8 door;
    s32 place;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x200;
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->castsShadow = 0;
        Enemy45_GoOnWithMotion(t, 0, 0);
        place = door = D_0071A054[t->set].v;
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(door, &kind, &room, &bit) == 0) {
            return;
        }
        if (kind != 0) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, place, (DrawObjFull *)t);
            STAND_BEFORE_DOOR(D_0071CD40);
        } else {
            if (resolve_interaction_pose_through_two_id_banks_candidate(place, (DrawObjFull *)t, (Vec3 *)t->standPos, &t->standHeading, 0) == 0) {
                return;
            }
            STAND_BEFORE_DOOR(D_0071CD40);
            back.x = 0.0f;
            back.y = 0.0f;
            back.z = 120.0f;
            Thing_RotateVector(t, (f32 *)&back, (f32 *)&way);
            func_003404F0((f32 *)&back, t->pos, (f32 *)&way);
            Zone_Trigger(50.0f, (f32 *)&back, (DrawObjFull *)t, 4);
        }
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 0:
                Enemy45_SetStep(t, 1, 0);
                break;
            case 7:
                t->act[2] = 1;
                break;
            case 26:
            case 41:
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)door)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    break;
                case 5:
                    t->act[2] = 3;
                    break;
                case 4:
                    t->act[2] = 5;
                    break;
                default:
                    t->act[2] = 9;
                    break;
                }
                break;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 39:
            case 40:
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)door)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    break;
                case 5:
                    t->act[2] = 7;
                    break;
                case 4:
                default:
                    t->act[2] = 9;
                    break;
                }
                break;
            }
        }
        break;
    case 1:
        t->act[2]++;
        t->timer1 = 0x5A;
        t->visible = 1;
        t->castsShadow = 1;
        Enemy45_GoOnWithMotion(t, 1, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate((s32)t, D_0071A054[t->set].v);
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy45_SetStep(t, 1, 0);
        }
        break;
    case 3:
        t->act[2]++;
        t->visible = 1;
        t->castsShadow = 1;
        Enemy45_GoOnWithMotion(t, 0, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set].v)) {
        case 1:
        case 6:
            t->act[2] = 1;
            break;
        case 4:
            t->act[2]++;
            break;
        case 5:
            break;
        }
        break;
    case 5:
        t->act[2]++;
        t->timer1 = 0x1E;
        t->visible = 1;
        t->castsShadow = 1;
        Enemy45_GoOnWithMotion(t, 0, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Actor_StartDoorModelProgram(t, t->doorModel);
        break;
    case 6:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2] = 3;
        }
        break;
    case 7:
        t->act[2]++;
        t->visible = 1;
        t->castsShadow = 1;
        Enemy45_GoOnWithMotion(t, 0, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 8:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set].v)) {
        case 1:
        case 6:
            t->act[2] = 1;
            break;
        case 5:
            break;
        case 4:
        default:
            t->act[2] = 9;
            break;
        }
        break;
    case 9:
        t->act[2]++;
        t->skipRootMotion = 1;
        t->visible = 1;
        t->castsShadow = 1;
        Enemy45_GoOnWithMotion(t, 5, 0);
        break;
    case 10:
        t->skipRootMotion = 1;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 7;
        }
        break;
    }
}
