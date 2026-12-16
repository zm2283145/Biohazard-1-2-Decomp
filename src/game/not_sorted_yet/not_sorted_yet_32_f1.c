/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_32_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "job.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"

u16 random_number(s32 n);
extern u8 D_0048BF7D[];
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
void Coll_PutOnFloor(const f32 *p, f32 *m, s32 want);
f32 flArcTan2(f32 y, f32 x);
extern f32 D_00239CE4;
extern u16 D_0023A8E8[2];

typedef struct {
    s16 v[4];
} MotRefCopy;
typedef struct {
    s8 set;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} MotInfoCopy;
MotRefCopy *Char_GetMotionRef(DrawObjFull *o, s16 id);
void Char_UnpackMotionRef(DrawObjFull *o, MotInfoCopy *info, MotRefCopy *m);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 a, f32 b);
void initialize_actor_animation_channel_in_selected_node_bank_candidate(f32 z, DrawObjFull *o, void *set, s32 frame, s32 layer, s32 d);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
extern u8 D_0048BF7D[];

/* The smoothing block of a positional sound task: gain and pan move from their old value to a new one over four updates. */
typedef struct SoundSmoothing {
    s16 gainFrames; /* 0x00: updates left for the gain */
    s16 panFrames; /* 0x02 */
    s32 gain; /* 0x04: the value sent to the sound */
    s32 pan; /* 0x08 */
    s32 gainTarget; /* 0x0C */
    s32 panTarget; /* 0x10 */
    f32 gainStep; /* 0x14 */
    f32 panStep; /* 0x18 */
    s16 id; /* 0x1C: the sound */
} SoundSmoothing;

typedef struct PositionalSoundTask {
    u8 pad00[8];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 id; /* 0x0C */
    u8 pad0E[0x70 - 0xE];
    f32 pos[3]; /* 0x70: where the sound is */
    u8 pad7C[0x80 - 0x7C];
    SoundSmoothing smooth; /* 0x80 */
} PositionalSoundTask;

extern s32 D_00217084[];
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);
s32 request_linked_sound_descriptor_events(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
void change_linked_sound_descriptor_events(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

typedef struct {
    u8 unk0[4];
    s8 unk4;
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[5];
    s16 delay;          /* 0x0E: frames before the item object is made */
    u16 item;           /* 0x10 */
    u8 unk12[0x28 - 0x12];
    DrawObjFull *owner; /* 0x28 */
    s32 obj;            /* 0x2C */
} OwnerItemFx;

extern u8 D_0030659C[];
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(void *slot, s16 id, s16 *out);
s8 Item_TypeOfId(s16 id);
s32 ItemObj_New(u16 id, s32 a);
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx);

void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, f32 speed, s32 b);

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 a, s32 id, s32 variant, s32 flags, void *update);
void update_effect_with_random_yaw(Obj250L *e);

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} AnchorLight;

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x28 - 9];
    s32 record;
    u8 pad2C[0x70 - 0x2C];
    f32 pos[3];
} LightAnchorTask;

typedef struct {
    u8 pad0[0xABB];
    u8 sel;
    u8 padABC[0xAD1 - 0xABC];
    u8 sub;
} AnchorView;

typedef struct {
    u8 pad0[0x44];
    s32 subPose;
    u8 subDir;
    u8 pad49[0x4C - 0x49];
    s32 pose;
    u8 pad50[4];
    u8 dir;
} AnchorDoor;

typedef struct {
    f32 m[16];
} AnchorMat;

typedef struct {
    u8 pad0[0xB20];
    AnchorMat pose[1];
} AnchorPoses;

typedef struct {
    u8 pad[0x10E0];
} AnchorViewSlot;

extern AnchorLight D_006D7A20;
extern f32 D_006D79F0[][3];
extern AnchorPoses D_470090;
extern u8 D_476DD0[];
extern u8 D_003AEF74[];
s32 find_first_byte_id(u8 sel);
void *Zone_FindDoor(u8 id, u8 sub);
void *Zone_FindDoorSub(u8 id, u8 sub);
void func_3404F0(f32 *out, f32 *a, f32 *b);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(f32 *p, u8 *sub, s32 want);
s32 allocate_lighting_primary_record(AnchorLight *def, u8 group, u8 kind);
void func_00680CA0(s32 record);
void func_005436F0(void *t);

