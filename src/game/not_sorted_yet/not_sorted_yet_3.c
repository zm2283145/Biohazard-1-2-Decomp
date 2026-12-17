/* BOTH GAMES | game > not sorted yet > not_sorted_yet_3.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "batch_gameplay_step.h"
#include "item.h"
#include "vu0.h"
#include "game.h"
#include "zonerec.h"
#include "job.h"
#include "relation.h"
#include "talkcond.h"
#include "savedtarget.h"
#include "options.h"
#include "enemy.h"
#include "map_state.h"

/* What an effect's unk1F4 points at. */
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} RenderWorkView;

/* What a sliding actor moves with (its 0xC40). */
typedef struct ActorSlideRoot {
    u8 pad0[0x4C];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    Vec3 unk58;
} ActorSlideRoot;

/* The members of a sliding actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x115];
    u8 unk115;
    u8 pad116[0xC40 - 0x116];
    ActorSlideRoot *unkC40;
} SlideView;

typedef struct {
    u8 pad0[2];
    u8 unk2;
} ProxyInfo;

typedef struct {
    s32 box[10];
    u8 pad28[0x34 - 0x28];
    ProxyInfo *info;
    u8 pad38[0x3C - 0x38];
    u8 unk3C;
    u8 pad3D[0x44 - 0x3D];
    s32 unk44;
} CollisionProxy;

/* The members of the phase counters' task and of the actor it belongs to that object.h does not name yet. */
typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[0xD24 - 0x2C];
    f32 unkD24;
    f32 unkD28;
} PhaseView;
extern u32 D_0048ADDC[];
extern Vec3 D_006D5F38;

void flSetRenderState(s32 cmd, u32 arg);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
    s32 variant, s32 flags);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void func_00620530(Obj250L *p);

typedef struct {
    s16 v[8];
} Delays16;
extern u16 D_003065B2[];
extern u8 D_0048BF50[];
extern f32 D_00239DAC;
extern void (*jtbl_006D4EC0[])(Obj250L *e);
extern void (*jtbl_006D53B8[])(Obj250L *e);
extern void (*jtbl_006D5DB0[])(Job *j);
extern u16 D_003065AC[];
extern u8 D_0048C019[];
extern DrawObjFull D_00476DD0[];
extern u8 D_0048C027[];
extern u32 D_0023BE14;
extern u8 D_00341EB0[];
extern u8 D_0048BF7D[];
extern Delays16 D_006D66E0;
extern u32 D_006D67A0[];
extern u16 D_0048AFB2[][6];
extern u8 D_004747C2[];
s32 Zone_Contains(void *z, f32 *p);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
s32 is_idle(void);
void func_005719B0(Job *r, DrawObjFull *o);
void finish_pose_request_clear_two_session_flags_and_recycle_candidate(Job *j, void *a);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
s32 test_other_active_actor_for_primary1_substate_c5_or_c8_candidate(Job *j, DrawObjFull *self);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_005426E0(Obj250L *e);
void func_00547AA0(Obj250L *e);
s32 is_locally_controlled_actor(DrawObjFull *o);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void clear_current_notification_and_refresh_camera_view_dispatch_candidate(void);
void refresh_actor_61c3e0_surface_basis_and_commit_pose_candidate(void *a);
void refresh_actor_6c_alignment_quaternion_and_commit_movement_candidate(void *a);
void refresh_actor_6d_alignment_quaternion_and_commit_movement_candidate(void *a);
void refresh_scripted_actor_up_alignment_and_commit_local_world_motion(void *a);
void refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(void *a);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void func_005B9E50(void);
#ifdef VERSION_F2
void func_00341EB0(DrawObjFull *obj);
#endif
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(u8 *t);
s32 ItemObj_Free(void *o);
s32 func_005436F0(void *p);
u16 random_number(s32 n);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckUseHandItem(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
extern EnemySet D_0071A030[];
extern u16 D_003065AA[];
extern void *D_006DA3A0[];
extern void *D_006D4F20[];
extern void *D_006FD7C0[];
extern void *D_006FD720[];
extern void *D_00707F30[];

typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;
extern ActionWeaponRow D_006E5940[];
extern u8 D_006DE480[];
extern s16 D_0023A7C0[4];
extern u8 D_0023BE2C;
extern u8 D_004BEEF0[];
extern u16 D_0038E77C[];
extern f32 D_006D5E00[][3];
extern s16 D_006D5E40[];
extern s32 D_006D5E50[];
extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern u8 D_003AEF84[][0x198];
extern u16 D_006DC3CE[];
extern u16 D_006DC3D6[];
extern u8 D_006DC3C8[];
extern u8 D_006DC3D0[];
extern Thing *D_0023BDF4;
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 rescache_lookup_current(s32 id);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
void spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(f32 *pos, s32 yaw, s32 a);
s32 refresh_resource_class_and_consume_primary_or_character_action_request(DrawObjFull *o);
s32 interrupt_resource_state_on_quantity_input_loss_or_broad_control_request(DrawObjFull *o);
s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o);
s32 allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o);
s32 interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o);
s32 interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o);
s32 leave_resource_action_for_primary_idle_on_extended_control_mask(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_00555BF0(DrawObjFull *o);
s32 enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(DrawObjFull *o);
s32 actor_action_two_default_zero_stub(DrawObjFull *o);
s32 allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_00555D50(DrawObjFull *o);
s32 select_animation_window_followup_phase_before_narrow_control_interrupt(DrawObjFull *o);
s32 allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F7EC0(DrawObjFull *o);
s32 steer_actor_yaw(DrawObjFull *o);
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o);
s32 route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F81F0(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F8230(DrawObjFull *o);
s32 end_actor_phase4_when_f80_bit10_released_candidate(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F82E0(DrawObjFull *o);
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth);
s16 Char_GetHeldWeaponKind(void *o);
s32 select_resource_use_action_from_quantity_class_template_and_character_flags(DrawObjFull *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o);
s32 check_inventory_content_198_and_remove_inactive_first_match(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *m);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* A record of the pool func_00551F20 gives back to. */
typedef struct PoolRecA {
    u8 active;          /* 0x00 */
    u8 unk1[0x1C - 1];
    struct PoolRecA *next; /* 0x1C */
    struct PoolRecA *prev; /* 0x20 */
} PoolRecA;

/* A record of the pool func_005A9890 gives back to. */
typedef struct PoolRecB {
    struct PoolRecB *next; /* 0x00 */
    struct PoolRecB *prev; /* 0x04 */
    u8 unk8[4];
    u8 active;          /* 0x0C */
} PoolRecB;

extern s16 D_0023BDA4;
extern PoolRecA *D_0023BDA8;
extern PoolRecA *D_0023BDAC;
extern PoolRecA *D_00386850[];
extern s16 D_0023BD98;
extern PoolRecB *D_0023BD9C;
extern PoolRecB *D_0023BDA0;
extern PoolRecB *D_00386750[];
extern Vec3 D_006D5DE8;
extern Vec3 D_006D66D0;
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
s32 classify_timed_claim_slot_against_local(s32 slot);
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(DrawObjFull *o, f32 *m,
    Vec3 *pos, s32 a);

typedef struct {
    s32 n0;
    s32 n1;
    s32 n2;
    u8 data[1];         /* 0x0C */
} RoomBlk;

typedef struct {
    u8 unk0[8];
    u8 *t0;             /* 0x08 */
    u8 *t1;             /* 0x0C */
    u8 *t2;             /* 0x10 */
} RoomBlkRef;

void memcpy(void *dst, const void *src, s32 n);
void copy_packed_three_span_scene_parameter(RoomBlk *src, RoomBlkRef *out, u8 *dst);

s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);
void apply_record_state_to_entity_when_record_room_matches_candidate(void *entity, EnemySet *rec);

