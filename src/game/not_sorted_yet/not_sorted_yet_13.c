/* BOTH GAMES | game > not sorted yet > not_sorted_yet_13.c */
/* Not sorted yet. */

#include "common.h"
#include "contact_basis.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "vu0.h"
#include "game.h"
#include "job.h"

s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(ItemSlot *it, s32 id, s16 *out);
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id);
extern Vec3 D_006D54A0;
extern u8 D_0030659C[];
typedef struct {
    u8 unk0[0x14];
    u8 *info;           /* 0x14: byte 0x16 is a mask of the contact kinds that do nothing */
    u8 unk18;
    u8 flags;           /* 0x19: 0x10 */
    u8 unk1A;
    u8 hit;             /* 0x1B: 0 none, 1 actor grid, 2 scene grid */
    f32 hitPos[3];      /* 0x1C */
    u8 unk28;           /* 0x28: counts the frames with a hit */
    u8 unk29[2];
    u8 hasLast;         /* 0x2B */
    u8 unk2C[4];
    f32 last[3];        /* 0x30: where the point was last time */
} ContactRec;
typedef struct {
    f32 v[3];           /* 0x00 */
    u16 radius;         /* 0x0C */
    u16 bone;           /* 0x0E: 0xFFFF the actor's own */
} SweepPoint;
typedef struct {
    u8 unk0[4];
    SweepPoint *pt;     /* 0x04 */
} SweepRef;
static inline s32 IdS32(s32 v) { return v; }
static inline f32 IdF32(f32 v) { return v; }
s32 func_0054AB30(f32 r, ContactRec *rec, f32 *prev, f32 *cur);
s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, f32 *prev, f32 *cur, f32 *hit, f32 *nrm, u32 mask, s32 b, u32 *flags);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
extern u8 D_004747C1[];

/* Each frame of the owner's motion 0x15F / 0x160 windows (the owner's byte 0xF6 is set while this task runs): copies the target's
   anchor matrix into the owner's model slot (0x820 + kind * 4), scales it over the window, and after the delay counter runs out
   copies it into the slot at 0x81C + kind * 4 with the target's yaw-turned offset added; ends (0xFF) when the window is over.
   match: IdU32 is an identity inline around the model pointers (the pointer joins the slot address after the index like the
   original); the matrix copies go through src and dst locals. */
static inline u32 IdU32(u32 v) { return v; }

/* Adds the actor's local velocity (0xC0), turned by its three angles (0x90 to 0x94), to its position. */
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
#ifdef NON_MATCHING /* 8 words: the original builds the two row addresses in other registers (a0/v1 swapped) and starts the loop counter with `andi s5,zero,0xFF` */
extern u16 D_006F1730[];
extern u16 D_006F1770[];
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 id);
u16 random_number(s32 a);
void *memset(void *p, s32 c, u32 n);
#endif

#define OUR_ACTOR (&D_00476DD0[D_0048BF60.unk1D])

extern struct {
    u8 used;
    u8 unk1[0x197];
} D_003AEF84[];
extern DrawObjFull D_00476DD0[];
extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern u32 D_0048AD90[];
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *j);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 classify_timed_claim_slot_against_local(s32 slot);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void initialize_confirmation_selection_and_register_draw_callback_candidate(Job *j, s8 side);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void request_mode0_spk_text_with_explicit_lifetime_priority_one(u16 msg, s32 a);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
s32 set_callback_cancel_phase(Job *j, u8 v, s32 mode);
s32 test_selected_player_BA0_mask20000(void);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(Job *j, s8 yes, s8 no);

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.) */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

void task_copy_anchor_matrices_and_delay_offset_for_f6_motion_windows_candidate(DrawObjFull *o) {
    f32 scale = 1.0f;
    Vec3 v = D_006D54A0;
    DrawObjFull *owner = FIELD(o, DrawObjFull *, 0x28);
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    f32 frame;

    if (owner->unk1F2 != 0x15F && owner->unk1F2 != 0x160) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->unkC = D_0030659C[0] ? 8 : 0x10;
        FIELD(owner, u8, 0xF6) = 1;
        target = (DrawObjFull *)owner->unk24;
        o->unk24 = (s32)target;
    case 1:
        {
            Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
            Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820);

            *dst = *src;
        }
        frame = owner->unk1E4;
        if (owner->unk1F2 == 0x15F && frame < 16.0f) {
            if (frame < 10.0f) {
                o->act[0] = 0xFF;
                return;
            }
            if (frame <= 14.0f) {
                scale = 0.375f * (frame - 10.0f);
            } else {
                scale = 1.5f + -0.25f * (frame - 14.0f);
            }
        } else if (owner->unk1F2 == 0x160) {
            if (!(frame <= 28.0f)) {
                if (frame <= 30.0f) {
                    scale = 1.0f + 0.25f * (frame - 28.0f);
                } else if (frame <= 34.0f) {
                    scale = 1.5f + -0.375f * (frame - 30.0f);
                } else {
                    o->act[0] = 0xFF;
                    return;
                }
            }
        }
        if (scale != 1.0f) {
            flmatScale33(*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820), scale);
        }
        if (--o->unkC < 0) {
            {
                Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
                Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C);

                *dst = *src;
            }
            flvecRotY(&v.x, D_00239E18 * (f32)(s32)(u16)target->unk92 / 65536.0f);
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[12] += v.x * target->unkB4[0];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[13] += v.y * target->unkB4[1];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[14] += v.z * target->unkB4[2];
        }
        if (FIELD(owner, s8, VER(0xD32, 0xD4A)) != 0) {
            o->act[0] = 0xFF;
        }
        break;
    default:
        FIELD(owner, u8, VER(0xD32, 0xD4A)) = 1;
        FIELD(owner, u8, 0xF6) = 0;
        func_005436F0(o);
        break;
    }
}

