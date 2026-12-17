/* BOTH GAMES | game > player > player_3.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "enemy_splash.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"

extern u8 D_006DC2D8[];
extern u8 D_006DC328[];
extern u8 D_006D57D0[];
extern f32 D_006E78FC[];

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 start, f32 blend);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

/* The four motion layers inside a character. */
typedef struct {
    u8 unk0[0x1E4];
    ObjLayer l[4];
} ObjLayers;

/* A loaded motion set: the motion ids per (motion, layer). */
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} MotionSet;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;

/* The root positions (0x4E4, 0x4F0, 0x4FC, 0x508). */
#define R(o) ((f32 *)(o)->unk4E4)

void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
void flSetMotionEx(void *anim, s32 id, u16 layer);
void sample_whole_node_tree_tail_adapter(void *anim, f32 frame);
void func_00192BD0(void *anim, f32 frame, u16 layer); /* frame before layer: the order the original's call sites evaluate them in */
void copy_track_specific_model_node_transforms_to_secondary_bank_candidate(DrawObjFull *o, u16 layer);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
u8 blend_actor_animation_track(DrawObjFull *o, u16 layer);
void *memset(void *p, s32 c, u32 n);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);
s32 lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(DrawObjFull *o, s32 m, s32 x);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);

/* Advances o's motion layer by speed (twice as fast at 30 fps) and poses the model; layer 0
   also moves the root (0x4E4) by the motion's root travel. Returns advance_animation_track_frame_and_boundary_flags's result. */
/* x itself. Reading a value through it makes MW load that operand first (the original's order). */
static inline f32 Value(f32 x) {
    return x;
}

#ifdef VERSION_F2
s32 func_0055F9D0(DrawObjFull *o, s32 m, s32 x);
#endif

typedef struct CurveRef {
    void *keys;
    s32 count;
} CurveRef;

typedef struct CurveMatrixOwner {
    u8 unk0[0x180];
    f32 matrix[16];     /* 0x180 */
} CurveMatrixOwner;

/* The object whose texture is scrolled: the u and v offsets are at 0x228 and 0x22C. */
typedef struct UvOwner {
    u8 unk0[0x228];
    f32 u;              /* 0x228 */
    f32 v;              /* 0x22C */
} UvOwner;

/* Frame-by-frame sheet of a scrolled texture. */
typedef struct UvGrid {
    s16 col;            /* 0x00 */
    s16 row;            /* 0x02 */
    u8 unk4[6];
    s16 timer;          /* 0x0A: frames to the next cell */
    u8 unkC[4];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12: frames before the first step */
    s16 interval;       /* 0x14: frames per cell */
} UvGrid;

/* The scalars this follow effect animates. */
typedef struct FollowFxScalars {
    u8 unk0[0x214];
    f32 unk214;         /* 0x214 */
    u8 unk218[4];
    f32 unk21C;         /* 0x21C */
    u8 unk220[0x230 - 0x220];
    f32 unk230;         /* 0x230 */
} FollowFxScalars;

/* The two key clocks of the effect (looped). */
typedef struct FollowClocks {
    u8 unk0[6];
    s16 frameA;         /* 0x06 */
    s16 frameB;         /* 0x08 */
} FollowClocks;
extern f32 D_00239D44;
extern u8 D_006D5A20[];
extern u8 D_006D5A30[];

void func_00620530(Obj250L *p);
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(void *keys, s32 frame, s32 count, s32 *end);
f32 Key_Interpolate(void *keys, s32 frame, s32 n);
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(Obj250L *p, void *scratch);

static inline f32 Reciprocal(s32 n) {
    return 1.0f / n;
}
void crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(s32 frame, Thing *t, s32 sound2, s32 sound,
    s32 alt, f32 speed);
s32 crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, Thing *t, s32 sound, s32 vary,
    f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed);

void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, u16 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 a);

extern u8 D_0030659C[];
extern f32 D_006E6C30[];
extern f32 D_006E6C50[];
s32 select_nearby_eligible_related_actor_and_record_request_candidate(DrawObjFull *o);
void start_substate_a1_and_publish_related_actor_request_candidate(DrawObjFull *o, s32 a);

extern u32 D_0023BE14;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull D_00476DD0[];
s16 func_346C50(f32 *from, f32 *to);
s32 admit_related_actor_and_update_shared_distance_bound_candidate(DrawObjFull *o, DrawObjFull *other, f32 *bound,
    s32 mode);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(DrawObjFull *o, s32 kind);
extern u8 D_0048C007[];
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
s32 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *p);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 slot);
void Char_TidyItems(DrawObjFull *o);
void service_scripted_motion_callback_only_for_secondary23(DrawObjFull *o);

extern s32 D_0023BF1C;
extern s32 D_0023BF18;
extern FaceMotionSlot D_0070F7B0[];
extern FaceMotionTarget D_0070F770[];
extern FaceMotionBank D_0070F670[];

int is_session_submode_1_or_2(void);
void mark_player_has_item(u8 a, u8 *b);

typedef struct {
    u8 used;
    u8 kind;
    u8 pad2[2];
    s16 id;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
} RoomEntity;

extern RoomEntity D_0070F9F8[0x40];

extern u8 D_0023BDF8[4];

void *memcpy(void *dst, const void *src, u32 n);

s16 find_resource_id(s32 id);
extern s32 D_0023BE0C;
extern u8 D_00489810[];

void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);

