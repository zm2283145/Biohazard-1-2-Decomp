// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > player_12.c */
/* The players when a room starts. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "gamedecl.h"
#include "partner_ai_talking.h"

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

extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;              /* players */
extern Thing *gEnemyList;           /* the room's things */
extern s16 D_0023BF0C;
extern PlayRecord gScoreRecords;
extern s32 D_0023BE10;          /* start points */
extern StartPoint D_00489C10[];

void *memset(void *p, s32 c, u32 n);
s32 is_session_submode_1_or_2(void);
void clear_motion_links_over_node_tree(void *bones);
void func_00825E30(s32 a);
void refresh_single_actor_active_room_transition_candidate(DrawObjFull *p, s32 a);
void deactivate_type_four_position_records(u8 a);
void collect_item_positions(u16 scenario);
void Char_DoZoneAction(DrawObjFull *p, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *p, s32 a);
void Char_DropHeldItems(DrawObjFull *p, s32 a);
void Char_SaveStart(DrawObjFull *p);
void Char_PickEndAction(DrawObjFull *p, s32 a);
void Char_StartMotion(DrawObjFull *p, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *p);
void Effect_SpawnPlayerFollowers(DrawObjFull *p);
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *p);
void update_single_actor_observations_goal_and_action_candidate(DrawObjFull *p);
void Char_TickGaugeFlags(DrawObjFull *p);
void Char_LinkFace(void *o);
void copy_mapped_input_to_actor(DrawObjFull *p);
void Player_StepHeldStill(DrawObjFull *p);
void Player_Step(void *o);
s32 Char_StepNetPush(DrawObjFull *p);
void Char_UpdateMatrix(void *o);
void Char_RotatedDisplacement(void *o);
void Char_StepCollSphere(void *o);
void Actor_QueueTagged(void *o);
void Character_TurnSphereCentre(DrawObjFull *o);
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

#ifdef VERSION_F2
void func_0068B8E0(void);
void set_players_area_mode(void);
void kill_player_actor(s32 restore);
#endif

/* Us (or, online, a player of this machine).
   File 2 clears the reservations only for a player, also resets the area mode, and uses its own status bits.
   Both games. */
void Player_RoomStartOwn(DrawObjFull *p) {
    p->room = gOptions.room;
    p->visible = 1;
    if (is_session_offline() == 1) {
#ifdef VERSION_F2
        /* File 2 clears the reservations only for a player, and resets the area's mode. */
        if (p->isNpc == 0) {
            ItemSlot_ClearAllReservations();
            func_0068B8E0();
        }
        set_players_area_mode();
#else
        ItemSlot_ClearAllReservations();
#endif
    }
    if (p->character == 2 && p->isNpc == 0) {
        deactivate_type_four_position_records(p->character);
        collect_item_positions(p->room);
    }
    if (p->doorPending != 0) {
        Char_DoZoneAction(p, 1);
        serialize_actor_state_message_candidate(p, 3);
        serialize_actor_state_message_candidate(p, 1);
        return;
    }
    switch (p->act[0]) {
    case 4:
        p->flags |= 4;
        return;
    case 1:
    case 2:
    case 3:
    case 5:
    default:
        if (p->motionKind == 0x28) {
            p->flags |= 4;
            return;
        }
        if (p->status & VER(0x40000, 0x100000)) {
            VER(force_player_terminal_state, kill_player_actor)(0);
            serialize_actor_state_message_candidate(p, 1);
            return;
        }
        if (p->status & VER(0x4A0, 0x70)) {
            Char_DropHeldItems(p, 0);
            p->motionKind = 0xA0;
            p->act[0] = 4;
            p->act[1] = 8;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p);
            p->status |= VER(0x1000, 0x400000);
            serialize_actor_state_message_candidate(p, 1);
            return;
        }
        if (p->hp == 0 && !(p->status & VER(0x18, 0x8))) {
            Char_PickEndAction(p, 0);
            return;
        }
        if (p->flags & 1) {
            p->flags &= ~1;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p);
            serialize_actor_state_message_candidate(p, 1);
            return;
        }
        p->flags |= 4;
        return;
    }
}

