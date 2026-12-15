// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > player_12.c */
/* The players when a room starts. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "gamedecl.h"

/* The play record: distance moved and frames spent in each condition. */
typedef struct {
    f32 dist;           /* 0x00 */
    u8 unk4[0x18 - 4];
    s32 fine;           /* 0x18 */
    s32 caution;        /* 0x1C: (and 0.25-0.5 of health) */
    s32 danger;         /* 0x20 */
    s32 status1;        /* 0x24 */
    s32 status2;        /* 0x28 */
} PlayRecord;

/* A start point for the players (room data). */
typedef struct {
    s32 x;              /* 0x00 */
    s32 z;              /* 0x04 */
    s32 angle;          /* 0x08 */
    s32 unkC[2];
    s32 y;              /* 0x14 */
    s32 unk18[2];
} StartPoint;           /* 0x20 */

/* (D_0048AC10 + 0x280: per player, whether it was placed and on which start point) */
typedef struct {
    u8 placed;
    u8 unk1;
    u8 point;
} PlayerPlace;

typedef struct {
    u8 unk0[0x280];
    PlayerPlace place[8];
} ScenePlaces;

extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;              /* players */
extern Thing *D_0023BDF4;           /* the room's things */
extern s16 D_0023BF0C;
extern PlayRecord D_00389650;
extern s32 D_0023BE10;          /* start points */
extern StartPoint D_00489C10[];

void *memset(void *p, s32 c, u32 n);
s32 is_session_submode_1_or_2(void);
void clear_motion_links_over_node_tree(void *bones);
void func_00825E30(s32 a);
void refresh_single_actor_active_room_transition_candidate(DrawObjFull *p, s32 a);
void deactivate_type_four_position_records(u8 a);
void collect_world_resource_positions_adapter(u16 scenario);
void Char_DoZoneAction(DrawObjFull *p, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *p, s32 a);
void Char_DropHeldItems(DrawObjFull *p, s32 a);
void Char_SaveStart(DrawObjFull *p);
void select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(DrawObjFull *p, s32 a);
void Char_StartMotion(DrawObjFull *p, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *p);
void construct_up_to_three_parent_bound_resource21_effect_variants_in_scenario18(DrawObjFull *p);
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *p);
void refresh_eight_single_actor_status_snapshots_candidate(void);
void update_single_actor_observations_goal_and_action_candidate(DrawObjFull *p);
void tick_actor_persistent_response_gauge_auxiliary_and_terminal_flags_candidate(DrawObjFull *p);
void Char_LinkFace(void *o);
void copy_mapped_input_to_actor(DrawObjFull *p);
void Player_StepHeldStill(DrawObjFull *p);
void Player_Step(void *o);
s32 Char_StepNetPush(DrawObjFull *p);
void Char_UpdateMatrix(void *o);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);
void Char_StepCollSphere(void *o);
void enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate(void *o);
void func_00346B90(void *o);
s32 RoomObj_FindUnder(s8 *area, f32 *pos);
void tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter(DrawObjFull *p);
void Zone_CheckFloorSwitches(void *o);
void remap_actor_substate_after_surface_type_change_candidate(void *o);
void Char_UpdateHeldItem(void *o);
void Char_ReadHeadTurn(DrawObjFull *p, s32 a);
void Char_UpdateHeadLook(DrawObjFull *p, u8 mode);
void Char_UpdateFace(void *o);
s32 is_locally_controlled_actor(DrawObjFull *p);
void flMemcpy(void *dst, void *src, s32 size);

/* Us (or, online, a player of this machine). */
void Player_RoomStartOwn(DrawObjFull *p) {
    p->unk1E2 = D_00306590.unk1C;
    p->visible = 1;
    if (is_idle() == 1) {
        ItemSlot_ClearAllReservations();
    }
    if (p->unkB98 == 2 && p->isNpc == 0) {
        deactivate_type_four_position_records(p->unkB98);
        collect_world_resource_positions_adapter(p->unk1E2);
    }
    if (p->unkAB8 != 0) {
        Char_DoZoneAction(p, 1);
        serialize_actor_state_message_candidate(p, 3);
        serialize_actor_state_message_candidate(p, 1);
        return;
    }
    switch (p->act[0]) {
    case 4:
        p->unkBA4 |= 4;
        return;
    case 1:
    case 2:
    case 3:
    case 5:
    default:
        if (p->unk54F == 0x28) {
            p->unkBA4 |= 4;
            return;
        }
        if (p->unkBA0 & 0x40000) {
            force_player_terminal_state(0);
            serialize_actor_state_message_candidate(p, 1);
            return;
        }
        if (p->unkBA0 & 0x4A0) {
            Char_DropHeldItems(p, 0);
            p->unk54F = 0xA0;
            p->act[0] = 4;
            p->act[1] = 8;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p);
            p->unkBA0 |= 0x1000;
            serialize_actor_state_message_candidate(p, 1);
            return;
        }
        if (p->unk544 == 0 && !(p->unkBA0 & 0x18)) {
            select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(p, 0);
            return;
        }
        if (p->unkBA4 & 1) {
            p->unkBA4 &= ~1;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p);
            serialize_actor_state_message_candidate(p, 1);
            return;
        }
        p->unkBA4 |= 4;
        return;
    }
}