/* A type 7 message: a header, a position and a heading. */
typedef struct {
    u8 type;            /* 0x00 */
    u8 size;            /* 0x01: up to the heading, rounded up to 4 */
    u8 unk2;
    u8 unk3;
    u8 unk4[4];
    f32 pos[3];         /* 0x08 */
    u16 yaw;            /* 0x14 */
    u8 unk16[0x10];
} PosHeadingMessage;
extern void (*D_0023B020[2])(Thing *t);

/* One row of the wait table: how many wait units the pick is worth and its weight in the roll. */
typedef struct {
    s8 mult;
    s8 weight;
} WaitRow;

/* The two timers set when a record is relocated. */
typedef struct {
    u8 pad0[0x14];
    s16 waitTime;    /* 0x14 */
    s16 refreshTime; /* 0x16 */
} TimerView;

extern WaitRow D_0023B0D0[4];
void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(Thing *t, f32 speed);

/* Walks to a spot, plays a motion, turns a quarter turn with the next one and goes on to step 0xCD (steps 0xCE and
   0xCF turn opposite ways). */
void align_actor_to_saved_goal(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0x27;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xCE ? 1 : 2) * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        o->unk92 += (s16)(o->act[1] == 0xCE ? 0x4000 : 0xC000);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D57D0 + (o->act[1] == 0xCE ? 3 : 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2] = 0xFF;
            or_primary_animation_track_flags_82(o);
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Plays two motions one after the other (a pair each for steps 0xD4 and 0xD5), then holds still until told to stand
   up. */
void play_d4_d5_two_stage_motion(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD4 ? 3 : 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD4 ? 7 : 8) * 8);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays one half of a paired motion while the character it is linked to plays the other, then runs the zone's
   action. */
void play_paired_related_actor_motion(DrawObjFull *o) {
    DrawObjFull *r = Char_GetLinked(o);

    o->unk54A |= 0x18;
    o->unk54A |= 0x4000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unkBA0 |= VER(0x80000, 0x8000000);
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x16;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
    case 1:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        Char_StartMotionRef(r, 0.0f, 10.0f, D_006DC328);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(r, 1.0f);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->unkBA0 &= ~VER(0x80000, 0x8000000);
            Char_DoZoneAction(o, 0);
        }
        break;
    }
}

/* Starts motion (in ms) on layer of o from frame start, blending over blend frames. 1 when
   there's no such motion (layer 2's is then cleared).
   match: the layer's address and the index-table read (the 0x7D0 entries behind ids) are written as byte-address sums so the
   operands join in the original's order; the type test is a switch. */
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend) {
    ObjLayer *l = (ObjLayer *)((s32)o + ((u32)layer << 5) + 0x1E4);
    ObjAnim *a = *(ObjAnim **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    if (motion & 0x4000) {
        return 1;
    }
    if (motion >= 2000) {
        return 1;
    }
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
#ifdef VERSION_F2
        id = ms->ids[(*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) & 0x7FFF) + layer];
#else
        id = ms->ids[*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) + layer];
#endif
        if (id == 0 && layer == 2) {
            find_and_clear_animation_track_links(a->anim, layer);
            memset(l, 0, sizeof(ObjLayer));
            return 1;
        }
        break;
    }
    if (id == 0) {
        return 1;
    }
    l->motion = motion;
    l->start = start;
    if (D_00306590.unkC) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        copy_track_specific_model_node_transforms_to_secondary_bank_candidate(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    flSetMotionEx(a->anim, id, layer);
    func_00192BD0(a->anim, start, layer);
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            consume_model_root_translation_delta(o, a);
        } else {
            switch (o->type) {
            case 0:
            case 1:
                scale = o->unkBA8;
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    blend_actor_animation_track(o, layer);
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if ((s32)l->unk4 % 2 != 0) {
        l->unk4 -= 1.0f;
    }
#ifndef VERSION_F2
    if (l->unkC % 2 != 0) {
        l->unkC -= 1.0f;
    }
#endif
    return 0;
}

/* Starts motion on every layer the set has (from start, blending over blend frames) and notes
   it in each layer. */
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, f32 start, f32 blend) {
    u32 i;

    for (i = 0; i < ms->nlayers; i++) {
        configure_actor_animation_track_candidate(o, ms, motion, i, start, blend);
        ((ObjLayer *)((u8 *)o + i * 0x20 + 0x1E4))->motion = motion;
    }
}

/* Advances layer l by speed (backwards when negative). 0 within the motion; 1 when it reached
   an end (0x40), 2 when it wrapped round (looping layers; 0x20 too), 3 for an empty motion. */
s8 advance_animation_track_frame_and_boundary_flags(ObjLayer *l, f32 speed) {
    f32 over;

    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}