/* The others.
   File 1 only. */
void Player_RoomStartOther(DrawObjFull *p) {
    if (is_session_submode_1_or_2() == 0) {
        p->room = gOptions.room;
        p->visible = 1;
        p->motionKind = 0;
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
    if (is_session_offline() == 1 && p->isNpc != 0) {
        if (p->status & 0x40) {
            p->flags |= 4;
            return;
        }
        if (!(p->flags & 0x80) || (p->flags & 1)) {
            p->flags &= ~0x81;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p);
            return;
        }
    }
    if (p->status & 0x120) {
        p->status |= 0x40;
    }
    if (p->room == gOptions.room) {
        if (p->act[0] == 1 && p->act[1] == 0xD7) {
            p->flags &= ~1;
        }
        if (p->flags & 1) {
            p->flags &= ~1;
            switch (p->act[0]) {
            case 4:
                p->flags |= 4;
                break;
            case 1:
                if (p->act[1] == 0x60) {
                    p->flags |= 4;
                    break;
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
                break;
            case 6:
            case 7:
                break;
            }
        } else {
            p->flags |= 4;
        }
    } else if (p->status & 0x40) {
        p->flags &= ~1;
    } else {
        p->flags &= ~0x81;
    }
}

/* A player's state when a room starts.
   File 1 only. */
void Player_RoomStart(DrawObjFull *p) {
    u8 i;

    if (p->active == 0) {
        return;
    }
    p->status &= ~0x10000;
    p->fired = 0;
    clear_motion_links_over_node_tree(*(void **)((u8 *)p->model + 0x820));
    p->unk4E4[0] = 0;
    p->unk4E4[1] = 0;
    p->unk4E4[2] = 0;
    for (i = 0; i < 12; i++) {
        memset((u8 *)p + 0x1E4 + i * 0x20, 0, 0x20);
    }
    p->flags |= 0x08000000;
    p->unkBD0 = 0;
    p->fadeColor = -1;
    p->fadeStep = 0;
    p->fadeTime = 0;
    p->flags &= ~0xC000;
    p->status &= 0xDBD7FFFF;
    p->unk548 &= ~1;
    p->tilt = 0;
    p->motion = 0;
    p->unkF4[0x13F - 0xF4] = 0;
    p->unkC64 = 0;
    if ((p->flags & 0x80) && p->reactionPending == 2) {
        p->reactionPending = 0;
    }
    if (is_session_offline() == 1) {
        if (p->kind == 0) {
            Player_RoomStartOwn(p);
        } else {
            Player_RoomStartOther(p);
        }
        if (p->isNpc != 0) {
            refresh_single_actor_active_room_transition_candidate(p, 0);
        }
    } else if (p->kind == gGame.playerNo) {
        Player_RoomStartOwn(p);
    } else {
        Player_RoomStartOther(p);
    }
    route_session_op_two_zero_args(p->kind);
}

#ifdef VERSION_F2
void func_00640100(DrawObjFull *p);
#endif
/* The players when a room starts, then what goes with them.
   Both games. */
void Players_RoomStart(void) {
    DrawObjFull *p;
    Thing *t;
    u8 i;

    if (is_session_offline() == 1) {
        func_00825E30(2);
    }
    for (i = 0; i < D_0023BE14; i++) {
#ifdef VERSION_F2
        func_00640100(&gPlayers[i]);
#else
        Player_RoomStart(&gPlayers[i]);
#endif
    }
    if (is_session_offline() == 1) {
        func_00825E30(0);
    }
    for (i = 0; i < D_0023BE14; i++) {
        p = &gPlayers[i];
#ifndef VERSION_F2
        if (gOptions.room == p->room) {
            Effect_SpawnPlayerFollowers(p);
        }
#endif
        if (p->status & 2) {
            construct_context_attached_type15_effect_with_random_counter_candidate(p);
        }
    }
    p = &gPlayers[gGame.playerNo];
    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->active != 0 && t->visible != 0) {
            if (*(u8 *)((s32)p + t->kind + CHR_VER(0xFB0, 0xFCC)) != 0xFF) {
                (*(u8 *)((s32)p + t->kind + CHR_VER(0xFB0, 0xFCC)))++;
            }
        }
    }
}

