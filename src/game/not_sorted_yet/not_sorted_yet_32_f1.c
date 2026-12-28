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

u16 random_number(s32 n);
extern u8 gGamePlayerNo[];
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
void Coll_PutOnFloor(const f32 *p, f32 *m, s32 want);
f32 flArcTan2(f32 y, f32 x);
extern f32 kTinyX;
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
extern u8 gGamePlayerNo[];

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
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);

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

extern u8 gOptionsHalfRate[];
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(void *slot, s16 id, s16 *out);
s8 Item_TypeOfId(s16 id);
s32 ItemObj_New(u16 id, s32 a);
void Item_FollowBoneBasis(DrawObjFull *o, void *fx, s32 joint);
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx);

void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, f32 speed, s32 b);

Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_UpdateSimple(Obj250L *e);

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
    u8 pad0[VER(0xB20, 0xB20)];
    AnchorMat pose[1];
} AnchorPoses;

typedef struct {
    u8 pad[CHARACTER_SIZE];
} AnchorViewSlot;

extern AnchorLight D_006D7A20;
extern f32 D_006D79F0[][3];
extern AnchorPoses D_470090;
extern u8 gPlayers[];
extern u8 D_003AEF74[];
s32 Room_FindModelIndex(u8 sel);
void *Zone_FindDoor(u8 id, u8 sub);
void *Zone_FindDoorSub(u8 id, u8 sub);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(f32 *p, u8 *sub, s32 want);
s32 allocate_lighting_primary_record(AnchorLight *def, u8 group, u8 kind);
void func_00680CA0(s32 record);
s32 Task_Free(void *p);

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
s32 Hit_SweepLine(f32 z, SegHit *h, f32 *a, f32 *b, f32 *out);
void pull_point_into_positive_xz(f32 *a, f32 *b);
void Eff_SpawnPlayerHitByFloor(SegHit *h, f32 *a, f32 *b, f32 *c, u8 kind);
s32 Grid_FirstTriangleHit(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, u8 *kind);
s32 Grid_ShortenSegment(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 disabled_feature_query_zero(s32 flag);
void flSetRenderState(s32 state, u32 value);
extern void (*D_00708290[])(Thing *);
extern void (*D_00708230[])(Thing *);
extern s16 D_0023B378[4];
s32 is_session_offline(void);
void spawn_yaw_effect5c_then_selector5_directional_burst_candidate(Vec3 *pos, s32 yaw);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void Job_Clear(Job *j);

extern u8 Job_WalkPlayerOutOfRoom[];
void Job_SlideModelSlotPair(Job *j);

void (*D_00708290[24])(Enemy *) = {
    (void (*)(Enemy *))Job_SlideModelSlotPair, (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear,
    (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear,
    (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear,
    (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear,
    (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear,
    (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear,
    (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear, (void (*)(Enemy *))Job_Clear,
    (void (*)(Enemy *))Job_WalkPlayerOutOfRoom, NULL, NULL,
};

Vec3 D_00708420[4] = {
    { 8426.0f, 530.0f, 8112.0f },
    { 8425.0f, 530.0f, 8051.0f },
    { 6960.0f, 130.0f, 9051.0f },
    { 6945.0f, 130.0f, 9104.0f },
};

char D_0070E0C0[16] = "<p1>";

/* Starts motion id on a character, loads the first frames of motion id2's two motion tracks from its motion set and
   blends the two motions by the weight w.
   File 1 only. */
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, s16 id, s16 id2, f32 w) {
    MotInfoCopy info;
    MotRefCopy m;
    void *set;
    f32 inv;

    o->prevCondition = o->condition;
    if (o->status & 8) {
        o->condition = 3;
        o->prevCondition = 3;
    }
    Char_StartMotion(o, id, 0.0f, 0.0f);
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    m = *Char_GetMotionRef(o, id2);
    Char_UnpackMotionRef(o, &info, &m);
    o->motion = id2;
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

/* Advances the four motion tracks of a character by a speed, blends them by the weight w and sets its motion flags
   (the mark frame passed, and for the local player a control held).
   File 1 only. */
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
        if (o->motionMark != 0) {
            o->motionPassed = o->unk1E4 >= o->motionMark ? 0x80 : 0;
            if (o->kind == gGamePlayerNo[0]) {
                o->motionPassed |= (o->ctrl.cur & 0xF3F) ? 0x40 : 0;
            }
        } else {
            o->motionPassed = 0;
        }
    }
    return r;
}

/* Tells how the floor ahead of a character slopes against its heading: 0xFF when there is no kind-1 floor ahead,
   else 2, 0 or 1 by the turn between the two.
   File 1 only. */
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
            n[0] = kTinyX;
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

/* Per-frame task: after a short delay (shorter with the half-rate option) it creates the object for the item the
   owner holds and keeps it on bone 15 of the owner's model; it ends at once when the item is of no matching kind.
   File 1 only. */
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx) {
    DrawObjFull *owner = fx->owner;
    s16 id;
    u32 flags;
    s16 extra;

    switch (fx->step) {
    case 0:
        fx->step++;
        id = lookup_resource_compatibility_type_and_extra_halfword_candidate(&gRoomItems[owner->handItem], 0xC, &extra);
        if (id <= 0) {
            fx->step = 0xFF;
            return;
        }
        fx->item = id;
        flags = gItemInfo[Item_TypeOfId(id)].flags;
        if (flags & 0x400) {
            fx->delay = gOptionsHalfRate[0] != 0 ? 3 : 6;
            fx->unk4 = 0;
        } else if (flags & 0x800) {
            fx->delay = gOptionsHalfRate[0] != 0 ? 0xD : 0x1A;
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

/* Per-frame task of a sound tied to a position: the first call starts the sound at the volume and pan its position
   gives; later calls ease the volume and pan to the new values over four updates.
   File 1 only. */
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
        play_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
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
            change_bank_sound(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}

/* Makes a light from a preset and places it at the door the selected view points at: at the door model's position
   moved by the door's offset. The task frees its light when that flag clears.
   File 1 only. */
void Task_PlaceDoorLight(LightAnchorTask *t) {
    AnchorView *v = (AnchorView *)(gPlayers + D_003AEF74[0] * sizeof(AnchorViewSlot));
    AnchorLight l = D_006D7A20;
    s32 id;
    s32 idx;
    AnchorMat *m;
    u8 dir;
    f32 delta[3];
    u8 sub;

    if (D_003AEF74[1] == 0) {
        func_00680CA0(t->record);
        Task_Free(t);
        return;
    }
    switch (t->state) {
    case 0:
        id = Room_FindModelIndex(v->sel) & 0xFF;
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
        func_003404F0(t->pos, t->pos, delta);
        *(Vec3 *)l.pos = *(Vec3 *)t->pos;
        query_floor_height_and_return_class_with_local_scratch_candidate(t->pos, &sub, 0);
        t->record = allocate_lighting_primary_record(&l, sub, 4);
        t->state++;
        break;
    case 1:
        break;
    }
}

/* Sweeps a segment tied to an owner against the room and the characters, ends it at the first hit and records the
   contact.
   File 1 only. */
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
    pull_point_into_positive_xz(&from.x, &to.x);
    if (h->flags & 0x10) {
        if (Grid_ShortenSegment(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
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
    if (Grid_FirstTriangleHit(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
    }
    if (Hit_SweepLine(0.0f, h, &from.x, &to.x, &stop.x) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
        to = stop;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        Eff_SpawnPlayerHitByFloor(h, &hitPoint.x, &point.x, &normal.x, kind2);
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

/* A segment of a character's hit shape with a margin: as SegDef, with the margin before the length. */
typedef struct {
    f32 from[3];        /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 margin;         /* 0x18: how far from the characters the segment counts as touching */
    u16 len;            /* 0x1A */
    u16 bone;           /* 0x1C */
} SegMarginDef;

typedef struct {
    s32 kind;           /* 0x00 */
    SegMarginDef *seg;  /* 0x04 */
} SegMarginHolder;

/* As query_owner_bound_segment_against_scene_and_actor_regions_with_contact_effects_candidate, with the segment's
   margin passed to the test against the characters, and without the debug line.
   File 1 only. */
s32 query_owner_bound_segment_with_actor_region_margin_and_scene_effects_candidate(SegHit *h, SegOwner *o, SegMarginHolder *d, s32 *k, s32 *done) {
    SegMarginDef *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 to;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    Vec3 stop;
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
    pull_point_into_positive_xz(&from.x, &to.x);
    if (h->flags & 0x10) {
        if (Grid_ShortenSegment(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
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
    if (Grid_FirstTriangleHit(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
    }
    if (Hit_SweepLine((f32)(u32)s->margin, h, &from.x, &to.x, &stop.x) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
        to = stop;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        Eff_SpawnPlayerHitByFloor(h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}

/* A cone of a character's hit shape: as SegDef, with its spread before the length. */
typedef struct {
    f32 from[3];        /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 spread;         /* 0x18: how wide it opens at its end */
    u16 len;            /* 0x1A */
    u16 bone;           /* 0x1C */
} SegConeDef;

typedef struct {
    s32 kind;           /* 0x00 */
    SegConeDef *seg;    /* 0x04 */
} SegConeHolder;

s32 Hit_SweepAngle(f32 spread, f32 len, SegHit *h, f32 *from, f32 *dir);

/* As query_owner_bound_segment_with_actor_region_margin_and_scene_effects_candidate for a cone: the room shortens it
   (and narrows it by as much) before the characters inside the cone are tested.
   File 1 only. */
s32 query_owner_bound_angular_contact_volume_with_scene_length_clipping_candidate(SegHit *h, SegOwner *o, SegConeHolder *d, s32 *k, s32 *done) {
    SegConeDef *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 dir;
    Vec3 to;
    Vec3 end;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    f32 len;
    f32 spread;
    s32 kind;
    u8 kind2;
    s32 r = 0;

    if (s->bone == 0xFFFF) {
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)o->mat);
        from.x += o->pos[0];
        from.y += o->pos[1];
        from.z += o->pos[2];
        flvecApplyMat33(&dir.x, s->dir, (f32 *)o->mat);
    } else {
        m = ((f32 **)o->bones)[0x208 + s->bone];
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)m);
        from.x += m[0xC];
        from.y += m[0xD];
        from.z += m[0xE];
        flvecApplyMat33(&dir.x, s->dir, (f32 *)m);
    }
    len = (u32)s->len;
    spread = (u32)s->spread;
    to.x = from.x + dir.x * len;
    to.y = from.y + dir.y * len;
    to.z = from.z + dir.z * len;
    end = to;
    if (h->flags & 0x10) {
        if (Grid_ShortenSegment(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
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
                end = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            } else {
                end = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            }
        }
    }
    if (Grid_FirstTriangleHit(&from.x, &end.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
        len = flvecCalcDistance(&from.x, &to.x);
        spread *= len / (u32)s->len;
    }
    if (Hit_SweepAngle(spread, len, h, &from.x, &dir.x) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        Eff_SpawnPlayerHitByFloor(h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}
/* Makes effect 130 on a character; with mode 2 it makes two more at half size, each a random height (0 to 31) above
   it.
   File 1 only. */
void Effect_Spawn82Cluster(DrawObjFull *o, s32 mode) {
    Obj250L *fx;
    s32 big = mode >= 2;
    f32 p[3];

    fx = Effect_Spawn(NULL, o->pos, 0, 0x82, big, 0x1A193,
            Effect_UpdateSimple);
    if (fx != NULL) {
        fx->unk23E = 0x100;
        fx->scale = big == 1 ? 0.5f : 1.0f;
    }
    if (mode == 2) {
        p[0] = o->pos[0];
        p[2] = o->pos[2];
        p[1] = o->pos[1] + (f32)(random_number(1) & 0xFFFF & 0x1F);
        fx = Effect_Spawn(NULL, p, 0, 0x82, big, 0x1A193, Effect_UpdateSimple);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
        p[1] = o->pos[1] + (f32)(random_number(1) & 0xFFFF & 0x1F);
        fx = Effect_Spawn(NULL, p, 0, 0x82, big, 0x1A193, Effect_UpdateSimple);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
    }
}

/* Runs the function for the character's type: from the offline table when the game is offline and the character has
   a part set, from the normal table otherwise.
   File 1 only. */
void Char_RunHandlerForType(Thing *t) {
    if (is_session_offline() == 1 && t->parts[12] != 0) {
        D_00708290[t->type](t);
        return;
    }
    D_00708230[t->type](t);
}

/* A Task_SlideModelSlotKeyframes task as the job that starts it sees it. */
typedef struct {
    u8 pad0[6];
    u8 slot;            /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;            /* 0x08: 0x63 stops it */
    u8 pad9[0x12 - 9];
    s16 delay;          /* 0x12: frames between its two moves */
} SlideChild;

/* The job's arguments and state at 0x60. */
typedef struct {
    s32 pad0;
    s32 flag;           /* 0x04: the player flag raised while it runs */
    s32 slots;          /* 0x08: the resource id of the first model slot */
    s32 mask;           /* 0x0C: the upper scene render mask bit */
    u32 stop;           /* 0x10: the event flag that stops it */
    SlideChild *children[2]; /* 0x14 */
    u8 started;         /* 0x1C: how many children it started */
    u8 done;            /* 0x1D: how many moves have finished (the children count them) */
} SlideJobArgs;

void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Task_SlideModelSlotKeyframes();
void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 i);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 i);

/* Job: starts two Task_SlideModelSlotKeyframes tasks on the model slots from resource args[2] on, and raises player
   flag args[1] while it runs. When the first moves are done it sets upper scene render mask bit args[3], when the
   second are done it clears it, and after the third it waits and then lowers the flag and ends. Event flag args[4]
   stops it and its tasks early. The wait is 600 or 1200 frames kept in a byte, so it is really 88 or 176.
   File 1 only. */
void Job_SlideModelSlotPair(Job *j) {
    s16 i;
    s16 delay;
    SlideChild *c;
    SlideJobArgs *a;

    a = (SlideJobArgs *)j->args;
    switch (j->step) {
    case 0:
        j->step = 1;
        a->started = 0;
        a->done = 0;
        delay = gOptionsHalfRate[0] != 0 ? 120 : 240;
        for (i = 0; i < 2; i++) {
            if ((c = create_callback_task(j, Task_SlideModelSlotKeyframes)) != NULL) {
                c->slot = resolve_resource_byte_id_table32(a->slots + i);
                c->delay = delay;
                a->children[i] = c;
                a->started++;
            } else {
                a->children[i] = NULL;
            }
        }
        PlayerFlag_Put(a->flag, 1, j->player);
        j->unk3 = 6;
        return;
    case 1:
        if (a->done == a->started) {
            j->step = 2;
            set_indexed_upper_scene_render_mask_bit_candidate(a->mask);
            for (i = 0; i < 2; i++) {
                if (a->children[i] == NULL) {
                    a->done++;
                }
            }
        }
        break;
    case 2:
        if (a->done == a->started * 2) {
            j->step = 3;
            clear_indexed_upper_scene_render_mask_bit_candidate(a->mask);
            for (i = 0; i < 2; i++) {
                if (a->children[i] == NULL) {
                    a->done++;
                }
            }
        }
        break;
    case 3:
        if (a->done >= a->started * 3) {
            j->step = 4;
            j->unk7[2] = gOptionsHalfRate[0] != 0 ? 600 : 1200;
        }
        break;
    case 4:
        if (*(s8 *)&j->unk7[2] == 0) {
            j->step = 5;
        }
        (*(s8 *)&j->unk7[2])--;
        break;
    case 5:
        PlayerFlag_Put(a->flag, 0, j->player);
        Job_Clear(j);
        return;
    case 6:
        clear_indexed_upper_scene_render_mask_bit_candidate(a->mask);
        PlayerFlag_Put(a->flag, 0, j->player);
        Job_Clear(j);
        return;
    }
    if (((u32 *)&D_0048AC10)[a->stop >> 5] & (1 << (a->stop & 0x1F))) {
        clear_indexed_upper_scene_render_mask_bit_candidate(a->mask);
        PlayerFlag_Put(a->flag, 0, j->player);
        for (i = 0; i < 2; i++) {
            if (a->children[i] != NULL) {
                a->children[i]->step = 0x63;
                a->children[i] = NULL;
            }
        }
        Job_Clear(j);
    }
}

/* The seven-stop lift's table: each stop's room, its kind-1 zone and its first room model. */
typedef struct {
    u16 room;           /* 0x00 */
    u16 zone;           /* 0x02 */
    u16 model;          /* 0x04 */
} LiftStop;

/* The menu job of the seven-stop lift. args[0] is the stop whose room models are dimmed, args[1] the event flag set
   when it is cancelled, args[2] the player flag set when it goes. */
typedef struct {
    u8 pad0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    s8 next;            /* 0x05: the step that step 2 goes to */
    u8 pad6[6];
    s16 cursor;         /* 0x0C: the cursor, and the frames the first message has been up */
    s16 count;          /* 0x0E: how many stops are offered (the cursor's last place is cancel) */
    s16 room;           /* 0x10: the room it started in; it ends when that changes */
    u8 pad12[0x60 - 0x12];
    s32 args[3];        /* 0x60 */
    u8 pad6C[0x74 - 0x6C];
    u8 stops[7];        /* 0x74: the offered entries of D_007082F0 */
    u8 pad7B[0x100 - 0x7B];
    u8 player;          /* 0x100 */
} Lift7MenuJob;

extern LiftStop D_007082F0[7];
extern u8 D_23B360[8];              /* the notification of each lift */
extern u8 D_23B368[8];              /* the message of each stop, then of cancel */
extern u16 gOptionsRoom[];
extern u8 D_0048C019[];
extern u32 D_48AC10[];              /* the player flags */
extern u32 D_003063E8[];            /* the pad buttons held */
extern volatile u32 D_003063F8[];   /* the pad buttons that repeat (read again after each use) */
extern s32 D_0048C020[];
extern s16 D_003AEF56[];
extern char D_0070E0C0[];           /* "<p1>" */
void close_status_menu(void);
void Actor_QueueReaction(void *o, u8 code);
void *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void set_actor_xyz_and_clear_delta(void *ch, f32 *pos);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void reset_all_128_model_slot_style_words_to_minus_one(void);
void set_remapped_model_slot_style_word(u8 slot, u32 word);
char *get_interaction_prompt_string(s32 id);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void play_bank_sound_default(s32 id, s32 a);
int sprintf(char *, const char *, ...);
u32 strlen(const char *s);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(char **lines, u16 color, u8 n, s32 x, s32 y);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(void *proxy);
void clear_actor_flag_200000_candidate(void *o);
void EvFlag_Set(u32 n);

/* the first model is read through a cast: as a member it would fold into the address */
#define LIFT7_MODEL(k) (*(u16 *)((u8 *)D_007082F0 + (k) * 6 + 4))
#define LIFT7_FLAG(n) ((1 << ((n) & 0x1F)) & D_48AC10[(n) >> 5])
/* The menu of the seven-stop lift, the same as Job_RunLiftMenu with seven stops (player flags 0x10 to 0x16): it ends
   at once if the room has changed since it started.
   File 1 only. */
void Job_RunSevenStopLiftMenu(Lift7MenuJob *j) {
    DrawObjFull *p = &((DrawObjFull *)gPlayers)[gGamePlayerNo[0]];
    s32 i;
    s32 k;
    s32 n;
    s32 old;
    char *s;
    char *d;
    char *lines[1];
    char buf[0x5C];
    u8 *z;

    D_0048C019[0] = 7;
    if (j->step != 0 && j->room != gOptionsRoom[0]) {
        Job_Clear((Job *)j);
        return;
    }
    switch (j->step) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (gOptionsRoom[0] == D_007082F0[i].room) {
                break;
            }
        }
        close_status_menu();
        z = find_linked_interaction_proxy_kind_one_by_id_candidate(D_007082F0[i].zone);
        set_actor_xyz_and_clear_delta(p, (f32 *)(z + 0x4C));
        Actor_QueueReaction(p, 0x29);
        publish_selected_notification_ID_duration_and_active_record_candidate(D_23B360[j->args[0]], 0xFFFE);
        j->step = 1;
        j->next = 3;
        j->cursor = 0;
        j->count = 0;
        j->room = gOptionsRoom[0];
        j->unk3 = 8;
        reset_all_128_model_slot_style_words_to_minus_one();
        for (i = 0; i < 7; i++) {
            if (LIFT7_FLAG(i + 0x10)) {
                if (gOptionsRoom[0] != D_007082F0[i].room) {
                    j->stops[j->count] = i;
                    j->count++;
                }
            } else {
                set_remapped_model_slot_style_word(i + LIFT7_MODEL(j->args[0]), 0xFF808080);
            }
        }
    case 1:
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, get_interaction_prompt_string(0xE));
        j->cursor++;
        if (!(D_003063E8[0] & 0xF) || j->cursor > 30) {
            j->step = j->next = 3;
            j->cursor = 0;
        }
        break;
    case 3:
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, get_interaction_prompt_string(0xE));
        old = j->cursor;
        if (D_003063F8[0] & 4) {
            j->cursor = old - 1;
        }
        if (D_003063F8[0] & 8) {
            j->cursor++;
        }
        if (j->cursor != old) {
            play_bank_sound_default(0xB, 0);
        }
        j->cursor = j->cursor < 0 ? 0 : (j->cursor > j->count ? j->count : j->cursor);
        if (D_0048C020[0] & 0x20) {
            if (j->cursor == j->count) {
                j->step = j->next = 5;
            } else {
                j->step = j->next = 4;
            }
        } else if (D_0048C020[0] & 0x10) {
            j->step = j->next = 5;
        }
        d = buf;
        sprintf(d, D_0070E0C0);
        strlen(d);
        for (i = 0; i < j->count + 1; i++) {
            if (i == j->count) {
                s = get_interaction_prompt_string(D_23B368[7]);
            } else {
                s = get_interaction_prompt_string(D_23B368[j->stops[i]]);
            }
            n = strlen(s);
            for (k = 0; k < n; k++) {
                *d++ = *s++;
                if (j->cursor == i && k == 2) {
                    d[-1] = '1';
                }
            }
        }
        *d = 0;
        lines[0] = buf;
        display_at_most_two_resource_pointer_lines_at_coordinates_candidate(lines, 1, 1, 0x50, 0x198);
        return;
    case 4:
        for (i = 0; i < 7; i++) {
            if (gOptionsRoom[0] == D_007082F0[i].room) {
                break;
            }
        }
        z = find_linked_interaction_proxy_kind_one_by_id_candidate(D_007082F0[i].zone);
        *(s32 *)(z + 0x44) = D_007082F0[j->stops[j->cursor]].room;
        *(s32 *)(z + 0x48) = D_007082F0[j->stops[j->cursor]].zone;
        *(DrawObjFull **)(z + 0x34) = p;
        z[0x3E] = z[0x31];
        PlayerFlag_Put(j->args[2], 1, j->player);
        dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
        request_bank2_sound_remapped(NULL, 0x87);
        j->step = j->next = 7;
        break;
    case 5:
        for (i = 0; i < 7; i++) {
            if (gOptionsRoom[0] == D_007082F0[i].room) {
                break;
            }
        }
        z = find_linked_interaction_proxy_kind_one_by_id_candidate(D_007082F0[i].zone);
        p->rot[1] = p->standHeading = *(s32 *)(z + 0x58);
        *(Vec3 *)p->standPos = *(Vec3 *)(z + 0x4C);
        p->walkOn = (f32)*(u32 *)(z + 0x70);
        p->unkAEA = 0;
        Actor_QueueReaction(p, 0x1D);
        clear_actor_flag_200000_candidate(p);
        D_003AEF56[0] = 0;
        EvFlag_Set(j->args[1]);
        j->step = j->next = 6;
        break;
    case 6:
        if (p->act[0] != 1 || p->act[1] != 0x61) {
            Job_Clear((Job *)j);
        }
        break;
    case 7:
        break;
    case 8:
        j->step = 2;
        j->unk3 = 8;
        break;
    case 2:
        j->step = j->next;
        if (j->next == 3) {
            publish_selected_notification_ID_duration_and_active_record_candidate(D_23B360[j->args[0]], 0xFFFE);
            reset_all_128_model_slot_style_words_to_minus_one();
            for (i = 0; i < 7; i++) {
                if (!LIFT7_FLAG(i + 0x10)) {
                    set_remapped_model_slot_style_word(i + LIFT7_MODEL(j->args[0]), 0xFF808080);
                }
            }
        }
        if (j->next != 6) {
            Actor_QueueReaction(p, 0x29);
        }
        break;
    }
}

/* The job's view used by Job_WatchRoomCounterAlarm: args[0] the event flag it raises, args[3] and args[4] the room counter it
   watches, the counter's last value at 0x1A. */
typedef struct {
    u8 pad0[4];
    s8 step;
    u8 pad5[0x1A - 5];
    s16 last;
} CounterJob;

typedef struct {
    s32 flag;
    s32 seen;
    s32 pad8;
    s32 row;
    s32 col;
    u8 pad14[0x29 - 0x14];
    u8 done;
} CounterArgs;

extern s16 gRoomCounters[0x80][0x18];
extern u32 gEventFlags[];
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *j);

extern u32 D_0023BE14;
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 count_matching_resource_contents_across_actor_four_and_thirty_two_slot_banks_candidate(DrawObjFull *o, u16 code);
s32 test_mode_selected_active_actor_ba4_flag_one_thousand_candidate(void);
#define PLAYERS ((DrawObjFull *)gPlayers)
extern s8 D_00477968[][CHARACTER_SIZE]; /* gPlayers[0].character */

/* Job: counts our player's items 0x138. With player flag 0x1000 it raises player flag 0x40 for none or 0x41 for any;
   otherwise 0x40 for one and 0x41 for two or more, and for none it raises 0x43 to 0x46 when both characters of our
   character's pair are here and active, or 0x42 when not. Then it raises event flag 0x9E and ends.
   File 1 only. */
void Job_PutFlagsByItemCountAndPair(Job *j) {
    s32 here[8];
    s8 n;
    s16 i;
    s8 who;

    for (i = 0; i < 8; i++) {
        here[i] = 0;
    }
    n = count_matching_resource_contents_across_actor_four_and_thirty_two_slot_banks_candidate(&PLAYERS[gGamePlayerNo[0]], 0x138);
    if (test_mode_selected_active_actor_ba4_flag_one_thousand_candidate() == 1) {
        if (n == 0) {
            PlayerFlag_Put(0x40, 1, j->player);
        } else {
            PlayerFlag_Put(0x41, 1, j->player);
        }
    } else {
        if (n == 1) {
            PlayerFlag_Put(0x40, 1, j->player);
        }
        if (n >= 2) {
            PlayerFlag_Put(0x41, 1, j->player);
        }
        if (n == 0) {
            for (i = 0; i < D_0023BE14; i++) {
                if ((PLAYERS[i].status & 0x5E0) || PLAYERS[i].active == 0) {
                    here[PLAYERS[i].character] = 0;
                } else {
                    here[PLAYERS[i].character] = 1;
                }
            }
            /* match: the original reads the character through its own symbol at gPlayers[0].character. */
            if (is_session_offline() == 1) {
                who = D_00477968[0][0];
            } else {
                who = D_00477968[gGamePlayerNo[0]][0];
            }
            switch (who) {
            case 0:
            case 2:
                if (here[0] && here[2]) {
                    PlayerFlag_Put(0x45, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            case 1:
            case 4:
                if (here[1] && here[4]) {
                    PlayerFlag_Put(0x44, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            case 5:
            case 6:
                if (here[5] && here[6]) {
                    PlayerFlag_Put(0x46, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            case 3:
            case 7:
                if (here[3] && here[7]) {
                    PlayerFlag_Put(0x43, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            }
        }
    }
    EvFlag_PutAsOurs(0x9E, 1);
    Job_Clear(j);
}

/* Job: watches room counter gRoomCounters[row][col]. Each change plays sound 0xCB; when it first drops to 0xA0 or
   below it raises event flag 0xA0, at 0x50 or below 0xA1, and at 0 flag 0xA2 (each with sound 0xCC), after which
   the job ends.
   File 1 only. */
void Job_WatchRoomCounterAlarm(CounterJob *j) {
    CounterArgs *a = (CounterArgs *)((u8 *)j + 0x60);
    s16 v;

    switch (j->step) {
    case 0:
        j->step++;
        a->done = 0;
        a->seen = gRoomCounters[a->row][a->col];
        j->last = gRoomCounters[a->row][a->col];
        break;
    case 1:
        v = gRoomCounters[a->row][a->col];
        if (j->last != v) {
            request_bank2_sound_remapped(NULL, 0xCB);
        }
        if (v <= 0) {
            j->step++;
            a->flag = 0xA2;
            EvFlag_PutAsOurs(a->flag, 1);
            request_bank2_sound_remapped(NULL, 0xCC);
            break;
        }
        if (v <= 0x50) {
            if (!(gEventFlags[0xA1 >> 5] & (1 << (0xA1 & 0x1F)))) {
                a->flag = 0xA1;
                EvFlag_PutAsOurs(a->flag, 1);
                request_bank2_sound_remapped(NULL, 0xCC);
            }
        } else if (v <= 0xA0) {
            if (!(gEventFlags[0xA0 >> 5] & (1 << (0xA0 & 0x1F)))) {
                a->flag = 0xA0;
                EvFlag_PutAsOurs(a->flag, 1);
                request_bank2_sound_remapped(NULL, 0xCC);
            }
        }
        j->last = gRoomCounters[a->row][a->col];
        break;
    case 2:
        Job_Clear((Job *)j);
        break;
    }
}

/* Spawns an effect at a table spot for each of the job's five numbers that is set (1 based), plays sound 165 and
   ends the job.
   File 1 only. */
void Job_SpawnEffectListThenSound(Job *j) {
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

/* A key of the curves the swung item follows: its value and the frame it is reached on (-1 ends the curve). */
typedef struct {
    f32 value;
    s32 frame;
} SwingKey;

/* The task of an item swung in the hand: its step, its frame and key on the curves, the character, the item and
   where it hangs. */
typedef struct {
    u8 pad0[8];
    u8 step;            /* 0x08 */
    u8 pad9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    u8 pad10[0x28 - 0x10];
    DrawObjFull *owner; /* 0x28 */
    ItemObj *item;      /* 0x2C */
    u8 pad30[0x70 - 0x30];
    f32 at[3];          /* 0x70 */
} SwingItemTask;

extern SwingKey *D_0023A910[2];
extern Vec3 D_006D79B0;
extern f32 D_00239D30;
void ItemObj_Free(void *o);

/* Callback task of a motion of character 2 (action 1, step 0xB6 or 0x40, motion 0x125): creates item object 0x193 at
   an offset turned to the character's facing, then moves it each frame (twice at the half rate) along two key curves,
   one for its turn about X and one for its height, showing it from frame 0x62; frees it and itself at the end or
   when the motion stops.
   File 1 only. */
void Task_MoveItemAlongKeyCurves(SwingItemTask *task) {
    DrawObjFull *owner;
    s32 n;
    ItemObj *item;
    s32 j;
    SwingKey *k;
    f32 v[2];
    Vec3 ofs;
    f32 *y;

    item = task->item;
    owner = task->owner;

    if (owner->act[0] != 1 || (owner->act[1] != 0xB6 && owner->act[1] != 0x40) || FIELD(owner, u16, 0x212) != 0x125) {
        task->step = 0xFF;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->key = 0;
        task->frame = 0;
        task->item = (ItemObj *)ItemObj_New(0x193, 0);
        if (task->item == NULL) {
            task->step = 0xFF;
            return;
        }
        ofs = D_006D79B0;
        flvecRotY(&ofs, D_00239D30 * (f32)(s32)(u16)owner->rot[1] / 65536.0f);
        func_003404F0(task->at, owner->pos, &ofs.x);
        item = task->item;
        item->flags |= 0x80000000;
        /* fall through */
    case 1:
        for (n = 0, y = &v[1]; n < gOptionsHalfRate[0] + 1; n++) {
            if (task->frame == 0x62) {
                item->flags &= ~0x80000000;
            }
            for (j = 0; j < 2; j++) {
                k = &D_0023A910[j][task->key];
                v[j] = (k[1].value - k[0].value) * (f32)(task->frame - k[0].frame) / (f32)(k[1].frame - k[0].frame) - -k[0].value;
            }
            task->frame++;
            if (k[1].frame <= task->frame) {
                k++;
                task->key++;
            }
            if (k[1].frame < 0) {
                task->step++;
            }
            flmatInit(item->mat);
            flmatRotX33(item->mat, v[0]);
            item->pos[0] = task->at[0];
            item->pos[1] = task->at[1] + *y;
            item->pos[2] = task->at[2];
        }
        break;
    default:
        if (task->item != NULL) {
            ItemObj_Free(task->item);
        }
        Task_Free(task);
        break;
    }
}

extern u8 Job_BlinkModelPairs[];
extern u8 Job_ClearViaTableEntry[];
extern u8 Job_MoveRoomLift[];
extern u8 Job_PickOneOfTwoModels[];
extern u8 Job_PlaySoundWhenFlagSet[];
extern u8 Job_RunLightPuzzle[];
extern u8 Job_RunThreePieces[];
extern u8 Job_SpawnEffectTripleList[];
extern u8 Job_SpawnShotEffectAndLight[];
extern u8 Job_StepPairVerticalCurve[];
extern u8 Job_TurnRoomModelsAndBack[];
extern u8 Task_RunCodeEntryWithHint[];
extern u8 Zone_StartKind1ForPlayer[];
extern u8 signal_category_nine_variant[];
extern u8 spawn_job_effects[];
extern u8 tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate[];

Vec3 D_006D79B0 = {
    7.0f, 149.0f, 40.0f,
};

f32 D_006D79F0[4][3] = {
    { 73.0f, 170.0f, 133.0f },
    { -73.0f, 170.0f, 133.0f },
    { 73.0f, 170.0f, -133.0f },
    { -73.0f, 170.0f, -133.0f },
};

AnchorLight D_006D7A20 = {
    { 0.35f, 0.35f, 0.35f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    0.005f,
    250.0f,
};

void (*D_00708230[24])(Enemy *) = {
    (void (*)(Enemy *))Job_SlideModelSlotPair, (void (*)(Enemy *))Job_RunSevenStopLiftMenu,
    (void (*)(Enemy *))Job_ClearViaTableEntry, (void (*)(Enemy *))Job_BlinkModelPairs,
    (void (*)(Enemy *))Job_RunLightPuzzle, (void (*)(Enemy *))Job_MoveRoomLift,
    (void (*)(Enemy *))Zone_StartKind1ForPlayer, (void (*)(Enemy *))Job_SpawnEffectTripleList,
    (void (*)(Enemy *))Task_RunCodeEntryWithHint, (void (*)(Enemy *))signal_category_nine_variant,
    (void (*)(Enemy *))Job_RunThreePieces, (void (*)(Enemy *))Job_StepPairVerticalCurve,
    (void (*)(Enemy *))tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate,
    (void (*)(Enemy *))Job_PickOneOfTwoModels, (void (*)(Enemy *))Job_SpawnShotEffectAndLight,
    (void (*)(Enemy *))Job_TurnRoomModelsAndBack, (void (*)(Enemy *))Job_PutFlagsByItemCountAndPair,
    (void (*)(Enemy *))Job_WatchRoomCounterAlarm, (void (*)(Enemy *))Job_SpawnEffectListThenSound,
    (void (*)(Enemy *))spawn_job_effects, (void (*)(Enemy *))Job_PlaySoundWhenFlagSet, (void (*)(Enemy *))Job_Clear,
    NULL, NULL,
};

LiftStop D_007082F0[7] = {
    { 36, 0, 2 },
    { 36, 0, 2 },
    { 76, 0, 3 },
    { 36, 0, 2 },
    { 78, 0, 7 },
    { 36, 0, 2 },
    { 94, 0, 2 },
};