s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed) {
    ObjAnim **m;
    ObjLayer *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((struct {
             u8 pad[0x1E4];
             ObjLayer l[4];
         } *)o)
             ->l[layer];
    m = (ObjAnim **)o->model;

    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = advance_animation_track_frame_and_boundary_flags(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            func_00192BD0((*m)->anim, l->start, layer);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            blend_actor_animation_track(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    func_00192BD0((*m)->anim, l->start, layer);
    if (layer == 0) {
        consume_model_root_translation_delta(o, *m);
    }
    blend_actor_animation_track(o, layer);
    return r;
}

/* Advances o's motion layers by speed (layer 0 last); the result is layer 0's (-1 when it is
   held). For players, 0xCE2 tells whether the motion is past its frame 0xCE3 (0x80) and, for
   ours, whether 0xF80 has any of 0xF3F (0x40). */
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed) {
    s8 i;
    s8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    for (i = 1; i < (u8)o->unk524; i++) {
        if (!(((u8 *)o)[0x1FE + i * 0x20] & 1)) {
            advance_actor_animation_track_and_extract_motion_candidate(o, i, speed);
        }
    }
    if (((u8 *)o)[0x1FE] & 1) {
        r = -1;
    } else {
        r = advance_actor_animation_track_and_extract_motion_candidate(o, 0, speed);
    }
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = (o->unk1E4 >= (f32)(u32)o->unkCE3) ? 0x80 : 0;
            if (o->kind == D_0048BF60.unk1D) {
                o->unkCE2 |= (u8)((FIELD(o, s32, VER(0xF80, 0xF90)) & 0xF3F) ? 0x40 : 0);
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}

/* Advances layer's blend: mixes the motion in (and, on layer 0, the root position). Returns the
   blend frames left (0 when not blending).
   match: the layer's address is formed before the frame-count test, and the plain blend goes through pointers to the
   current and saved positions. */
u8 blend_actor_animation_track(DrawObjFull *o, u16 layer) {
    void **m;
    ObjLayer *l;
    f32 w;
    f32 inv;

    if (!(((ObjLayer *)&o->unk1E4)[layer].flags & 8)) {
        return 0;
    }
    m = (void **)o->model;
    l = &((ObjLayers *)o)->l[layer];
    if (((ObjLayers *)o)->l[layer].blendFrames == 0) {
        return 0;
    }
    l->blendPos += l->blendStep;
    w = plFCVFcurveInterpolateHermite(l->blendPos, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    inv = 1.0 - w;
    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ObjAnim *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
    if (!(l->flags & 2) && layer == 0) {
        if (l->flags & 0x10) {
            R(o)[0] = R(o)[3] * l->blendPos + R(o)[6] * (1.0f - l->blendPos);
            R(o)[1] = R(o)[4] * l->blendPos + R(o)[7] * (1.0f - l->blendPos);
            R(o)[2] = R(o)[5] * l->blendPos + R(o)[8] * (1.0f - l->blendPos);
        } else {
            f32 *cur = R(o);
            f32 *saved = cur + 6;

            cur[0] = cur[0] * l->blendPos + saved[0] * (1.0f - l->blendPos);
            cur[1] = cur[1] * l->blendPos + saved[1] * (1.0f - l->blendPos);
            cur[2] = cur[2] * l->blendPos + saved[2] * (1.0f - l->blendPos);
        }
    }
    l->blendFrames--;
    if (l->blendFrames == 0) {
        l->flags &= ~8;
        l->flags &= ~0x10;
        l->flags &= ~2;
    }
    return l->blendFrames;
}

/* Takes the root's motion since the last frame (from where it was, 0x508) into o's 0x4E4, and
   clears it. */
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

/* Builds the rotation r (x, y, z) into o's model part k's matrix (+0x40). */
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(DrawObjFull *o, u8 k, s16 *r) {
    u8 *m = FIELD(o, u8 *, 0x34);

    func_00340210(r[0], r[1], r[2], (f32 *)(((u8 **)(m + 0x820))[k] + 0x40));
}

/* Clears the start-over mark of every motion layer of o (both copies, 0x1F0 and 0x370). */
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 0;
        ((u8 *)o)[0x370 + i * 0x20] = 0;
    }
}

/* Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over. */
void activate_actor_animation_track_banks(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 1;
        ((u8 *)o)[0x370 + i * 0x20] = 1;
    }
}

/* Sets bits 1 and 7 of the first motion layer's flags (0x1F1). */
void or_primary_animation_track_flags_82(DrawObjFull *o) {
    ((s8 *)o)[0x1F1] |= 0x82;
}

/* Starts motion set ms on anim's layer 0 at frame start and fills layer l: the start, the
   motion's length, its loop frame (not below 0) and loop flag. */
void initialize_scalar_frame_record_bind(void *anim, ObjLayer *l, s32 ms, f32 start) {
    l->start = start;
    flSetMotionEx(anim, ms, 0);
    func_00192BD0(anim, l->start, 0);
    l->unk4 = flGetMotionSetTime(ms);
    l->unkC = flGetMotionSetLoopInfo(ms, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
}

/* Advances o's layer 0 motion by speed, adds the root travel across a wrap and poses it; the
   frame advance's result. */
s8 tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(DrawObjFull *o, f32 speed) {
    ObjAnim **m = (ObjAnim **)o->model;
    ObjLayer *l = (ObjLayer *)&o->unk1E4;
    f32 prev;
    Vec3f tmp;
    s8 r;

    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = advance_animation_track_frame_and_boundary_flags(l, speed);
    if (r >= 2) {
        if (l->start != 0.0f) {
            sample_whole_node_tree_tail_adapter((*m)->anim, l->start);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    sample_whole_node_tree_tail_adapter((*m)->anim, l->start);
    consume_model_root_translation_delta(o, *m);
    return r;
}

/* Mixes layer's motion into o's other motion by w (and inv), when it has one. */
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv) {
    void **m = (void **)o->model;

    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ObjAnim *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
}

/* Advances layer of o's first (which 0) or second motion by speed (twice at 30 fps) and poses
   it; advance_animation_track_frame_and_boundary_flags's result, -1 when there is no such motion. */
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which) {
    void **m = (void **)o->model;
    s32 first = (which != 0) ^ 1;
    void *anim;
    s8 r;
    ObjLayer *l;

    if (first) {
        anim = ((ObjAnim *)m[0])->anim;
    } else {
        anim = *(void **)m[1];
    }
    if (first) {
        l = (ObjLayer *)((u8 *)o + (layer << 5) + 0x1E4);
    } else {
        l = (ObjLayer *)((u8 *)o + (layer << 5) + 0x364);
    }
    if (anim == NULL) {
        return -1;
    }
    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    r = advance_animation_track_frame_and_boundary_flags(l, speed);
    func_00192BD0(anim, l->start, layer);
    return r;
}

/* lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate with o's motion set (0x518). */
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x) {
#ifdef VERSION_F2
    return func_0055F9D0(o, FIELD(o, s32, 0x518), x);
#else
    return lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(o, FIELD(o, s32, 0x518), x);
#endif
}

