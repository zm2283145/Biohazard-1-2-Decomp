/* BOTH GAMES | game > not sorted yet > not_sorted_yet_4.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "shot.h"
#include "actor_step.h"
#include "cam_height_step.h"
s32 is_locally_controlled_actor(Character *o);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern Obj250L *D_0023BDD8[2];
extern void *D_0023BD48;
extern void *D_0023BD4C;
extern u8 D_0048C01D[];
extern u8 *D_003065F4[];
extern Obj250L *D_0023BDDC;
extern void (*D_006D5680[])(DrawObjFull *o);
extern u32 D_0048AD90[];
extern u8 D_003AEF52[];
extern u8 D_003AEF75[];
extern u8 D_003AEF77[];
extern s16 D_003AEF56[];
extern s16 D_003AEF7C[];
extern s16 D_003AEF7E[];
extern f32 D_003AEF80[];
void func_00551F20(void *p);
void Char_SaveStart(DrawObjFull *o);
s32 sample_joint_effect_children_and_advance_two_step_render_counters(DrawObjFull *o);
void Job_Clear(void *j);
void func_005A7D80(void);
void set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(void *h, s32 category,
                                                                                              s32 phase);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void allocate_eight_moving_work_variants_only_in_scenario1_room17(void);
void spawn_seven_parentless_follow_work_variants_in_scenario1_room14(void);
void func_005489B0(DrawObjFull *o);
void mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void set_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s16 id, s32 variant,
                                                                       s32 flags, void *update);
void update_effect_with_random_yaw(Obj250L *p);
void flSetRenderState(int state, u32 value);
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, u8 code);
extern u8 D_0023A7D0;
extern u8 D_0023A7D8;
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

typedef struct Rec40 {
    struct Rec40 *next; /* 0x00 */
    struct Rec40 *prev; /* 0x04 */
    u8 pad[0x38];
} Rec40;

/* The six phase handlers, copied to a local array by the original (D_006D5FF0 is the data the compiler made for its
   initialiser). */
typedef struct {
    void (*f[6])(Thing *t);
} Phase6;
extern s16 D_0023BD98;      /* how many 0x40-byte records are free */
extern Rec40 *D_0023BD9C;   /* the list's back */
extern Rec40 *D_0023BDA0;   /* its front */
extern Rec40 *D_00386750[]; /* the free ones */
extern Shot *D_0023BDA8;    /* the last shot */
extern Shot *D_0023BDAC;    /* the first */
extern Shot *D_00386850[];
extern Shot D_003BD5B0[];
extern Phase6 D_006D5FF0;
extern void (*D_006D5E70[])(Job *j, DrawObjFull *p);
extern DrawObjFull D_00476DD0[];
extern u8 D_0048C019[];
extern u8 D_0071A000[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0047F4D0[];
void push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(Thing *t);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
#ifdef VERSION_F2
s32 func_0058EBD0(void);
#endif
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);
void spawn_fade_effect51(s32 id, s16 flag);

typedef struct {
    u8 unk0[2];
    s8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05: the entry running (0xFF: none) */
    u16 timer;          /* 0x06: 0xFFFF, 0xFFFE: no count-down */
    u8 unk8[0x24 - 8];
    u8 player;          /* 0x24 */
    s8 mode;            /* 0x25 */
    u8 unk26;
    u8 unk27;           /* 0x27 */
    u8 unk28[4];
    s16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    f32 unk30;          /* 0x30 */
    struct {
        s8 active;      /* 0x00 */
        u8 unk1[0x198 - 1];
    } entries[1];       /* 0x34 */
} ItemUse;

/* The camera task that follows a player while it uses an item. */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04: 1 behind our player, 2 at the door it went through */
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[0x30 - 9];
    f32 m[16];          /* 0x30: (kind 1) the player's turn when it started, inverted */
    f32 at[3];          /* 0x70: (kind 1) what the camera looked at then */
} CamFollow;

typedef struct {
    u8 unk0[0x54];
    s32 unk54;          /* 0x54: which view (D_006D7A60, D_006D7A90) */
} DoorDef;

extern ItemUse D_003AEF50;
extern f32 D_006D7AC0[3];       /* (kind 1) what it looks at: up from the player's model */
extern f32 D_006D7ACC[3];       /* the eye from there (D_006D7AD8 in danger) */
extern f32 D_006D7AD8[3];
extern f32 D_006D7A60[][3];     /* (kind 2) the eye, per view, in the door's frame (File 2: four more, in danger) */
extern f32 D_006D7A90[][3];     /* what it looks at */
extern u16 D_0023A918;          /* the field of view */
extern u8 D_00470090[];

