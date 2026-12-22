/* BOTH GAMES | game > player > push and scripted > push_and_scripted.c */
/* Pushing objects, holding and releasing others, scripted walking. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "game.h"
#include "savedtarget.h"
#include "relation.h"
#include "room.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"

/* Two status bits the release routines set: File 1 bits 29 and 17, which File 2 moved to bits 11 and 26. */
#define STATUS_BIT29 VER(0x20000000, 0x800)
#define STATUS_BIT17 VER(0x20000, 0x4000000)

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void TimedText_ShowMode2For60(s32 id);

/* The members of a routed actor that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xCE2, 0xCEA)];
    u8 unkCE2;
} RouteView;
void Char_RunAction(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o);
s32 route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(DrawObjFull *o);

/* A room grid object (one the players push). */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[7];
    f32 pos[3];         /* 0x08 */
    u8 unk14[VER(0x24, 0x20) - 0x14];
    u32 flags;          /* 0x24 / 0x20 */
#ifdef VERSION_F2
    u8 unk24[0x2C - 0x24];
#endif
    u32 unk28;          /* 0x28 / 0x2C */
    u8 unk2C[VER(0x3C - 0x2C, 0x40 - 0x30)];   /* File 2's records are 0x40 bytes */
} RoomGridObject;

extern u8 D_006DC188[];
extern u8 D_006DC190[];
extern u8 D_006DC130[];
extern u8 D_006DC3B0[];
extern u8 D_006DC3B8[];
extern u8 D_006DC270[];
extern u8 D_006DC220[];
extern u8 D_006DC378[];
extern RoomGridObject gRoomObjects[];
extern u8 D_006DC388[];
extern u8 D_006DC368[];
extern u8 D_006DC360[];
extern u8 D_006DC370[];
extern u8 D_006DC390[];
extern u8 D_006DC3A0[];
extern u8 D_006DC118[];
extern u8 D_006DC138[];
extern u8 D_006DC1F0[];
extern u8 D_006DC200[];
extern u8 D_006DC120[];
extern u8 D_006DC140[];
extern u8 D_006DC1D0[];
extern u8 D_006DC110[];
extern f32 D_006E78F4[][4];
extern u8 D_0023AC48;
extern u8 D_0023AC50;
extern u8 D_006DC4D0[];
extern u8 D_0023AC58;
extern u8 D_006DC4B0[];
extern u8 D_006DC440[];
extern u8 D_006DC448[];
extern u8 D_006DC450[];
extern u8 D_006DC410[];
extern u8 D_006DC418[];
extern u8 D_006DC428[];
extern u8 D_006DC430[];
extern s32 D_00389660[];
extern u8 D_006DC148[];
extern u8 D_006DC150[];
s32 Char_TakeMotionChange(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Actor_QueueDoorReaction(DrawObjFull *o);
void Door_EndInteractionAdapter(void *o);
void func_00540750(DrawObjFull *o);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void decay_room_grid_object_request_and_clear_transition_direction_candidate(u8 slot);
void publish_room_grid_object_center(u8 slot);
s32 get_room_grid_object_type_param5(u8 slot);
void request_bank2_sound_unremapped(f32 *pos, s32 bank, s32 tag);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Player_StartYawModelTask(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag(u8 a, s32 b);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_matching_category_three_callback_phase_seven_candidate(DrawObjFull *o);
#ifdef VERSION_F2
void Job_SendOwnKind3ToStep7(DrawObjFull *o); /* File 2's copy of the routine above */
#endif
u8 classify_rotated_side_offset_forward_probe_surface_bits_candidate(DrawObjFull *o, s16 angle);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 id);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
void consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 id, s32 a);
#ifdef VERSION_F2
/* File 2's own name for this. */
#define Player_StartZModelTask start_door_slide_along_z_task
#endif
void Player_StartZModelTask(DrawObjFull *o, u8 a, s32 b);

DrawObjFull *Char_GetLinked(DrawObjFull *o);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(s32 unused, u8 n);
extern u8 D_006DC2D8[];

extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;

/* Returns 0.
   File 1 only. */