/* The others. */
void Player_RoomStartOther(DrawObjFull *p) {
    if (is_session_submode_1_or_2() == 0) {
        p->unk1E2 = D_00306590.unk1C;
        p->visible = 1;
        p->unk54F = 0;
        p->unk548 &= ~1;
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 1;
        p->act[3] = 0;
        Char_SaveStart(p);
        Char_StartMotion(p, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(p);
        return;
    }
    if (is_idle() == 1 && p->isNpc != 0) {
        if (p->unkBA0 & 0x40) {
            p->unkBA4 |= 4;
            return;
        }
        if (!(p->unkBA4 & 0x80) || (p->unkBA4 & 1)) {
            p->unkBA4 &= ~0x81;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p);
            return;
        }
    }
    if (p->unkBA0 & 0x120) {
        p->unkBA0 |= 0x40;
    }
    if (p->unk1E2 == D_00306590.unk1C) {
        if (p->act[0] == 1 && p->act[1] == 0xD7) {
            p->unkBA4 &= ~1;
        }
        if (p->unkBA4 & 1) {
            p->unkBA4 &= ~1;
            switch (p->act[0]) {
            case 4:
                p->unkBA4 |= 4;
                return;
            case 1:
                if (p->act[1] == 0x60) {
                    p->unkBA4 |= 4;
                    return;
                }
            case 0:
            case 2:
            case 3:
            case 5:
            default:
                p->act[0] = 1;
                p->act[1] = 0;
                p->act[2] = 0;
                p->act[3] = 0;
                Char_SaveStart(p);
                return;
            case 6:
            case 7:
                break;
            }
        } else {
            p->unkBA4 |= 4;
            return;
        }
    }
    if (p->unkBA0 & 0x40) {
        p->unkBA4 &= ~1;
    } else {
        p->unkBA4 &= ~0x81;
    }
}

/* A player's state when a room starts. */
void Player_RoomStart(DrawObjFull *p) {
    u8 i;

    if (p->active == 0) {
        return;
    }
    p->unkBA0 &= ~0x10000;
    p->unkD32 = 0;
    clear_motion_links_over_node_tree(*(void **)((u8 *)p->model + 0x820));
    p->unk4E4[0] = 0;
    p->unk4E4[1] = 0;
    p->unk4E4[2] = 0;
    for (i = 0; i < 12; i++) {
        memset((u8 *)p + 0x1E4 + i * 0x20, 0, 0x20);
    }
    p->unkBA4 |= 0x08000000;
    p->unkBD0 = 0;
    p->unkCE8 = -1;
    p->unkCEC = 0;
    p->unkCF0 = 0;
    p->unkBA4 &= ~0xC000;
    p->unkBA0 &= 0xDBD7FFFF;
    p->unk548 &= ~1;
    p->unkB90 = 0;
    p->unk520 = 0;
    p->unkF4[0x13F - 0xF4] = 0;
    p->unkC64 = 0;
    if ((p->unkBA4 & 0x80) && p->unkAD4 == 2) {
        p->unkAD4 = 0;
    }
    if (is_idle() == 1) {
        if (p->kind == 0) {
            Player_RoomStartOwn(p);
        } else {
            Player_RoomStartOther(p);
        }
        if (p->isNpc != 0) {
            refresh_single_actor_active_room_transition_candidate(p, 0);
        }
    } else if (p->kind == D_0048BF60.unk1D) {
        Player_RoomStartOwn(p);
    } else {
        Player_RoomStartOther(p);
    }
    route_session_op_two_zero_args(p->kind);
}