/* match: IdF32 around the y and z velocity loads it before the position, like the original. */
void add_rotated_local_velocity_to_pose_work_xyz(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    func_00340310(FIELD(o, s16, 0x90), FIELD(o, s16, 0x92), FIELD(o, s16, 0x94), &m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xC0), (f32 *)&m);
    o->unk38[0] = o->unk38[0] + v[0];
    o->unk38[1] += IdF32(v[1]);
    o->unk38[2] += IdF32(v[2]);
}

/* The slot in o's inventory that goes with room item slot `slot` for a use of `kind` (1 or 0xC), 0xFF for none.
   @bug: mode is not set for any other kind. */
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind) {
    s16 extra;
    s16 type;
    s16 i;
    s32 mode;

    type = lookup_resource_compatibility_type_and_extra_halfword_candidate(&D_003967D0[(u8)slot], kind, &extra);
    if (type == 0) {
        return 0xFF;
    }
    switch ((s16)kind) {
    case 1:
        mode = 0;
        break;
    case 0xC:
        mode = 1;
        break;
    }
    i = select_actor_inventory_slot_by_type_and_positive_quantity_candidate(o, mode, type);
    if (i == 0xFF) {
        return 0xFF;
    }
    if ((s16)kind == 0xC) {
        if (D_003967D0[(u8)slot].unk24 >= D_003967D0[o->unkC84[i]].unk24) {
            return 0xFF;
        }
    }
    return i;
}

/* Job: a yes/no prompt (message args[4], the next one for character 6); yes sets event flag args[1] and plays sound
   0x66 at our player. */
