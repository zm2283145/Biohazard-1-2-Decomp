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
s32 Motion_IsLayoutCompatible(Thing *t, s64 slot);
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
extern ActionWeaponRow gWeapons[];
extern s16 gRoomItemCount[][0x1E];
void Char_SaveStart(DrawObjFull *o);
s32 is_session_offline(void);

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
    u8 padAAC[CHR(0xB99) - CHR(0xAAC)];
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
extern CustomIdRow gNpcModelTable[];
u16 random_number(s32 n);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);

/* The alignment target of an actor, which object.h does not name yet. */
typedef struct {
    u8 pad0[CHR(0xC34)];
    f32 target[3];
    u8 padC40[0xC4C - 0xC40];
    s16 targetYaw;
} AlignView;
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
s16 func_346C50(f32 *from, f32 *to);

s32 is_session_submode_1_or_2(void);
void Player_Step(DrawObjFull *o);
void Char_RotatedDisplacement(void *o);
void Char_UpdateMatrix(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);

extern s16 D_0023BF0C;
extern s8 D_0048BF88[];
extern u8 gGamePlayerNo[];

/* The player members that object.h does not name. */
typedef struct {
    u8 pad0[0x194];
    s32 unk194;
} PlayerFrameView;

void announce_player_left_room(s32 player);
void ItemSlot_ClearReservations(u8 p);
void reset_room_grid_object_request_state(u8 id);
s32 RoomObj_FindUnder(u8 *area, f32 *pos);
void decrement_room_grid_object_capacity(u8 id);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_Recover(DrawObjFull *o, s32 what);
s32 is_locally_controlled_actor(DrawObjFull *o);
void announce_own_player_left_room(s32 player);
void Char_SendOwnState(DrawObjFull *o, u8 what);

extern u8 D_00477A80[][0x10E0];
extern u32 gVirusMax[];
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

extern DrawObjFull gPlayers[];
extern PlayRecord gScoreRecords;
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
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
void Effect_ResetScaleAndColour(Obj250L *e, s16 model);

/* One member of each player's 0x10E0-byte record, as an array over the players. */
typedef struct {
    u16 v;
    u8 pad[CHR(0x10DE)];
} SlotHalf;

typedef struct {
    u8 v;
    u8 pad[CHR(0x10DF)];
} SlotByte;

typedef struct {
    s32 v;
    u8 pad[CHR(0x10DC)];
} SlotValue;

extern SlotHalf D_00476FB2[];
extern SlotByte D_00477DC0[];
extern SlotHalf D_00477E5A[];
extern SlotValue D_00477E5C[];
void show_item_notice_lines(u16 a, u8 b, u8 c);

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

#ifdef NON_MATCHING   /* 1 word differs: after the first switch the original jumps to a shared return-0 with a nop, mine fills the delay slot with the return-0 load */