extern u8 D_003FFCA0[][VER(0xD90, 0xDB0)];
extern u8 D_0071A005[];
extern u8 D_0071A006[];
extern u8 D_0071A000[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A00B[];
extern u16 D_0071A00C[];
extern u8 D_0071A00E[];

/* The code being typed. */
typedef struct CodeInput {
    u8 pad0[4];
    s8 step;                    /* 0x04: of the screen that asked for it */
    u8 pad5[0x12 - 5];
    s16 cursor;                 /* 0x12: the digit being changed */
    s16 digit[4];               /* 0x14 */
} CodeInput;

extern u32 D_003063F8[];        /* directions pressed, repeating while held */
extern s32 D_003063E0[];        /* directions pressed this frame */
extern s32 D_0048C020[];        /* buttons pressed this frame */
extern u8 *D_0070E2A4[];        /* the line showing the code */

void DemoCameraRequest(s32 id, s32 bank);
void func_00586E40(CodeInput *e);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d,
                                                                u8 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);

void func_006C5950(Thing *t, void *rec, s32 kind);
void place_actor_from_last_matching_category_one_scene_record_candidate(Thing *t, void *rec);
void Zone_PlaceActorAtSide();
void refresh_single_actor_active_room_transition_candidate(Thing *t, s32 a);

extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern s32 D_00281DBC[];    /* the screen's width and height */
extern s32 D_00281DC0[];
/* Appends the packet that draws one sprite of the map texture and returns where the next one goes. */
#ifdef NON_MATCHING /* register allocation: the sprite's corner and texture corner are computed into other registers */
u8 *Map_AddTileSprite(MapState *st, u8 *p) {
    s32 ofx = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    s32 ofy = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    f32 scale = (f32)D_00281DBC[0] / 640.0f;
    s32 x = ofx + (s32)(16.0f * (st->spriteX * scale));
    s32 y = st->spriteY << 4;
    u32 w = 16.0f * (st->spriteW * scale);
    u32 h = st->spriteH << 4;
    u32 u = st->u << 4;
    u32 v = st->v << 4;
    u32 uw = st->uw << 4;
    u32 vh = st->vh << 4;
    u32 u1;
    u32 v1;
    u64 *q = (u64 *)p;

    if (D_00281DB4[0] == 0) {
        y >>= 1;
        h >>= 1;
        vh >>= 1;
    }
    y += ofy;
    u1 = u + uw;
    v1 = v + vh;
    if (u >= 8) {
        u -= 8;
    }
    if (u1 >= 8) {
        u1 -= 8;
    }
    if (v >= 8) {
        v -= 8;
    }
    if (v1 >= 8) {
        v1 -= 8;
    }
    ((u32 *)p)[0] = 0x10000008;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0x51000008;
    q[2] = 3 | ((u64)0x10000000 << 32);
    q[3] = 0xE;
    q[4] = 0;
    q[5] = 0x3F;
    q[6] = (u64)(u32)st->tbp | ((u64)(st->width >> 6) << 14) | (0x14 << 20) | ((u64)st->tw << 26) | ((u64)st->th << 30) |
           ((u64)1 << 34) | ((u64)(u32)(st->tbp2 + st->palette) << 37) | ((u64)1 << 61);
    q[7] = 6;
    q[8] = 0x60;
    q[9] = 0x14;
    q[10] = 0x8001 | ((u64)0x64000000 << 32);
    q[11] = 0x535310;
    q[12] = 0x156;
    q[13] = st->rgba;
    q[14] = (u64)(u + 8) | ((u64)(v + 8) << 16);
    q[15] = ((u64)st->spriteZ << 32) | ((s64)x | ((s64)y << 16));
    q[16] = (u64)(u1 + 8) | ((u64)(v1 + 8) << 16);
    q[17] = ((u64)st->spriteZ << 32) | ((s64)(s32)(x + w) | ((s64)(s32)(y + h) << 16));
    return p + 0x90;
}
#endif