typedef struct {
    u8 unk0[0x16];
    u8 blockMask;       /* 0x16 */
} SegHitDef;

typedef struct {
    u8 unk0[0x14];
    SegHitDef *def;     /* 0x14 */
    u8 unk18;
    u8 flags;           /* 0x19 */
    u8 unk1A;
    u8 result;          /* 0x1B */
    f32 end[3];         /* 0x1C */
    u8 unk28;           /* 0x28 */
} SegHit;

typedef struct {
    f32 from[3];        /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 len;            /* 0x18 */
    u16 bone;           /* 0x1A */
} SegDef;

typedef struct {
    u8 unk0[2];
    u8 kind;            /* 0x02 */
    u8 unk3[0x34 - 3];
    u8 *bones;          /* 0x34 */
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    u8 mat[0x138];      /* 0x50 */
    s8 unk188;          /* 0x188 */
} SegOwner;

typedef struct {
    s32 kind;           /* 0x00 */
    SegDef *seg;        /* 0x04 */
} SegHitDefHolder;

typedef struct {
    Vec3 v0;
    Vec3 v1;
    u32 color[2];
} SegLine;

extern u8 D_4747C1[];
s32 func_00549EA0(f32 z, SegHit *h, f32 *a, f32 *b, f32 *out);
void func_341250(f32 *a, f32 *b);
void dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(SegHit *h, f32 *a, f32 *b, f32 *c, u8 kind);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, u8 *kind);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 disabled_feature_query_zero(s32 flag);
void flSetRenderState(s32 state, u32 value);
extern void (*D_00708290[])(Thing *);
extern void (*D_00708230[])(Thing *);
extern s16 D_0023B378[4];
extern Vec3 D_00708420[];
s32 is_idle(void);
void spawn_yaw_effect5c_then_selector5_directional_burst_candidate(Vec3 *pos, s32 yaw);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void Job_Clear(Job *j);

/* Starts motion id on the primary channel, loads motion id2's two layers from its set and blends the channels by w. */
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, s16 id, s16 id2, f32 w) {
    MotInfoCopy info;
    MotRefCopy m;
    void *set;
    f32 inv;

    o->unkB9C = o->unkB9B;
    if (o->unkBA0 & 8) {
        o->unkB9B = 3;
        o->unkB9C = 3;
    }
    Char_StartMotion(o, id, 0.0f, 0.0f);
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    m = *Char_GetMotionRef(o, id2);
    Char_UnpackMotionRef(o, &info, &m);
    o->unk520 = id2;
    set = Char_GetMotionSet(o, info.set);
    if (set != NULL) {
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame1, 1, 1);
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame0, 0, 1);
        o->unk1F8 = w;
        inv = 1.0f - w;
        o->unk218 = w;
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, inv);
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, w, inv);
    }
}

/* Advances the four motion channels of an actor by a speed, blends them and sets its motion flags. */
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w) {
    s32 r;
    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 0);
    r = (u8)advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    o->unk1F8 = w;
    o->unk218 = w;
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, 1.0f - w);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->unk1F8, 1.0f - o->unk1F8);
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = o->unk1E4 >= o->unkCE3 ? 0x80 : 0;
            if (o->kind == D_0048BF7D[0]) {
                o->unkCE2 |= (o->ctrl.cur & 0xF3F) ? 0x40 : 0;
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}

/* The slope of the floor ahead of the actor against its heading: 0xFF with no kind-1 floor ahead, else 2, 0 or 1 by the turn between them. */
u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o) {
    f32 n[4];
    f32 p[4];
    f32 m[16];
    f32 v[3];
    u32 i;
    s32 d;
    u8 r = 0xFF;

    if (Char_IsFloorKind1Ahead(o, p) == 1) {
        Coll_PutOnFloor(p, m, 0xFF);
        v[1] = 1.0f;
        v[0] = 0.0f;
        v[2] = 0.0f;
        flvecApplyMat33(n, v, m);
        if (n[0] == 0.0f) {
            n[0] = D_00239CE4;
        }
        d = (s16)flAbs((s16)(o->unk92 - (s16)flConvertRtoS(flArcTan2(n[0], n[2])))) & 0xFFFF;
        for (i = 0; i < 2; i++) {
            if (d < D_0023A8E8[i]) {
                break;
            }
        }
        switch (i) {
        case 0:
            r = 2;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 1;
            break;
        }
    }
    return r;
}

