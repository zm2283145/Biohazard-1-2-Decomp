// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > movement > movement.c */
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

/* Action 1's step tables (0x20 bytes per set, by Char_CheckWalk's a). */
typedef struct {
    u16 s[16];          /* 1, 2 turning (left, right); 3 forward; 4, 5 turning on the spot (or
                           walking: 8 and 4); 6 running; 9 backing away (5: while aiming); 7, 8,
                           10, 11, 13, 14 turning in the other motions */
} StepSet;

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[0xA];
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;
extern StepSet D_006DD930[];   /* [0] on ordinary floors, [1] on kind 3 */
extern WeaponInfo D_006E5940[];
extern u16 D_006DD9B0[][2];     /* per zone action: its step (alone, and from 0x61D9A0's b) */
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 kind);
#ifdef VERSION_F2
s32 is_locally_controlled_actor(void *o);
#else
s32 is_locally_controlled_actor(DrawObjFull *o);
#endif
s32 Player_UpdateVirus(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
f32 func_00340100(s16 a);

s32 consume_actor_cooperation_request_kind2_candidate(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o);
s32 enter_action_two_state15_for_selected_character_one_candidate(DrawObjFull *o);
s32 Char_CheckStickFlick(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_fb70(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_fb80(DrawObjFull *o);
s32 Char_CheckAim(DrawObjFull *o);
s32 Char_CheckQuickTurn(DrawObjFull *o);
s32 Char_CheckUseHandItem(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_dcf0(DrawObjFull *o, s32 a);
s32 Char_PickAimTarget(DrawObjFull *o);
s32 test_resource_below_capacity_and_available_compatible_inventory_quantity(DrawObjFull *o, u8 item);
s32 Char_CheckActionButton(DrawObjFull *o);
s32 prepare_contact_alignment(DrawObjFull *o, s32 angle, f32 dist);
s32 derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void update_cooperation_request_fields_and_optional_notify_candidate(DrawObjFull *o, s32 k);
u16 Char_GetNetId(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* The actions a character may start this frame, first come first served (players only for
   most). */
s32 Char_CheckConditionChange(DrawObjFull *o);
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 set);
s32 set_actor_phase_ff_when_f80_turn_bits_released(DrawObjFull *o);
s32 Char_CheckStopTurn(DrawObjFull *o);
s32 Char_CheckResumeWalk(DrawObjFull *o);
s32 Char_CheckWalkTurn(DrawObjFull *o);
s32 Char_CheckResumeRun(DrawObjFull *o);
s32 select_nearby_eligible_related_actor_and_record_request_candidate(DrawObjFull *o);
void start_substate_a1_and_publish_related_actor_request_candidate(DrawObjFull *o, s32 a);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 n);
s32 derive_room_grid_object_entry_half_height_and_conditionally_count_candidate(u8 thing, DrawObjFull *o);

/* The standing step's checks: each starts its action (1 when it did). */

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* Walking forward (up). */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[3];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* Running (up with run held). */
s32 Char_CheckRun(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->unkBA0 & 8) {
        return 0;
    }
    c = o->ctrl.cur;
    if ((c & 0x10) && (c & 1)) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[6];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_dcf0(DrawObjFull *o, s32 a) {
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* Backing away (down). */
s32 Char_CheckBackAway(DrawObjFull *o, u8 set) {
    if (o->unkBA0 & 0x80) {
        if (o->ctrl.cur & 2) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[9];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Aiming (0x400 at the nearest target, 0x40 at nothing): action 2. */
s32 Char_CheckAim(DrawObjFull *o) {
    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if ((u16)o->unkCA8 != 0 && !(D_006E5940[(u16)o->unkCA8].flags & 1)) {
        return 0;
    }
    if (o->ctrl.cur & 0x400) {
        o->unk24 = Char_PickAimTarget(o);
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->ctrl.cur & 0x40) {
        o->unkCDC = 0xFF;
        o->unk24 = 0;
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* The quick turn (run pressed while backing away). */
s32 Char_CheckQuickTurn(DrawObjFull *o) {
    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->unkB9B == 3) {
        return 0;
    }
    if ((u16)o->unkCA8 != 0 && !(D_006E5940[(u16)o->unkCA8].flags & 4)) {
        return 0;
    }
    if ((o->ctrl.pressed & 0x10) && (o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Using the item in hand (0x800). */
s32 Char_CheckUseHandItem(DrawObjFull *o) {
    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->unkC7C != 0 && test_resource_below_capacity_and_available_compatible_inventory_quantity(o, o->unkC7C) && (o->ctrl.pressed & 0x800)) {
        o->act[0] = 1;
        o->act[1] = 0x38;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* (Busy, 0xBA0 & 0x80) 0x20 pressed: step 0xB7. */
s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o) {
    if (!(o->unkBA0 & VER(0x80, 0x20))) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0x20)) {
        return 0;
    }
    o->act[0] = 1;
    o->act[1] = 0xB7;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    return 1;
}

/* The right stick flicked (0xF00000): up for step 0x11, down for 0x3C. */
s32 Char_CheckStickFlick(DrawObjFull *o) {
    s32 q;

    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->ctrl.cur & 0x80) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0xF00000)) {
        return 0;
    }
    q = ((o->ctrl.langle + 0x2000) & 0xC000) >> 14;
    if (q == 0 && o->unk54F != 0x1E) {
        o->act[0] = 1;
        o->act[1] = 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (q == 2 && o->unk54F != 0x42) {
        o->act[0] = 1;
        o->act[1] = 0x3C;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o) {
    return 0;
}

/* 0x20 pressed (or a partner): Char_CheckActionButton's, unless ours with 0x8000 and no map request. */
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o) {
    if (o->type == 0 && !(o->ctrl.pressed & 0x20)) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && (o->ctrl.pressed & 0x8000) && D_0048BF7E[0] == 0) {
        return 0;
    }
    return Char_CheckActionButton(o) != 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o) {
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_fb70(DrawObjFull *o) {
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_fb80(DrawObjFull *o) {
    return 0;
}

/* (Character 1, ours) 0x10 with 0x440 held: action 2/0x15/10. */
s32 enter_action_two_state15_for_selected_character_one_candidate(DrawObjFull *o) {
    u32 c;

    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->unkB98 == 1 && o->kind == D_0048BF7D[0] && ((c = o->ctrl.cur) & 0x10) && (c & 0x440)) {
        o->act[0] = 2;
        o->act[1] = VER(0x15, 0x1F);
        o->act[2] = 10;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist);
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind);
/* What is ahead (Char_ProbeAhead's kinds, 55 ahead, 75 in danger, behind when backing): 0x20 at
   a step, ledge or the like starts climbing it (1/0x13, 0x47, 0x14, 0x3B, 0x56-0x58); then a
   wall 96 ahead pushed against for a second (ours) Char_TouchZones and Char_DoZoneAction. 1 when an
   action started. */
#if !defined(VERSION_F2) || defined(NON_MATCHING) /* File 2 still differs */
s32 Char_CheckObstacle(DrawObjFull *o) {
    f32 v[3];
    f32 d;
    f32 a;
    s32 k;
    u16 w;

    if (o->unkBA0 & 8) {
        return 0;
    }
    if (o->unk174 == 1) {
        return 0;
    }
    if (o->unkB9B == 2) {
        d = 75.0f;
    } else {
        d = 55.0f;
    }
    k = Char_ProbeAhead(o, -1, 0, o->unk54F == 2 ? -d : d);
    switch ((u16)k) {
    case 4:
    case 0x10:
        if ((o->ctrl.pressed & 0x20) && prepare_contact_alignment(o, 0x2000, 50.0f)) {
            if (k == 4) {
                o->act[0] = 1;
                o->act[1] = 0x13;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->act[0] = 1;
                o->act[1] = 0x47;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 8:
    case 0x20:
        if (o->ctrl.pressed & 0x20) {
            if ((o->unkBA0 & 0x4000) && !(s8)derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(o)) {
                break;
            }
            if (prepare_contact_alignment(o, 0x2000, 50.0f)) {
                if (k == 8) {
                    o->act[0] = 1;
                    o->act[1] = 0x14;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                } else {
                    o->act[0] = 1;
                    o->act[1] = 0x3B;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                serialize_actor_state_message_candidate(o, 6);
                return 1;
            }
        }
        break;
    case 0x40:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x56;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x100:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x58;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x80:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x57;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x800:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x56;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x200:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_alignment(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x57;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    }
    w = Char_ProbeAhead(o, -1, 0, o->unk54F == 2 ? -96.0f : 96.0f);
    if (w != 2) {
        o->unkCDE = 0;
    }
    if (w != 0) {
        switch (w) {
        case 2:
            if (is_locally_controlled_actor(o) == 1 && !(o->unkBA0 & 0x90)) {
                if (o->ctrl.cur & 1) {
                    v[0] = -1.0f * o->unk534[0];
                    v[1] = -1.0f * o->unk534[1];
                    v[2] = -1.0f * o->unk534[2];
                    a = flvecInnerProduct((f32 *)&o->unkA8, v);
                    if (a < func_00340100(0x2000)) {
                        o->unkCDE = 0;
                    } else {
                        o->unkCDE++;
                        if (o->unkCDE >= (D_00306590.unkC ? 30 : 60)) {
                            Char_TouchZones(o, 1, 5);
                            o->unkCDE = 0;
                            if (Char_DoZoneAction(o, 0)) {
                                serialize_actor_state_message_candidate(o, 3);
                                return 1;
                            }
                        }
                    }
                } else {
                    o->unkCDE = 0;
                }
            }
            break;
        }
    }
    return 0;
}
#endif
/* A zone's action for the player (0xAB8 asked, 0xAB9 which): the step D_006DD9B0 gives (while
   busy only some), or with b 0 and not walking, set_actor_flag_10000_and_local_status_byte_on_authority_candidate/execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate and request_room_owner_by_session_mode.
   1 when it acted. */
#ifdef NON_MATCHING   /* 2 words in both games: the delay slot of the switch's last compare */
s32 Char_DoZoneAction(DrawObjFull *o, u8 b) {
    s32 k;

    if (!o->unkAB8) {
        return 0;
    }
    o->unkAB8 = 0;
    k = o->unkAB9;
    if (!k) {
        return 0;
    }
    if (o->unkBA0 & VER(0x80, 0x20)) {
        if (k != 0x2F && k != 0x30 && k != 0x20 && k != 0x1F && k != 7 && k != 0x29 && k != 0x1A && k != 2 && k != 1) {
            return 0;
        }
    }
#ifdef VERSION_F2 /* File 2 also leaves a walking character (action 2, step 0x32) alone */
    if (b == 0) {
        switch (o->act[0]) {
        case 1:
            break;
        case 2:
            if (o->act[1] == 0x32) {
                break;
            }
        default:
            if (o->type != 0) {
                break;
            }
            if (is_locally_controlled_actor(o) == 1) {
                set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
            } else if (is_idle() == 1) {
                execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
                o->unkBD0 = 0;
            }
            request_room_owner_by_session_mode(o->kind);
            return 1;
        }
    }
#else
    if (b == 0 && o->act[0] != 1 && o->type == 0) {
        if (is_locally_controlled_actor(o) == 1) {
            set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
        } else if (is_idle() == 1) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
            o->unkBD0 = 0;
        }
        request_room_owner_by_session_mode(o->kind);
        return 1;
    }
#endif
    o->act[0] = 1;
    o->act[1] = D_006DD9B0[o->unkAB9][b];
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    switch (o->unkAB9) {
    case 0:
        return 1;
    case 1:
    case 2:
        if (b == 0) {
            o->act[0] = 1;
            o->act[1] = o->unkABA ? 0x17U : 0x18U;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 1;
}
#endif

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* (Also with the map up) the item and pick-up checks (Char_DoZoneAction), held 0xAB8 (in motion
   0x16: step 0xDD), and standing idle (0xBBD frames; 20/40 in motions 1, 3 starts step 0xAE
   for 900/1800 frames). 1 when an action started. */
s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 1);
    if (o->unkAD4) {
        o->unkAB8 = 0;
        return 1;
    }
    if (o->unkAB8) {
        switch (o->unk54F) {
        case 0x16:
            o->unkAB8 = 0;
            if (!o->unkAB9) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0xDD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    if (!(o->unkBA0 & 0x90) && o->unkBBD >= (D_00306590.unkC ? 20 : 40)) {
        switch (o->unk54F) {
        case 1:
        case 3:
            o->unkC = D_00306590.unkC ? 900 : 1800;
            o->act[0] = 1;
            o->act[1] = 0xAE;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 3, o->unkCB0);
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Turning (left 8, right 4 in 0xF80): standing turns at once; walking and the other motions
   turn their way, pressed (0xF78) for a quick turn, held (act[2] 1) to keep turning. */
s32 Char_CheckTurn(DrawObjFull *o, u8 set) {
    u32 c;
    u32 p;

    switch (o->unk54F) {
    case 0:
    case 0x21:
    case 0x2D:
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        } else if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 1:
    case 0x22:
    case 0x2E:
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[4];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[5];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[4];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 2:
    case 0x23:
    case 0x2F:
        if (o->unkBA0 & 0x80) {
            c = o->ctrl.cur;
            if (c & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[4];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (c & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[5];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            break;
        }
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[11];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[10];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[11];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[10];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 3:
    case 0x24:
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[7];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[8];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[7];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[8];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 4:
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[13];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[14];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[13];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[14];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    default:
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 1's standing step: the first of the player's possible actions that starts (each
   func_0061Cxxx-func_0061Exxx checks its buttons and starts it); 1 when one did. With the map
   screen up only Char_CheckZonesAndIdle's. */
s32 Char_CheckStandActions(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && func_006AC490()) {
        if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
            return 1;
        }
        return 0;
    }
    o->unkBBD = 0;
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (o->type == 0 && enter_action_two_state15_for_selected_character_one_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStickFlick(o)) {
        return 1;
    }
    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb80(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckUseHandItem(o)) {
        return 1;
    }
    return 0;
}

/* Whether o's condition changed since its motion started (then action 1/0x62 plays the
   change; not while bleeding). */
s32 Char_CheckConditionChange(DrawObjFull *o) {
    u8 cond;

    if (o->unkBA0 & VER(0x80, 0x20)) {
        return 0;
    }
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    cond = o->unkB9B;
    if (o->unkBA0 & 8) {
        cond = 3;
    }
    if (cond != o->unkB9C) {
        o->unk54A |= 0x10;
        o->act[0] = 1;
        o->act[1] = 0x62;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A character's pending hit (unkC64 2): what hit it (unkC65) decides the reaction. */

/* NOT USED BY FILE 2: its own is not finished yet. */
/* likely: Char_StartPendingEvent (medium; starts the reaction the pending event 0xC64 asks for) */
s32 consume_actor_cooperation_request_kind2_candidate(DrawObjFull *o) {
    s32 k;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (o->unkC64 == 2) {
        o->unkC64 = 0;
        switch (o->unkC65) {
        case 1:
            k = (s32)Char_GetLinked(o);
            if ((D_0048BF60.unkB9 & 2) || (o->unkB9B != 2 && !(o->unkBA0 & 8)) || (o->unkBA4 & 0x10000) ||
                o->unkBD0 != 0) {
                update_cooperation_request_fields_and_optional_notify_candidate(o, k);
                return 1;
            }
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 0xA:
                case 0xB:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0x31:
                case 0x32:
                    if (is_session_submode_1_or_2() == 1) {
                        switch (o->type) {
                        case 0:
                            o->unkC64 = 2;
                            o->unkC65 = 3;
                            o->unkC66 = Char_GetNetId((DrawObjFull *)k);
                            serialize_actor_state_message_candidate(o, 8);
                            break;
                        case 1:
                            break;
                        }
                    }
                    o->unkC64 = 0;
                    o->unkC65 = 0;
                    o->unkC66 = Char_GetNetId((DrawObjFull *)k);
                    o->unkBA0 |= 0x80000;
                    o->act[0] = 1;
                    o->act[1] = 0xAC;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    break;
                default:
                    update_cooperation_request_fields_and_optional_notify_candidate(o, k);
                    return 1;
                }
                break;
            default:
                update_cooperation_request_fields_and_optional_notify_candidate(o, k);
                return 1;
            }
            break;
        case 2:
            o->unkBA0 &= ~0x80000;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return 1;
        case 3:
            if (o->unk54F == 0x16) {
                o->act[0] = 1;
                o->act[1] = 0xA1;
                o->act[2] = 2;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        case 4:
            if (o->unk54F == 0x16 && o->act[1] != 0xA2) {
                o->act[0] = 1;
                o->act[1] = 0xA2;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        default:
            return 0;
        }
        if (is_locally_controlled_actor(o) == 1) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        return 1;
    }
    return 0;
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities): 1 once one starts. */
s32 actor_action_one_primary_states_01_02_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o) != 0) {
        return 1;
    }
    if (Char_CheckConditionChange(o) != 0) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o) != 0) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && transition_directional_substate_from_f78_edge_bits_candidate(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && set_actor_phase_ff_when_f80_turn_bits_released(o) != 0) {
        return 1;
    }
    return 0;
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_state03_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalkTurn(o)) {
        return 1;
    }
    return 0;
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_states_04_05_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalkTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckResumeWalk(o)) {
        return 1;
    }
    return 0;
}

/* A shorter chain of the action checks (cf. Char_CheckStandActions): 1 once one starts. */
s32 actor_action_one_primary_state06_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStopTurn(o)) {
        return 1;
    }
    return 0;
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_states_07_08_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStopTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckResumeRun(o)) {
        return 1;
    }
    return 0;
}
s32 return_one_actor_action_admission_stub(DrawObjFull *o);

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* Walking: turning (0x8 left, 0x4 right: action 1's step from the floor's step set) unless
   0xBA0 & 0x2000 (then Char_CheckTurn for players); else carrying on (return_one_actor_action_admission_stub). */
s32 Char_CheckWalkTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
        case 4:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (!(o->unkBA0 & 0x2000)) {
            if (c & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[1];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (c & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[2];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        } else if (o->type == 0 && Char_CheckTurn(o, 0)) {
            return 1;
        }
        if (!return_one_actor_action_admission_stub(o)) {
            return 0;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* With 0x1 held: walking (action 1, step 3). */
s32 Char_CheckResumeWalk(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* With 0x1 held: running (action 1, step 6). */
s32 Char_CheckResumeRun(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 6;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* Turning on the spot from the controls (0x8 left, 0x4 right: action 1's step from the floor's
   step set); with 0x1 held, backing (step 3) unless 0x10. */
s32 Char_CheckStopTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
        case 4:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        } else {
            o->act[2] = 0xFF;
            return 1;
        }
    } else if (!(c & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* Starts action 1 step s[1] / s[2] of set when its button (8 / 4) is pressed. */
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[1];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->ctrl.pressed & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[2];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* With neither button (4, 8) held: the action's sub-step to 0xFF, and 1. */
s32 set_actor_phase_ff_when_f80_turn_bits_released(DrawObjFull *o) {
    if (!(o->ctrl.cur & 0xC)) {
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* Whether a player (not an NPC) is in Char_CheckZonesAndIdle's state. */
s32 actor_action_one_primary_state16_control_transition_adapter(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    return 0;
}

/* In motion 0x200B from frame 6 on: the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_state15_motion200b_priorities(DrawObjFull *o) {
    if (o->unk520 != 0x200B) {
        return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb80(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The action button's requests (unkC78, unkC74) when o may act: a reaction pending, online
   select_nearby_eligible_related_actor_and_record_request_candidate's, Char_DoZoneAction's (3), a pick-up (1: action 1/0x16) or 3, then the things to
   open or push (unkC75 1: action 0x36, 2: 0x37, told to the server). 1 if one was taken. */
s32 Char_CheckActionButton(DrawObjFull *o) {
    s32 a;
    u8 k;

    if (o->unkBA0 & 0x3E8) {
        return 0;
    }
    if (o->unk544 == 0) {
        return 0;
    }
    switch (o->unk54F) {   /* match: a switch gives the original's branch to the next instruction */
    case 0x1A:
        k = 0;
        break;
    default:
        k = 1;
        break;
    }
    Char_TouchZones(o, k, 0);
    if (o->unkBA0 & 0x4000) {
        Char_TouchZones(o, 2, 0);
    }
    if (o->unkAD4 != 0) {
        o->unkAB8 = 0;
        o->unkC78 = 0;
        o->unkC74 = 0;
        return 1;
    }
    if (o->type == 0 && is_locally_controlled_actor(o) == 1 && (a = select_nearby_eligible_related_actor_and_record_request_candidate(o)) != 0) {
        start_substate_a1_and_publish_related_actor_request_candidate(o, a);
        o->unkAB8 = 0;
        o->unkC78 = 0;
        o->unkC74 = 0;
        return 1;
    }
    if (Char_DoZoneAction(o, 0) != 0) {
        o->unkC78 = 0;
        o->unkC74 = 0;
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->type == 0) {
        if (!(o->unkBA0 & 0x80) && o->isNpc == 0) {
            switch (o->unkC78) {
            case 1:
                o->unkC78 = 0;
                o->unkC74 = 0;
                if (o->act[1] == 0x1A) {
                    o->act[2] = 0x1E;
                } else {
                    o->act[0] = 1;
                    o->act[1] = 0x16;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                serialize_actor_state_message_candidate(o, 4);
                return 1;
            case 3:
                o->unkC78 = 0;
                o->unkC74 = 0;
                request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0xD);
                return 1;
            }
        } else {
            o->unkC78 = 0;
        }
    } else {
        o->unkC78 = 0;
    }
    if (o->unkC74 == 1) {
        o->unkC74 = 0;
        if (o->unkBA0 & 0x88) {
            return 0;
        }
        switch (o->unkC75) {
        case 1:
            if (is_session_submode_1_or_2() == 0 && (s8)derive_room_grid_object_entry_half_height_and_conditionally_count_candidate(o->unkCB0, o) == 0) {
                break;
            }
            o->act[0] = 1;
            o->act[1] = 0x36;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = o->unkC76;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 5, o->unkCB0);
            serialize_actor_state_message_candidate(o, 1);
            break;
        case 2:
            if (is_session_submode_1_or_2() == 0 && (s8)derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(o) == 0) {
                break;
            }
            o->act[0] = 1;
            o->act[1] = 0x37;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = o->unkAC8 >> 8;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 6, o->unkCB0);
            serialize_actor_state_message_candidate(o, 1);
            break;
        }
        return 1;
    }
    return 0;
}