/* Once a frame: each active player's control step, movement, area checks and flags (offline, each one is "us"
   in turn while it runs).
   File 1 only. */
#ifdef VERSION_F2
/* File 2's own: the area's table (0x40 bytes each; 0x19: which players (1 << kind) its entering touches), and the
   area functions and others it calls instead. */
typedef struct {
    u8 unk0[0x19];
    u8 who;             /* 0x19 */
    u8 unk1A[0x40 - 0x1A];
} AreaDef;

extern AreaDef gRoomObjects[];
s32 func_00638990(DrawObjFull *p);
void nudge_actor_by_surface_offset(DrawObjFull *p);
s32 f2_func_0068B150(s8 *area, f32 *pos);
f32 func_0068B270(u8 area);
void func_0068AA90(u8 idx, u8 bit);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item);
s32 disabled_feature_query_zero(s32 flag);
void func_0063E070(DrawObjFull *p, s32 a);

/* Once a frame: the players (offline, each one is "us" in turn while it runs).
   File 2 only. */
void Players_Update(void) {
    u8 i;
    DrawObjFull *p;
    s8 area;

    if (is_session_offline() == 1) {
        Players_UpdateDanger();
    }
    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        D_0023BF0C = 0;
        p->collMask = 0x1FFFF;
        *(s32 *)p->unk194 = 0;
        p->usedSlot = 0;
        p->itemEvents = 0;
        p->unkBB5[1] = 0;
        p->moveFlags = 0;
        p->headAngleSet[0] = 0;
        p->headAngleSet[1] = 0;
        p->unk548 &= ~2;
        p->status &= 0xFBFF77FF;
        p->flags &= ~0x40;
        p->castsShadow = 1;
        p->unkCAA[3] = 0;
        p->unkFAB = 0;
        if (p->unk31[1] == 0xFF) {
            p->unk31[1] = 0;
        }
        if (is_session_offline() == 1) {
            gGame.playerNo = p->kind;
            if (p->isNpc != 0) {
                update_single_actor_observations_goal_and_action_candidate(p);
            }
        }
        if (gGame.unk28 == 0) {
            if (p->room != gOptions.room) {
                p->visible = 0;
                if (is_session_offline() == 1) {
                    Char_TickGaugeFlags(p);
                }
                p->hasTarget = 0;
                p->status &= ~0x2000;
                p->status &= 0xFEFFFFFF;
                p->flags &= 0xFA9CFEFF;
                continue;
            }
            if (!(p->status & 0x100)) {
                p->visible = 1;
            }
        }
        Char_LinkFace(p);
        copy_mapped_input_to_actor(p);
        p->flags &= 0xFA9DFFFF;
        if (is_session_submode_1_or_2() == 1 && p->kind != gGame.playerNo) {
            memset(&p->ctrl, 0, sizeof(Ctrl));
        }
        Player_StepHeldStill(p);
        Player_Step(p);
        if (func_00638990(p) != 0) {
            Char_UpdateMatrix(p);
            p->moveFlags |= 4;
        } else {
            Char_RotatedDisplacement(p);
            Char_UpdateMatrix(p);
        }
        Char_StepCollSphere(p);
        Actor_QueueTagged(p);
        if (p->flags & 0x08000000) {
            p->flags &= ~0x08000000;
            Character_TurnSphereCentre(p);
        }
        nudge_actor_by_surface_offset(p);
        if (f2_func_0068B150(&area, p->pos) != 0) {
            p->floorY += func_0068B270(p->unkCB0);
            p->moveFlags |= 1;
            if (p->status & 0x100) {
                p->status &= 0xFEFFFFFF;
                if ((1 << (p->kind & 3)) & gRoomObjects[p->unkCB0].who) {
                    func_0068AA90(p->unkCB0, p->kind);
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(p, 6, p->unkCB0);
                }
            } else {
                p->status |= 0x1000000;
            }
        } else if ((p->status & 0x1000000) && !(p->moveFlags & 2)) {
            if ((1 << (p->kind & 3)) & gRoomObjects[p->unkCB0].who) {
                func_0068AA90(p->unkCB0, p->kind);
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(p, 6, p->unkCB0);
            }
            p->status &= 0xFEFFFFFF;
        }
        tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter(p);
        if (p->itemEvents != 0) {
            serialize_actor_state_message_candidate(p, 7);
            p->itemEvents = 0;
        }
        p->hasTarget = 0;
        FIELD(p, u8, CHR(0x10D1)) = 0;   /* (its unk10A9: File 2's fields past 0xFB0 aren't all mapped) */
        if (disabled_feature_query_zero(8)) {
            p->status |= 0x10000000;
        } else {
            p->status &= 0xEFFFFFFF;
        }
        func_0063E070(p, 0);
        if (p->kind == gGame.playerNo) {
            gGame.unkB9 = 0;
        }
    }
    if (is_session_offline() == 1) {
        gGame.playerNo = 0;
    }
}
#else
void Players_Update(void) {
    u8 i;
    DrawObjFull *p;
    s8 area;

    if (is_session_offline() == 1) {
        Players_UpdateDanger();
    }
    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        D_0023BF0C = 0;
        p->collMask = 0x1FFFF;
        *(s32 *)p->unk194 = 0;
        p->usedSlot = 0;
        p->itemEvents = 0;
        p->unkB9D[1] = 0;
        p->moveFlags = 0;
        p->headAngleSet[0] = 0;
        p->headAngleSet[1] = 0;
        p->status &= 0xDDFDFFFF;
        p->flags &= ~0x40;
        p->castsShadow = 1;
        if (p->unk31[1] == 0xFF) {
            p->unk31[1] = 0;
        }
        if (is_session_offline() == 1) {
            gGame.playerNo = p->kind;
            if (p->isNpc != 0) {
                update_single_actor_observations_goal_and_action_candidate(p);
            }
        }
        if (gGame.unk28 == 0) {
            if (p->room != gOptions.room) {
                p->visible = 0;
                if (is_session_offline() == 1) {
                    Char_TickGaugeFlags(p);
                }
                p->hasTarget = 0;
                p->status &= 0xFF7FFFFF;
                p->status &= ~0x4000;
                p->flags &= 0xFA9CFEFF;
                continue;
            }
            if (!(p->status & 0x100)) {
                p->visible = 1;
            }
        }
        Char_LinkFace(p);
        copy_mapped_input_to_actor(p);
        p->flags &= 0xFA9DFFFF;
        if (is_session_submode_1_or_2() == 1 && p->kind != gGame.playerNo) {
            memset(&p->ctrl, 0, sizeof(Ctrl));
        }
        Player_StepHeldStill(p);
        Player_Step(p);
        if (Char_StepNetPush(p) != 0) {
            Char_UpdateMatrix(p);
            p->moveFlags |= 4;
        } else {
            Char_RotatedDisplacement(p);
            Char_UpdateMatrix(p);
        }
        Char_StepCollSphere(p);
        Actor_QueueTagged(p);
        if (p->flags & 0x08000000) {
            p->flags &= ~0x08000000;
            Character_TurnSphereCentre(p);
        }
        if (RoomObj_FindUnder(&area, p->pos) != 0) {
            p->status |= 0x4000;
            if (p->unkCB0 != area) {
                RoomObj_MoveChar(area, p->unkCB0);
                p->unkCB0 = area;
            }
            p->floorY += RoomObj_GetLift(p->unkCB0);
            p->moveFlags |= 1;
        } else {
            if ((p->status & 0x4000) && !(p->moveFlags & 2)) {
                RoomObj_MoveChar(-1, p->unkCB0);
                p->unkCB0 = 0;
            }
            p->status &= ~0x4000;
        }
        tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter(p);
        if (p->itemEvents != 0) {
            serialize_actor_state_message_candidate(p, 7);
            p->itemEvents = 0;
        }
        p->hasTarget = 0;
        p->unk10A9 = 0;
#ifdef VERSION_F1_PAL
        if (disabled_feature_query_zero(8)) {    /* SLES_515.89 asks, as File 2 does, with File 1's bit */
            p->status |= 0x400000;
        } else {
            p->status &= 0xFFBFFFFF;
        }
#else
        p->status &= 0xFFBFFFFF;
#endif
        if (p->kind == gGame.playerNo) {
            gGame.unkB9 = 0;
        }
    }
    if (is_session_offline() == 1) {
        gGame.playerNo = 0;
    }
}
#endif