/* File 1 only. */
s32 Motion_IsLayoutCompatible(Thing *t, s64 slot) {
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
    if (t->form == 1) {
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
#ifdef NON_MATCHING   /* 3 of 59 words: the original keeps the step result in v0 across the restore call. It matches
when restore_model_node_track_ids_from_kind_table is a static function of this file, so it belongs in that function's
unit */

/* File 1 only. */
s8 advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o) {
    u8 *set = o->motions[0];
    s32 i;
    s8 r;

    if (set[1] == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, (s16)o->unk1F2)) {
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
   1 when it did; class 0x28 just clears the health.
   File 1 only. */
s32 override_hit_reaction(DrawObjFull *o) {
    switch (o->motionKind) {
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
        o->hp = 0;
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
   it sets the 0x80 bit of unkCDD and returns 1.
   File 1 only. */
s32 ready_held_item_use(DrawObjFull *o) {
    s32 item;

    if (o->act[0] != 5) {
        return 0;
    }
    if (!(o->flags & 0x800000)) {
        return 0;
    }
    if (o->type == 0 && is_session_offline() == 1 && o->isNpc != 0 && (o->flags & 0x800000)) {
        o->ctrl.cur |= 0x440;
    }
    if (o->ctrl.cur & 0x440) {
        item = o->handItem;
        if (item != 0 && (gWeapons[(u16)o->weaponKind].flags & 0x800) && gRoomItemCount[(u8)item][0] != 0) {
            *(s8 *)&o->unkCDD |= ~0x7F;   /* match: the original loads the byte signed */
            return 1;
        }
    }
    return 0;
}
#ifdef NON_MATCHING   /* 35 words (the original keeps the element addresses of both vectors in saved registers); next: try pointer locals for the three components */

/* Moves a point from one position toward another along a smooth curve: elapsed over total time picks the fraction along the line between them.
   File 1 only. */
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

/* Prepares an alignment target at the given radius from the contact point, facing the contact normal's direction; with a tolerance it refuses (returning 0) when the actor's heading is farther than that from the opposite direction.
   File 1 only. */
s32 prepare_contact_alignment(DrawObjFull *o, s32 tolerance, f32 radius) {
    AlignView *v = (AlignView *)o;
    s32 zero[3];
    s32 yaw;

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;
    yaw = func_346C50((f32 *)zero, o->probeNormal);
    if ((s16)tolerance != 0) {
        if (!(flAbs((f32)(s16)(o->unk92 - ((s16)yaw + 0x8000))) <= (f32)tolerance)) {
            return 0;
        }
    }
    v->target[0] = o->probeHit[0] + radius * func_3400C0(yaw);
    v->target[2] = o->probeHit[2] + radius * func_340100(yaw);
    v->target[1] = o->pos[1];
    v->targetYaw = (s16)yaw + 0x8000;
    return 1;
}
#ifdef NON_MATCHING   /* 78 words (the original keeps five saved registers for the record walk and the table rows); next: try the table rows as pointers advanced with the record */

/* Gives an NPC with a custom id its health, modifiers, size and speeds from the record of its id: the health is drawn at random from the record's band.
   File 1 only. */
void initialize_custom_actor(DrawObjFull *o) {
    CustomView *v = (CustomView *)o;
    CustomRecord *rec = D_00358F00;
    s32 id;
    s32 hi;
    s32 lo;
    CustomIdRow *row;
    f32 size;

    if (o->npcModel != 0) {
        id = o->npcModel - 1;
        while (rec->id != 0x3E7 && rec->id != id) {
            rec++;
        }
        lo = D_006E6C10[rec->healthBand & 7].lo;
        hi = D_006E6C10[rec->healthBand & 7].hi;
        row = &gNpcModelTable[id];
        o->maxHp = lo + random_number(0) % (hi - lo + 1);
        o->hp = (f32)o->maxHp * D_0023AE68[rec->healthFraction & 7];
        v->unkBBE = rec->flagByte;
        v->unkBC0 = D_006E6BD0[rec->speedBand & 7];
        v->unkBC4 = rec->turnRate;
        v->unkB99 = row->byte2;
        v->unkB9A = row->byte3;
        v->unkAA8 = row->value;
        size = row->size;
        o->scale[2] = size;
        o->scale[1] = size;
        o->scale[0] = size;
    }
}
#endif

/* Takes a player out of play: releases its room ownership and held grid object, then starts its down action (dropping its held items), and announces the state when the player is local.
   File 1 only. */
void func_00637ED0(DrawObjFull *o) {
    u8 area;

    if (is_locally_controlled_actor(o) == 0) {
        announce_player_left_room(o->kind);
        ItemSlot_ClearReservations(o->kind);
        if (o->motionKind == 8) {
            s32 held = o->unkCB0;
            if (held != 0) {
                u8 me = gGamePlayerNo[0];
                u8 *slot = D_00477A80[me];
                if ((u8)held == *slot) {
                    *slot = 0;
                }
                reset_room_grid_object_request_state(o->unkCB0);
                o->unkCB0 = 0;
                o->status &= ~0x04000000;
            }
        }
        if (o->status & 0x4000) {
            o->status &= ~0x4000;
            o->unkCB0 = 0;
            if (o->room == gOptions.room) {
                if (RoomObj_FindUnder(&area, o->pos) != 0) {
                    decrement_room_grid_object_capacity(area);
                }
            }
        }
    }
    if (!(o->status & 4)) {
        o->status &= ~0x18;
        Char_Recover(o, 5);
        o->status &= ~0x80;
        o->status |= 0x40000020;
        o->status |= 4;
        o->virus = gVirusMax[o->character];
        if (is_locally_controlled_actor(o) == 0) {
            Char_DropHeldItems(o, 1);
        }
        if (o->room == gOptions.room) {
            if (o->flags & 0x100) {
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->status |= 0x1000;
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->status |= 0x1000;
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
                    o->motionKind = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    break;
                default:
                    o->status |= 0x1000;
                    Char_DropHeldItems(o, 0);
                    o->motionKind = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 8;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    o->status |= 0x1000;
                    break;
                }
                break;
            case 4:
                break;
            default:
                o->status |= 0x1000;
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->status |= 0x1000;
                break;
            }
        }
        if (is_locally_controlled_actor(o) == 1) {
            announce_own_player_left_room(o->kind);
            Char_SendOwnState(o, 1);
            Char_SendOwnState(o, 7);
        }
    }
}

/* Clears the transient per-frame fields of a player (draw flags, held item slot, item action, hit counters), gives it a shadow unless the room has none, wipes a remote player's controls, then runs its step, displacement and matrix updates.
   File 1 only. */
void reset_player_frame_and_step(DrawObjFull *o) {
    D_0023BF0C = 0;
    o->collMask = 0x1FFFF;
    ((PlayerFrameView *)o)->unk194 = 0;
    o->usedSlot = 0;
    o->itemEvents = 0;
    o->unkB9D[1] = 0;
    o->moveFlags = 0;
    o->headAngleSet[0] = 0;
    o->headAngleSet[1] = 0;
    if (D_0048BF88[0] == 0) {
        o->castsShadow = 1;
    }
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == 0 && o->kind != gGamePlayerNo[0]) {
            memset(&o->ctrl, 0, 0x30);
        }
    }
    o->unk31[1] = 0;
    Player_Step(o);
    Char_RotatedDisplacement(o);
    Char_UpdateMatrix(o);
}

/* Once a frame, after the players' update: their motions, and the play record.
   match: the head calls with one argument rely on the 1 left in a1 by the act[0] test, as in the original.
   File 1 only. */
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
                    switch (p->motion) {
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
        if (is_locally_controlled_actor(p) == 1 && !(p->status & 4)) {
            gScoreRecords.dist += flAbs(*(f32 *)&p->unk4E4[2]);
            if (p->status & 1) {
                gScoreRecords.status1++;
            } else if (p->status & 2) {
                gScoreRecords.status2++;
            } else {
                h = (f32)p->hp / (f32)(p->maxHp >= p->hp ? p->maxHp : p->hp);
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

/* Uses the held item when the use animation reaches its event frame, then ends the action early once the item stack is full or its use is done.
   File 1 only. */
void advance_item_use_phase_a(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    MotionView *v = (MotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->unk20C, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);
    if (v->unk211 & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGame.playerNo && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            return;   /* match: the original leaves this arm through its own jump */
        }
    }
}

/* Copies the actor's position into its matrix when it is in action 1, substate 0xF, and rebuilds its up-direction
   alignment.
   File 1 only. */
void refresh_scripted_actor_up_alignment_and_commit_local_world_motion(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 0xF) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, CHR(0xBA3)));
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0(t);
}

