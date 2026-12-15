/* FILE 1 ONLY | game > player > player_25_f1.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "vu0.h"

void *mflRetrieve(u16 handle);

typedef struct {
    u8 base;
    u8 stride;
    u16 pad2;
    u16 slot[1];
} MotionSlots;

/* Tells whether the motion in the given slot of the actor's shared motion set is one its current state can play. */
s32 is_motion_resource_node_layout_compatible_candidate(Thing *t, s64 slot);
void func_005A1680(DrawObjFull *o, s16 motion);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s32 tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(DrawObjFull *o, f32 speed);
void restore_model_node_track_ids_from_kind_table(DrawObjFull *o);

/* Steps an actor's motion by tick: a single-layer set with a compatible node layout is stepped under temporary node track ids,
   any other set is stepped layer by layer. */
s8 advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o);

/* A weapon kind's record: its flags. */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;

/* An actor as the hit reactions see it: the height class of the hit, in what object.h has as the last part flags. */
typedef struct {
    u8 pad0[0x140];
    s8 heightClass;
} HitView;
extern ActionWeaponRow D_006E5940[];
extern s16 D_003967F4[][0x1E];
void Char_SaveStart(DrawObjFull *o);
s32 is_idle(void);

/* A custom actor's record: its id and the table indexes of its health, size and speed bands. */
typedef struct {
    u16 id;
    u8 pad2;
    u8 healthBand;
    u8 healthFraction;
    u8 flagByte;
    u8 speedBand;
    u8 pad7;
    f32 turnRate;
} CustomRecord;

/* A health band: the least and the most health an actor of the band can have. */
typedef struct {
    s16 lo;
    s16 hi;
} HealthBand;

/* Per actor id (0x14 bytes each): two bytes and two floats copied into the actor. */
typedef struct {
    u8 pad0[2];
    u8 byte2;
    u8 byte3;
    f32 size;
    f32 value;
    u8 padC[8];
} CustomIdRow;

/* The members of an actor that object.h does not name yet: bytes and floats at 0xAA8, 0xB99, 0xBBE, 0xBC0 and 0xBC4. */
typedef struct {
    u8 pad0[0xAA8];
    f32 unkAA8;
    u8 padAAC[0xB99 - 0xAAC];
    u8 unkB99;
    u8 unkB9A;
    u8 padB9B[0xBBE - 0xB9B];
    u8 unkBBE;
    u8 padBBF;
    f32 unkBC0;
    f32 unkBC4;
} CustomView;
extern CustomRecord D_00358F00[];
extern HealthBand D_006E6C10[];
extern f32 D_0023AE68[];
extern f32 D_006E6BD0[];
extern CustomIdRow D_006E2490[];
u16 random_number(s32 n);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);

/* The alignment target of an actor, which object.h does not name yet. */
typedef struct {
    u8 pad0[0xC34];
    f32 target[3];
    u8 padC40[0xC4C - 0xC40];
    s16 targetYaw;
} AlignView;
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
s16 func_346C50(f32 *from, f32 *to);

s32 is_session_submode_1_or_2(void);
void Player_Step(DrawObjFull *o);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);
void Char_UpdateMatrix(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);

extern s16 D_0023BF0C;
extern s8 D_0048BF88[];
extern u8 D_0048BF7D[];

/* The player members that object.h does not name. */
typedef struct {
    u8 pad0[0x194];
    s32 unk194;
} PlayerFrameView;

void remove_actor_room_owner_by_session_mode(u8 player);
void ItemSlot_ClearReservations(u8 p);
void reset_room_grid_object_request_state(u8 id);
s32 RoomObj_FindUnder(u8 *area, f32 *pos);
void decrement_room_grid_object_capacity(u8 id);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_Recover(DrawObjFull *o, s32 what);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_room_owner_by_session_mode(u8 player);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(DrawObjFull *o, s32 what);

extern u8 D_00477A80[][0x10E0];
extern u32 D_006E6C70[];
/* The play record: distance moved and frames spent in each condition. */
typedef struct {
    s32 dist;           /* 0x00 */
    u8 unk4[0x18 - 4];
    s32 fine;           /* 0x18 */
    s32 caution;        /* 0x1C */
    s32 danger;         /* 0x20 */
    s32 status1;        /* 0x24 */
    s32 status2;        /* 0x28 */
} PlayRecord;