s32 func_005F7770(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F7780(void) {
    return 0;
}

/* In its third step an actor either gains 15 on its gauge (up to 100) and says line 0x16, or loses the gauge and
   says line 0x17, on a coin flip; returns 1 when the zone and idle check ends the state at once.
   File 1 only. */
s32 roll_gauge_boost_or_reset(DrawObjFull *o) {
    u8 boost;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 3:
        boost = !(random_number(1) & 1);
        if (boost) {
            o->critChance += 15.0f;
            if (o->critChance > 100.0f) {
                o->critChance = 100.0f;
            }
        } else {
            o->critChance = 0.0f;
        }
        if (boost) {
            TimedText_ShowMode2For60(0x16);
        } else {
            TimedText_ShowMode2For60(0x17);
        }
        break;
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F7CA0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F7CE0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F7D20(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F7D60(void) {
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Moves the character through phases 2 to 4: leaves phase 2 on button 0x80 or once the stick's y is above -0x40, ends
   phase 3 at frame 10 of the second motion, and in phase 4 starts action 1 as soon as a direction is pressed. Returns 1
   when it started the action or the zone check handled the character.
   File 1 only. */
s32 route_actor_by_stick(DrawObjFull *o) {
    RouteView *v = (RouteView *)o;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if ((o->ctrl.cur & 0x80) || o->ctrl.ly > -0x40) {
            o->act[2] = 3;
        }
        break;
    case 3:
        if (!(*(f32 *)&o->unk204[0] < 10.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 4:
        if (o->ctrl.cur & 0xF) {
            v->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F7E80(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F7EC0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* In phases 0xA and 0xB turns the character by the left and right buttons (bits 8 and 4) and ends the phase when a held
   button is released; returns 1 when the zone check already handled the character.
   File 1 only. */
s32 steer_actor_yaw(DrawObjFull *o) {
    s16 step = 0x16C;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 0xA:
    case 0xB:
        step *= (gOptions.halfRate != 0 ? 2 : 1);
        if (o->ctrl.cur & 8) {
            o->unk92 -= step;
        }
        if (o->ctrl.cur & 4) {
            o->unk92 += step;
        }
        if (!(o->ctrl.cur & 0x10) || !(o->ctrl.cur & 0x440)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Ends a held action whose count reaches the character's limit or whose control is let go; in sub-step 5, below the
   limit, lets o walk off once the motion allows it.
   Both games. */
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o) {
    u8 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if ((u32)o->virus >= gVirusMax[o->character]) {
            o->act[2] = 0xFF;
        } else if (!(o->ctrl.cur & 0x10)) {
            o->act[2] = 0xFF;
        }
        break;
    case 5:
        if ((u32)o->virus < gVirusMax[o->character]) {
            f = o->motionPassed;
            if ((f & 0x80) && (f & 0x40)) {
                o->motionPassed = f | 0x20;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_RunAction(o);
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* When control 0x10 or 0x440 is let go, ends the held action: from sub-step 2 with its closing motion, from sub-step
   3 with step 0xF.
   File 1 only. */
s32 route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[2] = 5;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F81F0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F8230(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* In step 4, letting go of button 0x10 ends the state (step 0xFF). A player's zone and idle checks come first;
   returns 1 when those started an action.
   Both games. */
/* match: a one-case switch for the original's branch over the return */
s32 end_actor_phase4_when_f80_bit10_released_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if (!(o->ctrl.cur & 0x10)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action.
   File 1 only. */
s32 actor_category_zero_transition_predicate_candidate_005F82E0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Goes to a door's spot, plays motion D_006DC110 and starts the door's model at the frame the door type's row gives,
   then goes on to step 0x70.
   Both games. File 2 also sends the actor's state when a motion change cuts it short. */
/* match: the two blend values come from a two-label switch (the original tests 0x201C, then 0x201B, and shares the
   -10.0 call). */
void align_actor_then_play_descriptor2d3(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
#ifdef VERSION_F2
        serialize_actor_state_message_candidate(o, 1);   /* File 2 also sends its new state */
#endif
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC110);
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 2.0f, D_006DC110);
            break;
        }
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F4[o->doorAction][(u8)o->motionGroup],
                1.0f)) {
            Player_StartYawModelTask(o, o->doorModel, 1);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x70;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->standPos[0] = o->pos[0];
            o->standPos[2] = o->pos[2];
            o->standHeading = o->unk92;
        }
        break;
    }
}

/* Plays motion D_006DC118 with the door's model moving along and the top flag of the item in hand's object set, then
   turns half round and goes on to step 0x6D. Our player logs event 0x10.
   File 1 only. */
void play_resource_flagged_descriptor2d5(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    o->status |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        set_resource_instance_high_flag(o->handItem, 0);
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0x10, 0, 0);
        }
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC118);
        activate_actor_animation_track_banks(o);
        Player_StartYawModelTask(o, o->doorModel, 4);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x6D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->unk92 += -0x8000;
            serialize_actor_state_message_candidate(o, 1);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC138);
        }
        break;
    }
}

/* Plays motion D_006DC120 with the door's model moving along and the top flag of the item in hand's object cleared,
   turns half round with motion D_006DC140 and stands.
   Both games. File 2 uses other status bits and also clears our player's stick angle at the end. */
void play_resource_release_descriptors2d7_26e(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->status |= STATUS_BIT29;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->status |= STATUS_BIT17;
        set_resource_instance_high_flag(o->handItem, 1);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC120);
        Player_StartYawModelTask(o, o->doorModel, 5);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC140);
        o->unk92 += -0x8000;
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        VER(request_matching_category_three_callback_phase_seven_candidate, Job_SendOwnKind3ToStep7)(o);
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
#ifdef VERSION_F2
            o->cutStick = 0;   /* File 2 also forgets the stick angle */
#endif
        }
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Puts o at the door's spot and heading at once and holds motion D_006DC130 there.
   Both games. File 2 also sends the actor's state when a motion change cuts it short. */
void snap_saved_target_and_loop_descriptor2d4(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
#ifdef VERSION_F2
        serialize_actor_state_message_candidate(o, 1);   /* File 2 also sends its new state */
#endif
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->pos[0] = o->standPos[0];
        o->pos[2] = o->standPos[2];
        o->unk92 = o->standHeading;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC130);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Waits 30 frames, then plays motion D_006DC148 with the top flag of the item in hand's object cleared and a sound
   at frame 16, and stands. Our player logs event 0x11.
   Both games. File 2 uses other status bits and also clears our player's stick angle at the end. */
void delay_resource_release(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->status |= STATUS_BIT29;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->status |= STATUS_BIT17;
        o->timer0 = gOptions.halfRate ? 0xFU : 0x1EU;
        set_resource_instance_high_flag(o->handItem, 1);
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0x11, 0, 0);
        }
    case 1:
        if (o->timer0 != 0) {
            o->timer0--;
            tick_actor_animation_tracks_candidate(o, 1.0f);
        } else {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC148);
            request_class0_actor_sound(o, 1);
        }
        break;
    case 2:
        if (!(o->unk1E4 < 40.0f)) {
            o->moveFlags &= ~1;
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 1, 16.0f, o->motionSpeed)) {
            o->contactFlags &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x7A, 0);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->moveFlags &= ~1;
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
#ifdef VERSION_F2
            o->cutStick = 0;   /* File 2 also forgets the stick angle */