/* Holds a surface mark (240 frames, 150 in File 2), fades its opacity out over 60 more, then releases the effect. */
void tick_surface_mark(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 1;
        e->unk1F8 = ((RenderWorkView *)e->unk1F4)->unk18;
        e->unkC = VER(0xF0, 0x96);
    case 1:
        if (--e->unkC < 0) {
            e->unk8[0]++;
            e->unkC = 0x3C;
            e->unkF0 = *(f32 *)&e->unk208[0x214 - 0x208] / 60.0f;
        }
        break;
    case 2:
        *(f32 *)&e->unk208[0x214 - 0x208] -= e->unkF0;
        if (--e->unkC > 0) {
            break;
        }
        *(f32 *)&e->unk208[0x214 - 0x208] = 0;
    default:
        func_00620530(e);
        break;
    }
}

/* Runs an effect's step; without a target, or with the target in another room, it goes to step 2 first and clears
   the target's byte 0xD33. */
void func_00542680(Obj250L *e) {
    DrawObjFull *p = e->target;

    if (p == NULL || D_003065AC[0] != p->unk1E2) {
        e->unk8[0] = 2;
        if (p != NULL) {
            p->unkD33[0] = 0;
        }
    }
    jtbl_006D4EC0[e->unk8[0]](e);
}

/* Shows the effect, sets step 1 and runs it. */
void func_005426D0(Obj250L *e) {
    e->unk8[0] = 1;
    e->unk1 = 1;
    func_005426E0(e);
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a
   table. */
void *resolve_scenario_callback_pointer(u8 idx) {
    switch (D_003065AA[0]) {
    case 1:
        return D_006DA3A0[idx];
    case 2:
        return D_006D4F20[idx];
    case 0x1C:
        return D_006FD7C0[idx];
    case 0x23:
        return D_006FD720[idx];
    case 0x29:
        return D_00707F30[idx];
    }
    return NULL;
}

/* Animates a texture: after a first wait shows the pictures from 0x13D to 0x13E in turn, each for the frames in
   0x13C. */
void func_00547530(DrawObjFull *o) {
    u8 *a;
    u8 *row;
    s32 v;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->unkC = o->unkE = D_0023A7C0[FIELD(o, s8, 0x13C)];
        /* @bug: overwrites the time just taken from the table, which is then never used. */
        o->unkC = o->unkE = FIELD(o, s8, 0x13C);
    case 1:
        if (--*(s16 *)o->unk10 <= 0) {
            o->act[0]++;
            *(s16 *)o->unk10 = 0;
        } else {
            break;
        }
    case 2:
        if (o->unkC <= 0) {
            o->unkC = o->unkE;
            a = &FIELD(o, u8, 0x13F);
            ++*a;
            if (FIELD(o, u8, 0x13F) > FIELD(o, u8, 0x13E)) {
                *a = FIELD(o, u8, 0x13D);
            }
            row = D_004BEEF0 + D_0038E77C[FIELD(o, u8, 0x13B)] * 0x4C;
            v = rescache_lookup_current((D_0023BE2C << 7) + 0x1800 + *a);
            if (v != 0) {
                FIELD(row, s32, 0x44) = v;
            }
        }
        o->unkC--;
        break;
    }
}

/* Runs an effect's step from jtbl_006D53B8. */
void func_00547A50(Obj250L *e) {
    jtbl_006D53B8[e->unk8[0]](e);
}

/* Shows the effect, clears its movement, loads its time from its data and runs step 1. */
void func_00547A70(Obj250L *e) {
    e->unk1 = 1;
    e->unk8[0] = 1;
    e->unk8[2] = 0;
    e->unk8[3] = 0;
    e->unk1F8 = FIELD(e->unk1F4, s32, 0x18);
    FIELD(e, s32, 0xC8) = 0;
    FIELD(e, s32, 0xC4) = 0;
    FIELD(e, s32, 0xC0) = 0;
    func_00547AA0(e);
}

/* Creates effect 0x7A at pos, then drops the burst's position to the floor and emits the short delayed burst. */
void spawn_effect_7a(void *owner, f32 *pos, s32 count) {
    Obj250L *e;
    Vec3 burst;
    u8 kind;

    e = create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, pos, 0, 0x7A, 0, 0x1A193);
    if (e != NULL) {
        e->unkC = count;
        burst = *(Vec3 *)pos;
        burst.y = Coll_GetFloorHeight(pos, &kind, 0xFF);
        Eff_SpawnJitterBurst7B(owner, (f32 *)&burst, count, 1);
    }
}

/* Fills in effect type 0x0D from a parameter block: its scale, then an optional override of three render parameters. */
void init_effect_0d(Obj250L *e, u8 type, s16 id, f32 *params) {
    if (e != NULL) {
        e->kind = 0xD;
        e->unk4 = type;
        e->unkC = id;
        if (params[0] != 1.0f) {
            e->unk23E = 4;
            e->unkB4[0] = e->unkB4[1] = e->unkB4[2] = params[0];
        } else {
            e->unk23E = 0;
        }
        if (params[1] != 0.0f) {
            set_render_work_and_children_three_float_parameter_override_candidate(e, params[2], params[3], params[4]);
            e->scale = params[5];
            e->unk23E |= 0x100;
        }
    }
}

/* The data (from 0x48) of the last kind 0xC zone with id 1 and second id key, when pos is inside it; else NULL. */
u8 *return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(s32 key, f32 *pos) {
    ZoneRec *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    for (z = D_0023BD90; z != NULL; z = z->prev) {
        if (z->kind == 0xC && z->id == 1 && z->at44.id2 == key) {
            if (Zone_Contains(z, pos) == 1) {
                return (u8 *)z + 0x48;
            }
            break;
        }
    }
    return NULL;
}

/* Returns an item of a 64-record pool to its free table and unlinks it from the active list; returns 0 when the
   table is full. */