extern DrawObjFull D_00476DD0[];
extern PlayRecord D_00389650;
void Zone_CheckFloorSwitches(void *o);
void remap_actor_substate_after_surface_type_change_candidate(void *o);
void Char_UpdateHeldItem(void *o);
void Char_ReadHeadTurn();
void Char_UpdateHeadLook();
void Char_UpdateFace(void *o);
s32 is_locally_controlled_actor(DrawObjFull *p);

/* The members of an actor's motion state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x20C];
    f32 unk20C;
    u8 pad210;
    s8 unk211;
} MotionView;
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, u8 holder);
ItemInfo *ItemSlot_GetInfo(u8 i);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(void *a, void *b, s32 mode);
void consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0(Thing *t);
extern u8 D_0048C02B[];

void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
s16 find_resource_id(s32 id);
void *func_00620280(void *at, u8 list, s8 where);
void initialize_render_work_resource_and_unit_parameters(void *p, s16 kind);

/* One member of each player's 0x10E0-byte record, as an array over the players. */
typedef struct {
    u16 v;
    u8 pad[0x10DE];
} SlotHalf;

typedef struct {
    u8 v;
    u8 pad[0x10DF];
} SlotByte;

typedef struct {
    s32 v;
    u8 pad[0x10DC];
} SlotValue;

extern SlotHalf D_00476FB2[];
extern SlotByte D_00477DC0[];
extern SlotHalf D_00477E5A[];
extern SlotValue D_00477E5C[];
void func_006ACE70(u16 a, u8 b, u8 c);

void actor_6bda50_command_state_four_noop(Npc *n);
void classify_command_admission(Npc *n);
void enter_command_state_two(Npc *n);
void initialize_command_state_one(Npc *n);
void tail_enter_command_625670_from_6bda50(Npc *n);
void tail_enter_command_625930_without(Npc *n);
void tail_enter_command_625c50_from_6bda50(Npc *n);
void tail_route_actor_motion_10a4_from_6bda50(Npc *n);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
s32 flush_queued_actor_control_publication_candidate(Npc *n);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
s32 actor_command_post_update_original_noop(Npc *n);

s32 Npc_GetLifeState(Npc *n);
void dispatch_class64_script_phases(Npc *n);
s32 tick_actor_related_record_retry_sequence_candidate(Npc *n, u8 *c);
s32 publish_zero_actor_transition_payload_candidate(u8 id);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
s32 roll_relocation_timers(void);
s32 func_0069C4C0(s32 a, s32 b);

#ifdef NON_MATCHING   /* 1 word differs: after the first switch the original jumps to a shared return-0 with a nop, mine fills the delay slot with the return-0 load */

s32 is_motion_resource_node_layout_compatible_candidate(Thing *t, s64 slot) {
    MotionSlots *set = t->motions[0];
    s16 *m;
    s32 n = (s16)slot;
    s32 h = set->slot[(n / 100) * 200 + (n % 100) * set->stride - set->base];

    if (h == 0) {
        return 1;
    }
    m = mflRetrieve(h);
    if (t->type != 1 && t->type != 0) {
        return 0;
    }
    if (t->unk54D == 1) {
        switch (m[1]) {
        case 0x16:
        case 0x49:
            return 1;
        }
    } else {
        switch (m[1]) {
        case 0x16:
        case 0x24:
            return 1;
        }
    }
    return 0;
}
#endif
#ifdef NON_MATCHING   /* 3 of 59 words: the original keeps the step result in v0 across the restore call. It matches when restore_model_node_track_ids_from_kind_table is a static function of this file, so it belongs in that function's unit (src/shared/game/thingmot.c) */

s8 advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o) {
    u8 *set = o->motions[0];
    s32 i;
    s8 r;

    if (set[1] == 1) {
        if (is_motion_resource_node_layout_compatible_candidate((Thing *)o, (s16)o->unk1F2)) {
            func_005A1680(o, (s16)o->unk1F2);
            r = advance_actor_animation_track_and_extract_motion_candidate(o, 0, tick);
            restore_model_node_track_ids_from_kind_table(o);
            return r;
        }
        return tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(o, tick);
    }
    for (i = set[0] + 1; (u32)i < (u32)(set[0] + set[1]); i++) {
        advance_actor_animation_track_and_extract_motion_candidate(o, i, tick);
    }
    return advance_actor_animation_track_and_extract_motion_candidate(o, set[0], tick);
}
#endif