/* Sets the owner's matrix from six curves at a time (translation x y z, then rotation x y z); returns 1 once a curve
   has run out of keys. */
u8 evaluate_curve_matrix(CurveMatrixOwner *owner, CurveRef *curves, f32 time) {
    f32 v[6];
    s32 i;
    CurveRef *c;
    s32 frame;
    s32 end;

    end = 0;
    flmatInit(owner->matrix);
    frame = time;
    for (i = 0; i < 6; i++) {
        v[i] = 0.0f;
        c = &curves[i];
        if (c->keys != NULL && c->count != 0) {
            v[i] = evaluate_float_time_pairs_linear_and_mark_end_candidate(c->keys, frame, c->count, &end);
        }
    }
    flmatSetXYZ33(owner->matrix, v[3], v[4], v[5]);
    flmatSetTrans(owner->matrix, v[0], v[1], v[2]);
    return end;
}

/* Update of a follow effect: for its first 600 frames a scalar rises from 0 to 75/256, then it eases to 128/256 over
   200 frames and stays at 0.5; two other scalars follow looping key tables. Stage 2 ends the effect. */
void update_ramp_follow_effect(Obj250L *p, FollowClocks *clocks) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    s16 age;
    s16 life;

    switch (p->unk8[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, clocks);
        p->flags |= 0x240;
        p->unkE = 600;
    case 1:
        life = p->unkE;
        age = p->unkC;
        if (age <= life - 1) {
            fx->unk214 = 75.0f * ((f32)age / (f32)(life - 1)) / 256.0f;
        } else if (age <= life + 200) {
            fx->unk214 = (75.0f + 53.0f * ((f32)(age - life) / 200.0f)) / 256.0f;
        } else {
            fx->unk214 = 0.5f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        fx->unk21C = Key_Interpolate(D_006D5A20, clocks->frameA, 4) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 0x37) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A30, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 0xB5) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->unk8[0]++;
        p->unk1 = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}

/* Ramps a follow effect's opacity and y-scale over 300 frames while stepping two looped key curves. */
void Eff_StepFollowCurveSix(Obj250L *p, void *clocksIn) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    FollowClocks *clocks = (FollowClocks *)clocksIn;
    s16 age;
    s16 life;

    switch (p->unk8[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, clocks);
        p->flags |= 0x240;
        p->unkE = 300;
    case 1:
        life = p->unkE;
        age = p->unkC;
        if (age <= life - 1) {
            fx->unk214 = (32.0f + 32.0f * ((f32)age / (f32)(life - 1))) / 256.0f;
        } else if (age <= life * 2) {
            fx->unk214 = (64.0f + 191.0f * ((f32)(age - life) / (f32)life)) / 256.0f;
        } else {
            fx->unk214 = 1.0f;
        }
        life = p->unkE;
        age = p->unkC;
        if (age <= life / 3) {
            ((FollowFxScaleY *)p)->scaleY = D_00239D80 + D_00239CF0 * ((f32)age / ((f32)life / 3.0f));
        } else {
            ((FollowFxScaleY *)p)->scaleY = 1.0f;
        }
        if (p->unkC < 1201) {
            p->unkC++;
        }
        fx->unk21C = Key_Interpolate(D_006D5A50, clocks->frameA, 4) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 55) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A60, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 181) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->unk8[0]++;
        p->unk1 = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}

/* Ramps a follow effect's opacity and y-scale up to 1.5 over 400 frames while stepping two looped key curves. */
void Eff_StepFollowCurveSeven(Obj250L *p, void *clocksIn) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    FollowClocks *clocks = (FollowClocks *)clocksIn;
    s16 age;
    s16 life;

    switch (p->unk8[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, clocks);
        p->flags |= 0x240;
        p->unkE = 400;
    case 1:
        life = p->unkE;
        age = p->unkC;
        if (age <= life - 1) {
            fx->unk214 = 64.0f * ((f32)age / (f32)(life - 1)) / 256.0f;
        } else if (age <= life * 2) {
            fx->unk214 = (64.0f + 191.0f * ((f32)(age - life) / (f32)life)) / 256.0f;
        } else {
            fx->unk214 = 1.0f;
        }
        life = p->unkE;
        age = p->unkC;
        if (age <= life) {
            ((FollowFxScaleY *)p)->scaleY = D_00239CE4 + 1.5f * ((f32)age / (f32)life);
        } else {
            ((FollowFxScaleY *)p)->scaleY = 1.5f;
        }
        if (p->unkC < 1201) {
            p->unkC++;
        }
        fx->unk21C = Key_Interpolate(D_0023A800, clocks->frameA, 2) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 40) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A80, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 181) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->unk8[0]++;
        p->unk1 = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}

/* Steps a texture sheet by one frame: after an initial delay it moves one cell every interval frames, a column along
   u and a row along v, and starts again from the first cell. */
