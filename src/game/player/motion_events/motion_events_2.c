/* BOTH GAMES | game > player > motion events > motion_events_2.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"
#include "shot.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "vu0.h"

/* (0x44 bytes each, by DrawObjFull.unkCA8) */
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

/* Effect events: 0 a muzzle (D_006D5C40[c]'s offset from bone b), 1 ..., 2 at its feet,
   3/6 by b, 4/5 the weapon in hand's. */
typedef struct {
    f32 ry;
    f32 rx;
    f32 dy;
    f32 ofs[3];
} MuzzleDef;            /* 0x18 */

typedef struct {
    u8 unk0[0x1C];
    u8 *obj;            /* 0x1C */
    u8 unk20[0x3C - 0x20];
} HeldItem;

extern WeaponMot D_006E5944[];
extern MuzzleDef D_006D5C40[];
extern HeldItem D_003967D0[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void request_actor_surface_sound(DrawObjFull *o, s8 se);
void request_class0_actor_sound(DrawObjFull *o, s32 se);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se);
void request_actor_sound_or_class1_remap(DrawObjFull *o, u16 se);
void expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate(void);
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, u8 a, s32 b);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(DrawObjFull *o, s32 a);
void dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(s32 a, Mat44 *m, f32 *pos, s32 b);
void create_random_surface_mark(DrawObjFull *o);
void Player_PutAwayHandItem(DrawObjFull *o);
void allocate_room_gated_owner_effect_type10_variant_candidate(DrawObjFull *o, s32 b);
void spawn_actor_surface_height_effects_by_mode_candidate(DrawObjFull *o, s32 b);
void create_room24_effect22(f32 *pos);
void construct_type7_local_flight_effect_from_mapped_style_and_matrix_y_axis_bearing(DrawObjFull *o, void *mtx, s32 n);
void *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void follow_parent_anchor(void *e);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

/* Motion events: each fires when layer 1's (0's for MotEvent_Footstep0) motion passes frame. */

/* A footstep: sound se, then one of 12/13. */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_actor_surface_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Footstep on layer 0. */
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 0, frame, speed)) {
        request_actor_surface_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* Sound base (or one of the n from it). */
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            request_class0_actor_sound(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class0_actor_sound(o, (u16)base);
        }
    }
}

/* MotEvent_Sound through request_class1_actor_sound_bank13. */
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            request_class1_actor_sound_bank13(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class1_actor_sound_bank13(o, (u16)base);
        }
    }
}

/* Motion event: request_actor_sound_or_class1_remap's sound se. */
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_actor_sound_or_class1_remap(o, se);
    }
}

/* The weapon in hand's effect (expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate's) gets its timer set. */
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, DrawObjFull *o, f32 speed) {
    s16 *p;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed) && o->unkC7C != 0 && (p = create_callback_task(o, expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate)) != NULL) {
        p[6] = D_00306590.unkC ? 0x20 : 0x40;
    }
}

/* Motion event: emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, a). */
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, a);
    }
}

/* Motion event: request_bank2_sound_remapped's sound a at o. */
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_bank2_sound_remapped(o->unk38, a);
    }
}

/* The hit of an attack (what: 0 by b, 1 the weapon's, 2 a thrust, 3 flag only). */
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed) {
    u8 k;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 1:
            k = D_006E5944[(u16)o->unkCA8].unk1[1];
            o->unkF4[0x115 - 0xF4] &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, k, 0);
            break;
        case 2:
            o->unkF4[0x115 - 0xF4] &= ~1;
            Shot_Fire(o, (Mat44 *)((u8 *)o + 0x50), o->unk38, o->unkC7C);
            break;
        case 3:
            o->unkF4[0x115 - 0xF4] |= 1;
            break;
        case 0:
            o->unkF4[0x115 - 0xF4] &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, b, 0);
            break;
        }
    }
}

/* A hit or effect at a frame of the players' motion events. */
#ifdef NON_MATCHING   /* the original keeps the unused offset vector's stores; registers */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed) {
    Mat44 **bones = (Mat44 **)((u8 *)o->model + 0x820);
    u8 *obj;
    u32 *e;
    Mat44 m;
    f32 v[4];
    f32 pos[4];

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)a) {
        case 0:
            if ((u8)D_0048BF60.unk60 != 0 && o->type == 2 && o->kind == 1) {
                b = 0x12;
            }
            flmatInit(&m);
            c = (u16)c;
            flmatSetXYZ33(&m, D_006D5C40[c].rx, D_006D5C40[c].ry, 0.0f);
            v[0] = D_006D5C40[c].ofs[0];
            v[1] = D_006D5C40[c].ofs[1];
            v[2] = D_006D5C40[c].ofs[2] + D_006D5C40[c].dy;
            flmatMul2(&m, bones[(u16)b]);
            flmatGetTrans(pos, &m);
            flmatMakeScale(&m, 1.0f, 1.0f, 1.0f);
            dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(0, &m, pos, 1);
            create_random_surface_mark(o);
            return;
        case 1:
            o->unkBA0 |= 0x80000000;
            Player_PutAwayHandItem(o);
            break;
        case 6:
            if (D_00306590.scenario == 0x23) {
                allocate_room_gated_owner_effect_type10_variant_candidate(o, (u16)b);
            }
            break;
        case 3:
            spawn_actor_surface_height_effects_by_mode_candidate(o, (u16)b);
            break;
        case 2:
            create_room24_effect22(o->unk38);
            break;
        case 4:
            if (D_003967D0[o->unkC7C].obj != NULL) {
                construct_type7_local_flight_effect_from_mapped_style_and_matrix_y_axis_bearing(o, D_003967D0[o->unkC7C].obj + 0x1C0, o->unkCA8 - 1);
            }
            break;
        case 5:
            obj = D_003967D0[o->unkC7C].obj;
            if (obj != NULL) {
                flmatInit(&m);
                flmatCopy33(&m, (u8 *)o + 0x50);
                e = create_child_render_work_and_optional_parent_matrix_candidate(&m, pos, 0xFF, (u16)b, 0, 0x1A193, follow_parent_anchor);
                if (e != NULL) {
                    e[9] = (u32)o;
                    e[10] = (u32)obj;
                }
            }
            break;
        }
    }
}
#endif

/* Motion event: select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate with 1-3 for what 2-4; what 5 runs it with 0 once, for flag 0x100000. */
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 what, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 0:
        case 1:
            break;
        case 5:
            if (o->unkBA4 & 0x100000) {
                select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 0);
                o->unkBA4 &= ~0x100000;
            }
            break;
        case 2:
            select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 1);
            break;
        case 3:
            select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 2);
            break;
        case 4:
            select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 3);
            break;
        }
    }
}

/* Makes effect 0x41 at the actor's height when its motion passes a frame. */
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, (f32)frame, speed)) {
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
    }
}

/* At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14. */
void motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}

/* At frame 0x12 of motion 0x12 (and 0x44), an effect on node 0x14. */
void motion12_44_node14_effect_profile1_at_frame12_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x12, o, 0, 0x14, 1, speed);
        break;
    }
}

/* At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14. */
void alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}
