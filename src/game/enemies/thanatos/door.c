/* BOTH GAMES | game > enemies > thanatos > door.c */
/* Action 9, step 0 room-entry door breakthrough and spawn placement for the File 1 Thanatos Tyrant (type 43). */

#include "thanatos_door.h"
extern u16 gOptionsScenario[];

/* Places Thanatos at its room-entry door or spawn spot, waits out the door interaction timer, plays breakthrough motion
   0x12, and resets its room entry state once the animation completes.
   File 2 skips the flag 0x50 in scenarios 21 to 23.
   Both games. */
void Thanatos_StepDoorBreakthrough(Thing *t) {
    s32 door;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->act[3] = 0;
        t->visible = 1;
        t->castsShadow = 1;
        t->doorPending = 0;
        t->doorAction = 0;
        door = D_0071A054[t->set].v;
#ifdef VERSION_F2
        if (!(gOptionsScenario[0] >= 21 && gOptionsScenario[0] <= 23)) { /* File 2 skips it in scenarios 21 to 23 */
            PlayerFlag_Put(0x50, 1, 0);
        }
#else
        PlayerFlag_Put(0x50, 1, 0);
#endif
        if ((u8)door < 16) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, door, t);
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)door)) {
            case 2:
            case 3:
            case 4:
                t->timer0 = 90 / gFrameStep;
                func_006C4300(t, 0, 0, 0.0f, 0.0f);
                break;
            case 5:
            case 6:
                t->timer0 = 1;
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, door);
                break;
            case 1:
                t->timer0 = 1;
                break;
            }
        } else {
            t->timer1 = 120 / gFrameStep;
            switch ((u8)Thanatos_PlaceAtRoomEntry(t, door)) {
            case 0:
                t->act[1] = 2;
                t->act[2] = 0;
                t->act[3] = 0;
                func_006C4300(t, 3, 0, 0.0f, 0.0f);
                return;
            case 1:
                t->act[1] = 1;
                t->act[2] = 0;
                t->act[3] = 0;
                func_006C4300(t, 6, 0, 0.0f, 0.0f);
                return;
            default:
                t->act[1] = 2;
                t->act[2] = 0;
                t->act[3] = 0;
                func_006C4300(t, 3, 0, 0.0f, 0.0f);
                break;
            }
        }
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2]++;
            func_006C4300(t, 0x12, 0, 0.0f, 10.0f);
        }
        t->unkC82 = 1;
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) != 0) {
            func_006C4410(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
}