void advance_uv_grid(UvOwner *owner, UvGrid *grid) {
    s16 col;
    s16 row;

    if (grid->delay != 0) {
        grid->delay--;
        return;
    }
    if (grid->timer <= 0) {
        grid->timer = grid->interval;
        col = grid->col + 1;
        grid->col = col;
        if (col >= grid->cols) {
            owner->u = 0;
            grid->col = 0;
            row = grid->row + 1;
            grid->row = row;
            if (row >= grid->rows) {
                owner->v = 0.0f;
                grid->row = 0;
            } else {
                owner->v += Reciprocal(grid->rows);
            }
        } else {
            owner->u += Reciprocal(grid->cols);
        }
    }
    grid->timer--;
}

/* Whether player p may open the map now (in one of its plain standing or moving actions):
   0 no, 1 yes, 2 yes but hurt (status 0x480). */
s32 func_005C1060(DrawObjFull *p) {
    if (p->unkBD0 != 0) {
        return 0;
    }
    if (D_0048BF60.unkB9 & 1) {
        return 0;
    }
    if (p->unkBA0 & 0x160) {
        return 0;
    }
    if (p->act[0] != 1) {
        return 0;
    }
    switch (p->act[1]) {
    case 0:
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
        return (p->unkBA0 & 0x480) != 0 ? 2 : 1;
    }
    return 0;
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 61c3e0 actor's primary motions as their listed frames pass. */
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0xC, 0, speed);
        break;
    }
}
#endif

/* Every 10th frame (every 5th with D_0030659C set) returns 10 with the character's chance in percent (D_006E6C30),
   else 0. */