#endif
        }
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Goes to a door's spot, starts the door's model and the motion of step 0x71 or 0x72, then stands. File 2 blends
   the motion of 0x201B and 0x201C in from 16 frames back for character type 2 and 8 for the others.
   Both games. */
/* match: k is left unset for the other values of act[1] (the original reads an unset register there too). */
void align_states71_72(DrawObjFull *o) {
    u16 k;

    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2C;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x71:
            k = 0;
            Player_StartZModelTask(o, o->doorModel, 0);
            break;
        case 0x72:
            k = 1;
            Player_StartYawModelTask(o, o->doorModel, 0);
            break;
        }
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
#ifdef VERSION_F2
            /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
            Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, D_006DC150 + k * 8);
#else
            Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC150 + k * 8);
#endif
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC150 + k * 8);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Steps 0x77 to 0x79 of action 1: holds the moving motion D_006DC188 going straight on (0x77) or turning one way or
   the other (0x78, 0x79); interrupted, it goes to step 0x74.
   File 1 only. */
void steer_states77_78_79(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x77:
        break;
    case 0x78:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x79:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x2E;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        if (o->motion != 0x2DE) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* As steer_states77_78_79, for steps 0x7A to 0x7C and motion D_006DC190.
   File 1 only. */
void steer_states7a_7b_7c(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    case 0x7C:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x2F;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        if (o->motion != 0x2DF) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC190);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Goes to a spot, plays motion D_006DC1D0 without a shadow and goes on to step 0x81.
   File 2 sets status bit 0x2000 instead, and blends the motion in from 16 frames back for character type 2 and 8
   for the others.
   Both games. */
void align_then_play_descriptor399(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->motionKind = 0x31;
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, D_006DC1D0);
#else
        Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC1D0);
#endif
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Plays motions D_006DC1F0 and D_006DC200 without a shadow, then stands.
   Both games. */
void play_descriptors39c_39e_clear_mask2(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC1F0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 5;
        }
        break;
    case 5:
        o->moveFlags &= ~2;
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC200);
        activate_actor_animation_track_banks(o);
        break;
    case 6:
        o->moveFlags &= ~2;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->moveFlags &= ~2;
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

#ifdef VERSION_F2
u8 func_00559050(DrawObjFull *o, s16 angle);
#endif

/* Moves sideways (step 0x82 to one side, others to the other) without a shadow; what the probe to that side finds
   stops the movement or sends o on to step 0x80.
   File 2 asks its own copy of the side probe, which can also answer 4, and stops for descriptor 0x311 too.
   Both games. */