void func_005A9080();
void create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate(void);
s32 find_first_byte_id(u8 door);
void *Zone_FindDoor(u8 id);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

#ifdef VERSION_F2
extern f32 D_00249800; /* (kind 2) the eye's height over the player's scale (95 in File 1; in danger D_00249804) */

extern f32 D_00249804;
#endif

#ifdef VERSION_F2
extern u16 D_24980A;
#endif
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u8 item);
extern EnemySet D_0071A030[];
void func_006782F0(Thing *t);
void Enemy_Wither(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 motion);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 n);

/* Makes the effects of room 0x17 (mode 0) or room 0x14 (mode 1) of scenario 1. */
void func_005479C0(s32 mode) {
    switch (mode) {
    case 0:
        allocate_eight_moving_work_variants_only_in_scenario1_room17();
        break;
    case 1:
        spawn_seven_parentless_follow_work_variants_in_scenario1_room14();
        break;
    }
}

/* Sends every effect with flag 0x20000 to step 2. */
void func_00547A10(void) {
    Obj250L *p;

    for (p = D_0023BDDC; p != NULL; p = p->next) {
        if (p->flags & 0x20000) {
            p->unk8[0] = 2;
        }
    }
}

/* Waits out the object's delay, then shows it and runs its step 2. */
void func_00548970(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 n = o->unkC - 1;

    o->unkC = n;
    if (n < 0) {
        o->act[0] = 2;
        o->visible = 1;
        func_005489B0(o);
    }
}

/* Starts action 1, step 0xD9. */
void enter_actor_action_one_d9_and_save_transform(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o);
}

/* Starts action 1, step 0xDA and tells the others (message 3). */
void enter_actor_action_one_da_save_and_serialize_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDA);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xDB. */
void enter_actor_action_one_db_and_save_transform(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o);
}

/* Starts action 1, step 0xDC and tells the others (message 3). */
void enter_actor_action_one_dc_save_and_serialize_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDC);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xDF and tells the others (message 3). */
void enter_actor_action_one_df_save_and_serialize_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Plays motion D_0023A7D0 without a blend, then stands. */
void actor_motion02f8_zero_blend_phase(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x26;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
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

/* Goes to a door's spot, plays motion D_0023A7D8 and stands. */
void func_0054F1C0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x35;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 0);
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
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

/* The room model number of entry id (below 16) in the room data's table at 0x8000; 0 for a higher id. */
s32 resolve_resource_byte_id_table16_00551650(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_003065F4[0] + 0x8000))[id];
}

/* A new (cleared) shot with its place in the pool, put last in the list, or first when last is 0; NULL when none is
   free. */
Shot *func_00551E30(s32 last) {
    Shot *t;

    if (D_0023BDA4 == 0) {
        return NULL;
    }
    D_0023BDA4--;
    t = D_00386850[D_0023BDA4];
    memset(t, 0, sizeof(Shot));
    t->index = (u32)((u8 *)t - (u8 *)D_003BD5B0) / sizeof(Shot);
    if (D_0023BDAC == NULL) {
        D_0023BDA8 = t;
        D_0023BDAC = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = D_0023BDAC;
        t->prev = NULL;
        D_0023BDAC->prev = t;
        D_0023BDAC = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDA8;
        D_0023BDA8->next = t;
        D_0023BDA8 = t;
    }
    return t;
}

/* Hides a pose work and gives it back to its pool. */
void clear_pose_work_active_and_render_flags_then_return_pool_record(u8 *w) {
    w[0] = 0;
    w[1] = 0;
    func_00551F20(w);
}

/* Shows a pose work on its first frame. */
void enable_pose_work_render_flag_on_initial_update_only(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    case 1:
        break;
    }
}

/* Ends a joint effect whose owner is gone, and runs its step. */
void func_00554810(DrawObjFull *o) {
    mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(o);
    D_006D5680[o->act[0]](o);
}

/* Samples a joint effect's parts and ends it once they are through. */
void advance_joint_effect_samples_and_enter_release_phase_on_nonzero_completion(DrawObjFull *o) {
    if (sample_joint_effect_children_and_advance_two_step_render_counters(o)) {
        o->act[0] = 3;
    }
}

