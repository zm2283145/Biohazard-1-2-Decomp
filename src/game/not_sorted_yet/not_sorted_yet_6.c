/* BOTH GAMES | game > not sorted yet > not_sorted_yet_6.c */
/* Not sorted yet. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "ver.h"
#include "motion.h"
#include "model.h"
#include "shot.h"
#include "room.h"
#include "thing.h"
#include "vu0.h"

extern u8 D_00386650[0x100];

void *memset(void *p, s32 c, u32 n);
void func_00550220(u8 opener, s32 doorId, DrawObjFull *o);
void func_005508A0(s32 id, DrawObjFull *o);
void func_00550CF0(s32 id, DrawObjFull *o);
s32 func_005510C0(u8 id, DrawObjFull *o, f32 *pos, s32 *angle);
s32 find_fixed_interaction_pose(u8 id, DrawObjFull *o, f32 *pos, s32 *angle);
#ifdef VERSION_F2
void clear_auxiliary_collision_boundary_work(void);
#endif
void clear_auxiliary_collision_boundary_bytes(void);

/* A motion reference: which set and entry, and two more numbers. */
typedef struct {
    s16 v[4];
} MotRef;

/* (0x44 bytes each, by DrawObjFull.unkCA8) */
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

/* The motion state that a temporary start must not change (0x204-0x223). */
typedef struct {
    u32 w[8];
} MotState;

/* A motion reference unpacked (Char_UnpackMotionRef). */
typedef struct {
    s8 set;             /* 0x0: which of the character's motion sets */
    u8 unk1;
    s8 unk2;            /* 0x2: (nonzero) or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate */
    s8 unk3;            /* 0x3: its D_006E7C30 entry */
    s8 unk4;            /* 0x4: its D_006E7C50 entry (the move per frame) */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 pad7;
    s16 frame1;         /* 0x8: layer 1's (and 2-4's) motion */
    s16 frame0;         /* 0xA: layer 0's */
} MotInfo;              /* 0xC */

/* A move: its distance and its length in frames. */
typedef struct {
    f32 v[4];
    s32 frames;         /* 0x10 */
} MotMove;

typedef struct {
    f32 v[4];
} Vec4;

/* A character's motion layer (0x20 bytes from 0x1E4; cf. objmot_f2.c's ObjLayer). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04: the frame it ends on */
    f32 begin;          /* 0x08: the frame it began on */
    u8 unkC[0x20 - 0xC];
} MotLayer;

/* The fields Char_TakeStepMove reads: layer 0's play state and the move per frame. */
typedef struct {
    u8 unk0[0x1E4];
    f32 pos;            /* 0x1E4: layer 0's frame */
    f32 unk1E8;
    f32 end;            /* 0x1EC: its last frame */
    u8 unk1F0;
    s8 flags;           /* 0x1F1 */
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0x4EC - 0x1F4];
    f32 move;           /* 0x4EC */
    u8 unk4F0[0xCE4 - 0x4F0];
    f32 start;          /* 0xCE4 */
} StepView;

typedef struct {
    s16 v[4];
} Rot4;

/* Fields of the room's items (0x3C bytes, D_003967D0) and the weapons (0x44, D_006E5940) read through their own
   symbols. */
typedef struct {
    u8 *obj;            /* the item's thing (its muzzle at 0x200, its matrix at 0x1C0) */
    u8 pad[0x3C - 4];
} ItemObjRef;

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSound;

extern WeaponMot D_006E5944[];
extern MotRef D_006F2780[];     /* the motions */
extern u16 D_006F26D0[];        /* ids 0x1nnn: one motion each */
extern u16 *D_006F1980[];       /* ids 0x2nnn: per weapon kind, four (by condition) each */
extern u16 D_006F2250[][4];     /* ids 0x3nnn: four (by condition) each */
extern s32 *D_006E7C30[];       /* per character */
extern MotMove **D_006E7C50[];  /* per character */
extern f32 D_0023A8E0;
extern u8 D_006E5940[];         /* (WeaponMot entries, flags first) */
extern ItemObjRef D_003967EC[];
extern WeaponSound D_006E5946[];

s32 override_actor_motion_for_flag80_candidate(DrawObjFull *o);
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b);
void or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate(DrawObjFull *o, s32 a);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
DrawObjFull *Char_Get(u8 a, u8 b);
void copy_track_specific_model_node_transforms_to_secondary_bank_candidate(DrawObjFull *o, u16 layer);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, u8 a, s32 b);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void func_00341EB0(void);       /* (SUBMAIN.BIN) the shot's draw */
Shot *func_00551E30(s32 last);
u32 *ItemSlot_GetInfo(u8 i);    /* (an ItemInfo: its flags first) */
void Shot_Update(Shot *s);
void clear_pose_work_active_and_render_flags_then_return_pool_record(Shot *s);
void enable_pose_work_render_flag_on_initial_update_only(Shot *s);
void replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(Shot *s);
void follow_linked_resource_pose_until_contact_loss_or_owner_stop_flag(Shot *s);
void advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(Shot *s);
void launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(Shot *s);
void tick_falling_pose_work(Shot *s);
void func_00553300(Shot *s);
void tick_upward_falling_pose_work(Shot *s);
void func_005534E0(Shot *s);
void func_00553990(Shot *s);
void func_005539F0(Shot *s);
void func_00553E80(Shot *s);
void tick_rising_pose_work(Shot *s);
void advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release(Shot *s);
void launch_owner_state_dependent_pose_work_then_release_below_floor(Shot *s);
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Shot *s);
void create_secondary_follow_work_then_walk_pose_on_floor_with_fixed_offset(Shot *s);