void play_side_motion_and_classify_collision(DrawObjFull *o) {
    s32 angle;

    o->moveFlags |= 0x17;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC1D0 + (o->act[1] == 0x82 ? 2 : 3) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        angle = o->act[1] == 0x82 ? 0xC000 : 0x4000;
#ifdef VERSION_F2
        switch (func_00559050(o, angle)) { /* File 2's own copy of the probe */
#else
        switch (classify_rotated_side_offset_forward_probe_surface_bits_candidate(o, angle)) {
#endif
        case 0:
            break;
#ifdef VERSION_F2
        case 4:
            break;
#endif
        case 1:
        case 3:
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        case 2:
            if (lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x304)
#ifdef VERSION_F2
                || lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x311) /* File 2 also stops for 0x311 */
#endif
                ) {
                o->unk4E4[0] = 0;
                o->unk4E4[1] = 0;
                o->unk4E4[2] = 0;
            } else {
                o->act[0] = 1;
                o->act[1] = 0x80;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        }
        break;
    }
}

extern u8 D_006DC220[];
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

/* Starts an interaction at a door: walks to its spot (unless within 40), plays the entry motion (one for door type
   0x18 and one for the others) while sliding back onto the spot over 20 frames (10 at half rate), then goes on to
   step 0x89.
   File 2 starts the walk again on a motion change, starts the door motion with a blend of -16 or -8, and tells others when it moves on to action 0x89.
   Both games. */
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o) {
    u8 base;
    f32 nf;

    base = o->doorAction == 0x18 ? 0 : 5;
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
#ifdef VERSION_F2
        o->act[2] = 0; /* File 2 starts the walk again */
#else
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
#endif
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(20.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f), D_006DC220 + base * 8);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x89;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        serialize_actor_state_message_candidate(o, 1);
#endif
        break;
    case 4:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Ends an interaction and holds its waiting motion, one for door type 0x18 and one for the others.
   In File 2 a motion change of 1 restarts the step and 2 gives up, starting motion 0x2050 with no blend.
   Both games. */