/* Once a frame, after the players' update: their motions, and the play record.
   Both games. */
#ifdef NON_MATCHING /* not matching: File 1: 99 instructions differ (original: 225), File 2: 193 instructions differ (original: 238) */
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void) {
    DrawObjFull *p;
    f32 h;
    u32 i;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        if (is_session_offline() == 1) {
            gGame.playerNo = p->kind;
        }
        p->flags &= ~0x80;
        if (p->status & 0x80000000) {
            Char_UpdateHeldItem(p);
        }
        if (p->room != gOptions.room) {
            continue;
        }
        Zone_CheckFloorSwitches(p);
        remap_actor_substate_after_surface_type_change_candidate(p);
        if (p->type == 0) {
            if (p->act[0] == 1 && !(p->status & 0x80)) {
                switch (p->motionKind) {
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
                    switch (p->motion) {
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
        if (is_locally_controlled_actor(p) == 1 && !(p->status & 4)) {
            gScoreRecords.dist += flAbs(*(f32 *)&p->unk4E4[2]);
            if (p->status & 1) {
                gScoreRecords.status1++;
            } else if (p->status & 2) {
                gScoreRecords.status2++;
            } else {
                h = (f32)p->hp / (f32)(p->maxHp < p->hp ? p->hp : p->maxHp);
                if (h >= 0.75f) {
                    gScoreRecords.fine++;
                } else if (h >= 0.5f) {
                    gScoreRecords.caution++;
                } else if (h >= 0.25f) {
                    gScoreRecords.caution++;
                } else {
                    gScoreRecords.danger++;
                }
            }
        }
    }
    if (is_session_offline() == 1) {
        gGame.playerNo = 0;
    }
}
#endif

/* Takes the room's start points from f and puts each player not yet placed (and not in one of
   the 0x5E0 states) on its own.
   File 1 only. */
void func_00631290(s32 *f) {
    DrawObjFull *p;
    StartPoint *s;
    u8 i;
    u32 n;

    D_0023BE10 = f[0];
    flMemcpy(D_00489C10, f + 1, D_0023BE10 * sizeof(StartPoint));
    n = D_0023BE14;
    for (i = 0; i < n; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && ((ScenePlaces *)&D_0048AC10)->place[i].placed == 0 && !(p->status & 0x5E0)) {
            s = &D_00489C10[((ScenePlaces *)&D_0048AC10)->place[i].point];
            p->pos[0] = s->x;
            p->pos[1] = s->y;
            p->pos[2] = s->z;
            p->unk90 = 0;
            p->unk92 = s->angle;
            p->unk94 = 0;
            ((ScenePlaces *)&D_0048AC10)->place[i].placed = 1;
            p->flags |= 1;
        }
    }
}