/* Offline, applies a resource notice; online, sends our own player's notices to the others and, when the link is idle
   and the other player is in the same room, keeps the value in that player's record for 150 frames.
   File 1 only. */
void route_or_apply_selected_actor_resource_notification_and_peer_cache(s32 actor, s32 other, s32 id, s32 value,
                                                                          s32 extra) {
    u8 m[8];

    if (is_session_submode_1_or_2() == 0) {
        show_item_notice_lines(id, actor, extra);
        return;
    }
    if (actor == gGamePlayerNo[0]) {
        m[0] = 0xD;
        m[1] = 8;
        *(s16 *)&m[4] = id;
        m[6] = extra;
        m[2] = 0;
        m[3] = other;
        func_001AF000(actor + 1, m, 0, 4);
        if (is_session_offline() == 1) {
            if (D_00477DC0[other].v != 0 && D_00476FB2[actor].v == D_00476FB2[other].v) {
                D_00477E5A[other].v = 0x96;
                D_00477E5C[other].v = value;
            }
        }
    }
}

/* Sends a type-1 member state notice for our player.
   File 1 only. */
void route_registry_member_state_type_one_notice(void) {
    u8 m[8];

    m[0] = 1;
    m[1] = 8;
    m[2] = gGamePlayerNo[0];
    m[3] = 0;
    m[4] = gGamePlayerNo[0];
    func_001AF000(6, m, 0, 4);
}