/* A player's zone and idle checks; returns 1 when they started an action. */
s32 actor_category_zero_transition_predicate_candidate_00555BF0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* A player's zone and idle checks; returns 1 when they started an action. */
s32 actor_category_zero_transition_predicate_candidate_00555D50(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Which of o's four item places holds item id with the smallest count (mode 0) or the largest (mode 1), counts of 0
   left out; 0xFF when none does. */
/* match: `q >= bestq` for the maximum search (the compare lands in v1, not $at). */
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id) {
    u16 q;
    u8 slot;
    ItemSlot *e;
    u8 best = 0xFF;
    u8 i;
    u16 bestq = 0xFFFF;

    switch (mode) {
    case 0:
        break;
    case 1:
        bestq = 0;
        break;
    }
    for (i = 0; i < 4; i++) {
        slot = o->unkC84[i];
        if (slot != 0) {
            e = &D_003967D0[slot];
            if (id == e->unk6) {
                switch (mode) {
                case 0:
                    q = (u16)e->unk24;
                    if (!(q > bestq) && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                case 1:
                    q = (u16)e->unk24;
                    if (q >= bestq && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                }
            }
        }
    }
    return best;
}

/* Tells whether another active player is in action 1, substate 0xC5 or 0xC8; always 0 for a job whose first argument
   is 0xA. */
s32 test_other_active_actor_for_primary1_substate_c5_or_c8_candidate(Job *j, DrawObjFull *self) {
    DrawObjFull *p;

    if (j->args[0] != 0xA) {
        for (p = D_00476DD0; p < (DrawObjFull *)D_0047F4D0; p++) {
            if (p == self) {
                continue;
            }
            if (p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Ends the pose request task early when the control lock is set, then runs the handler for the task's current
   state. */
void dispatch_actor_pose_request_task(Job *j) {
    DrawObjFull *p = &D_00476DD0[j->player];

#ifdef VERSION_F2
    if (func_0058EBD0()) {
#else
    if (test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
#endif
        j->step = 2;
        FIELD(j, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_006D5E70[j->step](j, p);
}

/* Starts a request job at step 1 with step 3 to go back to, and publishes interaction 5 for the player. */
void initialize_actor_pose_request_task_and_action5_candidate(Job *j, DrawObjFull *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->unk3 = 3;
    publish_actor_pending_interaction_code_candidate(o, 5);
}

/* For event ids 0x29 and 0x2F, starts fade effects on their room models (each ends at its own event flag), then ends
   the job. */
void route_two_event_ids(Job *j) {
    switch (j->step) { /* match: a one-case switch gives the original's branch over the return */
    case 0:
        if (j->args[4] == 0x2F) {
            spawn_fade_effect51(1, 0x12D);
        }
        if (j->args[4] == 0x29) {
            if (j->args[3] == 0) {
                spawn_fade_effect51(0, 0x130);
            }
            if (j->args[3] == 1) {
                spawn_fade_effect51(2, 0x131);
            }
        }
        Job_Clear(j);
        break;
    }
}

/* Runs the handler for the actor's current phase, then pushes its contacts out of the sliding model's rectangle. */
void dispatch_six_sliding_motion_phases(Thing *t) {
    /* match: a struct copy of the table stands for the original's local array initialiser */
    Phase6 phases = D_006D5FF0;

    phases.f[t->act[1]](t);
    push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(t);
}

/* Ends a cycle of the sliding model with a sound: back to action 1, and event flag 0x60 cleared. */
void finish_sliding_cycle_reset_action_and_optional_scenario_flag_candidate(DrawObjFull *o) {
    if (D_0048AD90[3] & 1) {
        EvFlag_PutAsOurs(0x60, 0);
    }
    o->act[0] = 1;
    request_bank2_sound_remapped(o->unk38, 0x7B);
}

/* In an online session, sends a type 0x49 event about an enemy set entry to the other players, unless another
   machine runs it. */
void send_type49_record_event_with_ff_payload_candidate(EnemySet *rec) {
    if (is_session_submode_1_or_2()) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x49;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A004[0] = 0xFF;
        func_001AF000(8, D_0071A000, 0, 4);
    }
}

/* Ends the job. */
void clear_callback_record_category_twenty_tail_adapter_candidate(void *j) {
    Job_Clear(j);
}

/* Sends our player's kind 3 job to step 7. */
void request_matching_category_three_callback_phase_seven_candidate(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 3, 7);
}

/* Sends our player's kind 4 job to step 5. */
void request_matching_category_four_callback_phase_five_candidate(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 4, 5);
}

/* Ends the job. */
void clear_callback_record_registered_tail_adapter_candidate(void *j) {
    Job_Clear(j);
}

/* Sets a push to end at pos after frames (at least 1), with no movement or turn per frame yet. */
void set_actor_d90_target_xyz_and_clear_delta_fields_candidate(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->unkD90 = n;
    *(Vec3 *)o->unkD74 = *(Vec3 *)pos;
    o->unkD80[0] = 0.0f;
    o->unkD80[1] = 0.0f;
    o->unkD80[2] = 0.0f;
    o->unkD8E = 0;
}

/* Once a frame. */
#ifdef NON_MATCHING /* not matching: File 1: 145 instructions differ (original: 228), File 2: 160 instructions differ (original: 204) */
void tick_camera_override_modes_effect_tasks(void) {
    ItemUse *f = &D_003AEF50;
    DrawObjFull *p = &D_00476DD0[D_003AEF50.player];
    u8 *o;

    switch (D_003AEF50.mode) {
    case 1:
        switch (f->step) {
        case 0:
            if (p->unk54F != 0xA && p->unk54F != 0x3A) {
                break;
            }
            f->step++;
        case 1:
            if (p->unk54F != 0xA && p->unk54F != 0x3A) {
                f->mode = 0;
                break;
            }
            o = create_callback_task(0, func_005A9080);
            if (o != NULL) {
                o[4] = 1;
                create_callback_task(0, create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate);
                f->unk3 = 0xFF;
                f->step++;
            } else {
                f->mode = 0;
            }
            func_00345740();
            return;
        case 2:
            if (p->unk54F == 0xA || p->unk54F == 0x3A) {
                func_00345740();
                return;
            }
            f->mode = 0;
            break;
        default:
            func_00345740();
            return;
        }
        break;
    case 2:
        switch (f->step) {
        case 0:
            f->step++;
            RoomCam_Choose();
        case 1:
            if (p->unk54F == 0xA) {
                o = create_callback_task(0, func_005A9080);
                if (o != NULL) {
                    o[4] = 2;
                    create_callback_task(0, create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate);
                    f->unk3 = 0xFF;
                    f->step++;
                } else {
                    f->mode = 0;
                }
            }
            func_00345740();
            return;
        case 2:
            if (p->unk54F == 0xA) {
                func_00345740();
                return;
            }
            f->mode = 0;
            break;
        default:
            func_00345740();
            return;
        }
        break;
    case 3:
        if (f->timer != 0) {
            f->entries[f->cur].active = 0;
            f->cur = 0xFF;
            f->timer = 0;
            f->mode = 0;
            break;
        }
        func_00345740();
        f->mode = 0;
        return;
    case 4:
        if (f->timer != 0) {
            D_0048BF60.unkB9 = 1;
            if (f->timer != 0xFFFF && f->timer != 0xFFFE) {
                D_003AEF50.timer--;
            }
            if (f->timer != 0xFFFE && (p->unkBA0 & 0x20000)) {
                f->timer = 0;
            }
            if (f->timer == 0) {
                f->entries[f->cur].active = 0;
                f->cur = 0xFF;
                f->mode = 0;
            }
        } else {
            f->mode = 0;
            f->unk3 = 0xFF;
        }
        break;
    case 5:
        switch (f->step) {
        case 0:
            o = create_callback_task(0, Task_StepCamHeightCurve);
            if (o != NULL) {
                o[4] = f->unk27;
                *(s16 *)(o + 0x10) = f->unk2C;
                *(s16 *)(o + 0x12) = f->unk2E;
                *(f32 *)(o + 0x70) = f->unk30;
                f->step++;
            } else {
                f->mode = 0;
            }
            break;
        case 1:
            break;
        }
        break;
    }
    RoomCam_Choose();
}
#endif

/* Starts camera task 5 (the shake) with its four values. */
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(s16 a, u8 b, s16 c, f32 d) {
    D_003AEF77[0] = b;
    D_003AEF7E[0] = c;
    D_003AEF75[0] = 5;
    D_003AEF7C[0] = a;
    D_003AEF80[0] = d;
    D_003AEF52[0] = 0;
}

/* Clears the two records of func_005903E0, D_003AEF56 and the four bytes at 0x290 of the scene data. */
void func_005903A0(void) {
    s32 i;

    D_0023BD48 = NULL;
    D_0023BD4C = NULL;
    D_003AEF56[0] = 0;
    for (i = 3; i >= 0; i--) {
        D_0048AC10.unk0[0x290 + i] = 0;
    }
}

/* Keeps p in D_0023BD48, or in D_0023BD4C when its second byte is set. */
void func_005903E0(s8 *p) {
    if (p[1] == 0) {
        D_0023BD48 = p;
    } else {
        D_0023BD4C = p;
    }
}

/* Clears the camera cut. */
void clear_camera_curve_channel_state_108_bytes_candidate(void) {
    memset(&D_0035FF60, 0, sizeof(CutWork));
}

/* A zone's function: a player in it sets script flag 0x48 says, when its id is 0. */
void collision_proxy_set_auxiliary_work_bit_for_class_zero_selector_zero_candidate(Zone *z) {
    if (((DrawObjFull *)z->who)->type == 0) {
        switch (z->u.id) {
        case 0:
            set_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
            break;
        case 1:
            break;
        }
    }
}

/* A zone's function: sets or clears the script flag 0x48 says, by the word at 0x44, and turns the zone off unless
   0x4C is set. */
void collision_proxy_set_or_clear_auxiliary_bit_and_optionally_deactivate_candidate(Zone *z) {
    if (z->unk44 != 0) {
        set_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
    } else {
        clear_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
    }
    if (z->unk4C == 0) {
        z->on = 0;
    }
}

/* Turns the zone off. */
void deactivate_linked_collision_proxy_return_adapter(Zone *z) {
    z->on = 0;
}

/* Starts action 1, step 0xF without saving where it starts. */
void enter_actor_primary_one_secondary_fifteen_and_clear_subphases(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

/* Sets flags of the first two motion layers: the low and the high four bits of packed. */
void or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate(DrawObjFull *o, s8 packed) {
    s8 lo = packed & 0xF;
    s8 hi = (packed & 0xF0) >> 4;

    FIELD(o, s8, 0x1F1) |= lo;
    FIELD(o, s8, 0x211) |= hi;
}

/* Ends the object when the one it belongs to has left action 2, step 0xB, then passes on to func_005A7D80. */
void func_005A7D30(DrawObjFull *o) {
    DrawObjFull *t = (DrawObjFull *)o->unk24;

    if (t != NULL) {
        if (t->act[0] != 2 || t->act[1] != 0xB) {
            o->act[0] = 3;
        }
    }
    func_005A7D80();
}

/* Only passes on to func_005A7D80. */
void func_005A7D70(void) {
    func_005A7D80();
}

/* Each frame: the camera follows our player while it uses an item (kind 1, from behind it,
   turning with it) or looks through the door it uses (kind 2); ends with the item mode. */
void func_005A9080(CamFollow *t) {
    DrawObjFull *p = &D_00476DD0[D_003AEF50.player];
    f32 m[16];
    f32 b[3];
    f32 a[3];
    DoorDef *d;

    if ((u8)D_003AEF50.mode == 0 || (u8)D_003AEF50.mode == 4) {
        func_005436F0(t);
        return;
    }
    switch (t->kind) {
    case 1:
        switch (t->step) {
        case 0:
            t->step++;
            flmatGetTrans((f32 *)&D_00306320.target, (f32 *)p->model->unk82C);
            func_003404F0((f32 *)&D_00306320.target, (f32 *)&D_00306320.target, D_006D7AC0);
            if (p->unkB9B != 2) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            func_00340310(0, p->unk92, 0, m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&D_00306320.pos, b, (f32 *)&D_00306320.target);
            D_00306320.fov = D_0023A918;
            D_00306320.roll = 0;
            flmatInvert(t->m, m);
            *(Vec3 *)t->at = D_00306320.target;
            break;
        case 1:
            flmatGetTrans(b, (f32 *)p->model->unk82C);
            func_00340560(b, b, t->at);
            flvecApplyMat33(a, b, t->m);
            a[0] = a[1] = 0.0f;
            func_00340310(0, p->unk92, 0, m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&D_00306320.target, t->at, b);
            if (p->unkB9B != 2) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&D_00306320.pos, b, (f32 *)&D_00306320.target);
            break;
        }
        break;
    case 2:
        switch (t->step) {
        case 0:
            t->step++;
            d = Zone_FindDoor(find_first_byte_id((u8)p->unkABB));
            flmatGetTrans(b, (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
#ifdef VERSION_F2
            if (p->unkB9B != 2) {
                b[1] += D_00249800 * p->unkB4[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
            } else {
                b[1] += D_00249804 * p->unkB4[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54 + 4], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
            }
#else
            b[1] += 95.0f * p->unkB4[1];
            flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
#endif
            func_003404F0((f32 *)&D_00306320.pos, b, a);
            flvecApplyMat33(a, D_006D7A90[d->unk54], (f32 *)(D_00470090 + (u8)p->unkABB * 64 + 0xB20));
            func_003404F0((f32 *)&D_00306320.target, b, a);
#ifdef VERSION_F2
            D_00306320.fov = D_24980A;
#else
            D_00306320.fov = D_0023A918;
#endif
            D_00306320.roll = 0;
            break;
        case 1:
            break;
        }
        break;
    }
    D_0048AEA0[0] = 0;
    D_0048AEA0[1] = 1;
    D_0048AEA0[2] = 1;
    D_0048AEA0[3] = 1;
}

/* A new (cleared) 0x40-byte record: with at 0 it becomes D_0023BDA0 (the front the releasing function starts from),
   otherwise D_0023BD9C (the back); NULL when none is free. */
Rec40 *func_005A97C0(s32 at) {
    Rec40 *a;

    if (D_0023BD98 == 0) {
        return NULL;
    }
    D_0023BD98--;
    a = D_00386750[D_0023BD98];
    memset(a, 0, sizeof(Rec40));
    if (D_0023BDA0 == NULL) {
        D_0023BD9C = a;
        D_0023BDA0 = a;
        a->prev = NULL;
        a->next = NULL;
    } else if (at == 0) {
        a->next = D_0023BDA0;
        a->prev = NULL;
        D_0023BDA0->prev = a;
        D_0023BDA0 = a;
    } else {
        a->next = NULL;
        a->prev = D_0023BD9C;
        D_0023BD9C->next = a;
        D_0023BD9C = a;
    }
    return a;
}

/* Puts effect 0x62 at pos with a random heading. */
void spawn_effect62_at_position_with_flag80_candidate(f32 *pos) {
    Obj250L *e = create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, 0xC, 0x62, 0, 0x1A193,
                                                                       update_effect_with_random_yaw);

    if (e != NULL) {
        e->unk23E = 0x80;
    }
}

/* The first effect of a kind in list 0, or NULL. */
Obj250L *func_005AFC90(s32 kind) {
    Obj250L *p;

    for (p = D_0023BDD8[0]; p != NULL; p = p->next) {
        if (p->kind == kind) {
            break;
        }
    }
    return p;
}

/* NOT USED BY FILE 2: its own is in game/player/player_45_f2.c. */
/* Whether o can't do what now (1 pick up, 3 / 9 / 6 / 7 ...): its status, not standing, or
   test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate busy (7 also on floor kind 1). */
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what) {
    s32 f = o->unkBA0;

    if (f & 0x160) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x80) {
        return 1;
    }
    if ((f & 0x18) && what != 2) {
        return 1;
    }
    switch (what) {
    case 9:
    case 1:
    case 3:
    case 6:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        if (o->unk174 == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Sets D_0048C01D. */
void set_control_gate_4bae8d(void) {
    D_0048C01D[0] = 1;
}

/* Starts action 1, step 0xF without saving where it starts. */
void set_actor_primary_one_secondary_fifteen_and_reset_subphases(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

/* Starts action 1, step 8 without saving where it starts. */
void set_actor_60bd20_primary_one_received_interpolation_secondary_eight(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

/* For the model part named at 0xCA0, sets render state 0x67 to white with the opacity at 0xCA1. */
void write_gs_register67_alpha_when_actor_selector_matches_candidate(Thing *t, s32 selector) {
    s8 sel = FIELD(t, s8, VER(0xCA0, 0xCBA));

    if (sel != -1 && sel == selector) {
        flSetRenderState(0x67, (FIELD(t, u8, VER(0xCA1, 0xCBB)) << 24) | 0xFFFFFF);
    }
}

/* Empties the list of the objects' triangles. */
void func_005E8600(void) {
    D_0023BEC4 = 0;
    D_0070E6D0[0] = -1;
}

/* While its enemy set is flagged (0x8) to wither: a thing standing (action 1, or 2 at step 7)
   loses 5 hp a frame and, when that would kill it (and test_actor_room_owner_authority_when_session_submode_requires_it_candidate allows), goes down. */
void Enemy_Wither(Thing *t) {
    s32 die = 0;
    u8 m;
    s16 hp;

    if (!(D_0071A030[t->set].unk45 & 8)) {
        return;
    }
    if (t->act[0] == 1 || (t->act[0] == 2 && t->act[1] == 7)) {
    } else {
        return;
    }
    hp = t->hp;
    /* match: the two returns as one test */
    if (hp == 0x7FFF || hp <= 0) {
        return;
    }
    t->hp = hp - 5;
    if (hp > 0) {
        if (t->hp <= 0) {
            if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
                die = 1;
            } else {
                die = 0;
                t->hp = 1;
            }
        }
    }
    if (die) {
        if (t->unk4 == 6) {
            t->act[1] = 6;
            m = 8;
            t->unkBA3 = 2;
        } else if (t->unk4 == 9) {
            m = 9;
            t->act[1] = 8;
            t->unkBA3 = 1;
        } else {
            t->act[1] = 2;
            t->unkBA3 = 1;
            if (test_actor_nonpositive_health_and_roster_status_one_candidate(t)) {
                m = 0xB;
            } else {
                m = 2;
            }
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, m);
        D_0071A030[t->set].unk45 = 1;
        t->act[0] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 1);
    }
}

/* (empty) */
void func_00682800(void) {
}

#ifndef VERSION_F2
/* Steps a shutter or breakable lock zone hit by a player, updating its lock durability, flags, and stand pose. */
void Zone_StepShutterHit(ShutterZone *z) {
    DrawObjFull *o = z->who;

    if (o->type != 0) {
        return;
    }
    switch (z->kind) {
    case 2:
        o->doorAction = 0x2A;
        z->lock = 200;
        clear_gameplay_ui_owner_gate_and_close_candidate();
        o->doorPending = 1;
        break;
    case 6:
        if (z->lock != 0) {
            z->lock -= (s16)random_content_value_by_difficulty(z->power, o->usedSlot);
            if (z->lock <= 0) {
                o->doorAction = 0x2C;
                if (is_locally_controlled_actor(o) != 0) {
                    request_mode2_spk_text(2, 0x28, 0x3C);
                }
                if (z->flagScope == 0) {
                    EvFlag_PutAsOurs(z->flagId, 1);
                } else if (z->flagScope == 1) {
                    if (is_idle() == 1) {
                        PlayerFlag_Put(z->flagId, 1, o->kind);
                    } else {
                        PlayerFlag_Put(z->flagId, 1, 0);
                    }
                }
                o->doorPending = 1;
            } else {
                o->doorAction = 0x2B;
                o->doorPending = 0;
                request_bank1_sound_no_owner(&z->standPos.x, 0xD);
            }
        }
        break;
    }
    o->standHeading = z->standHeading;
    *(ShutterStandPos *)o->standPos = z->standPos;
    o->doorPending = 1;
}
#endif

#ifndef VERSION_F2
/* Steps a keyframed vertical camera offset on D_00306338[1] and [4] while camera override mode 5 is active. */
void Task_StepCamHeightCurve(void *taskIn) {
    CamHeightTask *t = (CamHeightTask *)taskIn;
    CamHeightKey *k;
    f32 delta;

    if (D_003AEF75[0] != 5) {
        func_005436F0(t);
        return;
    }
    switch (t->step) {
    case 0:
        if (--t->age >= 0) {
            break;
        }
        t->frame = 0;
        t->keyIdx = 0;
        t->age = 0;
        t->step++;
    case 1:
        k = &D_0023A91C[t->bank][t->keyIdx];
        delta = ((k[1].val - k[0].val) * (f32)(t->frame - k[0].frame)) / (f32)(k[1].frame - k[0].frame);
        delta += k[0].val;
        delta *= t->scale;
        D_00306338[1] += delta;
        D_00306338[4] += delta;
        t->frame++;
        if (t->maxAge != -1) {
            t->age++;
            if (t->age >= t->maxAge) {
                func_005436F0(t);
                break;
            }
        }
        if (k[1].frame < t->frame) {
            t->keyIdx++;
            if (k[2].frame == -1) {
                t->frame = 0;
                t->keyIdx = 0;
            }
        }
        break;
    }
}
#endif