/* The players when a room starts, then what goes with them. */
void Players_RoomStart(void) {
    DrawObjFull *p;
    Thing *t;
    u8 i;

    if (is_idle() == 1) {
        func_00825E30(2);
    }
    for (i = 0; i < D_0023BE14; i++) {
        Player_RoomStart(&D_00476DD0[i]);
    }
    if (is_idle() == 1) {
        func_00825E30(0);
    }
    for (i = 0; i < D_0023BE14; i++) {
        p = &D_00476DD0[i];
        if (D_00306590.unk1C == p->unk1E2) {
            construct_up_to_three_parent_bound_resource21_effect_variants_in_scenario18(p);
        }
        if (p->unkBA0 & 2) {
            construct_context_attached_type15_effect_with_random_counter_candidate(p);
        }
    }
    p = &D_00476DD0[D_0048BF60.unk1D];
    for (t = D_0023BDF4; t != NULL; t = t->next) {
        if (t->active != 0 && t->visible != 0) {
            if (*(u8 *)((s32)p + t->kind + 0xFB0) != 0xFF) {
                (*(u8 *)((s32)p + t->kind + 0xFB0))++;
            }
        }
    }
}

/* Once a frame: each active player's control step, movement, area checks and flags (offline, each one is "us"
   in turn while it runs). */
#ifdef VERSION_F2
/* File 2's own: the area's table (0x40 bytes each; 0x19: which players (1 << kind) its entering touches), and the
   area functions and others it calls instead. */
typedef struct {
    u8 unk0[0x19];
    u8 who;             /* 0x19 */
    u8 unk1A[0x40 - 0x1A];
} AreaDef;

extern AreaDef D_00395720[];
void func_00640410(DrawObjFull *p);
s32 func_00638990(DrawObjFull *p);
void nudge_actor_by_surface_offset(DrawObjFull *p);
s32 f2_func_0068B150(s8 *area, f32 *pos);
f32 func_0068B270(u8 area);
void func_0068AA90(u8 idx, u8 bit);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item);
s32 disabled_feature_query_zero(s32 flag);
void func_0063E070(DrawObjFull *p, s32 a);