#ifdef VERSION_F2
s32 func_005A4AB0(DrawObjFull *o);
void func_005A5000(DrawObjFull *o, MotRef *m, s32 slot, f32 a, f32 b); /* File 2's Char_ApplyMotionRef */
#define APPLY_MOTION(o, m, a, b) func_005A5000(o, m, 0xFF, a, b)
#else
#define APPLY_MOTION(o, m, a, b) Char_ApplyMotionRef(o, m, a, b)
#endif

/* Motion f's first slot in set's anims (the original adds index's offset to the set itself; File 2 also
   masks the slot to 15 bits). */
#ifdef VERSION_F2
#define MOT_SLOT(set, f) (*(u16 *)((u8 *)(set) + 0xFA4 + ((f) & 0x7FFF) * 2) & 0x7FFF)
#else
#define MOT_SLOT(set, f) (*(u16 *)((u8 *)(set) + 0xFA4 + ((f) & 0x7FFF) * 2))
#endif

/* One character cell of the code line: a style and a two-byte character code. */
typedef struct CodeCell {
    u8 style;           /* 0x00: 0x31 selected, 0x37 not */
    u8 unk1;
    u8 hi;              /* 0x02 */
    u8 lo;              /* 0x03 */
    u8 unk4[2];
} CodeCell;

typedef struct CodeLine {
    u8 unk0[8];
    CodeCell cell[4];   /* 0x08 */
} CodeLine;

typedef struct ChildModes {
    u8 mode[4];
} ChildModes;

/* A child task this one starts (the pose children also carry a copy of the model's pose from 0x30). */
typedef struct WatchChild {
    u8 unk0[4];
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 slot;            /* 0x06: the model slot */
    u8 unk7;
    u8 unk8;            /* 0x08 */
    u8 unk9[2];
    u8 unkB;            /* 0x0B */
    s16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u8 unk14[0x1C];
    Mat44 pose;         /* 0x30 */
} WatchChild;

/* What the task watches: the halfword D_00472F90[row][col]. */
typedef struct WatchData {
    s32 flag;           /* 0x00: the event flag set when it ends */
    s32 last;           /* 0x04: the value last seen */
    u8 childId;         /* 0x08 */
    u8 unk9[3];
    s32 row;            /* 0x0C */
    s32 col;            /* 0x10 */
    u8 unk14[4];
    WatchChild *child;  /* 0x18 */
    u8 unk1C[0xC];
    u8 unk28;           /* 0x28 */
    u8 unk29;           /* 0x29 */
} WatchData;

typedef struct WatchTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 unk6;            /* 0x06 */
    u8 unk7[0x59];
    WatchData data;     /* 0x60 */
} WatchTask;

typedef struct HandshakeChild {
    u8 unk0[4];
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 unk6;            /* 0x06 */
    u8 unk7[0xB];
    s16 unk12;          /* 0x12 */
} HandshakeChild;

typedef struct HandshakeData {
    s32 flag;           /* 0x00: the event flag set when it ends */
    u8 unk4[4];
    s32 base;           /* 0x08: the first of the four resource ids */
    u8 unkC[0xC];
    HandshakeChild *kids[4]; /* 0x18 */
    u8 started;         /* 0x28: children started */
    u8 acked;           /* 0x29: acknowledgements counted */
} HandshakeData;

typedef struct HandshakeTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[4];
    s8 timer;           /* 0x09 */
    u8 unkA[0x56];
    HandshakeData data; /* 0x60 */
} HandshakeTask;

typedef struct CodeEntryTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 timer;          /* 0x0C */
    u8 unkE[4];
    s16 cursor;         /* 0x12 */
    s16 digits[4];      /* 0x14 */
    u8 unk1C[0x44];
    s32 flag;           /* 0x60: the player flag cleared when it ends */
    s32 solved;         /* 0x64: the event flag set when the code is right */
    s32 unk68;
    s32 camera;         /* 0x6C: the camera it starts */
    s32 text;           /* 0x70: the message in use, then 0 or 1 */
    u8 unk74[0x100 - 0x74];
    u8 player;          /* 0x100 */
} CodeEntryTask;

/* The item whose text is shown. */
typedef struct ItemTextTarget {
    u8 unk0[0x3C];
    u8 unk3C;           /* 0x3C */
} ItemTextTarget;

typedef struct ItemTextData {
    s32 itemId;         /* 0x00 */
    ItemTextTarget *target; /* 0x04 */
} ItemTextData;

typedef struct ItemTextTask {
    u8 unk0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[0x5B];
    ItemTextData data;  /* 0x60 */
} ItemTextTask;

extern s16 D_00472F90[0x80][0x18];
extern u32 D_0048AD90[];        /* the event flags, a bit each */
extern DrawObjFull D_00476DD0[];
extern u8 D_0048C019[];
extern u32 D_0048AC14[];        /* flags 0x20 and up of D_0048AC10 */
extern u8 D_003AEF55[];
extern CodeLine *D_0070E2A4[];
extern u8 D_0023A820;
extern u8 D_0023A821;
extern u8 D_006D5CC0[][4];
extern u8 D_0030659C[];
extern u8 D_0048C01D[];
extern u16 D_0048BE02[];
extern u8 D_00709CB0[];
extern ChildModes D_0023A81C;     /* 0, 1, 1, 0 */