/* Replaces the pending hit reaction of some hit classes with a fixed action (a fall, a recoil or a stagger), returning
   1 when it did; class 0x28 just clears the health. */
s32 override_hit_reaction(DrawObjFull *o) {
    switch (o->unk54F) {
    case 0xB:
        if (o->act[1] == 0x47) {
            ((HitView *)o)->heightClass = 2;
            o->act[0] = 3;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 0x31:
        o->act[0] = 3;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 0x27:
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 0x30:
        if (o->act[1] == 0xC5) {
            o->act[0] = 1;
            o->act[1] = 0xC7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (o->act[1] == 0xC8) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 0x28:
        o->unk544 = 0;
        return 1;
    case 0x1A:
        o->act[0] = 3;
        o->act[1] = 0x12;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* While in action 5, presses the 0x440 buttons for a computer-controlled partner, and when the held item's row allows
   it sets the 0x80 bit of unkCDD and returns 1. */
s32 ready_held_item_use(DrawObjFull *o) {
    s32 item;

    if (o->act[0] != 5) {
        return 0;
    }
    if (!(o->unkBA4 & 0x800000)) {
        return 0;
    }
    if (o->type == 0 && is_idle() == 1 && o->isNpc != 0 && (o->unkBA4 & 0x800000)) {
        o->ctrl.cur |= 0x440;
    }
    if (o->ctrl.cur & 0x440) {
        item = o->unkC7C;
        if (item != 0 && (D_006E5940[(u16)o->unkCA8].flags & 0x800) && D_003967F4[(u8)item][0] != 0) {
            *(s8 *)&o->unkCDD |= ~0x7F;   /* match: the original loads the byte signed */
            return 1;
        }
    }
    return 0;
}
#ifdef NON_MATCHING   /* 35 words (the original keeps the element addresses of both vectors in saved registers); next: try pointer locals for the three components */

/* Moves a point from one position toward another along a smooth curve: elapsed over total time picks the fraction along the line between them. */
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total) {
    f32 delta[3];
    f32 progress;
    f32 dist;

    if (total == 0.0f) {
        progress = 1.0f;
    } else {
        progress = elapsed / total;
    }
    progress = plFCVFcurveInterpolateHermite(progress, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    dist = progress * flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= dist;
    delta[1] *= dist;
    delta[2] *= dist;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif

/* Prepares an alignment target at the given radius from the contact point, facing the contact normal's direction; with a tolerance it refuses (returning 0) when the actor's heading is farther than that from the opposite direction. */
s32 prepare_contact_alignment(DrawObjFull *o, s32 tolerance, f32 radius) {
    AlignView *v = (AlignView *)o;
    s32 zero[3];
    s32 yaw;

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;
    yaw = func_346C50((f32 *)zero, o->unk534);
    if ((s16)tolerance != 0) {
        if (!(flAbs((f32)(s16)(o->unk92 - ((s16)yaw + 0x8000))) <= (f32)tolerance)) {
            return 0;
        }
    }
    v->target[0] = o->unk528[0] + radius * func_3400C0(yaw);
    v->target[2] = o->unk528[2] + radius * func_340100(yaw);
    v->target[1] = o->unk38[1];
    v->targetYaw = (s16)yaw + 0x8000;
    return 1;
}
#ifdef NON_MATCHING   /* 78 words (the original keeps five saved registers for the record walk and the table rows); next: try the table rows as pointers advanced with the record */

/* Gives an NPC with a custom id its health, modifiers, size and speeds from the record of its id: the health is drawn at random from the record's band. */
void initialize_custom_actor(DrawObjFull *o) {
    CustomView *v = (CustomView *)o;
    CustomRecord *rec = D_00358F00;
    s32 id;
    s32 hi;
    s32 lo;
    CustomIdRow *row;
    f32 size;

    if (o->unkBB4 != 0) {
        id = o->unkBB4 - 1;
        while (rec->id != 0x3E7 && rec->id != id) {
            rec++;
        }
        lo = D_006E6C10[rec->healthBand & 7].lo;
        hi = D_006E6C10[rec->healthBand & 7].hi;
        row = &D_006E2490[id];
        o->unk546 = lo + random_number(0) % (hi - lo + 1);
        o->unk544 = (f32)o->unk546 * D_0023AE68[rec->healthFraction & 7];
        v->unkBBE = rec->flagByte;
        v->unkBC0 = D_006E6BD0[rec->speedBand & 7];
        v->unkBC4 = rec->turnRate;
        v->unkB99 = row->byte2;
        v->unkB9A = row->byte3;
        v->unkAA8 = row->value;
        size = row->size;
        o->unkB4[2] = size;
        o->unkB4[1] = size;
        o->unkB4[0] = size;
    }
}
#endif

/* Takes a player out of play: releases its room ownership and held grid object, then starts its down action (dropping its held items), and announces the state when the player is local. */
void func_00637ED0(DrawObjFull *o) {
    u8 area;

    if (is_locally_controlled_actor(o) == 0) {
        remove_actor_room_owner_by_session_mode(o->kind);
        ItemSlot_ClearReservations(o->kind);
        if (o->unk54F == 8) {
            s32 held = o->unkCB0;
            if (held != 0) {
                u8 me = D_0048BF7D[0];
                u8 *slot = D_00477A80[me];
                if ((u8)held == *slot) {
                    *slot = 0;
                }
                reset_room_grid_object_request_state(o->unkCB0);
                o->unkCB0 = 0;
                o->unkBA0 &= ~0x04000000;
            }
        }
        if (o->unkBA0 & 0x4000) {
            o->unkBA0 &= ~0x4000;
            o->unkCB0 = 0;
            if (o->unk1E2 == D_00306590.unk1C) {
                if (RoomObj_FindUnder(&area, o->unk38) != 0) {
                    decrement_room_grid_object_capacity(area);
                }
            }
        }
    }
    if (!(o->unkBA0 & 4)) {
        o->unkBA0 &= ~0x18;
        Char_Recover(o, 5);
        o->unkBA0 &= ~0x80;
        o->unkBA0 |= 0x40000020;
        o->unkBA0 |= 4;
        o->unkBAC = D_006E6C70[o->unkB98];
        if (is_locally_controlled_actor(o) == 0) {
            Char_DropHeldItems(o, 1);
        }
        if (o->unk1E2 == D_00306590.unk1C) {
            if (o->unkBA4 & 0x100) {
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->unkBA0 |= 0x1000;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkBA0 |= 0x1000;
            }
        } else {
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
                case 10:
                case 11:
                case 21:
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    break;
                default:
                    o->unkBA0 |= 0x1000;
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 8;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    o->unkBA0 |= 0x1000;
                    break;
                }
                break;
            case 4:
                break;
            default:
                o->unkBA0 |= 0x1000;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkBA0 |= 0x1000;
                break;
            }
        }
        if (is_locally_controlled_actor(o) == 1) {
            request_room_owner_by_session_mode(o->kind);
            send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 1);
            send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 7);
        }
    }
}

/* Clears the transient per-frame fields of a player (draw flags, held item slot, item action, hit counters), gives it a shadow unless the room has none, wipes a remote player's controls, then runs its step, displacement and matrix updates. */
void reset_player_frame_and_step(DrawObjFull *o) {
    D_0023BF0C = 0;
    o->unk190 = 0x1FFFF;
    ((PlayerFrameView *)o)->unk194 = 0;
    o->unkC82 = 0;
    o->unkD92 = 0;
    o->unkB9D[1] = 0;
    o->unk54A = 0;
    o->unkBDC[0] = 0;
    o->unkBDC[1] = 0;
    if (D_0048BF88[0] == 0) {
        o->unk553 = 1;
    }
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == 0 && o->kind != D_0048BF7D[0]) {
            memset(&o->ctrl, 0, 0x30);
        }
    }
    o->unk31[1] = 0;
    Player_Step(o);
    build_rotated_actor_displacement_candidate_0062CA30(o);
    Char_UpdateMatrix(o);
}