void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx) {
    DrawObjFull *owner = fx->owner;
    s16 id;
    u32 flags;
    s16 extra;

    switch (fx->step) {
    case 0:
        fx->step++;
        id = lookup_resource_compatibility_type_and_extra_halfword_candidate(&D_003967D0[owner->unkC7C], 0xC, &extra);
        if (id <= 0) {
            fx->step = 0xFF;
            return;
        }
        fx->item = id;
        flags = D_00716980[Item_TypeOfId(id)].flags;
        if (flags & 0x400) {
            fx->delay = D_0030659C[0] != 0 ? 3 : 6;
            fx->unk4 = 0;
        } else if (flags & 0x800) {
            fx->delay = D_0030659C[0] != 0 ? 0xD : 0x1A;
            fx->unk4 = 1;
        } else {
            fx->step = 0xFF;
            return;
        }
    case 1:
        if (--fx->delay < 0) {
            fx->step++;
            fx->obj = ItemObj_New(fx->item, 0);
    case 2:
            Item_FollowBoneBasis(owner, fx, 0xF);
        }
    }
}

/* Per-frame task of a sound that follows a position: the first call starts the sound at the volume and pan the listener's
   position gives; later calls ease the volume and pan to a new target over four updates. */
void request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate(PositionalSoundTask *t) {
    SoundSmoothing *s = &t->smooth;
    s32 gain;
    s32 pan;
    s32 update;
    s16 left;

    switch (t->step) {
    case 0:
        t->step++;
        s->id = t->id;
        compute_placed_sound_volume_pan(t->pos, D_00217084[0], &s->gainTarget, &s->panTarget);
        s->gain = s->gainTarget;
        s->pan = s->panTarget;
        request_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
        t->id = 4;
    case 1:
        compute_placed_sound_volume_pan(t->pos, D_00217084[0], &gain, &pan);
        if (s->gainTarget != gain) {
            s->gain = s->gainTarget;
            s->gainTarget = gain;
            s->gainFrames = 4;
            s->gainStep = (f32)(s->gainTarget - s->gain) / 4.0f;
        }
        if (s->panTarget != pan) {
            s->pan = s->panTarget;
            s->panTarget = pan;
            s->panFrames = 4;
            s->panStep = (f32)(s->panTarget - s->pan) / 4.0f;
        }
        update = 0;
        if (s->gainFrames != 0) {
            left = s->gainFrames - 1;
            s->gainFrames = left;
            if (left == 0) {
                s->gain = s->gainTarget;
            } else {
                s->gain = (f32)s->gain + s->gainStep;
            }
            update = 1;
        }
        if (s->panFrames != 0) {
            left = s->panFrames - 1;
            s->panFrames = left;
            if (left == 0) {
                s->pan = s->panTarget;
            } else {
                s->pan = (f32)s->pan + s->panStep;
            }
            update = 1;
        }
        if (update != 0) {
            change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}

/* Builds a light from the preset at D_006D7A20 and binds it to the room surface under the door that the selected
   player view points at, placed at the actor's position moved by the door's offset. */
void create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate(LightAnchorTask *t) {
    AnchorView *v = (AnchorView *)(D_476DD0 + D_003AEF74[0] * sizeof(AnchorViewSlot));
    AnchorLight l = D_006D7A20;
    s32 id;
    s32 idx;
    AnchorMat *m;
    u8 dir;
    f32 delta[3];
    u8 sub;

    if (D_003AEF74[1] == 0) {
        func_00680CA0(t->record);
        func_005436F0(t);
        return;
    }
    switch (t->state) {
    case 0:
        id = find_first_byte_id(v->sel) & 0xFF;
        if (v->sub == 0xFF) {
            AnchorDoor *d = Zone_FindDoor(id, v->sub);
            idx = d->pose;
            dir = d->dir;
            m = &D_470090.pose[idx];
        } else {
            AnchorDoor *d = Zone_FindDoorSub(id, v->sub);
            idx = d->subPose;
            dir = d->subDir;
            m = &D_470090.pose[idx];
        }
        flmatGetTrans(t->pos, m);
        flvecApplyMat33(delta, D_006D79F0[dir], (f32 *)m);
        func_3404F0(t->pos, t->pos, delta);
        *(Vec3 *)l.pos = *(Vec3 *)t->pos;
        query_floor_height_and_return_class_with_local_scratch_candidate(t->pos, &sub, 0);
        t->record = allocate_lighting_primary_record(&l, sub, 4);
        t->state++;
        break;
    case 1:
        break;
    }
}

/* Sweeps an owner-bound segment against the scene and the actor regions, ends it at the first hit and records the contact. */
s32 query_owner_bound_segment_against_scene_and_actor_regions_with_contact_effects_candidate(SegHit *h, SegOwner *o, SegHitDefHolder *d, s32 *k, s32 *done) {
    SegDef *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 to;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    Vec3 stop;
    f32 mat[16];
    SegLine line;
    s32 kind;
    u8 kind2;
    s32 r = 0;

    if (s->bone == 0xFFFF) {
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)o->mat);
        from.x += o->pos[0];
        from.y += o->pos[1];
        from.z += o->pos[2];
        flvecApplyMat33(&to.x, s->dir, (f32 *)o->mat);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    } else {
        m = ((f32 **)o->bones)[0x208 + s->bone];
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)m);
        from.x += m[0xC];
        from.y += m[0xD];
        from.z += m[0xE];
        flvecApplyMat33(&to.x, s->dir, (f32 *)m);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    }
    func_341250(&from.x, &to.x);
    if (h->flags & 0x10) {
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
            if ((kind & 0x4002) && !(h->def->blockMask & 8)) {
                *k = (((u32)(kind & 0xFFFF0000) >> 16) & 0xF00) >> 8;
                if (kind & 2) {
                    if (D_4747C1[*k * 0x60] == 0) {
                        r = 1;
                    }
                } else {
                    r = 2;
                    *k += 0x10;
                }
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            } else {
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            }
        }
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
    }
    if (func_00549EA0(0.0f, h, &from.x, &to.x, &stop.x) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
        to = stop;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (disabled_feature_query_zero(0x3D) != 0) {
        flmatInit(mat);
        flSetRenderState(0x1A, (u32)mat);
        line.color[1] = 0xFFFF0000;
        line.color[0] = 0xFFFF0000;
        line.v0 = from;
        line.v1 = to;
        project_and_emit_gouraud_line((WorldLine *)&line);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}

/* Makes an effect at an actor; with mode 2 it makes two more, each a random height above it, at half size. */
void spawn_actor_effect82_with_mode_selected_multiplicity_candidate(DrawObjFull *o, s32 mode) {
    Obj250L *fx;
    s32 big = mode >= 2;
    f32 p[3];

    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, o->unk38, 0, 0x82, big, 0x1A193, update_effect_with_random_yaw);
    if (fx != NULL) {
        fx->unk23E = 0x100;
        fx->scale = big == 1 ? 0.5f : 1.0f;
    }
    if (mode == 2) {
        p[0] = o->unk38[0];
        p[2] = o->unk38[2];
        p[1] = o->unk38[1] + (f32)(random_number(1) & 0xFFFF & 0x1F);
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, p, 0, 0x82, big, 0x1A193, update_effect_with_random_yaw);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
        p[1] = o->unk38[1] + (f32)(random_number(1) & 0xFFFF & 0x1F);
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, p, 0, 0x82, big, 0x1A193, update_effect_with_random_yaw);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
    }
}