void tick_selected_player_request8_message(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (test_selected_player_BA0_mask20000()) {
        j->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        publish_actor_pending_interaction_code_candidate(p, 8);
        p->unkAD4 = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        if (p->unkB98 == 6) {
            j->args[4] += 1;
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        publish_actor_pending_interaction_code_candidate(p, 0);
        request_bank2_sound_remapped(p->unk38, 0x66);
    case 4:
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

/* Job: a yes/no prompt (message args[4], with notification args[3] unless it is 0xFF); yes shows text args[2]. */
void tick_message_with_optional_notification(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 0);
    switch (j->step) {
    case 0:
        id = j->args[3];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 5);
        OUR_ACTOR->unkAD4 = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        request_mode0_spk_text_with_explicit_lifetime_priority_one(j->args[2], 0x3C);
    case 3:
        if (D_003AEF55[0] == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

/* Job: a yes/no prompt (message args[1]); yes sets event flag args[0] and shows text args[2]. */
void tick_message64_then_flag60(Job *j) {
    if (test_selected_player_BA0_mask20000()) {
        j->step = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 5);
        OUR_ACTOR->unkAD4 = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[0], 1);
        request_mode0_spk_text_with_explicit_lifetime_priority_one(j->args[2], 0x3C);
    case 3:
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

/* Job: asks for timed claim args[0] and waits for the answer; when it is ours, sets player flag args[1]. */
void tick_record_selected_transition_channel(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (test_selected_player_BA0_mask20000()) {
        j->step = 2;
    } else {
        D_0048BF60.unkB9 = 3;
        p->unk31[1] = 0xFF;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        publish_actor_pending_interaction_code_candidate(p, 5);
        p->unkAD4 = 2;
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 0x12C);
        j->unk3 = 2;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            PlayerFlag_Put(j->args[1], 1, j->player);
        case 1:
            publish_actor_pending_interaction_code_candidate(p, 0);
            Job_Clear(j);
            break;
        case 2:
            break;
        }
        break;
    case 2:
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 0, 0);
        publish_actor_pending_interaction_code_candidate(p, 0);
        Job_Clear(j);
        break;
    }
}

/* Job: a yes/no prompt (message args[4], with notification args[2] unless it is 0xFF); yes sets event flag args[1].
   Both answers clear player flag args[0] and end the job. */
void tick_optional_notification_prompt_flag64(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
    case 3:
        if (D_003AEF55[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    }
}

/* As tick_optional_notification_prompt_flag64, also marking our player as busy with the prompt (code 5). */
void tick_request_five_prompt_flag64(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 5);
        OUR_ACTOR->unkAD4 = 2;
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
    case 3:
        if (D_003AEF55[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
        break;
    }
}

/* As tick_optional_notification_prompt_flag64, but an event flag that is set already counts as yes, and no sets the
   player flag instead of clearing it. */
void tick_prompt_with_flag64_completion(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 1);
    if (FlagTest(D_0048AD90, j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        if (D_003AEF55[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    case 3:
        if (D_003AEF55[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
        break;
    }
}
#ifdef NON_MATCHING /* 8 words: the original builds the two row addresses in other registers (a0/v1 swapped) and starts the loop counter with `andi s5,zero,0xFF` */

u16 select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class(DrawObjFull *o, u8 dir) {
    u16 cand[4];
    u8 cls;
    u8 i;
    u8 n;
    u16 *ids;
    u16 *motions;
    u8 cnt;

    if (o->act[1] == 0x40) {
        cls = 3;
    } else {
        cls = FIELD(o, u8, 0x140);
        if (FIELD(o, u8, 0x143) & 1) {
            return 0x1049;
        }
    }
    memset(cand, 0, 8);
    n = 0;
    ids = (u16 *)((s32)D_006F1730 + (cls << 3) + (dir << 5));
    i = 0;
    motions = (u16 *)((s32)D_006F1770 + (cls << 3) + (dir << 5));
    for (; (u8)i < 4; i++) {
        if (ids[i] != 0 && lookup_actor_current_descriptor_motion_variant_entry_candidate(o, ids[i]) != 0 && FIELD(o, u16, 0xC32) != motions[i]) {
            cand[n++] = motions[i];
        }
    }
    cnt = n;
    if (cnt == 0) {
        return FIELD(o, u16, 0xC32);
    }
    return cand[random_number(1) % cnt];
}
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Sweeps the point `ref` (on the actor's skeleton, or its own bone) from where the record last saw it to where it is now:
   against the actor grid (kind 1, twice with different masks) and then the scene grid (kind 2); a hit sets rec->hit and *hit, an
   actor of type 9 is told the hit position, normal and the scene hit kind 0x81. Returns 1 or 2 for the grid a-contact kinds that
   the caller reacts to, 0 otherwise.
   match: IdF32 around the first addend and IdS32 around the bone offset are identity inlines (load order, address sum order);
   found is tested with `& 0xFF`; the vector copies are struct assignments through casts. */
s32 query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(ContactRec *rec, DrawObjFull *a, SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == 2 && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, (f32 *)((u8 *)a + 0x50));
        cur.x += IdF32(a->unk38[0]);
        cur.y += a->unk38[1];
        cur.z += a->unk38[2];
    } else {
        m = *(f32 **)((s32)a->model + IdS32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += IdF32(m[12]);
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (func_0054AB30((f32)(u32)p->radius, rec, &prev.x, &cur.x) == 0) {
        if (rec->flags & 0x10) {
            found = 0;
            if (!(rec->info[22] & 8)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x24002, 0, &flags) == 1) {
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (D_004747C1[*out * 0x60] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            if (!(found & 0xFF)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, &flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0) {
            if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&prev.x, &cur.x, pa, pb, 0, 0, &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        FIELD(a, u8, 0x188) = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            if (!(rec->info[22] & (1 << rec->hit))) {
                Eff_SpawnPlayerHitByFloor((ContactBasisHit *)rec, pa, nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->unk28++;
    }
    return ret;
}

#ifndef VERSION_F2
/* Tracks room 0x18 entries in D_0048BF38 and claims slot 0 once the visit threshold is met to set flags. */
void Job_StepRoom18VisitGate(Job *j) {
    DrawObjFull *c = &D_00476DD0[j->player];

    if ((D_0048AD90[2] & 0x8000) || is_idle() == 1 || Char_IsOutOfGame(c, 0) != 0 || (c->unkBA0 & 8)) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        if (D_0048BF38[1] != D_00306590.unk1C) {
            D_0048BF38[1] = D_00306590.unk1C;
            if (D_0048BF38[1] == 0x18 && D_0048BF38[0] != 0xFF) {
                D_0048BF38[0]++;
            }
        }
        if (D_00306590.unk1C == 0x18 && D_0048BF38[0] >= D_0048BF38[2]) {
            j->step = 1;
        } else {
            Job_Clear(j);
        }
        break;
    case 1:
        request_or_release_timed_claim_slot_using_local_session_owner(0, 1, 30);
        j->step = 2;
        break;
    case 2:
        switch (classify_timed_claim_slot_against_local(0)) {
        case 0:
            EvFlag_PutAsOurs(j->args[1], 1);
            PlayerFlag_Put(j->args[0], 1, j->player);
        case 1:
            j->step = 3;
            break;
        case 2:
            break;
        }
        break;
    case 3:
        Job_Clear(j);
        break;
    }
}
#endif