u8 sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(DrawObjFull *o) {
    u8 r = 0;
    s32 period = D_0030659C[0] ? 5 : 10;

    if (D_0048BF93[0] % period == 0) {
        if ((f32)(random_number(1) % 100) < D_006E6C30[o->unkB98]) {
            r = 10;
        }
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/player/player_30_f2.c. */
/* Sets or clears flag 0x800000 of a computer-controlled partner at random, with the chance (in percent) the
   character table gives; every other actor always gets the flag. */
void choose_actor_gauge_flag(DrawObjFull *o) {
    if (o->type == 0 && is_idle() == 1 && o->isNpc != 0) {
        if ((f32)(random_number(1) % 100) < D_006E6C50[o->unkB98]) {
            o->unkBA4 |= 0x800000;
        } else {
            o->unkBA4 &= ~0x800000;
        }
        return;
    }
    o->unkBA4 |= 0x800000;
}

/* Starts a push of the actor to p over n frames (one at least), without a step or a turn yet.
   match: the target is copied as a Vec3 (three loads, then three stores) */
void set_actor_d90_target_xyz(DrawObjFull *o, f32 *p, u16 n) {
    o->unkD90 = n ? n : 1;
    *(Vec3 *)o->unkD74 = *(Vec3 *)p;
    o->unkD80[0] = 0;
    o->unkD80[1] = 0;
    o->unkD80[2] = 0;
    o->unkD8E = 0;
}

/* Counts down the actor's colour fade and raises its colour value by a step each call; at the end, clears the fade
   flag. */
void advance_actor_ce8_highbyte_increase_candidate(DrawObjFull *o) {
    if (--o->unkCF0 != 0) {
        o->unkCE8 = (s32)o->unkCE8 + o->unkCEC; /* match: signed add gives the original's operand order */
    } else {
        o->unkBA4 &= ~0x4000;
        o->unkCE8 = -1;
        o->unkCEC = 0;
    }
}

/* Counts down the actor's colour fade and lowers its colour value by a step each call; at the end, clears the fade
   flag. */
void advance_actor_ce8_highbyte_decrease_candidate(DrawObjFull *o) {
    if (--o->unkCF0 != 0) {
        o->unkCE8 = o->unkCE8 - o->unkCEC;
    } else {
        o->unkBA4 &= ~0x8000;
        o->unkCE8 = 0xFFFFFF;
        o->unkCEC = 0;
    }
}

/* Starts a fade-up of the actor's top colour byte from a value over a number of steps. */
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b) {
    u8 k = a;

    o->unkBA4 |= 0x4000;
    o->unkCE8 = (k << 24) | 0xFFFFFF;
    o->unkCF0 = b;
    o->unkCEC = ((0xFF - k) / (u32)o->unkCF0) << 24;
}

/* Offers each player of another kind to the target test and returns the last result that is not 0. */
s32 pick_related_actor_in_slots(DrawObjFull *o, s32 mode, f32 bound) {
    s32 found = 0;
    u32 i;
    s32 r;

    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != D_00476DD0[i].kind) {
            r = admit_related_actor_and_update_shared_distance_bound_candidate(o, &D_00476DD0[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    return found;
}

/* Like pick_related_actor_in_slots, then goes on through the list of NPCs in use. */
s32 pick_related_actor(DrawObjFull *o, s32 mode, f32 bound) {
    s32 found = 0;
    u32 i;
    DrawObjFull *p;
    s32 r;

    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != D_00476DD0[i].kind) {
            r = admit_related_actor_and_update_shared_distance_bound_candidate(o, &D_00476DD0[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    for (p = D_0023BE04; p != NULL; p = p->next) {
        r = admit_related_actor_and_update_shared_distance_bound_candidate(o, p, &bound, mode);
        if (r != 0) {
            found = r;
        }
    }
    return found;
}

/* Whether the actor's heading is within limit of the opposite of the direction it pushes against; a zero limit
   always passes. */
s32 check_yaw_opposite_heading(DrawObjFull *o, s32 limit) {
    f32 zero[3];
    s16 heading;

    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    heading = func_346C50(zero, o->unk534);
    if ((s16)limit != 0) {
        if (!(flAbs((s16)(o->unk92 - ((s16)heading + 0x8000))) <= limit)) {
            return 0;
        }
    }
    return 1;
}

/* Puts our player in its terminal state (health 0, status flags set, held items dropped, action 4, substate 7) and
   sends it to the others; with restore 1 the health, status, action and byte 0x54F are put back afterwards. */
void force_player_terminal_state(s32 restore) {
    DrawObjFull *p;
    s32 status;
    s16 health;
    u8 unk54F;
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;

    if (is_idle() == 1) {
        p = D_00476DD0;
    } else {
        p = &D_00476DD0[D_0048BF7D[0]];
    }
    D_0048C007[0] = 1;
    clear_gameplay_ui_owner_gate_and_close_candidate();
    func_0034B7D0(0x26, 0, 0);
    if (restore == 1) {
        health = p->unk544;
        status = p->unkBA0;
        act0 = p->act[0];
        act1 = p->act[1];
        act2 = p->act[2];
        act3 = p->act[3];
        unk54F = p->unk54F;
    }
    p->unkBA0 |= 0x40000000;
    p->unk544 = 0;
    p->unkBA0 |= 0x120;
    p->unkD92 = 0;
    Char_DropHeldItems(p, 0);
    p->unk54F = 0xA0;
    p->act[0] = 4;
    p->act[1] = 7;
    p->act[2] = 0;
    p->act[3] = 0;
    Char_SaveStart(p);
    p->unkBA0 |= 0x1000;
    send_local_player_actor_full_or_auxiliary_state_event_candidate(p, 1);
    if (p->unkD92 != 0) {
        send_local_player_actor_full_or_auxiliary_state_event_candidate(p, 7);
        p->unkD92 = 0;
    }
    if (restore == 1) {
        p->unk544 = health;
        p->unkBA0 = status;
        p->act[0] = act0;
        p->act[1] = act1;
        p->act[2] = act2;
        p->act[3] = act3;
        p->unk54F = unk54F;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_30_f2.c. */
/* The integer count of virus points a percentage of the character's full gauge is worth, plus 5. */
s32 actor_gauge_threshold(DrawObjFull *o, f32 percent) {
    return (u32)(percent / 100.0f * (f32)D_006E6C70[o->unkB98]) + 5;
}

/* Starts the substate of action 1 that fits a requested state code (on floor kind 4 always the one for 0x2D). */
void start_action_one_for_request(DrawObjFull *o, s32 request) {
    u8 floorKind;
    u8 kind;

    kind = request;
    Coll_GetFloorHeight(o->unk38, &floorKind, 0xFF);
    switch (floorKind) {
    case 4:
        kind = 0x2D;
        break;
    }
    switch (kind) {
    case 0x2D:
    case 0x2E:
    case 0x2F:
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x1A:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x27:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x31:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Tells whether the actor's action code is 0x21 to 0x24. */
s32 test_actor_action_code_byte54f_is_21(DrawObjFull *o) {
    switch (o->unk54F) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    return 0;
}

/* Starts o using item slot on p: turns towards p over a few frames and applies the effect; an item used up is taken
   from o. Returns 1 when o cannot do it now. */
s32 admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate(DrawObjFull *o, DrawObjFull *p,
                                                                              s32 slot) {
    u16 ang[4];
    s8 r;

    if (D_003967D0[(u8)slot].active == 0) {
        return 1;
    }
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 9) != 0) {
        return 1;
    }
    o->unk54F = 0x12;
    o->act[0] = 1;
    o->act[1] = 0x21;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    func_00346DE0(o, p, (s16 *)ang);
    o->unkC = D_00306590.unkC ? 5 : 10;
    *(s16 *)o->unkC4E = (s16)(ang[1] - (u16)o->unk92) / o->unkC;
    r = apply_owned_resource_effect_by_exact_template_mask_candidate(slot, p);
    switch (r) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return 0;
}

/* Starts a request with a nearby eligible actor and clears the interaction bytes; returns 0 when it started and 1
   when no actor was found. */
s32 start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(DrawObjFull *o) {
    s32 a = select_nearby_eligible_related_actor_and_record_request_candidate(o);

    if (a == 0) {
        return 1;
    }
    start_substate_a1_and_publish_related_actor_request_candidate(o, a);
    o->unkAB8 = 0;
    o->unkC78 = 0;
    o->unkC74 = 0;
    return 0;
}

/* Puts the actor at pos, now and for the last frame, and clears its speed; an AI partner (byte 0xFF0) also gets its
   goal and action reset. */
void set_actor_xyz_and_clear_delta(DrawObjFull *o, Vec3 *pos) {
    *(Vec3 *)o->unk38 = *pos;
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    if (o->type == 0 && FIELD(o, u8, 0xFF0) != 0) {
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        set_single_actor_action_and_clear_substates(o, 0);
    }
}

/* Goes through a door: walks to its spot, plays motion 0x2053, marks the player as leaving at frame 500, then fades
   out and changes room. */
void func_0063F5D0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        if (o->unkABA != 0 && o->type == 0) {
            request_room_owner_by_session_mode(o->kind);
        }
        o->unkBA0 |= 0x10000;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2053, 0.0f, 0.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 500.0f, o->unkBA8) && o->type == 0) {
            set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
            Char_StartColorFade(o, 0xFF, D_00306590.unkC ? 0xF : 0x1E);
        }
        break;
    case 4:
        if (o->type == 1) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else if (o->unkCF0 == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}

/* Goes through a door from where it stands: plays motion 0x205D (step 0x44) or 0x205E for the frames the door type's
   row gives, then fades out and changes room. */
void func_0063FC40(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        if (o->unkABA != 0 && o->type == 0) {
            request_room_owner_by_session_mode(o->kind);
        }
        o->unkBA0 |= VER(0x10000, 0x2000000);
    case 1:
        o->act[2]++;
        o->unkC = D_006E78FC[o->unkAB9 * 4];
        o->unkC = o->unkC / (s16)(D_00306590.unkC ? 2 : 1);
        or_primary_animation_track_flags_82(o);
        if (o->act[1] == 0x44) {
            if (o->unk520 != 0x205D) {
                Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
            }
        } else if (o->unk520 != 0x205E) {
            Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        if (o->unkC != 0) {
            if (--o->unkC == 0) {
                if (o->type == 0) {
                    set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
                }
                o->act[2]++;
                Char_StartColorFade(o, 0xFF, D_00306590.unkC ? 0xF : 0x1E);
            }
        }
        break;
    case 3:
        if (o->type == 1) {
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if (o->unkCF0 == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}

/* Runs action 6, a scripted motion: clears the movement and the motion layers at step 0, shows the actor at step 1,
   then plays the script's motion and its callback. */
void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o) {
    u8 i;

    switch (*(s8 *)&o->unkB36[2]) {
    case 0:
        o->act[0] = 6;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        for (i = 0; i < 12; i++) {
            memset((u8 *)o + (i << 5) + 0x1E4, 0, 0x20);
        }
        break;
    case 1:
        o->visible = 1;
        (*(s8 *)&o->unkB36[2])++;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    case 2:
        Char_StepScriptedOffset((Character *)o);
        service_scripted_motion_callback_only_for_secondary23(o);
        break;
    }
    if (o->unkBA4 & 2) {
        o->unk54A |= 0x40;
    }
}

/* Empties the tables at 0x70F670, 0x70F770 and 0x70F7B0 and sets the first word of 0x70F670 to the options' word at
   0x74 plus 0x6000. */
void func_0064A670(void) {
    D_0023BF1C = 0;
    D_0023BF18 = 0;
    memset(D_0070F7B0, 0, 0x100);
    memset(D_0070F770, 0, 0x40);
    memset(D_0070F670, 0, 0x100);
    D_0070F670[0].offsets = (s32 *)(*(s32 *)&D_00306590.unk70[4] + 0x6000);
}

/* Claims a free face-motion slot for owner and binds its target index and five track pointers from the bank. */
/* match: optimization_level 4 keeps the scaled slot offset live across the inner target and bank loops. */
#pragma push
#pragma optimization_level 4
void Char_BindFaceMotionSlot(void *owner, u16 kind, u16 group, u16 id) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 8; i++) {
        if (D_0070F7B0[i].active == 0) {
            for (j = 0; j < D_0023BF1C; j++) {
                if (D_0070F770[j].owner == owner && D_0070F770[j].kind == kind) {
                    D_0070F7B0[i].targetIdx = j;
                    break;
                }
            }
            for (j = 0; j < D_0023BF18; j++) {
                if (D_0070F670[j].group == group && D_0070F670[j].id == id) {
                    s32 *base = D_0070F670[j].offsets;
                    for (k = 0; k < 5; k++) {
                        D_0070F7B0[i].tracks[k] = (u8 *)base + base[k];
                    }
                    break;
                }
            }
            D_0070F7B0[i].active = 1;
            D_0070F7B0[i].frame = 0;
            D_0070F7B0[i].owner = owner;
            break;
        }
    }
}
#pragma pop

/* Plays the sounds, variant sounds and collision events of the 67ce70 actor's motions as their listed frames pass. */
void dispatch_actor_67ce70_primary_motion_sound_variant_and_collision_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if ((t->rot[1] & 1) != 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0x33, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0x33, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        }
        break;
    case 0x65:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x18, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x72, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xB8, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x112, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x170, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x1D2, t, 0, 0xF, 1, speed);
        break;
    case 0x73:
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x5C, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x96, t, 0, 0xF, 1, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x33, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2C, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x56, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 9, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x6A, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x8A, t, 2, 0, speed);
        break;
    case 0xC9:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xA, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 0, 0xF, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 9, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x94, t, 0, 0xF, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0xA, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xDA, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x116, t, 0, 0xF, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2A, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x68, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x80, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xB2, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (t->parts2[8] == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x18, t, 4, 0x11, 0, speed);
        break;
    case 0x136:
        if (t->parts2[8] == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 4, 0x11, 0, speed);
        break;
    case 0x13D:
    case 0x13E:
        if (t->parts2[8] == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 4, 0x11, 0, speed);
        break;
    }
}

/* A player told us it got an item (byte 2 who, byte 4 on which): marks it, online only. */
void apply_received_scene_ack_tuple_for_packet_sender_candidate(u8 *p) {
    if (is_session_submode_1_or_2()) {
        mark_player_has_item(p[2], p + 4);
    }
}

/* Removes the first room entity with the given kind and id from the registry. */
void unregister_first_room_entity_matching(s32 kind, s64 id) {
    s32 i;
    s32 found;
    RoomEntity *e;

    found = 0;
    i = 0;
    e = D_0070F9F8;
    while (i < 0x40) {
        if (e->used != 0 && e->kind == (u8)kind && e->id == (s16)id) {
            found = 1;
            break;
        }
        i++;
        e++;
    }
    if (found != 0) {
        e->used = 0;
        e->kind = 0;
        e->id = 0;
        e->unk16 = 0;
        e->unk14 = 0;
        e->unk12 = 0;
        e->unk10 = 0;
    }
}

/* Copies the room entity registry (0x848 bytes) to the caller's buffer, or back from it when the flag is set. */
void copy_entire_room_entity_registry_state(void *buf, s8 fromCaller) {
    if (fromCaller == 0) {
        memcpy(buf, D_0070F8B0, 0x848);
    } else {
        memcpy(D_0070F8B0, buf, 0x848);
    }
}

/* Binds an effect resource id to the actor and finds its model index in the catalogue. */
void bind_effect_resource_id_model_index(Thing *t, s16 id, s16 variant) {
    u8 *catalogue = (u8 *)(*(s32 *)VER(0x3065DC, 0x3137FC) + 0x301100);

    FIELD(t, s16, 0x204) = id;
    FIELD(t, s16, 0x23A) = find_resource_id(id);
    FIELD(t, s16, 0x206) = variant + catalogue[(u16)id];
}

/* Claims the first free of four attachment slots and returns its index, or 0xFF when all are taken. */
u8 claim_first_of_four_auxiliary_actor_attachment_slots(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (D_0023BDF8[i] == 0) {
            D_0023BDF8[i] = 1;
            return i;
        }
    }
    return 0xFF;
}