void edit_four_digit_task_values_and_cursor_from_input_candidate(void *task, s32 limit, s32 value, s32 messageIndex);
s32 resolve_resource_byte_id_table32(u8 id);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
void animate_x_rotation_child_and_clear_two_parent_signal_halfwords_candidate(void);
void animate_x_rotation_child_with_terminal_ack_flag_candidate(void);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void animate_z_translation_child_through_three_parent_acknowledgements_candidate(void);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *task, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 message, u16 color);
void display_indexed_task_message_without_extra_parameter_candidate(s32 index, s32 a);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(void *lines, s32 a, s32 b, s32 x, s32 y);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *task, s8 yes, s8 no);
s32 compare_four_task_digit_bytes_against_code(void *task, u8 *code);
void clear_current_notification_and_refresh_camera_view_dispatch_candidate(void);
s32 request_mode0_spk_text_with_explicit_lifetime_priority_one(u16 id, s32 frames);
void close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(void *task);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
extern int sprintf(char *, const char *, ...);
s32 set_callback_cancel_phase(u8 *j, u8 v, s32 mode);
void display_two_cached_confirmation_strings(u16 color);
char *func_006AB9D0(s32 id);
char *get_interaction_prompt_string(s32 id);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(s32 text, s32 life, s32 prio);
extern u8 D_006D7E00[];
void *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void func_00623A10(void);
void *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void rewrite_code_line(CodeEntryTask *task);
void clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate(void);

/* Where character o stands, and which way it faces, for pose id: from 0x10 on a fixed pose
   (find_fixed_interaction_pose), below that func_005510C0's. Returns 0 when there is none. */
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, DrawObjFull *o, f32 *pos, s32 *angle) {
    if (id >= 0x10) {
        return find_fixed_interaction_pose(id - 0x10, o, pos, angle);
    }
    return func_005510C0(id, o, pos, angle);
}

/* Starts character o on door or pose id, the way mode says: 1 and 5 walk through the door (func_00550220), 2 is
   func_005508A0 and 4 func_00550CF0; 0 and 3 do nothing. */
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *o) {
    switch (mode) {
    case 0:
    case 3:
        break;
    case 1:
    case 5:
        func_00550220(mode, id, o);
        break;
    case 2:
        func_005508A0(id, o);
        break;
    case 4:
        func_00550CF0(id, o);
        break;
    }
}

/* Where v is in the 16 bytes that the room script's pointer at 0x8000 gives; 0xFF when it is not there. */
u8 find_first_byte_id(u8 v) {
    u32 i;
    u8 *list = FIELD(D_00306590.script, u8 *, 0x8000);

    for (i = 0; i < 16; i++) {
        if (v == list[i]) {
            return i;
        }
    }
    return 0xFF;
}

/* Character o fires item (a weapon in hand): a shot from its muzzle matrix m and pos (or the item thing's own for
   weapons with flag 0x1000000 or 0x10400), with the weapon's sound. Only our own player's. */
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item) {
    s8 w = func_00584800(item);
    Shot *s;
    ItemObjRef *h;
    u32 f;

    if (o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    if (item == 0) {
        return;
    }
    h = &D_003967EC[item];
    if (h->obj == NULL) {
        return;
    }
    if ((s = func_00551E30(1)) == NULL) {
        return;
    }
    s->active = 1;
    s->type = 9;
    s->item = item;
    s->kind = 0;
    s->unk30 = 0xFF;
    s->update = Shot_Update;
    s->draw = func_00341EB0;
    s->owner = o;
    s->unk31 = 0x40 - D_0023BDA4;
    s->life = 1;
    s->unkC4 = 0;
    s->unkC0 = 0;
    s->unkC8 = 0;
    o->unkF4[0x115 - 0xF4] &= ~1;
    if (*ItemSlot_GetInfo(item) & 0x1000000) {
        s->kind = 9;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)(h->obj + 0x200);
        s->mtx = *(Mat44 *)(h->obj + 0x1C0);
        *(Rot4 *)s->rot = *(Rot4 *)&o->unk90;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
        return;
    }
    f = *(u32 *)(D_006E5940 + w * 0x44);   /* 0x10: three frames, 0x10400: from the item, 0x100000: kind 0xF */
    if (f & 0x10400) {
        s->kind = 2;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)(h->obj + 0x200);
        s->mtx = *(Mat44 *)(h->obj + 0x1C0);
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
        return;
    }
    if (f & 0x10) {
        s->kind = 1;
        s->life = 3;
    }
    *(Vec3 *)s->pos = *(Vec3 *)pos;
    s->mtx = *m;
    if (f & 0x100000) {
        s->kind = 0xF;
        s->weapon = w;
        s->life = -1;
    }
    attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
}

/* A shot's frame: it ends when its life runs out, else it flies by its kind. File 2 drops kind 10 and adds 21, 22
   and 101-104 (its own functions). */
#ifdef VERSION_F2
void func_00552600(Shot *s);

void func_00552730(Shot *s);

void func_00553460(Shot *s);

void func_00553F40(Shot *s);

void func_00553FE0(Shot *s);

void func_005540D0(Shot *s);

void func_005541A0(Shot *s);

void func_00554250(Shot *s);

void func_005542A0(Shot *s);