/* Once a frame: the players (offline, each one is "us" in turn while it runs). */
void Players_Update(void) {
    u8 i;
    DrawObjFull *p;
    s8 area;

    if (is_idle() == 1) {
        refresh_eight_single_actor_status_snapshots_candidate();
    }
    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active == 0) {
            continue;
        }
        D_0023BF0C = 0;
        p->unk190 = 0x1FFFF;
        *(s32 *)p->unk194 = 0;
        p->unkC82 = 0;
        p->unkD92 = 0;
        p->unkBB5[1] = 0;
        p->unk54A = 0;
        p->unkBDC[0] = 0;
        p->unkBDC[1] = 0;
        p->unk548 &= ~2;
        p->unkBA0 &= 0xFBFF77FF;
        p->unkBA4 &= ~0x40;
        p->unk553 = 1;
        p->unkCAA[3] = 0;
        p->unkFAB = 0;
        if (p->unk31[1] == 0xFF) {
            p->unk31[1] = 0;
        }
        if (is_idle() == 1) {
            D_0048BF60.unk1D = p->kind;
            if (p->isNpc != 0) {
                update_single_actor_observations_goal_and_action_candidate(p);
            }
        }
        if (D_0048BF60.unk28 == 0) {
            if (p->unk1E2 != D_00306590.unk1C) {
                p->visible = 0;
                if (is_idle() == 1) {
                    tick_actor_persistent_response_gauge_auxiliary_and_terminal_flags_candidate(p);
                }
                p->unkC53 = 0;
                p->unkBA0 &= ~0x2000;
                p->unkBA0 &= 0xFEFFFFFF;
                p->unkBA4 &= 0xFA9CFEFF;
                continue;
            }
            if (!(p->unkBA0 & 0x100)) {
                p->visible = 1;
            }
        }
        Char_LinkFace(p);
        copy_mapped_input_to_actor(p);
        p->unkBA4 &= 0xFA9DFFFF;
        if (is_session_submode_1_or_2() == 1 && p->kind != D_0048BF60.unk1D) {
            memset(&p->ctrl, 0, sizeof(Ctrl));
        }
        Player_StepHeldStill(p);
        func_00640410(p);
        if (func_00638990(p) != 0) {
            Char_UpdateMatrix(p);
            p->unk54A |= 4;
        } else {
            build_rotated_actor_displacement_candidate_0062CA30(p);
            Char_UpdateMatrix(p);
        }
        Char_StepCollSphere(p);
        enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate(p);
        if (p->unkBA4 & 0x08000000) {
            p->unkBA4 &= ~0x08000000;
            func_00346B90(p);
        }
        nudge_actor_by_surface_offset(p);
        if (f2_func_0068B150(&area, p->unk38) != 0) {
            p->unk170 += func_0068B270(p->unkCB0);
            p->unk54A |= 1;
            if (p->unkBA0 & 0x100) {
                p->unkBA0 &= 0xFEFFFFFF;
                if ((1 << (p->kind & 3)) & D_00395720[p->unkCB0].who) {
                    func_0068AA90(p->unkCB0, p->kind);
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(p, 6, p->unkCB0);
                }
            } else {
                p->unkBA0 |= 0x1000000;
            }
        } else if ((p->unkBA0 & 0x1000000) && !(p->unk54A & 2)) {
            if ((1 << (p->kind & 3)) & D_00395720[p->unkCB0].who) {
                func_0068AA90(p->unkCB0, p->kind);
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(p, 6, p->unkCB0);
            }
            p->unkBA0 &= 0xFEFFFFFF;
        }
        tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter(p);
        if (p->unkD92 != 0) {
            serialize_actor_state_message_candidate(p, 7);
            p->unkD92 = 0;
        }
        p->unkC53 = 0;
        FIELD(p, u8, 0x10D1) = 0;   /* (its unk10A9: File 2's fields past 0xFB0 aren't all mapped) */
        if (disabled_feature_query_zero(8)) {
            p->unkBA0 |= 0x10000000;
        } else {
            p->unkBA0 &= 0xEFFFFFFF;
        }
        func_0063E070(p, 0);
        if (p->kind == D_0048BF60.unk1D) {
            D_0048BF60.unkB9 = 0;
        }
    }
    if (is_idle() == 1) {
        D_0048BF60.unk1D = 0;
    }
}
#else
void Players_Update(void) {
    u8 i;
    DrawObjFull *p;
    s8 area;

    if (is_idle() == 1) {
        refresh_eight_single_actor_status_snapshots_candidate();
    }
    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active == 0) {
            continue;
        }
        D_0023BF0C = 0;
        p->unk190 = 0x1FFFF;
        *(s32 *)p->unk194 = 0;
        p->unkC82 = 0;
        p->unkD92 = 0;
        p->unkB9D[1] = 0;
        p->unk54A = 0;
        p->unkBDC[0] = 0;
        p->unkBDC[1] = 0;
        p->unkBA0 &= 0xDDFDFFFF;
        p->unkBA4 &= ~0x40;
        p->unk553 = 1;
        if (p->unk31[1] == 0xFF) {
            p->unk31[1] = 0;
        }
        if (is_idle() == 1) {
            D_0048BF60.unk1D = p->kind;
            if (p->isNpc != 0) {
                update_single_actor_observations_goal_and_action_candidate(p);
            }
        }
        if (D_0048BF60.unk28 == 0) {
            if (p->unk1E2 != D_00306590.unk1C) {
                p->visible = 0;
                if (is_idle() == 1) {
                    tick_actor_persistent_response_gauge_auxiliary_and_terminal_flags_candidate(p);
                }
                p->unkC53 = 0;
                p->unkBA0 &= 0xFF7FFFFF;
                p->unkBA0 &= ~0x4000;
                p->unkBA4 &= 0xFA9CFEFF;
                continue;
            }
            if (!(p->unkBA0 & 0x100)) {
                p->visible = 1;
            }
        }
        Char_LinkFace(p);
        copy_mapped_input_to_actor(p);
        p->unkBA4 &= 0xFA9DFFFF;
        if (is_session_submode_1_or_2() == 1 && p->kind != D_0048BF60.unk1D) {
            memset(&p->ctrl, 0, sizeof(Ctrl));
        }
        Player_StepHeldStill(p);
        Player_Step(p);
        if (Char_StepNetPush(p) != 0) {
            Char_UpdateMatrix(p);
            p->unk54A |= 4;
        } else {
            build_rotated_actor_displacement_candidate_0062CA30(p);
            Char_UpdateMatrix(p);
        }
        Char_StepCollSphere(p);
        enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate(p);
        if (p->unkBA4 & 0x08000000) {
            p->unkBA4 &= ~0x08000000;
            func_00346B90(p);
        }
        if (RoomObj_FindUnder(&area, p->unk38) != 0) {
            p->unkBA0 |= 0x4000;
            if (p->unkCB0 != area) {
                RoomObj_MoveChar(area, p->unkCB0);
                p->unkCB0 = area;
            }
            p->unk170 += RoomObj_GetLift(p->unkCB0);
            p->unk54A |= 1;
        } else {
            if ((p->unkBA0 & 0x4000) && !(p->unk54A & 2)) {
                RoomObj_MoveChar(-1, p->unkCB0);
                p->unkCB0 = 0;
            }
            p->unkBA0 &= ~0x4000;
        }
        tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter(p);
        if (p->unkD92 != 0) {
            serialize_actor_state_message_candidate(p, 7);
            p->unkD92 = 0;
        }
        p->unkC53 = 0;
        p->unk10A9 = 0;
        p->unkBA0 &= 0xFFBFFFFF;
        if (p->kind == D_0048BF60.unk1D) {
            D_0048BF60.unkB9 = 0;
        }
    }
    if (is_idle() == 1) {
        D_0048BF60.unk1D = 0;
    }
}
#endif