/* Sets one member's bit in the session mask.
   File 1 only. */
void mark_member_bit(u8 *p) {
    u16 bit = 1 << p[4];

    D_0048C02B[0] &= ~bit;
    D_0048C02B[0] |= bit;
}

/* Creates a render work item for an effect resource id and returns it, or NULL when the resource is not found.
   File 1 only. */
void *allocate_render_work(s16 id) {
    void *r;
    s16 k = find_resource_id(id);

    if (k != -1) {
        if ((r = Effect_Alloc(NULL, 0, 1)) != NULL) {
            Effect_ResetScaleAndColour(r, k);
        }
        return r;
    }
    return NULL;
}

/* Runs the handler for the NPC's current command state, then its common updates.
   File 1 only. */
void dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->state) {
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
   sends the change.
   File 1 only. */
void classify_command_admission(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        dispatch_class64_script_phases(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10A4);
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* What the spider relocation wants of a room at each try, loosest last: 1 a free resource, 2 a player there, 4 one
   of them flagged 2. */
typedef struct {
    u8 m[5];
} RelocMasks;

/* One row of the wait table: how many wait units the pick is worth and its weight in the roll. */
typedef struct {
    s8 mult;
    s8 weight;
} RelocWaitRow;

/* The two timers of the record that is relocated. */
typedef struct {
    u8 pad0[0x14];
    s16 waitTime;    /* 0x14 */
    s16 refreshTime; /* 0x16 */
} RelocTimers;

extern RelocMasks D_0023B0D8;
extern RelocWaitRow D_0023B0D0[4];
extern s8 D_006FD0A0[];         /* the rooms it may go to, ended by a value of 0 or less */
extern s8 D_0048BF88[];
extern u8 D_0048C01E[];         /* how many set records there are */
extern u8 gOptionsHalfRate[];
/* D_0048AC10 as this sees it: the bits of the scene flags that are set, at 0xFB0. */
typedef struct {
    u8 pad0[0xFB0];
    u32 setBits[1];
} SceneFlagsView;

extern s32 D_0023BE14;
extern EnemySet gEnemySets[];
s32 Room_RemoveFirstResource3200(s32 room);
s32 Leechman_IsRoomClosed(u8 flag, s32 room);
s8 find_unowned_flagged_resource_id_by_group_and_content_candidate(u8 group, s32 content);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
u16 random_number(s32 n);
u8 Leechman_PickSpawnPoint(s32 room, s8 mode);
s8 Leechman_GetSpawnPoint(f32 *out, u8 room, s8 index);
void EnemySet_MoveToRoomAndTell(EnemySet *rec, s32 room, f32 *pos, s32 value);

s32 func_0069C4C0(EnemySet *e, RelocTimers *r);

#ifdef NON_MATCHING   /* 33 of 319 words, all register choice: the original keeps the record in s1, the room
                         index in s3 and the timers in s4 (here s4, s1 and s3) */

/* When the record's wait runs out, moves its leechman (type 0x1B) to another room on the list: the first try that
   finds rooms with fewer than two other leechmen, open, and with what the try's mask asks of them, then a random one of
   those. It also restarts the wait from the weighted table, and the resource refresh time. Returns 1 when it moved
   it.
   File 1 only. */
s32 func_0069C4C0(EnemySet *e, RelocTimers *r) {
    s32 f;
    RelocMasks masks = D_0023B0D8;
    f32 pos[4];
    u8 flags[0x20];
    u8 rooms[0x20];
    s8 count[0x24];
    EnemySet *s;
    s32 i;
    s32 j;
    DrawObjFull *p;
    s32 try;
    s32 n;
    s8 mode;
    s32 roll;
    u8 room;
    s32 point;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (e->unk2E == 0) {
        return 0;
    }
    if (r->refreshTime > 0) {
        if (--r->refreshTime == 0) {
            if (Room_RemoveFirstResource3200(e->room)) {
                r->refreshTime = gOptionsHalfRate[0] ? 0x4B0 : 0x960;
            }
        }
    }
    if (--r->waitTime > 0) {
        return 0;
    }
    s = gEnemySets;
    memset(count, 0, sizeof(count));
    for (i = 0; i < D_0048C01E[0]; i++, s++) {
        if (s != e && s->type == 0x1B && (((SceneFlagsView *)&D_0048AC10)->setBits[(u32)s->flag >> 5] & (1 << (s->flag & 0x1F))) && s->room < 0x24) {
            count[s->room]++;
        }
    }
    memset(flags, 0, sizeof(flags));
    for (j = 0; D_006FD0A0[j] > 0; j++) {
        if ((s8)Leechman_IsRoomClosed(e->flag, D_006FD0A0[j])) {
            continue;
        }
        if (count[D_006FD0A0[j]] >= 2) {
            continue;
        }
        f = 0;
        if (find_unowned_flagged_resource_id_by_group_and_content_candidate(D_006FD0A0[j], 0x3200) > 0) {
            f |= 1;
        }
        p = gPlayers;
        for (i = 0; i < D_0023BE14; i++, p++) {
            if (p->active != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == D_006FD0A0[j]) {
                f |= 2;
                if (FIELD(p, u32, 0xBA0) & 2) {
                    f |= 4;
                }
            }
        }
        flags[j] = f;
    }
    for (try = 0; try < 5; try++) {
        n = 0;
        for (j = 0; D_006FD0A0[j] > 0; j++) {
            if ((s8)Leechman_IsRoomClosed(e->flag, D_006FD0A0[j])) {
                continue;
            }
            if (count[D_006FD0A0[j]] >= 2) {
                continue;
            }
            if ((masks.m[try] & flags[j]) == masks.m[try]) {
                rooms[n++] = D_006FD0A0[j];
            }
        }
        if (n > 0) {
            mode = try;
            goto found;
        }
    }
    return 0;
found:
    roll = (s8)(random_number(1) % 100);
    for (i = 0; i < 4; i++) {
        roll = (s8)(roll - D_0023B0D0[i].weight);
        if (roll < 0) {
            r->waitTime = (s16)(gOptionsHalfRate[0] ? 0x1E : 0x3C) * D_0023B0D0[i].mult;
            break;
        }
    }
    room = rooms[random_number(1) % n];
    if (e->room == room) {
        return 0;
    }
    if (Leechman_IsRoomClosed(e->flag, room)) {
        return 0;
    }
    if (count[room] >= 2) {
        return 0;
    }
    point = Leechman_PickSpawnPoint(room, mode);
    if (point >= 0) {
        if (Leechman_GetSpawnPoint(pos, room, point) == 0) {
            return 0;
        }
        EnemySet_MoveToRoomAndTell(e, room, pos, point);
        if (masks.m[mode] & 1) {
            r->refreshTime = gOptionsHalfRate[0] ? 0x4B0 : 0x960;
        }
        if (!(masks.m[mode] & 2)) {
            r->waitTime = gOptionsHalfRate[0] ? 0x384 : 0x708;
        }
        return 1;
    }
    return 0;
}
#endif

/* While the gate byte is 0, mode 0 rolls the relocation timers and mode 1 runs func_0069C4C0; returns the result, or
   0.
   File 1 only. */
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
        ret = func_0069C4C0((EnemySet *)a, (RelocTimers *)b);
        return ret;
    }
    return ret;
}

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} SpiderRot4;