void Shot_Update(Shot *s) {
    if (--s->life == 0) {
        clear_pose_work_active_and_render_flags_then_return_pool_record(s);
        return;
    }
    switch (s->kind) {
    case 0:
        func_00552600(s);
        break;
    case 1:
        replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(s);
        break;
    case 2:
        func_00552730(s);
        break;
    case 3:
        func_00552600(s);
        break;
    case 4:
        func_00552600(s);
        break;
    case 5:
        func_00552600(s);
        break;
    case 6:
        advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(s);
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        func_00553460(s);
        break;
    case 11:
        tick_rising_pose_work(s);
        break;
    case 12:
        launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(s);
        break;
    case 13:
        tick_falling_pose_work(s);
        break;
    case 14:
        func_00553300(s);
        break;
    case 15:
        advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release(s);
        break;
    case 16:
        tick_upward_falling_pose_work(s);
        break;
    case 17:
        func_005534E0(s);
        break;
    case 18:
        launch_owner_state_dependent_pose_work_then_release_below_floor(s);
        break;
    case 19:
        func_00553990(s);
        break;
    case 20:
        spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(s);
        break;
    case 21:
        func_00553F40(s);
        break;
    case 22:
        func_00553FE0(s);
        break;
    case 100:
        break;
    case 101:
        func_005540D0(s);
        break;
    case 102:
        func_005541A0(s);
        break;
    case 103:
        func_00554250(s);
        break;
    case 104:
        func_005542A0(s);
        break;
    }
}
#else
void Shot_Update(Shot *s) {
    if (--s->life == 0) {
        clear_pose_work_active_and_render_flags_then_return_pool_record(s);

        return;
    }

    switch (s->kind) {
    case 0:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 1:
        replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(s);

        break;

    case 2:
        follow_linked_resource_pose_until_contact_loss_or_owner_stop_flag(s);

        break;

    case 3:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 4:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 5:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 6:
        advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(s);

        break;

    case 7:
        break;

    case 8:
        break;

    case 9:
        func_005539F0(s);

        break;

    case 10:
        func_00553E80(s);

        break;

    case 11:
        tick_rising_pose_work(s);

        break;

    case 12:
        launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(s);

        break;

    case 13:
        tick_falling_pose_work(s);

        break;

    case 14:
        func_00553300(s);

        break;

    case 15:
        advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release(s);

        break;

    case 16:
        tick_upward_falling_pose_work(s);

        break;

    case 17:
        func_005534E0(s);

        break;

    case 18:
        launch_owner_state_dependent_pose_work_then_release_below_floor(s);

        break;

    case 19:
        func_00553990(s);

        break;

    case 20:
        spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(s);

        break;

    case 100:
        create_secondary_follow_work_then_walk_pose_on_floor_with_fixed_offset(s);

        break;
    }
}
#endif

/* Task that follows a halfword of the room table D_00472F90 with one child that shakes a room model: the child
   starts from the model's matrix again when the value drops to 0 or changes, and now and then (1 in 128) while it
   holds. It sets an event flag 0x22 frames after the value is gone. */