void finish_interaction_then_loop_ab9_pair(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5;
    o->moveFlags |= 0x1F;
#ifdef VERSION_F2
    /* File 2: 1 restarts the step, 2 gives up on it as File 1 does. */
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
#else
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
#endif
    Door_EndInteractionAdapter(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 1) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Leaves the zone it was using, plays the second motion of finish_interaction_then_loop_ab9_pair's two sets and
   stands.
   Both games. */
void clear_interaction_flags_play_ab9_pair(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5;
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        func_00540750(o);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 2) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Holds the third motion of the same two sets.
   Both games. */
void loop_ab9_pair_descriptor_plus_three(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5;
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 3) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays the fourth motion of the same two sets, then stands.
   Both games. */
void play_ab9_pair_descriptor_plus_four(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5;
    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays motion D_0023AC48, then stands.
   Both games. */
void func_005FABC0(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, &D_0023AC48);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Walks to the door spot, then plays the motion for the alignment and starts the next state.
   File 1 only. */
/* match: with the motion last in Char_StartMotionRef's declaration (as here), the float arguments are evaluated
   before the table index. */
void align_states8e_8f(DrawObjFull *o) {
    u16 base;
    u16 extra;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        base = o->act[1] == 0x8E ? 0 : 5;
        extra = o->condition == 2 ? 3 : 0;
        base += extra;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + base * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0x8E ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Ends an interaction and holds a motion for 3600 frames, then goes from step 0x90 to 0x94, or from 0x91 to 0x95.
   File 1 only. */
/* match: Char_StartMotionRef is declared with the motion last, so the float arguments are evaluated before the table
   index. */
void complete_interaction_and_wait_timed(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
#ifdef VERSION_F2
    o->flags |= 0x100;
    /* File 2: 1 restarts the step, 2 gives up on it as File 1 does. */
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
#else
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
#endif
    Actor_QueueDoorReaction(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->timer0 = gOptions.halfRate ? 0x708U : 0xE10U;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + (u16)(o->act[1] == 0x90 ? 1 : 6) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (o->timer0 != 0) {
            o->timer0--;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (o->timer0 == 0) {
                o->act[0] = 1;
                o->act[1] = o->act[1] == 0x90 ? 0x94 : 0x95;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        }
        break;
    }
}

/* Releases a paired actor: plays the release motion and clears the hold flag on both characters.
   Both games. */
void Char_StepReleasePair(DrawObjFull *o) {
    DrawObjFull *link;

    link = Char_GetLinked(o);
    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    o->moveFlags |= 0x4000;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16;
        o->status |= VER(0x80000, 0x8000000);
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        if (link != NULL && link->type == 1) {
            link->status &= ~VER(0x80000, 0x8000000);
        }
        if (o->act[1] == 0xDD) {
            switch (o->doorAction) {
            case 0x1A:
            case 0x1F:
            case 0x20:
            case 0x29:
            case 0x2F:
            case 0x30:
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate((s32)o, o->doorId);
                break;
            }
        }
    case 1:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        o->status |= VER(0x80000, 0x8000000);
        break;
    case 2:
        o->status |= VER(0x80000, 0x8000000);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->status &= ~VER(0x80000, 0x8000000);
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 0xFF:
    case 0x46:
        o->act[2] = 0x47;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        o->status &= ~VER(0x80000, 0x8000000);
        if (link != NULL && link->type == 1) {
            link->status &= ~VER(0x80000, 0x8000000);
        }
        break;
    case 0x47:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 0x48:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

extern u16 D_0038968C[];
extern u8 D_006DC328[];
#ifdef VERSION_F2
extern u8 D_0071DE40[]; /* File 2: the table D_006DC328 is entry 1 of */
#endif
#ifdef VERSION_F2
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s16 dmg, s32 a);
#else
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
#endif

/* Gets up after a partner's help: a dying character (status 8) becomes danger and, at 0 health, gets 10 to 19 back;
   the local player counts it in D_0038968C and logs event 0xE with the helper's character. Then plays the motion
   D_006DC328 of action 0x3B and returns to the idle state.
   File 2 clears other status bits, logs the revived character's own code, can hold the camera longer, and picks
   entry 8 or 1 of its motion table.
   Both games. */
void Char_StepGetRevived(DrawObjFull *o) {
    DrawObjFull *link;

    link = Char_GetLinked(o);
    o->moveFlags |= 0x1C;
    o->unk548 &= ~1;
    if (o->status & 8) {
        o->status &= ~VER(0x18, 0x8);
        o->condition = 2;
        o->prevCondition = 2;
        if (o->hp == 0) {
            gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, random_number(1) % 10 + 10, 1);
            if (is_locally_controlled_actor(o) == 1) {
                D_0038968C[0]++;
                if (link != NULL && link->type == 0) {
#ifdef VERSION_F2
                    /* File 2 logs the revived character's own code */
                    Log_EventRecordWithValues(0xE, (u16)(((o->character & 0xF) << 12) | (o->npcModel & 0xFFF)), 0);
#else
                    Log_EventRecordWithValues(0xE, link->character, 0);
#endif
                }
            }
        }
    }
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x80000, 0x8000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->status &= ~VER(0x80000, 0x8000000);
#ifdef VERSION_F2
        if (o->act[3] == 1) { /* File 2 holds the camera longer for this kind */
            o->unk31[1] = gOptions.halfRate ? 30 : 60;
        }
#endif
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 picks entry 8 of the table when act[3] is set, else entry 1 */
        Char_StartMotionRef(o, 0.0f, 20.0f, D_0071DE40 + (o->act[3] ? 8 : 1) * 8);
#else
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC328);
#endif
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x80000, 0x8000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Turns o square to the grid and holds motion D_006DC360 at a room grid object; when the object is gone o stands.
   Both games. */
void validate_room_object(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC360);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays motion D_006DC368 at a room grid object; when the object is gone o stands.
   File 2 clears its own status bit and only waits in step 3.
   Both games. */
void validate_room_object_play_descriptor21c(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC368);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
#ifdef VERSION_F1 /* File 2 only waits in step 3 */
        tick_actor_animation_tracks_candidate(o, 1.0f);
#endif
        break;
    }
}

#ifdef VERSION_F2
extern char D_00752E00[];
extern char D_00752B48[];
extern char D_00752B58[];
extern s32 D_0048BF78[];
s32 printf(const char *fmt, ...);
u8 func_0068C420(u8 id);
#endif

/* Plays the room grid object's sound and motion D_006DC370, sends request 4 about the object, then stands.
   File 2 clears its own status bit, asks its own copy of the object parameter and logs step 1, naming the box master.
   Both games. */
void request_room_object_sound(DrawObjFull *o) {
    u8 slot;
    s32 param;

    o->moveFlags |= 0xC;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        param = VER(get_room_grid_object_type_param5, func_0068C420)(o->unkCB0);
        request_bank2_sound_unremapped(gRoomObjects[o->unkCB0].pos, 0x1C, (u8)param);
    case 1:
        o->act[2]++;
#ifdef VERSION_F2
        /* File 2 logs the step, naming the box's master. */
        printf(D_00752E00, D_0048BF78[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
#endif
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 4, o->unkCB0);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC370);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

#ifdef VERSION_F2
extern char D_00752E40[];
extern char D_00752E80[];
extern char D_00752B48[];
extern char D_00752B58[];
extern s32 D_0048BF78[];
s32 printf(const char *fmt, ...);
void func_0068BB30(u8 id, DrawObjFull *o);
#endif

/* Sends request 4 about the room grid object o uses, plays motion D_006DC378, then stands.
   File 2 clears its own status bit and sends the message in step 0, logging around it and handing the slot to func_0068BB30, before it starts the motion.
   Both games. */
void send_object_action4_play_descriptor21d(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
#ifdef VERSION_F2
    /* File 2 sends the message in step 0, logging around it and handing the slot to func_0068BB30, and only then
       starts the motion. */
    case 0:
        o->act[2]++;
        printf(D_00752E40, D_0048BF78[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 4, o->unkCB0);
        printf(D_00752E80, D_0048BF78[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        func_0068BB30(o->unkCB0, o);
    case 1:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC378);
        break;
#else
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 4, o->unkCB0);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC378);
        break;
#endif
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

extern u8 D_006DC380[];
void accumulate_room_grid_object_primary_direction_request_candidate(u8 slot, u16 dir);

/* Pushes a room grid object along o's facing (motion D_006DC380, kind 8). The one who started it (status bit 26)
   moves the object's model by o's own move each frame and goes on after 50 of it; each other player pushing the same
   object keeps in line with that one, at its frame, and goes on when its step changes. More pushers play faster.
   File 1 only. */
#ifdef NON_MATCHING /* 76 words off: same 499 instructions; the slot sits in a1 in the original (v1 here) and the
                       counting loop of step 2 uses other registers. Not under b38, b50 or 3.0.3 either. */
void func_005FD920(DrawObjFull *o) {
    u8 slot;
    u8 i;
    u8 n;
    DrawObjFull *q;

    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~0x4000000;
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~0x4000000;
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        if (o->status & 0x4000000) {
            accumulate_room_grid_object_primary_direction_request_candidate(o->unkCB0, o->unk92);
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC380);
            activate_actor_animation_track_banks(o);
            FIELD(o, f32, 0xC48) = o->rootMove[2];
            serialize_actor_state_message_candidate(o, 9);
            request_bank2_sound_unremapped(gRoomObjects[o->unkCB0].pos, 0x1B, (u8)get_room_grid_object_type_param5(o->unkCB0));
            switch ((u16)o->unk92) {
            case 0:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x208) += o->rootMove[2];
                break;
            case 0x4000:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x200) += o->rootMove[2];
                break;
            case 0x8000:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x208) -= o->rootMove[2];
                break;
            case 0xC000:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x200) -= o->rootMove[2];
                break;
            }
            break;
        }
        for (i = 0; i < D_0023BE14; i++) {
            q = &gPlayers[i];
            if ((q->status & 0x4000000) && o->unkCB0 == q->unkCB0) {
                or_primary_animation_track_flags_82(o);
                Char_StartMotionRef(o, q->motionTracks[0].frame, 10.0f, D_006DC380);
                activate_actor_animation_track_banks(o);
                FIELD(o, f32, 0xC48) = FIELD(q, f32, 0xC48);
                switch ((u16)o->unk92) {
                case 0:
                    o->pos[2] = q->pos[2];
                    break;
                case 0x4000:
                    o->pos[0] = q->pos[0];
                    break;
                case 0x8000:
                    o->pos[2] = q->pos[2];
                    break;
                case 0xC000:
                    o->pos[0] = q->pos[0];
                    break;
                }
            }
        }
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    case 2:
        n = 0;
        for (i = 0; i < D_0023BE14; i++) {
            if (o->kind != i) {
                q = &gPlayers[i];
                if (slot == q->unkCB0 && o->act[0] == q->act[0] && o->act[1] == q->act[1]) {
                    n++;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f + (f32)(u32)n);
        if (o->status & 0x4000000) {
            FIELD(o, f32, 0xC48) += o->rootMove[2];
            if (FIELD(o, f32, 0xC48) >= 50.0f) {
                o->rootMove[2] -= FIELD(o, f32, 0xC48) - 50.0f;
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 9);
                break;
            }
            switch ((u16)o->unk92) {
            case 0:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x208) += o->rootMove[2];
                break;
            case 0x4000:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x200) += o->rootMove[2];
                break;
            case 0x8000:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x208) -= o->rootMove[2];
                break;
            case 0xC000:
                FIELD(gRoomObjects[o->unkCB0].unk28, f32, 0x200) -= o->rootMove[2];
                break;
            }
            break;
        }
        for (i = 0; i < D_0023BE14; i++) {
            q = &gPlayers[i];
            if ((q->status & 0x4000000) && o->unkCB0 == q->unkCB0) {
                switch ((u16)o->unk92) {
                case 0:
                    o->pos[2] = q->pos[2];
                    break;
                case 0x4000:
                    o->pos[0] = q->pos[0];
                    break;
                case 0x8000:
                    o->pos[2] = q->pos[2];
                    break;
                case 0xC000:
                    o->pos[0] = q->pos[0];
                    break;
                }
                if (o->act[1] != q->act[1] || o->act[2] != q->act[2]) {
                    o->act[2]++;
                    o->rootMove[0] = 0;
                    o->rootMove[1] = 0;
                    o->rootMove[2] = 0;
                    break;
                }
            }
        }
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    case 3:
        break;
    }
}
#endif