/* Once a frame, after the players' update: their motions, and the play record. */
#ifdef NON_MATCHING /* not matching: File 1: 99 instructions differ (original: 225), File 2: 193 instructions differ (original: 238) */
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void) {
    DrawObjFull *p;
    f32 h;
    u32 i;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active == 0) {
            continue;
        }
        if (is_idle() == 1) {
            D_0048BF60.unk1D = p->kind;
        }
        p->unkBA4 &= ~0x80;
        if (p->unkBA0 & 0x80000000) {
            Char_UpdateHeldItem(p);
        }
        if (p->unk1E2 != D_00306590.unk1C) {
            continue;
        }
        Zone_CheckFloorSwitches(p);
        remap_actor_substate_after_surface_type_change_candidate(p);
        if (p->type == 0) {
            if (p->act[0] == 1 && !(p->unkBA0 & 0x80)) {
                switch (p->unk54F) {
                case 0:
                    if (p->act[1] != 0) {
                        Char_ReadHeadTurn(p, 1);
                    } else {
                        Char_UpdateHeadLook(p, 1);
                    }
                    break;
                case 1:
                case 3:
                case 25:
                    Char_UpdateHeadLook(p, 1);
                    break;
                case 2:
                    switch (p->unk520) {
                    default:
                        Char_UpdateHeadLook(p, 1);
                        break;
                    case 0x2011:
                    case 0x2014:
                        Char_ReadHeadTurn(p, 1);
                        break;
                    }
                    break;
                default:
                    Char_ReadHeadTurn(p, 1);
                    break;
                }
            } else {
                Char_ReadHeadTurn(p, 1);
            }
        }
        Char_UpdateFace(p);
        if (is_locally_controlled_actor(p) == 1 && !(p->unkBA0 & 4)) {
            D_00389650.dist += flAbs(*(f32 *)&p->unk4E4[2]);
            if (p->unkBA0 & 1) {
                D_00389650.status1++;
            } else if (p->unkBA0 & 2) {
                D_00389650.status2++;
            } else {
                h = (f32)p->unk544 / (f32)(p->unk546 < p->unk544 ? p->unk544 : p->unk546);
                if (h >= 0.75f) {
                    D_00389650.fine++;
                } else if (h >= 0.5f) {
                    D_00389650.caution++;
                } else if (h >= 0.25f) {
                    D_00389650.caution++;
                } else {
                    D_00389650.danger++;
                }
            }
        }
    }
    if (is_idle() == 1) {
        D_0048BF60.unk1D = 0;
    }
}
#endif

/* Takes the room's start points from f and puts each player not yet placed (and not in one of
   the 0x5E0 states) on its own. */
void func_00631290(s32 *f) {
    DrawObjFull *p;
    StartPoint *s;
    u8 i;
    u32 n;

    D_0023BE10 = f[0];
    flMemcpy(D_00489C10, f + 1, D_0023BE10 * sizeof(StartPoint));
    n = D_0023BE14;
    for (i = 0; i < n; i++) {
        p = &D_00476DD0[i];
        if (p->active != 0 && ((ScenePlaces *)&D_0048AC10)->place[i].placed == 0 && !(p->unkBA0 & 0x5E0)) {
            s = &D_00489C10[((ScenePlaces *)&D_0048AC10)->place[i].point];
            p->unk38[0] = s->x;
            p->unk38[1] = s->y;
            p->unk38[2] = s->z;
            p->unk90 = 0;
            p->unk92 = s->angle;
            p->unk94 = 0;
            ((ScenePlaces *)&D_0048AC10)->place[i].placed = 1;
            p->unkBA4 |= 1;
        }
    }
}