/* Frees one of the four actor attachment slots when the index is valid. */
void release_auxiliary_actor_attachment_slot(u8 i) {
    if (i != 0xFF && i < 4) {
        D_0023BDF8[i] = 0;
    }
}

/* Copies a list of 32-byte records into the room table and stores their count. */
void func_00652B30(s32 *p) {
    D_0023BE0C = p[0];
    flMemcpy(D_00489810, p + 1, D_0023BE0C << 5);
}

/* Sends the position and heading of an auxiliary descriptor to the other players. */
void route_auxiliary_descriptor_position(u8 *d) {
    PosHeadingMessage m;

    m.type = 7;
    m.unk3 = 0;
    m.unk2 = 0;
    m.size = 0x18;
    m.pos[0] = *(f32 *)(d + 8);
    m.pos[1] = *(f32 *)(d + 0xC);
    m.pos[2] = *(f32 *)(d + 0x10);
    m.yaw = *(u16 *)(d + 0x14);
    func_001AF000(9, (u8 *)&m, 0, 4);
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Requests the sounds and attack and collision events of the actor's motions as their listed frames pass. */
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x66:
        if (t->act[1] == 6) {
            Actor_SpawnFloorSplashOnFrame(0x4E, t, 4, 0, 0x10, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 4, 0, speed);
        break;
    case 0x68:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x82, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC2, t, 0, 1, speed);
        break;
    case 0x6F:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x56, t, 0, 1, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x30, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x40, t, 9, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4C, t, 0, 1, speed);
        Actor_SpawnFloorSplashOnFrame(0x42, t, 4, 0, 0x10, speed);
        Actor_SpawnFloorSplashOnFrame(0x48, t, 4, 0, 0x10, speed);
        Actor_SpawnFloorSplashOnFrame(0x4E, t, 4, 0, 0x10, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0x46, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x72, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x86, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xAC, t, 0, 1, speed);
        break;
    case 0xC9:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0x8A, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0, 1, speed);
        Actor_SpawnFloorSplashOnFrame(0x14, t, 1, 0, 0x11, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 2, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x54, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x4A, t, 0, 0x47, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 5, 0, speed);
        break;
    case 0xD2:
        if (t->act[0] == 3) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed);
        break;
    case 0xD3:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 7, 0, speed);
        break;
    case 0xD4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDE, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0x10, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3E, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x9E, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xEC, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x11C, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x152, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x172, t, 0xF, 0, speed);
        Actor_SpawnFloorSplashOnFrame(0x172, t, 0, 0, 0x11, speed);
        break;
    }
}
#endif