void update_pose_watch_task(WatchTask *task) {
    Room *room = &D_00470090;
    WatchData *d = &task->data;
    WatchChild *child;
    s32 value;

    switch (task->step) {
    case 0:
        task->step++;
        d->unk28 = 0;
        d->unk29 = 0;
        d->last = D_00472F90[d->row][d->col];
        task->unk6 = 0x22;
        if ((child = create_callback_task(task, animate_x_rotation_child_with_terminal_ack_flag_candidate)) != NULL) {
            child->slot = resolve_resource_byte_id_table32(d->childId);
            child->unk4 = 2;
            d->child = child;
        } else {
            Job_Clear(task);
        }
        break;
    case 1:
        value = D_00472F90[d->row][d->col];
        child = d->child;
        if (value <= 0) {
            task->step++;
            child->unkC = 0;
            child->unkE = 0;
            child->pose = room->partMtx[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 1;
            child->unk8 = 1;
            child->unkB = 1;
            request_bank2_sound_remapped(NULL, 0x16 + (random_number(1) & 1));
        } else if (d->last != value) {
            child->unkC = 0;
            child->unkE = 0;
            child->pose = room->partMtx[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 0;
            child->unkB = 1;
            request_bank2_sound_remapped(NULL, 0x16 + (random_number(1) & 1));
        } else if (child->unkB == 0 && child->unk4 == 3) {
            if ((s16)(random_number(1) % 0x80) == 1) {
                child->unkC = 0;
                child->unkE = 0;
                child->pose = room->partMtx[child->slot];
                bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
                child->unk4 = 2;
                *(u8 *)&child->unkC = 1;
                request_bank2_sound_remapped(NULL, 0x7E + (random_number(1) & 1));
            } else {
                child->unk4 = 3;
            }
        }
        d->last = D_00472F90[d->row][d->col];
        break;
    case 2:
        task->unk6--;
        if (task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}

/* Task that follows a halfword of the room table D_00472F90, which event flag 0xC or 0xD clears: it starts a child
   that turns a room model, tells it each time the value changes (with a sound), and sets an event flag once the
   value is gone and the child has finished. */
void update_halfword_watch_task(WatchTask *task) {
    WatchData *d = &task->data;
    WatchChild *child;
    u32 flags;
    s32 value;

    switch (task->step) {
    case 0:
        task->step++;
        d->unk28 = 0;
        d->unk29 = 0;
        d->last = D_00472F90[d->row][d->col];
        if ((child = create_callback_task(
                 task, animate_x_rotation_child_and_clear_two_parent_signal_halfwords_candidate)) != NULL) {
            child->slot = resolve_resource_byte_id_table32(d->childId);
            child->unk4 = 0;
            d->child = child;
            d->unk28++;
        }
        break;
    case 1:
        flags = D_0048AD90[0];
        if (flags & 0x1000) {
            D_00472F90[d->row][d->col] = 0;
        }
        if (flags & 0x2000) {
            D_00472F90[d->row][d->col] = 0;
        }
        value = D_00472F90[d->row][d->col];
        if (value <= 0) {
            task->step++;
        } else {
            if (d->last != value) {
                child = d->child;
                child->unk10 = 1;
                child->unk12 = 1;
                request_bank2_sound_remapped(NULL, 0x13);
            }
            d->last = D_00472F90[d->row][d->col];
        }
        break;
    case 2:
        if (d->child->unk12 == 0 && task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}

/* Starts four z-translation children and steps through their three acknowledgements, with a sound after the first
   two, then waits and sets its event flag. */
void update_four_child_handshake_task(HandshakeTask *task) {
    ChildModes modes = D_0023A81C;
    s16 i;
    s16 delay;
    HandshakeChild *child;
    HandshakeData *d = &task->data;

    switch (task->step) {
    case 0:
        task->step++;
        d->started = 0;
        d->acked = 0;
        delay = D_0030659C[0] ? 0x78 : 0xF0;
        for (i = 0; i < 4; i++) {
            if ((child = create_callback_task(
                     task, animate_z_translation_child_through_three_parent_acknowledgements_candidate)) != NULL) {
                child->unk6 = resolve_resource_byte_id_table32((u8)(d->base + i));
                child->unk4 = modes.mode[i];
                child->unk12 = delay;
                d->kids[i] = child;
                d->started++;
            }
        }
        request_bank2_sound_remapped(NULL, 0x19);
        break;
    case 1:
        if (d->acked == d->started) {
            task->step++;
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 2:
        if (d->acked == d->started * 2) {
            task->step++;
            request_bank2_sound_remapped(NULL, 0x1A);
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 3:
        if (d->acked >= d->started * 3) {
            task->step++;
            task->timer = D_0030659C[0] ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if (task->timer == 0) {
            task->step++;
            d->flag = 0x78;
            EvFlag_PutAsOurs(d->flag, 1);
        }
        task->timer--;
        break;
    case 5:
        Job_Clear(task);
        break;
    }
}

/* Four-digit code entry task: asks first, lets the player type the digits, then compares them with one of four codes
   picked by flags 0x21 to 0x23 of D_0048AC10. The right code sets an event flag, a wrong one or our player being
   busy ends the task. */
void update_code_entry_task(CodeEntryTask *task) {
    s32 sel;
    s16 n;

    if ((D_00476DD0[D_0048BF7D[0]].unkBA0 & 0x20000) ||
        test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        task->step = 6;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->camera = 0x17;
        publish_selected_notification_ID_duration_and_active_record_candidate(task->camera, 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        task->cursor = task->digits[0] = task->digits[1] = task->digits[2] = task->digits[3] = 0;
        rewrite_code_line(task);
        display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        break;
    case 1:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 6) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(task->text + 1, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        }
        break;
    case 2:
        edit_four_digit_task_values_and_cursor_from_input_candidate(task, 9, 6, task->text + 1);
        break;
    case 3:
        D_0048C019[0] = 3;
        sel = 0;
        if (D_0048AC14[0] & 2) {
            sel = 1;
        }
        if (D_0048AC14[0] & 4) {
            sel = 2;
        }
        if (D_0048AC14[0] & 8) {
            sel = 3;
        }
        if (compare_four_task_digit_bytes_against_code(task, D_006D5CC0[sel]) == 1) {
            EvFlag_PutAsOurs(task->solved, 1);
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
            task->step = 4;
            task->timer = 0x78;
            request_bank2_sound_remapped(NULL, 0x4F);
            task->text = 1;
            request_bank2_sound_remapped(NULL, 0xB9);
            request_mode0_spk_text_with_explicit_lifetime_priority_one(task->text, 0x3C);
        } else {
            task->step = 5;
            task->text = 0;
            request_mode0_spk_text_with_explicit_lifetime_priority_one(task->text, 0x3C);
        }
        break;
    case 4:
        D_0048C019[0] = 3;
        n = task->timer - 1;
        task->timer = n;
        if (n < 0) {
            close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(task);
        }
        break;
    case 5:
    case 6:
        if (D_003AEF55[0] == 0x17) {
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
        }
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
        PlayerFlag_Put(task->flag, 0, task->player);
        Job_Clear(task);
        break;
    }
}

/* Redraws the four-digit code line: the cell under the cursor gets the selected style and every cell the character
   code of its digit. */
void rewrite_code_line(CodeEntryTask *task) {
    u16 code;
    u16 base;
    s32 i;
    CodeLine *line = D_0070E2A4[0];

    for (i = 0; i < 4; i++) {
        line->cell[i].style = i == task->cursor ? 0x31 : 0x37;
        base = (u16)(D_0023A820 << 8) | D_0023A821;
        code = base + (u8)task->digits[i];

        line->cell[i].hi = code >> 8;
        line->cell[i].lo = code;
    }
}

/* Task of a special item's text: asks for confirmation with the item's name and prompts shown; on yes it notes the
   item among the facts collected and deactivates it. */
void update_item_text_task(ItemTextTask *task) {
    ItemTextData *d = &task->data;
    char text[0x100];
    DrawObjFull *player;
    char *name;

    set_callback_cancel_phase((u8 *)task, 3, 1);
    if (D_0048C01D[0] != 0) {
        task->step = 3;
    }
    task->unk3 = 3;
    player = &D_00476DD0[D_0048BF7D[0]];
    switch (task->step) {
    case 0:
        task->step = 1;
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 3);
        display_two_cached_confirmation_strings(1);
        name = func_006AB9D0(d->itemId);
        if (name != NULL) {
            sprintf(text, (char *)D_00709CB0, name, get_interaction_prompt_string(0x1D));
        }
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, text);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1E));
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_00476DD0[D_0048BF7D[0]].unkAD4 = 2;
        break;
    case 2:
        D_0048BE02[D_0048AEA9[0]] = d->itemId;
        D_0048AEA9[0]++;
        d->target->unk3C = 0;
        task->step = 3;
        request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x1F, 0x3C, 2);
        break;
    case 3:
        publish_actor_pending_interaction_code_candidate(player, 0);
        Job_Clear(task);
        break;
    }
}

#pragma push

#pragma optimization_level 4

/* Copies the local matrices and scales of o's bones that motion layer layer moves into the
   second skeleton (model unk4). */

/* likely: Char_CopyLayerBones (high; copies the bones a motion layer moves to the second skeleton; not applied: a netwk comment names it, and the rename tool would add the symbol to netwk) */
void copy_track_specific_model_node_transforms_to_secondary_bank_candidate(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->unk0;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}

#pragma pop

/* Notes (0xCE0, 0xCE1) which motion set a motion comes from: the shared or own (by unkB99),
   the character's (players: +2; NPCs: 10), or another character's (0xFF and its kind). */
void Char_NoteMotionSource(DrawObjFull *o, u8 set) {
    u8 a = 0;
    u8 b = 0;
    DrawObjFull *p;

    switch (set) {
    case 0:
    case 1:
        b = (u8)o->unkB99 != 0;
        break;
    case 2:
        switch (o->type) {
        case 0:
            b = o->unkB98 + 2;
            break;
        case 1:
            b = 10;
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, VER(0xB24, 0xB3C));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 12:
    case 13:
    case 14:
        p = Char_Get(FIELD(o, u8, 0x14A), FIELD(o, u8, 0x14B));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    }
    o->unkCE0 = a;
    o->unkCE1 = b;
}

/* Unpacks motion reference m (set 0xF: the character's own entry, m's last number on). */
void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m) {
    info->set = (((u8 *)m)[0] & 0xF0) >> 4;
    if (info->set == 0xF) {
        switch (o->type) {
        case 0:
            m = &D_006F2780[(u16)m->v[3] + o->unkB98];
            info->set = (((u8 *)m)[0] & 0xF0) >> 4;
            break;
        case 1:
            m = &D_006F2780[(u16)m->v[3] + o->unk4[0]];
            break;
        }
    }
    if (o->type == 1) {
        switch (info->set) {
        case 2:
        case 0xF:
            info->set = 1;
            break;
        }
    }
    info->unk3 = (((u8 *)m)[2] & 0xF0) >> 4;
    info->unk4 = ((u8 *)m)[2] & 0xF;
    info->unk2 = ((u8 *)m)[0] & 0xF;
    info->unk5 = (((u16)m->v[2] & 0xF000) >> 8) | (((u16)m->v[3] & 0xF000) >> 12);
    info->frame1 = (u16)m->v[2] & 0xFFF;
    info->frame0 = (u16)m->v[3] & 0xFFF;
    info->unk6 = ((u8 *)m)[3];
    info->unk2 = ((info->unk2 & 0xC) << 3) | ((info->unk2 & 3) << 1);
}

/* The motion for id (0x1000s: plain, 0x2000s: by weapon and condition, 0x3000s: by
   condition; the condition is 3 when poisoned or bleeding, 0 with status 0x20). */
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id) {
    u16 n;
    u8 cond = o->unkB9B;
    u16 *tbl;
    u16 x;

    if (o->unkBA0 & VER(0x18, 0x8)) {
        cond = 3;
    }
    if (o->unkBA0 & VER(0x20, 0x40)) {
        cond = 0;
    }
    x = id;
    n = x & 0xFFF;
    switch ((u16)((x & 0xF000) >> 12)) {
    default:
        return D_006F2780;
    case 1:
        return &D_006F2780[D_006F26D0[n]];
    case 2:
        if ((u16)o->unkCA8 != 0) {
            tbl = D_006F1980[D_006E5944[(u16)o->unkCA8].heavy];
        } else {
            tbl = D_006F1980[0];
        }
        return &D_006F2780[tbl[n * 4 + cond]];
    case 3:
        return &D_006F2780[D_006F2250[n][cond]];
    }
}

/* The motion set number set means for o: its own three, or those of another character. */
void *Char_GetMotionSet(DrawObjFull *o, s8 set) {
    void *r;
    DrawObjFull *p;

    Char_NoteMotionSource(o, set);
    switch (set) {
    case 0:
    case 1:
    case 2:
        r = o->motions[set];
        if (o->type == 1) {
            r = o->motions[1];
        }
        break;
    case 3:
    case 4:
    case 5:
        r = o->motions[(u32)(set - 3)];
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, VER(0xB24, 0xB3C));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 6)];
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 9)];
        break;
    case 12:
    case 13:
    case 14:
        p = Char_Get(FIELD(o, u8, 0x14A), FIELD(o, u8, 0x14B));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 12)];
        break;
    }
    return r;
}

