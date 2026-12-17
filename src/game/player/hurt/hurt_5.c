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
#include "hurt_terminal_step.h"
void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
void ItemSlot_PutAway(u8 i);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void func_34B7D0(s32 a, s32 b, s32 c);
s32 tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(DrawObjFull *o);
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
void request_room_owner_by_session_mode(s32 id);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* A player dying without a motion: health 0, leaves the room, and our own player makes sound 0. */
void enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkBA0 |= VER(0x120, 0x140);
            o->unkD10[0] = 1;
            o->unk544 = 0;
            Char_SaveStart(o);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->type == 0) {
                request_room_owner_by_session_mode(o->kind);
            }
            if (is_locally_controlled_actor(o) == 1) {
                D_0048BF60.unkA7 = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 1:
            break;
        }
    }
}

/* Runs a character's action 4 (dying) by its step: puts the item in hand away and drops what it carries first. */
void actor_action_four_secondary_dispatch(DrawObjFull *o) {
    o->unkBA0 |= 0x20000;
    if (o->unkC7C != 0) {
        ItemSlot_PutAway(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (!(o->unkBA4 & 0x2000000)) {
        Char_DropHeldItems(o, 0);
    }
    if (o->act[1] != 7 && o->act[1] > 0 && o->act[2] == 0 && is_locally_controlled_actor(o) == 1) {
        func_34B7D0(0x26, 0, 0);
    }
    switch (o->act[1]) {
    case 0:
        tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(o);
        break;
    case 1:
        Char_StepTerminalMotion((Character *)o);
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
        o->unk54F = 0;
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

/* Starts terminal death motion 0x1043 or 0x1044 from torso orientation (or sub-step 1..2) and ticks its tracks. */
void Char_StepTerminalMotion(Character *o) {
    o->moveFlags |= 0x1C;
    o->noHitTimer = 0xFF;
    if (o->flags & 4) {
        o->flags &= ~4;
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        o->unk548 |= 1;
        o->tilt = 1.0f;
        o->tiltStep = 0.0f;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->status |= VER(0x160, 0x1C0);
            o->unk_D10 = 1;
            o->hp = 0;
            Char_SaveStart((DrawObjFull *)o);
        case 1:
            o->act[2]++;
            or_primary_animation_track_flags_82((DrawObjFull *)o);
            switch (o->act[3]) {
            case 1:
                Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                break;
            case 2:
                Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                break;
            default:
                if ((u16)(func_00346C50(o->pos, ((TerminalModelView *)o->model)->bone21->trans) - o->rot[1] + 0x4000) <
                    0x8000) {
                    Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                    o->act[3] = 1;
                } else {
                    Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                    o->act[3] = 2;
                }
                break;
            }
            activate_actor_animation_track_banks((DrawObjFull *)o);
            break;
        case 2:
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
            break;
        }
    }
}