/* Runs the handler for the actor's type: the idle handler when the game is idle and the actor has a part set, the
   normal one otherwise. */
void func_006C7740(Thing *t) {
    if (is_idle() == 1 && t->parts[12] != 0) {
        D_00708290[t->type](t);
        return;
    }
    D_00708230[t->type](t);
}

/* Spawns an effect for each of a job's five arguments that is set, plays a sound and ends the job. */
void func_006CC440(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        s32 n = j->args[i];

        if (n != 0) {
            n--;
            spawn_yaw_effect5c_then_selector5_directional_burst_candidate(&D_00708420[n], D_0023B378[n]);
        }
    }
    request_bank2_sound_remapped(NULL, 0xA5);
    Job_Clear(j);
}

void Char_ApplyMotionRef(DrawObjFull *o, void *ref, f32 a, f32 b);
void flmatGetTrans(void *trans, const void *lpmat);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);

/* Applies motion ref1 on the primary channel, unpacks ref2 across the secondary channels, and blends both by w. */
void Char_BlendTwoMotions(DrawObjFull *o, void *ref1, void *ref2, f32 w) {
    MotInfoCopy info;
    void *set;
    f32 inv;

    Char_ApplyMotionRef(o, ref1, 0.0f, 0.0f);
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    Char_UnpackMotionRef(o, &info, ref2);
    set = Char_GetMotionSet(o, info.set);
    if (set != NULL) {
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame1, 1, 1);
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame0, 0, 1);
        o->unk1F8 = w;
        inv = 1.0f - w;
        o->unk218 = w;
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, inv);
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, w, inv);
    }
}