/* Once a frame, after the players' update: their motions, and the play record.
   match: the head calls with one argument rely on the 1 left in a1 by the act[0] test, as in the original. */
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
                        Char_ReadHeadTurn(p);
                    } else {
                        Char_UpdateHeadLook(p);
                    }
                    break;
                case 1:
                case 3:
                case 25:
                    Char_UpdateHeadLook(p, 1);
                    break;
                case 2:
                    switch (p->unk520) {
                    case 0x2011:
                    case 0x2014:
                        Char_ReadHeadTurn(p);
                        break;
                    default:
                        Char_UpdateHeadLook(p);
                        break;
                    }
                    break;
                default:
                    Char_ReadHeadTurn(p, 1);
                    break;
                }
            } else {
                Char_ReadHeadTurn(p);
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
                h = (f32)p->unk544 / (f32)(p->unk546 >= p->unk544 ? p->unk546 : p->unk544);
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

/* Uses the held item when the use animation reaches its event frame, then ends the action early once the item stack is full or its use is done. */
void advance_item_use_phase_a(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    MotionView *v = (MotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->unk20C, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBA8);
    if (v->unk211 & 0x40) {
        if (it->unk24 == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == D_0048BF60.unk1D && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            return;   /* match: the original leaves this arm through its own jump */
        }
    }
}

/* Copies the actor's position into its matrix when it is in action 1, substate 0xF, and rebuilds its up-direction
   alignment. */
void refresh_scripted_actor_up_alignment_and_commit_local_world_motion(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 0xF) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, 0xBA3));
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0(t);
}