/* The giant spider's fields that thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];             /* 0xC0: how far it moved this frame */
    u8 padCC[0xCD8 - 0xCC];
    u8 slots[0x10];         /* 0xCD8 */
    u8 padCE8[0xD28 - 0xCE8];
    f32 ceiling;            /* 0xD28: the ceiling's height, from D_0047092C when it starts */
    f32 floorY;             /* 0xD2C: the floor's height, kept for the climb limits */
} SpiderWork;

extern f32 D_0047092C[];
extern f32 *D_0023B0F0[];   /* the collision sphere on the floor */
extern f32 *D_0023B0F4[];   /* the collision sphere on a wall or ceiling */
extern void (*D_006FD0C0[])(Thing *t); /* its actions */
extern u8 D_006FD148[];
f32 Enemy_MeasureTargetDistance(Thing *t, void *target);
s32 GiantSpider_GetYawToPoint(Thing *t, f32 *p);
void Enemy_DecayKnockDown(Thing *t);
s32 Spider_TakeHit(Thing *t);
void GiantSpider_SetStepTimers(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void GiantSpider_MoveByMotion(Thing *t);
void Spider_TiltToFloor(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks();
void GiantSpider_TurnOntoWall(Thing *t);
void GiantSpider_FollowSurfaceEdge(Thing *t);
s32 GiantSpider_ApplyMovement();

/* Runs the giant spider for one frame: keeps its floor and ceiling heights, remembers where it was, measures its target, answers a
   hit, runs its action, moves it by its motion, sets its collision sphere by how it clings, turns it onto the next
   surface while it walks, keeps it under the ceiling and on a wall 100 inside the floor and ceiling, and tells the
   other players when its action changed.
   File 1 only. */
void update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate(Thing *t) {
    SpiderWork *sp = (SpiderWork *)t;
    Thing *target;
    s32 result;

    sp->floorY = t->floorY;
    if (t->prevAct[0] == 0 && t->act[0] != 0) {
        sp->ceiling = D_0047092C[0];
        if (t->posture == 2) {
            t->pos[1] = sp->ceiling;
        }
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(SpiderRot4 *)t->prevRot = *(SpiderRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = (s16)GiantSpider_GetYawToPoint(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->timer3 > 0) {
        t->timer3--;
    }
    if (t->hitPending != 0) {
        result = Spider_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                GiantSpider_SetStepTimers(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006FD0C0[t->act[0]](t);
    if (t->unkC82 == 0) {
        GiantSpider_MoveByMotion(t);
    } else {
        memset(sp->vel, 0, sizeof(sp->vel));
    }
    if (t->posture == 1) {
        t->moveFlags |= 4;
    }
    if (t->posture == 0) {
        *(Vec4f *)t->sphere = *(Vec4f *)D_0023B0F0[0];
    } else {
        *(Vec4f *)t->sphere = *(Vec4f *)D_0023B0F4[0];
    }
    Spider_TiltToFloor(t);
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006FD148, sp->slots);
    if (t->posture != 0) {
        t->noFloor = 1;
    }
    if (t->act[0] == 1 && (t->act[1] == 1 || t->act[1] == 4) && t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            GiantSpider_TurnOntoWall(t);
            break;
        case 1:
            GiantSpider_FollowSurfaceEdge(t);
            break;
        case 2:
            GiantSpider_TurnOntoWall(t);
            break;
        }
    }
    if (t->posture == 2 && !(t->pos[1] <= sp->ceiling)) {
        t->pos[1] = sp->ceiling;
    }
    if (t->act[1] != 7) {
        if (t->posture == 1) {
            f32 y;
            if (t->pos[1] < (y = 100.0f + sp->floorY)) {
                t->pos[1] = y;
            } else if (!(t->pos[1] <= (y = sp->ceiling - 100.0f))) {
                t->pos[1] = y;
            }
        }
        GiantSpider_ApplyMovement(t);
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    /* The test does nothing either way. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}