/* The length of motion id's layer-0 (which 0) or layer-1 (1) motion, in frames. */
f32 Char_GetMotionEndFrame(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    u16 f;
    MotionSet *set;

    m = *Char_GetMotionRef(o, id);
    Char_UnpackMotionRef(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    return flGetMotionSetTime(set->anims[MOT_SLOT(set, f) + which]);
}

/* The frame motion id's layer-0 (which 0) or layer-1 (1) motion loops back to (0 when it doesn't). */
f32 Char_GetMotionLoopFrame(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    f32 len = 0.0f;
    u16 f;
    MotionSet *set;

    m = *Char_GetMotionRef(o, id);
    Char_UnpackMotionRef(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    flGetMotionSetLoopInfo(set->anims[MOT_SLOT(set, f) + which], &len);
    if (len < 0.0f) {
        len = 0.0f;
    }
    return len;
}

/* Where layer `which` is in motion id, mapped from its own frames (begin..end) onto id's
   (Char_GetMotionLoopFrame..Char_GetMotionEndFrame). */
f32 Char_MapFrameToMotion(DrawObjFull *o, s32 id, u16 which) {
    s32 off;
    f32 end;
    f32 a;
    f32 t;
    f32 begin = ((MotLayer *)((u8 *)o + 0x1E4))[which].begin;
    f32 b;

    off = which << 5;
    if ((*(MotLayer *)(off + (s32)o + 0x1E4)).frame < begin) {
        t = 0.0f;
    } else {
        t = (*(MotLayer *)(off + (s32)o + 0x1E4)).frame - begin;
    }
    end = (*(MotLayer *)((which << 5) + (s32)o + 0x1E4)).end;
    a = Char_GetMotionLoopFrame(o, id, which);
    b = Char_GetMotionEndFrame(o, id, which);
    if (end - begin <= 0.0f) {
        return 0.0f;
    }
    return a + t * (b - a) / (end - begin);
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Starts motion id on o (a and b: the blend and the start frame, it seems). */
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b) {
    MotState save;
    MotRef m;
    s16 alt;
    s32 flags = o->unkBA4;

#ifdef VERSION_F2
    if ((o->unkBA0 & 0x20) && func_005A4AB0(o) != 0) {
#else
    if ((o->unkBA0 & 0x80) && override_actor_motion_for_flag80_candidate(o) != 0) {
#endif
        return;
    }
    o->unkB9C = o->unkB9B;
    if (o->unkBA0 & 8) {
        o->unkB9C = 3;
    }
    o->unk520 = id;
    switch (id) {
    case 0x2050:
    case 0x2051:
        if (D_006E5944[(u16)o->unkCA8].heavy == 1 && o->unkB9B < 2) {
            m = *Char_GetMotionRef(o, (u16)id);
            APPLY_MOTION(o, &m, a, b);
            if (flags & 2) {
                o->unkBA4 |= 2;
            }
            Char_StartMotion(o, 0x2002, 0.0f, 10.0f);
            o->unk204[0xC] = 1;
            o->unk520 = id;
            return;
        }
        if (o->unkB9B == 1) {
            save = *(MotState *)o->unk204;
            o->unkB9B = 0;
            alt = id == 0x2050 ? 0x200C : 0x200D;
            m = *Char_GetMotionRef(o, (u16)alt);
            APPLY_MOTION(o, &m, a, b);
            o->unkB9B = 1;
            if (((u16 *)&save)[7] == 0x82) {
                *(MotState *)o->unk204 = save;
                return;
            }
            m = *Char_GetMotionRef(o, (u16)id);
            if (flags & 2) {
                o->unkBA4 |= 2;
            }
            APPLY_MOTION(o, &m, a, b);
            return;
        }
        m = *Char_GetMotionRef(o, (u16)id);
        APPLY_MOTION(o, &m, a, b);
        return;
    case 0x2003:
        if (o->unkB98 == 5 && a < 1.0f && D_006E5944[(u16)o->unkCA8].heavy == 1 && o->unkB9B < 2) {
            m = *Char_GetMotionRef(o, (u16)id);
            APPLY_MOTION(o, &m, 62.0f, b);
            return;
        }
        break;
    }
    m = *Char_GetMotionRef(o, (u16)id);
    APPLY_MOTION(o, &m, a, b);
}

/* Starts motion m on o and records its id (m's last number) in unk520. */
void Char_StartMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b) {
    o->unk520 = ((u16 *)m->v)[3];
    APPLY_MOTION(o, m, a, b);
}

/* Starts motion m on o: its move per frame, its layers' motions. */
#ifdef NON_MATCHING /* first draft; 180 instructions differ (original: 289) */
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b) {
    MotInfo info;
    s32 *t30;
    MotMove **t50;
    MotMove *mv;
    void *set;
    u32 i;
    s8 *p;

    Char_UnpackMotionRef(o, &info, m);
    switch (o->type) {
    case 0:
        t50 = D_006E7C50[o->unkB98];
        t30 = D_006E7C30[o->unkB98];
        break;
    case 1:
        t30 = D_006E7C30[o->unk4[0]];
        t50 = D_006E7C50[o->unk4[0]];
        break;
    }
    o->unk1A8 = (s32)&t30[info.unk3];
    FIELD(o, MotMove *, 0xCB8) = t50[info.unk4];
    mv = FIELD(o, MotMove *, 0xCB8);
    FIELD(o, f32, 0xCC8) = mv->v[0] - o->unk1AC[0];
    FIELD(o, f32, 0xCCC) = FIELD(o, MotMove *, 0xCB8)->v[1] - o->unk1AC[1];
    FIELD(o, f32, 0xCD0) = FIELD(o, MotMove *, 0xCB8)->v[2] - o->unk1B4[0];
    FIELD(o, u8, 0xCB2) = t50[info.unk4]->frames;
    if (FIELD(o, u8, 0xCB2) != 0) {
        FIELD(o, f32, 0xCC8) /= (u32)FIELD(o, u8, 0xCB2);
        FIELD(o, f32, 0xCCC) /= (u32)FIELD(o, u8, 0xCB2);
        FIELD(o, f32, 0xCD0) /= (u32)FIELD(o, u8, 0xCB2);
    } else {
        *(Vec4 *)o->unk1AC = *(Vec4 *)FIELD(o, MotMove *, 0xCB8)->v;
    }
    for (i = 0; i < 2; i++) {
        p = &FIELD(o, s8, 0x1F1 + i * 0x20);
        if (*p & 0x80) {
            *p &= 0x7F;
        } else {
            switch (i) {
            case 0:
                if (info.frame0 != 0) {
                    *p = 0;
                }
                break;
            case 1:
                if (info.frame1 != 0) {
                    *p = 0;
                }
                break;
            default:
                *p = 0;
                break;
            }
        }
    }
    if (info.unk2 != 0) {
        or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate(o, info.unk2);
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return;
    }
    if (o->type == 0 && (o->unkCE2 & 0x20)) {
        b += D_0023A8E0;
    }
    if (o->unkBA4 & 2) {
        o->unkBA4 &= ~2;
        b = 0.0f;
    }
    configure_actor_animation_track_candidate(o, set, info.frame1, 1, info.frame1 != 0 ? a : FIELD(o, f32, 0x204), b);
    configure_actor_animation_track_candidate(o, set, info.frame0, 0, info.frame0 != 0 ? a : o->unk1E4, b);
    FIELD(o, s16, 0x212) = info.frame1;
    FIELD(o, s16, 0x1F2) = info.frame0;
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 2);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 3);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 4);
    memset(&FIELD(o, u8, 0x224), 0, 0x20);
    memset(&FIELD(o, u8, 0x244), 0, 0x20);
    memset(&FIELD(o, u8, 0x264), 0, 0x20);
    configure_actor_animation_track_candidate(o, set, info.frame1, 2, a, b);
    configure_actor_animation_track_candidate(o, set, info.frame1, 3, a, b);
    configure_actor_animation_track_candidate(o, set, info.frame1, 4, a, b);
    if (o->type == 0) {
        o->unkCE3 = o->unkB99 != 0 ? info.unk6 : info.unk5;
        o->unkCE2 = 0;
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_28_f2.c. */
/* Takes the root's forward move out of the step motions into o's 0x4EC (0-10): motion 0x67
   (as layer 0) while it runs (from where it started, 0xCE4); 10 for other characters. */
void Char_TakeStepMove(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    if (o->unkB98 != 0) {
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        return;
    }
    switch (v->motion) {
    case 0x65:
        break;
    case 0x67:
        if (v->flags & 0x20) {
            break;
        }
        if (!(v->pos <= v->end)) {
            break;
        }
        if (v->pos < 3.0f - (D_00306590.unkC != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
        z -= v->start;
        v->start = t[2];
        t[2] = 0.0f;
        v->move += z;
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        if (v->move < 0.0f) {
            v->move = 0.0f;
        }
        break;
    }
}

/* Clears the actor contact registry and the auxiliary collision boundary. */
void clear_contact_registry_and_auxiliary_collision_boundary_candidate(void) {
    clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate();
#ifdef VERSION_F2
    clear_auxiliary_collision_boundary_work();
#else
    clear_auxiliary_collision_boundary_bytes();
#endif
}

/* Clears the actor contact count and its 64 slots. */
void clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate(void) {
    D_0023BD94 = 0;
    memset(D_00386650, 0, sizeof(D_00386650));
}

/* Creates the effect 0x54 render work at the offset ofs (the origin when it is NULL). */
void spawn_effect54_with_local_vector(void *m, f32 *ofs) {
    f32 v[3] = {0.0f, 0.0f, 0.0f};

    if (ofs != NULL) {
        *(Vec3 *)v = *(Vec3 *)ofs;
    }
    create_child_render_work_and_optional_parent_matrix_candidate(m, v, 0, 0x54, 0, 0x1A193, func_00623A10);
}

/* Every 5 or 6 calls, creates effect 0x80 within 25 units of one of ten of the actor's model parts, picked at
   random. */
void periodically_spawn_effect80_near_random_actor_node_candidate(Thing *t) {
    f32 v[3];
    u8 **node;

    s32 n = (u8)(t->unkC39 + 1);

    t->unkC39 = n;
    if (((u16)random_number(1) & 1) + 4 < n) {
        t->unkC39 = 0;
        node = (u8 **)((u8 *)t->model + 0x820);
        node += D_006D7E00[random_number(1) % 10];
        v[0] = *(f32 *)(*node + 0x30) + ((s32)(random_number(1) % 50) - 25.0f);
        v[1] = *(f32 *)(*node + 0x34) + ((s32)(random_number(1) % 50) - 25.0f);
        v[2] = *(f32 *)(*node + 0x38) + ((s32)(random_number(1) % 50) - 25.0f);
        create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, v, 0, 0x80, 0, 0x1A193);
    }
}

/* Tells whether the floor found from 200 units above the actor is of kind 0x81 and the actor is at or below its
   height. */
s32 test_actor_below_surface_type81_query(DrawObjFull *o) {
    f32 p[3];
    u8 kind;

    p[0] = o->unk38[0];
    p[1] = 200.0f + o->unk38[1];
    p[2] = o->unk38[2];
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        if (o->unk38[1] <= p[1]) {
            return 1;
        }
    }
    return 0;
}