/* Offline, applies a resource notice; online, sends our own player's notices to the others and, when the link is idle
   and the other player is in the same room, keeps the value in that player's record for 150 frames. */
void route_or_apply_selected_actor_resource_notification_and_peer_cache(s32 actor, s32 other, s32 id, s32 value,
                                                                          s32 extra) {
    u8 m[8];

    if (is_session_submode_1_or_2() == 0) {
        func_006ACE70(id, actor, extra);
        return;
    }
    if (actor == D_0048BF7D[0]) {
        m[0] = 0xD;
        m[1] = 8;
        *(s16 *)&m[4] = id;
        m[6] = extra;
        m[2] = 0;
        m[3] = other;
        func_001AF000(actor + 1, m, 0, 4);
        if (is_idle() == 1) {
            if (D_00477DC0[other].v != 0 && D_00476FB2[actor].v == D_00476FB2[other].v) {
                D_00477E5A[other].v = 0x96;
                D_00477E5C[other].v = value;
            }
        }
    }
}

/* Sends a type-1 member state notice for our player. */
void route_registry_member_state_type_one_notice(void) {
    u8 m[8];

    m[0] = 1;
    m[1] = 8;
    m[2] = D_0048BF7D[0];
    m[3] = 0;
    m[4] = D_0048BF7D[0];
    func_001AF000(6, m, 0, 4);
}

/* Sets one member's bit in the session mask. */
void mark_member_bit(u8 *p) {
    u16 bit = 1 << p[4];

    D_0048C02B[0] &= ~bit;
    D_0048C02B[0] |= bit;
}

/* Creates a render work item for an effect resource id and returns it, or NULL when the resource is not found. */
void *allocate_render_work(s16 id) {
    void *r;
    s16 k = find_resource_id(id);

    if (k != -1) {
        if ((r = func_00620280(NULL, 0, 1)) != NULL) {
            initialize_render_work_resource_and_unit_parameters(r, k);
        }
        return r;
    }
    return NULL;
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_command_state_one(n);
        break;
    case 1:
        enter_command_state_two(n);
        break;
    case 2:
        classify_command_admission(n);
        break;
    case 3:
        tail_enter_command_625670_from_6bda50(n);
        break;
    case 5:
        tail_enter_command_625930_without(n);
        break;
    case 6:
        tail_enter_command_625c50_from_6bda50(n);
        break;
    case 7:
        tail_route_actor_motion_10a4_from_6bda50(n);
        break;
    case 4:
        actor_6bda50_command_state_four_noop(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Runs the NPC's script phases while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void classify_command_admission(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        dispatch_class64_script_phases(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10A4);
        return;
    }
    if (life == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* While the gate byte is 0, mode 0 rolls the relocation timers and mode 1 runs func_0069C4C0; returns the result, or
   0. */
s32 dispatch_record_relocation_queries_when_auxiliary_gate_zero_candidate(s32 a, s32 b, s32 gate, s32 mode) {
    s32 ret = 0;
    s32 m = mode & 0xFF;

    if (m == 0) {
        if (gate & 0xFF) {
            ret = 0;
        } else {
            ret = roll_relocation_timers();
        }
    }
    if (m == 1) {
        if (gate & 0xFF) {
            return ret;
        }
        ret = func_0069C4C0(a, b);
        return ret;
    }
    return ret;
}