#ifdef VERSION_F2
extern char D_00752F60[];
extern char D_00752B48[];
extern char D_00752B58[];
extern s32 D_0048BF78[];
s32 printf(const char *fmt, ...);
void func_0068BB30(u8 id, DrawObjFull *o);
#endif

/* Ends o's push of a room grid object: turns o square to the grid and holds motion D_006DC388; when the object is
   gone o stands.
   File 2 clears its own status bit and, instead of telling the room grid, logs the step (naming the box master) and hands the slot to func_0068BB30.
   Both games. */
void finish_shared_room_object_descriptor21b(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
#ifdef VERSION_F2
        /* File 2 logs it (naming the box's master) and hands the slot to its own message. */
        printf(D_00752F60, D_0048BF78[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        func_0068BB30(o->unkCB0, o);
#else
        if (o->status & 0x4000000) {
            decay_room_grid_object_request_and_clear_transition_direction_candidate(o->unkCB0);
            publish_room_grid_object_center(o->unkCB0);
            serialize_actor_state_message_candidate(o, 9);
        }
#endif
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC388);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Goes to a door's spot, plays motion D_006DC390, turns half round with motion D_006DC3A0 and goes on to step 0x34.
   Both games. */
/* match: the turn of half a circle is `+= -0x8000` (the plain `-= 0x8000` splits into two adds). */
void align_state64_play_two_descriptors_turn(DrawObjFull *o) {
    o->moveFlags |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 2);
        break;
    default:
        if (Char_StepToDoorSpot(o, 2)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC390);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
    case 4:
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC3A0);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Plays motions D_006DC3B0 and D_006DC3B8 one after the other, then stands.
   Both games. */
void play_visual36_descriptors125_126(DrawObjFull *o) {
    o->moveFlags |= 7;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x36;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B0);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B8);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Holds motion D_006DC410 on top of the standing one until sub-step 0xFF, then plays D_006DC418 and stands; the
   standing motion is the unhurt one whatever its condition.
   Both games. */