/* Runs the handler for the actor's current substate. */
void dispatch_idle_wander_secondary(Thing *t) {
    D_0023B020[t->act[1]](t);
}

/* Rolls a percentage against the weighted wait table to set the record's wait time, then sets its resource refresh
   time. */
s32 roll_relocation_timers(s32 unused, TimerView *r) {
    s32 i;
    s32 roll = (s8)((s32)(random_number(1) & 0xFFFF) % 100);

    for (i = 0; i < 4; i++) {
        roll = (s8)(roll - D_0023B0D0[i].weight);
        if (roll < 0) {
            r->waitTime = (s16)(D_0030659C[0] ? 0x1E : 0x3C) * D_0023B0D0[i].mult;
            break;
        }
    }
    r->refreshTime = D_0030659C[0] ? 0x4B0 : 0x960;
    return 0;
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds and applies the collision events of the 6f18a0 actor as its motions pass their listed frames; one
   placed by a variant other than 0 is left to the 703300 actor's routine. */
void MotionEvents_006C5480(Thing *t, f32 speed) {
    if (t->def != 0) {
        dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(t, speed);
        return;
    }

    switch ((u16)t->layers[0].frame) {
    case 0x65:
        switch (t->act[0]) {
        case 9:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 2, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0x66:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x35, 0, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x58, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x80, t, 0, 1, speed);
        break;
    case 0xC9:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        switch (t->act[0]) {
        case 9:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        case 8:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
        default:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x6E, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0xCD:
        break;
    case 0x12C:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x20, t, 0, 0x6C, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x22, t, 7, 0, speed);
        break;
    case 0x12D:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x9A, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xA0, t, 0, 0x79, speed);
        break;
    case 0x136:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 3, 0, speed);
        break;
    case 0x137:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 2, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0, 1, speed);
        break;
    case 0x138:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0x89, speed);
        break;
    case 0x139:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x82, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1E, t, 7, 0, speed);
        break;
    case 0x190:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x32, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 5, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC2, t, 4, 0, speed);
        break;
    }
}
#endif