/* Aligns an attached item's matrix and position to a normalized bone basis and scaled offset on character o. */
void Item_FollowBoneBasis(DrawObjFull *o, void *fx, s32 bone) {
    f32 world[3];
    Vec3 off = D_006D7918;
    Vec3 rot = {0};
    Mat44 m;
    ItemObj *obj;

    obj = (ItemObj *)((Obj250L *)fx)->owner;
    if (obj != NULL) {
        Mat44 **jp = &((Mat44 **)((Slot1468 *)o->model)->unk820)[bone];
        *(Mat44 *)obj->mat = **jp;
        flmatGetTrans(obj->pos, *jp);
        flvecNormalize(&obj->mat[0]);
        flvecNormalize(&obj->mat[4]);
        flvecNormalize(&obj->mat[8]);
        off.x *= o->scale[0];
        off.y *= o->scale[1];
        off.z *= o->scale[2];
        if (bone == 0xF) {
            off.x *= -1.0f;
        }
        if (((Obj250L *)fx)->unk4 != 0) {
            rot.y = D_00239CA0;
        }
        flvecApplyMat33(world, &off.x, obj->mat);
        ((Vec3 *)obj->pos)->x += ((Vec3 *)world)->x;
        ((Vec3 *)obj->pos)->y += ((Vec3 *)world)->y;
        ((Vec3 *)obj->pos)->z += ((Vec3 *)world)->z;
        flmatInit((f32 *)&m);
        flmatRotXYZ33(&m, rot.x, rot.y, rot.z);
        flmatMul33(obj->mat, &m, obj->mat);
    }
}

/* Counts down a signed byte timer on enemy o and spawns blood-drip effect 0x69 on one of its bones when negative. */
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *o, u8 *counter) {
    s8 *cnt = (s8 *)counter;
    s32 bone;
    u16 idx;
    s32 dur;
    Obj250L *e;

    if (*cnt < 0) {
        switch (o->kind) {
        case 0:
            bone = 0x11;
            idx = random_number(1) & 3;
            dur = 0x10;
            break;
        case 2:
            bone = 0x12;
            idx = (random_number(1) & 3) + 4;
            dur = bone;
            break;
        case 0x16:
            bone = 0x18;
            idx = (random_number(1) & 3) + 8;
            dur = 0xE;
            break;
        default:
            return;
        }
        e = create_child_render_work_and_optional_parent_matrix_candidate(
            NULL, &D_006D7C60[idx].x, 0xFFFE, 0x69, 0, 0x1A593, func_00547A50);
        if (e != NULL) {
            u32 bones = (u32)((Slot1468 *)o->model)->unk820;
            e->unk1 = 0;
            e->unk4 = idx;
            e->unk12 = dur;
            e->target = *(void **)(bones + bone * 4);
            *(Thing **)e->unk28 = o;
            e->unk5 = bone;
            e->unk92 = D_006D7CF0[e->unk4];
        }
        *cnt = (random_number(1) % 85) + 5;
    } else {
        (*cnt)--;
    }
}