void hold_visual1e_secondary_descriptor(DrawObjFull *o) {
    u8 saved = o->condition;

    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x1E;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        o->condition = 0;
        Char_StartMotion(o, 0x2051, 0.0f, -12.0f);
        o->condition = saved;
        Char_StartMotionRef(o, 0.0f, -12.0f, D_006DC410);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 0xFF:
        o->act[2] = 4;
        o->motionSpeed = 1.0f;
        o->condition = 0;
        Char_StartMotion(o, 0x2051, 0.0f, 0.0f);
        o->condition = saved;
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC418);
        break;
    case 4:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks[1].event & 0x40) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        Char_StartMotion(o, 0x2051, 0.0f, -18.0f);
        activate_actor_animation_track_banks(o);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Plays the blow D_006DC428 and, when it hit something (0x116), the follow-up D_006DC430, then stands. Counts our
   player's blows in D_00389660. File 2 also sets the track flags again when the follow-up ends.
   Both games. */
void actor_action_two_state14_event_followup(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC428);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        if (o->touched != 0) {
            *(u8 *)((s32)o + 0x116) = 0;
            o->contactFlags |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC430);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
#ifdef VERSION_F2
            or_primary_animation_track_flags_82(o);
#endif
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Plays motion D_006DC440, then holds D_006DC448 with the gun level until sub-step 0xFF asks for the closing motion
   D_006DC450, and stands.
   Both games. */
void actor_action_two_state15_descriptor_hold(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC440);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xA;
        }
        break;
    case 0xA:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC448);
        activate_actor_animation_track_banks(o);
        break;
    case 0xB:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC450);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays motion D_006DC4B0, uses up the carried item 0x198 at frame 16 and stands.
   Both games. */
