/* BOTH GAMES | game > player > hurt > hurt_5.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
void ItemSlot_PutAway(u8 i);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
s32 tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(DrawObjFull *o);
s32 Char_StepTerminalMotion(DrawObjFull *o);
void enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(DrawObjFull *o);
s32 Char_StepDeathFall(DrawObjFull *o);
s32 enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_without_authority_event_zero_publication_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate(DrawObjFull *o);
s32 delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate(DrawObjFull *o);
s32 enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate(DrawObjFull *o);
s32 enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate(DrawObjFull *o);
void announce_own_player_left_room(s32 id);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* A player dying without a motion: health 0, leaves the room, and our own player makes sound 0.
   Both games. */
void enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->status |= VER(0x120, 0x140);
            o->unkD10[0] = 1;
            o->hp = 0;
            Char_SaveStart(o);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->type == 0) {
                announce_own_player_left_room(o->kind);
            }
            if (is_locally_controlled_actor(o) == 1) {
                gGame.unkA7 = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 1:
            break;
        }
    }
}

#ifdef VERSION_F1
s32 func_00596850(DrawObjFull *o);
s32 enter_secondary_three_forced_zero_health(DrawObjFull *o);
s32 Char_RestoreBaseMotion(DrawObjFull *o);
s32 Char_StepGetUp(DrawObjFull *o);
s32 Char_StepFallAndKnockDown(DrawObjFull *o);
s32 Char_StepDoorHit(DrawObjFull *o);
s32 tick_secondary_three_motion_30C(DrawObjFull *o);
s32 tick_secondary_three_surface_selected_fall_land_or_model_sink_sequence_candidate(DrawObjFull *o);
s32 Char_StepShoved(DrawObjFull *o);
s32 tick_secondary_three_ballistic_response_using_parameter_rows_two_and_three_candidate(DrawObjFull *o);
s32 tick_related_actor_148_149_reverse(DrawObjFull *o);
s32 tick_related_actor_14A_14B_facing(DrawObjFull *o);
s32 tick_related_actor_facing_motion(DrawObjFull *o);
s32 secondary_three_second_response_alias_to_directional_ballistic_handler_candidate(DrawObjFull *o);
s32 Char_StepSideDrop(DrawObjFull *o);
s32 tick_related_actor_facing_alternate(DrawObjFull *o);
s32 tick_related_actor_facing_motion_then_inverse_quarter_turn_response_candidate(DrawObjFull *o);
s32 secondary_three_response_alias_to_directional_ballistic_handler_candidate(DrawObjFull *o);

/* Runs a character's action 3 (hurt or knocked about) by its step; at its first frame our own player stops keeping
   its old walking direction. Unknown steps go back to standing (action 1).
   File 1 only. */
void actor_action_three_secondary_dispatch(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->status |= 0x20000;
    o->status |= 0x200;
    o->moveFlags |= 0x4000;
    if (o->act[2] == 0) {
        o->flags |= 0x200000;
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
        }
    }
    switch (o->act[1]) {
    case 0x0:
        func_00596850(o);
        break;
    case 0x1:
        func_00596850(o);
        break;
    case 0x2:
        func_00596850(o);
        break;
    case 0x3:
        func_00596850(o);
        break;
    case 0x4:
        func_00596850(o);
        break;
    case 0x5:
        func_00596850(o);
        break;
    case 0x6:
        func_00596850(o);
        break;
    case 0x7:
        func_00596850(o);
        break;
    case 0x8:
        func_00596850(o);
        break;
    case 0x9:
        enter_secondary_three_forced_zero_health(o);
        break;
    case 0xA:
        Char_RestoreBaseMotion(o);
        break;
    case 0xB:
        func_00596850(o);
        break;
    case 0xC:
        func_00596850(o);
        break;
    case 0xD:
        func_00596850(o);
        break;
    case 0xE:
        func_00596850(o);
        break;
    case 0xF:
        func_00596850(o);
        break;
    case 0x10:
        Char_StepGetUp(o);
        break;
    case 0x11:
        Char_StepGetUp(o);
        break;
    case 0x12:
        Char_StepFallAndKnockDown(o);
        break;
    case 0x13:
        Char_StepDoorHit(o);
        break;
    case 0x14:
        tick_secondary_three_motion_30C(o);
        break;
    case 0x15:
        tick_secondary_three_surface_selected_fall_land_or_model_sink_sequence_candidate(o);
        break;
    case 0x40:
        func_00596850(o);
        break;
    case 0x41:
        Char_StepShoved(o);
        break;
    case 0x42:
        tick_secondary_three_ballistic_response_using_parameter_rows_two_and_three_candidate(o);
        break;
    case 0x43:
        tick_related_actor_148_149_reverse(o);
        break;
    case 0x44:
        tick_related_actor_14A_14B_facing(o);
        break;
    case 0x45:
        tick_related_actor_facing_motion(o);
        break;
    case 0x46:
        secondary_three_second_response_alias_to_directional_ballistic_handler_candidate(o);
        break;
    case 0x47:
        Char_StepSideDrop(o);
        break;
    case 0x48:
        tick_related_actor_facing_alternate(o);
        break;
    case 0x49:
        tick_related_actor_facing_motion_then_inverse_quarter_turn_response_candidate(o);
        break;
    case 0x4A:
        secondary_three_response_alias_to_directional_ballistic_handler_candidate(o);
        break;
    default:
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
#endif
/* Runs a character's action 4 (dying) by its step: puts the item in hand away and drops what it carries first.
   File 1 only. */
void actor_action_four_secondary_dispatch(DrawObjFull *o) {
    o->status |= 0x20000;
    if (o->handItem != 0) {
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    if (!(o->flags & 0x2000000)) {
        Char_DropHeldItems(o, 0);
    }
    if (o->act[1] != 7 && o->act[1] > 0 && o->act[2] == 0 && is_locally_controlled_actor(o) == 1) {
        Log_EventRecordWithValues(0x26, 0, 0);
    }
    switch (o->act[1]) {
    case 0:
        tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(o);
        break;
    case 1:
        Char_StepTerminalMotion(o);
        break;
    case 2:
        enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(o);
        break;
    case 3:
        Char_StepDeathFall(o);
        break;
    case 4:
        enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(o);
        break;
    case 5:
        hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate(o);
        break;
    case 6:
        hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate(o);
        break;
    case 7:
        hide_zero_health_actor_without_authority_event_zero_publication_candidate(o);
        break;
    case 8:
        hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate(o);
        break;
    case 9:
        delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate(o);
        break;
    case 10:
        enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate(o);
        break;
    case 11:
        enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate(o);
        break;
    default:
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