s32 func_00551F20(PoolRecA *n) {
    if (D_0023BDA4 == 0x40) {
        return 0;
    }
    n->active = 0;
    D_00386850[D_0023BDA4] = n;
    D_0023BDA4++;
    if (D_0023BDAC == n) {
        if (n->next == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BDAC = n->next;
        }
        return 1;
    }
    if (D_0023BDA8 == n) {
        if (n->prev == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BDA8 = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* Waits until the effect has finished its work, then flags it done and returns its pool record. */
void func_00553E80(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
    case 1:
        if (FIELD(o, u8, 0x13F) != 0) {
            o->act[0]++;
            FIELD(o, u8, 0x115) |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(o);
        }
        break;
    }
}

/* Starts a 30-frame fade of a joint effect when its owner is gone, dead or no longer the one it was made for.
   @bug: the owner's set is read before the test that there is an owner. */
void mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(Obj250L *e) {
    Thing *owner = e->target;
    u8 id = owner->set;
    s32 flags = D_0071A030[id].unk45 & 8;

    if (e->unk32[0] == 0 && e->unk4 != 3) {
        if (flags == 0 || owner == NULL || owner->active == 0 || e->unk32[1] != id) {
            e->unk32[0] = 1;
            e->unk8[1] = 1;
            e->unk12 = 0x1E;
        }
    }
}

/* Runs what may interrupt a character's action 2 (item in hand) by its step, unless a motion change is pending. */
s32 actor_action_two_primary_dispatch(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->unkBA4 |= 4;
        return r;
    }
    switch (o->act[1]) {
    case 0:
        return refresh_resource_class_and_consume_primary_or_character_action_request(o);
    case 1:
        return apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
    case 2:
        return interrupt_resource_state_on_quantity_input_loss_or_broad_control_request(o);
    case 3:
        return interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(o);
    case 4:
        return allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 5:
        return interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(o);
    case 6:
        return interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(o);
    case 7:
        return leave_resource_action_for_primary_idle_on_extended_control_mask(o);
    case 8:
        return actor_category_zero_transition_predicate_candidate_00555BF0(o);
    case 9:
        return enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(o);
    case 10:
        return actor_action_two_default_zero_stub(o);
    case 11:
        return allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(o);
    case 12:
        return actor_category_zero_transition_predicate_candidate_00555D50(o);
    case 13:
        return select_animation_window_followup_phase_before_narrow_control_interrupt(o);
    case 14:
        return interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(o);
    case 15:
        return allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 16:
        return allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 17:
        return interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(o);
    case 18:
        return actor_action_two_default_zero_stub(o);
    case 19:
        return actor_action_two_default_zero_stub(o);
    case 20:
        return actor_category_zero_transition_predicate_candidate_005F7EC0(o);
    case 21:
        return steer_actor_yaw(o);
    case 22:
        return gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(o);
    case 23:
        return route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(o);
    case 24:
        return actor_category_zero_transition_predicate_candidate_005F81F0(o);
    case 25:
        return actor_category_zero_transition_predicate_candidate_005F8230(o);
    case 26:
        return end_actor_phase4_when_f80_bit10_released_candidate(o);
    case 27:
        return actor_category_zero_transition_predicate_candidate_005F82E0(o);
    default:
        return actor_action_two_default_zero_stub(o);
    }
}

/* Action 2 step 0: reads the held weapon's kind, then uses it on control 0x20 or starts the character's own action
   on 0x10. Returns 1 when the step is over. */
s32 refresh_resource_class_and_consume_primary_or_character_action_request(DrawObjFull *o) {
    o->unkCA8 = Char_GetHeldWeaponKind(o);
    o->unkBA4 &= ~0x800;
    if (!(o->ctrl.cur & 0x440)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        if (!(D_006E5940[(u16)o->unkCA8].flags & 2)) {
            update_local_actor_resource_pose_pitch_candidate(o, 0);
            if (select_resource_use_action_from_quantity_class_template_and_character_flags(o)) {
                return 1;
            }
        }
    }
    if (o->ctrl.pressed & 0x10) {
        if (enter_character_specific_secondary_action_fourteen_to_twentyseven(o)) {
            o->unkBA4 &= ~0x800;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Stops the held weapon's repeated use (weapon flag 8) with action 2 step 8 when a control is let go or the weapon
   runs out; otherwise lets any control of 0xB3F interrupt once 0xCE2 bit 0x80 is set. */
s32 interrupt_resource_state_on_quantity_input_loss_or_broad_control_request(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        f = o->ctrl.cur;
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (D_003967D0[o->unkC7C].unk24 == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((o->unkCE2 & 0x80) != 0) {
        if ((o->ctrl.cur & 0xB3F) != 0) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* As interrupt_resource_state_on_quantity_input_loss_or_broad_control_request, but only controls 0x440 interrupt. */
s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        f = o->ctrl.cur;
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (D_003967D0[o->unkC7C].unk24 == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((o->unkCE2 & 0x80) != 0) {
        if ((o->ctrl.cur & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Lets the actor leave its item action: a zone action or item use returns 1, a held control in the mask sends it
   back to action 1, substate 0. */
s32 leave_resource_action_for_primary_idle_on_extended_control_mask(DrawObjFull *o) {
    u8 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckUseHandItem(o) != 0) {
        return 1;
    }
    f = o->unkCE2;
    if ((f & 0x80) != 0) {
        if ((o->ctrl.cur & 0xF3F) != 0) {
            o->unkCE2 = f | 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* Starts the character's own action of action 2, a step each; character 4 needs item 0x198 for it. */
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o) {
    switch (o->unkB98) {
    case 0:
        o->act[0] = 2;
        o->act[1] = VER(0x14, 0x1E);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 1:
        o->act[0] = 2;
        o->act[1] = VER(0x15, 0x1F);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 2:
        o->act[0] = 2;
        o->act[1] = VER(0x16, 0x20);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 3:
        o->act[0] = 2;
        o->act[1] = VER(0x17, 0x21);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 4:
        if (check_inventory_content_198_and_remove_inactive_first_match(o)) {
            o->act[0] = 2;
            o->act[1] = VER(0x18, 0x22);
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 5:
        o->act[0] = 2;
        o->act[1] = VER(0x19, 0x23);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 6:
        o->act[0] = 2;
        o->act[1] = VER(0x1A, 0x24);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        o->act[3] = 0;
#endif
        return 1;
    case 7:
        o->act[0] = 2;
        o->act[1] = VER(0x1B, 0x25);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Leaves using an item: our player and partners go to action 2 step 1, or 9 when the item type has flag 2; other
   players' characters go to step 7. */
void select_actor_resource_action_exit_by_locality_and_flag2_candidate(DrawObjFull *o) {
    if (o->kind == D_0048BF60.unk1D || o->type == 1) {
        if (!(D_006E5940[(u16)o->unkCA8].flags & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            update_local_actor_resource_pose_pitch_candidate(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 7;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* Copies block src's tables to dst and points out at them. */
#ifdef NON_MATCHING   /* a reload of out->t0 */
void copy_packed_three_span_scene_parameter(RoomBlk *src, RoomBlkRef *out, u8 *dst) {
    s32 n0 = src->n0;
    s32 n1 = src->n1;

    memcpy(dst, src->data, n0 * 8 + n1 * 8 + src->n2 * 4);
    out->t0 = dst;
    out->t1 = out->t0 + n0 * 8;
    out->t2 = out->t1 + n1 * 8;
}
#endif

/* Runs a request job's step, at step 4 when its player has status 0x20000, and sets D_0048C019 to 3 for a real
   player or 2 for a partner. */
void func_00571760(Job *a) {
    DrawObjFull *p = &D_00476DD0[a->player];

    if (p->unkBA0 & 0x20000) {
        a->step = 4;
        FIELD(a, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    } else {
        D_0048C019[0] = 2;
    }
    jtbl_006D5DB0[a->step](a);
}

/* Starts a request job at step 1 with step 5 to go back to, and publishes interaction 5 for the player. */
void func_005717F0(Job *a, void *b) {
    a->step = 1;
    a->unk5 = 0;
    a->count = 0;
    a->unk7[0] = 0;
    a->unk7[1] = 0;
    a->unk3 = 5;
    publish_actor_pending_interaction_code_candidate(b, 5);
}

/* NOT USED BY FILE 2: its own is in game/player/player_39_f2.c. */
/* Completes a request job: with a count, sends the player to a fixed place (interaction 0x15) when another one is in
   action 1, step 0xC5 or 0xC8, else shows text 0x7B to a real player, and ends the job; without one, releases its
   claim slot and goes to step 4. */
void func_005719B0(Job *r, DrawObjFull *o) {
    if ((s8)r->unk7[0] == 0) {
        publish_actor_pending_interaction_code_candidate(o, 0);
    }
    if (r->count != 0) {
        if (test_other_active_actor_for_primary1_substate_c5_or_c8_candidate(r, o) == 1) {
            o->unkABC[0] = D_00239DAC;
            o->unkABC[1] = 1800.0f;
            o->unkABC[2] = (f32)0x34E4;
            o->unkAC8 = 0xC000;
            publish_actor_pending_interaction_code_candidate(o, 0x15);
        } else if (o->isNpc == 0) {
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x7B, 0x3C, 0);
        }
        PlayerFlag_Put(r->args[1], 0, r->player);
        Job_Clear(r);
    } else {
        if ((s8)r->unk7[1] != 0) {
            request_or_release_timed_claim_slot_using_local_session_owner(r->args[2], 0, 0);
            r->unk7[1] = 0;
            FIELD(r, s16, 0xC) = 0x12C;
        }
        r->step = 4;
    }
}

/* Waits for a timed claim to resolve, then clears its flag and frees the job; asks again every 300 frames while it
   waits. */
void wait_request_completion(Job *j) {
    s16 t;

    if (classify_timed_claim_slot_against_local(j->args[2]) == 1) {
        PlayerFlag_Put(j->args[1], 0, j->player);
        Job_Clear(j);
        return;
    }
    t = *(s16 *)&j->unk7[0xC - 7] - 1;
    *(s16 *)&j->unk7[0xC - 7] = t;
    if (t < 0) {
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[2], 0, 0);
        *(s16 *)&j->unk7[0xC - 7] = 300;
    }
}

/* Moves the request on when its actor is still valid, otherwise clears its flag, releases its claim and frees the
   job. */
void resume_or_recycle_actor_request(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->unk1E2 == D_00306590.unk22) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 5;
        return;
    }
    PlayerFlag_Put(j->args[1], 0, j->player);
    if ((s8)j->unk7[1] != 0) {
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[2], 0, 0);
        j->unk7[1] = 0;
    }
    Job_Clear(j);
}

/* Marks the player's third job as answered and completes it, when it is the kind 6 one. */
void route_matching_actor_event_record_to_request_completion_candidate_00571C80(DrawObjFull *o) {
    Job *r;

    if (is_idle() == 1) {
        r = &D_00387670[o->kind][2];
    } else {
        r = &D_00387670[0][2];
    }
    if (o->kind == r->player && r->active != 0 && r->slot == 2 && r->kind == 6) {
        r->unk7[0] = 1;
        func_005719B0(r, o);
    }
}

/* Creates a pose shot at a fixed position and clears the job. */
void create_transform_at_fixed_position(Job *j) {
    f32 m[16];
    Vec3 pos = D_006D5DE8;

    switch (j->step) {    /* match: a one-case switch gives the original's branch over the return */
    case 0:
        flmatInit(m);
        create_pose_shot(0, m, &pos, 0);
        Job_Clear(j);
        break;
    }
}

/* Event job: makes the effects its five words number (0: none) from three tables, then ends. */
void emit_up_to_five_table_selected_yaw_pair_effects_candidate(Job *job) {
    s32 i;
    s32 id;
    s32 k;

    for (i = 0; i < 5; i++) {
        id = job->args[i];
        if (id != 0) {
            k = id - 1;
            spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(D_006D5E00[k], D_006D5E40[k], D_006D5E50[k]);
        }
    }
    Job_Clear(job);
}

/* Ends a pose request: publishes interaction code 0 when needed, clears its two player flags and frees the job. */
void finish_pose_request_clear_two_session_flags_and_recycle_candidate(Job *j, void *a) {
    if (j->count == 0) {
        publish_actor_pending_interaction_code_candidate(a, 0);
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Marks the player's first job as answered and finishes it, when it is the kind 0xC one. */
void route_matching_kind_c_event_record_to_pose_request_cleanup_candidate(DrawObjFull *o) {
    Job *r;

    if (is_idle() == 1) {
        r = D_00387670[o->kind];
    } else {
        r = D_00387670[0];
    }
    if (o->kind == r->player && r->active != 0 && r->slot == 0 && r->kind == 0xC) {
        r->unk7[0] = 1;
        finish_pose_request_clear_two_session_flags_and_recycle_candidate(r, o);
    }
}

/* Goes back to the step the job was in before (its byte 3) while the player has flag 0x40 and D_0048BF50 is 0; a
   partner also has to be in the room on screen. Otherwise clears the job's two player flags and ends it. */
void resume_pose_request_or_clear_two_session_flags_candidate(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->unk1E2 == D_003065B2[0]) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Ends an event job: stops the timer it started, clears our player's interaction code and the job's player flag. */
void close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(Job *job) {
    s32 id = job->args[3];

    if (id != 0xFF) {
        if (D_003AEF55[0] == id) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]][0] = 0;
        }
    }
    publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF60.unk1D], 0);
    PlayerFlag_Put(job->args[0], 0, job->player);
    Job_Clear(job);
}

/* Shows the first n (one or two) lines of tbl as text, for msg frames. */
void str_play_sub(s32 *tbl, u16 msg, u8 n, s32 a) {
    if (n--) {
        create_text_message_unless_suppressed(a, 0x50, 0x17C, msg, 0x18, tbl[0]);
        if (n) {
            create_text_message_unless_suppressed(a, 0x50, 0x198, msg, 0x18, tbl[1]);
        }
    }
}

/* Starts the sliding action when bit 0 of D_0048ADDC is set: stops the slide's speed, starts three looping sounds
   and plays sound 0x7A. */
void start_sliding(DrawObjFull *o) {
    SlideView *v = (SlideView *)o;

    if (D_0048ADDC[0] & 1) {
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[3] = 0;
        v->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x20, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x21, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x22, 1);
        v->unkC40->unk54 = 0;
        v->unkC40->unk50 = 0;
        v->unkC40->unk4C = 0;
        v->unkC40->unk58 = D_006D5F38;
        request_bank2_sound_remapped(o->unk38, 0x7A);
    }
}

/* Sends the first enemy of kind 0x34 into action 2 step 3 for 45 frames, when it is ours to run, and tells the
   others. */
void func_005758E0(void) {
    Thing *p;

    for (p = D_0023BDF4; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x34) {
            if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(p)) {
                p->act[0] = 2;
                p->act[1] = 3;
                p->act[2] = 0;
                *(s16 *)p->unkC = 0x2D;
                FIELD(p, u8, 0x115) |= 1;
                p->unkC37 = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(p, 0x14);
            }
            return;
        }
    }
}

/* Stores the position in the entry and, in an online session, sends it to the others with event 0x35; an entry another
   machine runs is left alone. */
void write_record_position(EnemySet *rec, f32 *pos) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x35;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk39 = 0;
}

/* The same for the position and the byte at 0x2A, with event 0x4C. */
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x4C;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk2A = value;
}

/* Does what write_record_pose does, with event 0x4D, and also clears byte 0x39 for enemy type 1 when byte 0x46 is 1. */
void write_record_pose_dirty(EnemySet *rec, f32 *pos, s16 hp, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x4D;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = hp;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hp = hp;
    rec->unk45 = b;
    rec->unk3B[5] = c;
    if (rec->type == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
}

/* The same for the position, the health and the bytes at 0x45 and 0x40, with event 0x4E. */
void write_record_pose(EnemySet *rec, f32 *pos, s16 hp, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x4E;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = hp;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hp = hp;
    rec->unk45 = b;
    rec->unk3B[5] = c;
}

/* The same for the position and the bytes at 0x2A and 0x40, with event 0x4F. */
void write_record_position_flags(EnemySet *rec, f32 *pos, u8 a, u8 b) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x4F;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = a;
        *(u8 *)D_0071A00C = b;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk2A = a;
    rec->unk3B[5] = b;
}

/* In an online session, stores the position, the room and the byte at 0x24 in an entry this machine runs, sends them
   with event 0x33 and brings the entry's thing up to date when it has one. */
void send_explicit_xyz_record_event(EnemySet *rec, s32 room, f32 *pos, s32 value) {
    s8 end;

    if (is_session_submode_1_or_2() != 0 && rec->unk2B != 1) {
        D_0071A000[0] = 0x33;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->index;
        end = 0;
        D_0071A004[0] = room;
        D_0071A005[0] = value;
        encode_float_xyz(pos, D_0071A006, 0, &end);
        func_001AF000(8, D_0071A000, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = value;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
            apply_record_state_to_entity_when_record_room_matches_candidate(D_003FFCA0[rec->obj], rec);
        }
    }
}

/* Aligns a thing to the ground under it and moves it, by its kind's own function. */
void dispatch_five_category_specific_entity_refresh_adapters_candidate(Thing *t) {
    switch (t->kind) {
    case 0:
        refresh_actor_61c3e0_surface_basis_and_commit_pose_candidate(t);
        break;
    case 6:
        refresh_actor_6c_alignment_quaternion_and_commit_movement_candidate(t);
        break;
    case 7:
        refresh_actor_6d_alignment_quaternion_and_commit_movement_candidate(t);
        break;
    case 0x12:
        refresh_scripted_actor_up_alignment_and_commit_local_world_motion(t);
        break;
    case 0x24:
        refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(t);
        break;
    }
}
#ifdef NON_MATCHING   /* 73 words: the four clamps branch the other way round (beqz/blez here, bnez on slt in the original) */

/* Up and down change the digit under the cursor (0 to `max`, wrapping), left and right move it, circle moves the
   screen on and triangle puts it back to step `back`; then draws the code under message `msg`. */
void edit_selected_halfword_digit_with_wrapping_and_four_column_cursor_candidate(CodeInput *e, s16 max, s8 back, s32 msg) {
    if ((D_003063F8[0] & 3) || (D_003063E0[0] & 0xC)) {
        DemoCameraRequest(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        e->digit[e->cursor] = e->digit[e->cursor] < max ? e->digit[e->cursor] + 1 : 0;
    } else if (D_003063F8[0] & 2) {
        e->digit[e->cursor] = e->digit[e->cursor] > 0 ? e->digit[e->cursor] - 1 : max;
    } else if (D_003063E0[0] & 4) {
        e->cursor = e->cursor > 0 ? e->cursor - 1 : 0;
    } else if (D_003063E0[0] & 8) {
        e->cursor = e->cursor < 3 ? e->cursor + 1 : 3;
    } else if (D_0048C020[0] & 0x20) {
        e->step++;
        DemoCameraRequest(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        e->step = back;
    }
    func_00586E40(e);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}
#endif

/* Spawns a contact effect group at a fixed position on the selected player and frees the job. */
void invoke_selected_player_matrix_position(Job *j) {
    f32 m[16];
    Vec3 pos = D_006D66D0;

    flmatInit(m);
    *(s32 *)m = 0;
    spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
        &D_00476DD0[D_0048BF60.unk1D], m, &pos, 1);
    Job_Clear(j);
}

/* A job that waits one of eight random times and then sets a player flag; a time of 0 ends it without the flag. */
void tick_random_delay_then_set_flag60_except_zero_delay_skip_candidate(Job *j) {
    Delays16 t = D_006D66E0;
    s16 n;

    if (j->step == 0) {
        *(s16 *)&j->unk7[5] = t.v[random_number(1) & 7];
        if (*(s16 *)&j->unk7[5] == 0) {
            Job_Clear(j);
            return;
        }
        j->step = 1;
    }
    n = *(s16 *)&j->unk7[5] - 1;
    *(s16 *)&j->unk7[5] = n;
    if (n < 0) {
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
    }
}

/* Sets the step of our player's first active job of a kind that still runs that kind's function. */
void set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(DrawObjFull *o, s32 cat,
                                                                                              u8 phase) {
    Job *j;
    s32 i;

    if (is_idle() == 1) {
        j = D_00387670[o->kind];
    } else {
        j = D_00387670[0];
    }
    if (o->kind == D_0048BF7D[0]) {
        for (i = 0; i < 10; j++, i++) {
            if (j->active == 1 && j->kind == cat && (u32)j->fn == D_006D67A0[cat]) {
                j->step = phase;
                break;
            }
        }
    }
}

/* A job that starts a camera (its first argument), raises D_0048C027, and stops the camera once that is cleared. */
void tick_notification_and_wait_for_external_gate_clear_candidate(Job *j) {
    u8 *id = (u8 *)&j->args[0];

    switch (j->step) {
    case 0:
        publish_selected_notification_ID_duration_and_active_record_candidate(*id, 0xFFFF);
        j->step = 1;
        break;
    case 1:
        D_0048C027[0] = 1;
        j->step = 2;
    case 2:
        if (D_0048C027[0] == 0) {
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
            Job_Clear(j);
        }
        break;
    }
}

/* A zone's function: marks its switch as used and, for our player, sets its bit in the room's flags and flag 0x20000
   of the player. */
void collision_proxy_mark_kind_zero_scene_slot_and_actor_transition_flag_candidate(u8 *p) {
    u8 *z = *(u8 **)(p + 0x40);
    DrawObjFull *a = *(DrawObjFull **)(p + 0x34);

    switch (a->type) {
    case 0:
        if (is_locally_controlled_actor(a)) {
            D_0048AFB2[D_003065AC[0]][0] |= (u16)(1 << *(s32 *)(z + 0x40));
            a->unkBA4 |= 0x20000;
        }
        if (is_idle() == 1) {
            a->unkBA4 |= 0x20000;
        }
        break;
    case 1:
    case 2:
        break;
    }
    D_004747C2[*(s32 *)(z + 0x40) * 0x60] = 1;
}

/* Plays the proxy's sound at the middle of its box and clears its flag, when its info names class 0. */
void play_proxy_center_sound(CollisionProxy *p) {
    f32 pos[3];

    if (p->info->unk2 == 0) {
        pos[0] = (f32)(p->box[0] + p->box[2] + p->box[4] + p->box[6]) / 4.0f;
        pos[2] = (f32)(p->box[1] + p->box[3] + p->box[5] + p->box[7]) / 4.0f;
        pos[1] = (f32)(p->box[8] + p->box[9]) / 2.0f;
        request_bank2_sound_remapped(pos, p->unk44);
        p->unk3C = 0;
    }
}

/* Moves render state 0x19's matrix up by the actor's first or second phase fraction. */
void set_phase_translation(DrawObjFull *o, s32 which) {
    PhaseView *v = (PhaseView *)o;
    Mat44 m;

    switch (which) {
    case 1:
        flmatMakeTrans((f32 *)&m, 0.0f, v->unkD24, 0.0f);
        flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
        flSetRenderState(0x19, (u32)&m);
        break;
    case 2:
        flmatMakeTrans((f32 *)&m, 0.0f, v->unkD28, 0.0f);
        flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
        flSetRenderState(0x19, (u32)&m);
        break;
    }
}

/* Replaces the standing and walking motions by D_006DC3C8 and the running and turning ones by D_006DC3D0. Returns
   whether id was one of them. */
s32 override_actor_motion_for_flag80_candidate(DrawObjFull *o, s16 id) {
    switch (id) {
    case 0x2050:
    case 0x2002:
    case 0x2051:
        if (o->unk1F2 != D_006DC3CE[0]) {
            Char_StartMotionRef(o, D_006DC3C8);
        }
        return 1;
    case 0x2003:
    case 0x2005:
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        if (o->unk1F2 != D_006DC3D6[0]) {
            Char_StartMotionRef(o, D_006DC3D0);
        }
        return 1;
    }
    return 0;
}

/* Keeps an item shown in the hand of its owner while its time runs and the owner is in action 1, step 0x38, 0x3E,
   0x3F or 0x40; then frees the item and the task. */
void expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate(u8 *t) {
    DrawObjFull *owner = *(DrawObjFull **)(t + 0x28);
    s16 n;

    n = *(s16 *)(t + 0xC) - 1;
    *(s16 *)(t + 0xC) = n;
    if (n < 0) {
        t[8] = 0xFF;
    }
    if (owner->act[0] != 1 || (owner->act[1] != 0x3E && owner->act[1] != 0x3F && owner->act[1] != 0x38 &&
                               owner->act[1] != 0x40)) {
        t[8] = 0xFF;
    } else {
        resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(t);
    }
    if (t[8] == 0xFF) {
        if (*(void **)(t + 0x2C) != NULL) {
            ItemObj_Free(*(void **)(t + 0x2C));
        }
        func_005436F0(t);
    }
}

/* Returns an item of a second 64-record pool to its free table and unlinks it from the active list; returns 0 when
   the table is full. */
s32 func_005A9890(PoolRecB *n) {
    if (D_0023BD98 == 0x40) {
        return 0;
    }
    n->active = 0;
    D_00386750[D_0023BD98] = n;
    D_0023BD98++;
    if (D_0023BDA0 == n) {
        if (n->next == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BDA0 = n->next;
        }
        return 1;
    }
    if (D_0023BD9C == n) {
        if (n->prev == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BD9C = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* Traces the segment through the first collision grid and then, up to that hit, the second one. hit gets the nearest
   contact and basis a rotation facing the surface there (not for a first-grid surface with flag 2). Returns 0 for no
   contact, 1 or 2 for the grid that was hit. */
u8 trace_contact_surface(f32 *from, f32 *to, f32 *hit, Mat44 *basis) {
    u8 kindB;
    s32 kindA;
    f32 normalA[3];
    f32 normalB[3];
    f32 start[3];
    f32 dir[3];
    f32 up[3];
    u8 result;
    s32 mask;

    result = 0;
    mask = 0x2FFFF;
    *(Vec3 *)start = *(Vec3 *)to;
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            from, start, hit, normalA, mask, 0, &kindA) == 1) {
        result = 1;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(from, start, hit, normalB, 0, 0, &kindB) == 1) {
        result = 2;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    switch (result) {
    case 1:
        if (!(kindA & 2)) {
            func_003404F0(dir, hit, normalA);
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            flmatMakeLookAt(basis, dir, hit, up);
            basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        }
        break;
    case 2:
        func_003404F0(dir, hit, normalB);
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        flmatMakeLookAt(basis, dir, hit, up);
        basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        break;
    }
    return result;
}

/* Makes a hidden kind 0x17 effect for each player. */
void construct_type17_effect_for_each_fixed_actor_candidate(void) {
    Obj250L *e;
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
        e = func_00620280(NULL, 0, 1);
        if (e != NULL) {
            e->unk0 = 1;
            e->unk1 = 0;
            e->update = func_005B9E50;
#ifdef VERSION_F2
            e->draw = func_00341EB0;
#else
            e->draw = D_00341EB0;
#endif
            e->kind = 0x17;
            e->unk4 = i;
            e->target = &D_00476DD0[i];
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Makes effect id on matrix m at ofs (or at its middle) and sets its counter. */
Obj250L *spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate(s32 id, Mat44 *m, f32 *ofs,
                                        s32 counter) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *p;

    if (ofs == NULL) {
        ofs = zero;
    }
    p = create_child_render_work_with_default_callback_tail_adapter_candidate(m, ofs, D_006DE480[id], id, 0, 0x1A193);
    if (p != NULL) {
        p->unkC = counter;
    }
    return p;
}

/* Whether o is too busy to use an item: not in action 1, or in one of ten steps; an offline partner may only in
   steps 0 to 0xB. */
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o) {
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->type == 0 && is_idle() == 1 && o->isNpc != 0) {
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
            return 0;
        default:
            return 1;
        }
    }
    switch (o->act[1]) {
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
    case 0xCD:
        return 1;
    }
    return 0;
}

/* When the room matches, places the actor from the scene record of the given kind. */
void initialize_actor_room_and_dispatch_matching_scene_placement_candidate(Thing *t, s16 id, void *rec, s32 kind) {
    if (*(u16 *)VER(0x3065AC, 0x3137BC) == (u16)id) {
        switch ((u8)kind) {
        case 1:
        case 5:
            func_006C5950(t, rec, kind);
            break;
        case 2:
            place_actor_from_last_matching_category_one_scene_record_candidate(t, rec);
            break;
        case 4:
            Zone_PlaceActorAtSide(t, rec);
            break;
        case 6:
            place_actor_from_last_matching_category_one_scene_record_candidate(t, rec);
            break;
        }
    }
    FIELD(t, s16, 0x1E2) = id;
    refresh_single_actor_active_room_transition_candidate(t, 1);
}

#ifndef VERSION_F2
/* Picks one of 22 8-flag scenario presets (0x1F2..0x1F9), sets player flag 0x5E, and sets one of 0x20..0x23. */
void Job_RandomizeEightFlags(Job *j) {
    s32 *args = j->args;
    s16 pick;
    s16 pick4;

    pick = random_number(0) % 22;
    args[0] = 0x1F2;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[0]);
    args[0] = 0x1F3;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[1]);
    args[0] = 0x1F4;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[2]);
    args[0] = 0x1F5;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[3]);
    args[0] = 0x1F6;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[0]);
    args[0] = 0x1F7;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[1]);
    args[0] = 0x1F8;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[2]);
    args[0] = 0x1F9;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[3]);
    args[0] = 0x5E;
    PlayerFlag_Put(args[0], 1, j->player);
    pick4 = (random_number(0) >> 6) % 4;
    if (pick4 == 0) {
        PlayerFlag_Put(0x20, 1, j->player);
    }
    if (pick4 == 1) {
        PlayerFlag_Put(0x21, 1, j->player);
    }
    if (pick4 == 2) {
        PlayerFlag_Put(0x22, 1, j->player);
    }
    if (pick4 == 3) {
        PlayerFlag_Put(0x23, 1, j->player);
    }
    Job_Clear(j);
}
#endif