void actor_action_two_state18_frame16(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4B0);
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 16.0f, 1.0f)) {
            consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(o, 0);
            o->act[2] = 0xA;
        }
    case 0xA:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 0xB:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* As actor_action_two_state1b, with motion D_006DC4D0 and 10 frames (24 in File 2; half at double speed).
   Both games. */
void actor_action_two_state19_short(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
        o->unk31[1] = gOptions.halfRate ? VER(5U, 12U) : VER(0xAU, 24U);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Levels the gun and plays motion D_0023AC50, with 0x32 set to 60 frames (30 at double speed), then stands.
   Both games. */
void actor_action_two_state1b(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
        o->unk31[1] = gOptions.halfRate ? 0x1EU : 0x3CU;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0023AC50);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays motion D_0023AC58, then stands.
   File 1 only. */
void play_visual_42_then_return(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x42;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0023AC58);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

#ifdef VERSION_F1
extern u8 gOptionsHalfRate[];
extern f32 D_00239DE0;
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(DrawObjFull *o, u8 k, s16 *r);

#define PAIR_TIMER(o) ((o)->timer0)
#define PAIR_SIDE(o) FIELD(o, u8, 0xB99)

/* In a paired action, bends node 13 of the character o as the pair's timer runs down. The timer (timer0)
   is first held to two seconds and counted down. When o is the first of the pair (unkB99 0) and its partner the
   second, or when o's partner is shorter (scale[1] under D_00239DE0) and o is not, o turns 360 - 15 / timer degrees
   about z; when o is the second, it leans 31 / timer degrees about y, unless its partner is an NPC in step 0x1D.
   File 1 only; File 2 has its own. */
void Char_PosePairNode13(DrawObjFull *o) {
    DrawObjFull *other;
    s16 ang[3];
    f32 lim;
    s16 t;

    other = Char_GetLinked(o);
    ang[0] = 0;
    ang[1] = 0;
    ang[2] = 0;
    if ((t = PAIR_TIMER(o)) != 0) {
        if (t > (gOptionsHalfRate[0] ? 60 : 120)) {
            PAIR_TIMER(o) = gOptionsHalfRate[0] ? 60 : 120;
        }
        PAIR_TIMER(o)--;
    }
    if (PAIR_SIDE(o) == 0 && PAIR_SIDE(other) == 1) {
        ang[2] = 0.5f + 65536.0f * (360.0f - 15.0f / (f32)(PAIR_TIMER(o) ? PAIR_TIMER(o) : 1)) / 360.0f;
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(o, 0xD, ang);
        return;
    }
    if (PAIR_SIDE(o) == 1 && PAIR_SIDE(other) == 0) {
        if (other->type == 1 && FIELD(other, u16, CHR(0xBB4)) == 0x1D) {
            return;
        }
        ang[1] = 0.5f + 65536.0f * (31.0f / (f32)(PAIR_TIMER(o) ? PAIR_TIMER(o) : 1)) / 360.0f;
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(o, 0xD, ang);
        return;
    }
    if (!(o->scale[1] < (lim = D_00239DE0)) && other->scale[1] < lim) {
        ang[2] = 0.5f + 65536.0f * (360.0f - 15.0f / (f32)(PAIR_TIMER(o) ? PAIR_TIMER(o) : 1)) / 360.0f;
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(o, 0xD, ang);
    }
}
#endif

/* Counts the other players whose action code (unk54F) is 8 and whose unkCB0 is this actor's.
   File 1 only. */
u8 count_other_visual_state8_actors_sharing_room_object_id_candidate(DrawObjFull *o) {
    u8 n = 0;
    u8 i;
    DrawObjFull *p;

    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != i) {
            p = &gPlayers[i];
            if (p->motionKind == 8 && o->unkCB0 == p->unkCB0) {
                n++;
            }
        }
    }
    return n;
}

/* Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first
   two also make a sound (kind 0 in File 1, 3 in File 2) and log event 0x12 for our player.
   Both games. */
void play_visual33_exit_descriptors(DrawObjFull *o) {
    u16 v;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x92:
            v = 2;
            emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, VER(0, 3));
            if (is_locally_controlled_actor(o) == 1 && o->doorAction != 0x2C) {
                Log_EventRecordWithValues(0x12, 0, 0);
            }
            break;
        case 0x93:
            v = 7;
            emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, VER(0, 3));
            if (is_locally_controlled_actor(o) == 1 && o->doorAction != 0x2C) {
                Log_EventRecordWithValues(0x12, 0, 0);
            }
            break;
        case 0x94:
            v = 2;
            break;
        case 0x95:
            v = 7;
            break;
        }
        v += o->condition == 2 ? 2 : 0;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + v * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}
