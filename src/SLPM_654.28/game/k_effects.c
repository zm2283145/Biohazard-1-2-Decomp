/* GAME.BIN (File 1): per-frame effect tasks. */

#include "common.h"
#include "gamedecl.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "model.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step;                /* 0x008 */
    u8 pad09[0x28 - 0x9];
    s32 owner;              /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3];           /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed;          /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity;            /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY;             /* 0x170 */
} FallingPose;

extern f32 D_00239D50;          /* the fall acceleration */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void attach_contact_descriptor_from_three_banks_to_owner_packet(void *o, s32 a, s32 b);
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o);
void construct_actor_bone_offset_resource65_with_callback57fd50_candidate(void *o);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *o);
void request_spatial_actor_sound_bank12(s32 owner, s32 sound, s32 a);
void flmatInit(f32 *m, ...);

/* Per-frame task of a falling-pose effect: the first step starts the fall (speed -2 and the floor height under it); the second
   moves it forward by 1.5 times its facing, drops it by the fall speed and, when it reaches the floor, lands it,
   marks it done, frees its pose work and plays the landing sound of its owner. */
void advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 1;
        e->fallSpeed = -2.0f;
        e->gravity = D_00239D50;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        attach_contact_descriptor_from_three_banks_to_owner_packet(e, 3, 1);
        request_actor_bone_offset_child_resource64_with_callback580230_candidate(e);
        construct_actor_bone_offset_resource65_with_callback57fd50_candidate(e);
        break;
    case 1:
        func_00340210(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* The parts of a moving thing that the step uses. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    u8 padC[0x38 - 0xC];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x50 */
    s16 rot[3];         /* 0x90 */
    u8 pad96[0xD8 - 0x96];
    f32 velocity[3];    /* 0xD8 */
    f32 push[3];        /* 0xE4 */
} StepView;


Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_005BA250(Obj250L *fx);
void update_effect_with_random_yaw(Obj250L *e);


f32 flvecCalcDistance(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
void flvecNormalize(f32 *v);


void flmatGetTrans(f32 *out, const f32 *m);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, f32 *pos);

extern Vec3 D_006D54F8;
void update_camera_adjusted_effect(Obj250L *e);

/* Starts a child render effect at the offset D_006D54F8 turned by its target's yaw and carried by one of the target's
   bone matrices (bone 14, or 21 when the target's variant entry is not 1). */
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o) {
    Vec3 off;
    f32 pos[3];
    f32 rot[16];
    Thing *t;
    s32 bone;

    off = D_006D54F8;
    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = D_00357500[t->kind].defs;
        flmatInit(rot, &off, &D_006D54F8);
        func_00340210(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)(t->model->unk820 + bone * 4));
        flmatGetTrans(pos, *(f32 **)(t->model->unk820 + bone * 4));
        func_003404F0(pos, pos, (f32 *)&off);
        create_child_render_work_and_optional_parent_matrix_candidate((Mat44 *)rot, pos, 0, 0x64, 0, 0x1A193, update_camera_adjusted_effect);
    }
}

/* Plays the effect's start sound once, then casts a segment 30 units down from pos onto the floor; on the first hit it
   marks the effect and starts the splash child where the segment ended. */
void func_00547E10(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->unk10 == 0) {
        request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(actor, e->unk12, pos);
    }
    if (e->unk8[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->unk50);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->unk8[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->unk8[2] = 1;
        }
    }
}

void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *fx, f32 a, f32 b, f32 c);
void update_sampled_effect_fade_out(Obj250L *e);
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;

/* The tint scale of a marker effect, which Obj250L does not name. */
typedef struct {
    u8 pad0[0xA8];
    f32 tint;               /* 0x0A8 */
} TintedEffect;

/* A pose effect that copies the position and matrix of a linked item thing each frame. */
typedef struct LinkedPose {
    s8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02;
    u8 item;               /* 0x003: the linked item's slot */
    u8 pad04[4];
    u8 step;                /* 0x008 */
    u8 pad09[0x12 - 0x9];
    s16 done;               /* 0x012 */
    u8 pad14[0x28 - 0x14];
    u8 *owner;              /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    Vec3 pos;               /* 0x038 */
    u8 pad44[0x50 - 0x44];
    Mat44 mat;              /* 0x050 */
    u8 pad90[0x115 - 0x90];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x13F - 0x116];
    u8 stop;                /* 0x13F */
} LinkedPose;

typedef struct {
    u8 pad[0x1C0];
    Mat44 mat;              /* 0x1C0 */
    Vec3 muzzle;            /* 0x200 */
} LinkedItemThing;

typedef struct {
    LinkedItemThing *thing;
    u8 pad[0x3C - 4];
} LinkedItemRef;

extern LinkedItemRef D_3967EC[];

/* Per-frame task: copies the linked item's muzzle position and matrix until the item is gone or its owner's
   flag 1 is set, then marks the effect done and clears that flag. */
void follow_linked_resource_pose_until_contact_loss_or_owner_stop_flag(LinkedPose *e) {
    u8 *owner = e->owner;
    LinkedItemThing *t;

    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 0;
    case 1:
        if (e->stop != 0 || (t = D_3967EC[e->item].thing) == 0 || (owner[0x115] & 1)) {
            e->step++;
            e->flags115 |= 1;
            e->done = 1;
            owner[0x115] &= 0xFE;
            return;
        }
        e->pos = t->muzzle;
        e->mat = D_3967EC[e->item].thing->mat;
        break;
    }
}



/* A character's model: the joint matrices. */
typedef struct JointModel {
    u8 pad00[0x820];
    f32 *joint[32];         /* 0x820 */
} JointModel;

/* The parts of a character that a joint-following effect reads. */
typedef struct JointOwner {
    u8 pad00[0x34];
    JointModel *model;      /* 0x034 */
    f32 pos[3];             /* 0x038 */
    u8 pad44[0xB98 - 0x44];
    u8 variant;             /* 0xB98 */
} JointOwner;

extern u16 D_003065AC[];
extern u32 D_0048BFA0[];
extern f32 D_006D5720[];
u16 func_005445D0(f32 *p);
void update_sampled_effect(Obj250L *e);

/* Per-frame task of an effect that exists only while the current room is admitted: it follows a joint of its character,
   lifted by a height from a table, and is then updated as a sampled effect. */
void update_region_admitted_effect_from_character_joint_with_table_height_offset(Obj250L *e);
#ifdef NON_MATCHING   /* 3 words: the character's model pointer is loaded into v0 and the joint offset shift goes into v1; ours swaps those two registers */
void update_region_admitted_effect_from_character_joint_with_table_height_offset(Obj250L *e) {
    f32 t[4];
    u32 *p;
    u32 word;
    s32 bit;
    JointOwner *c;

    c = e->target;
    word = (u32)D_003065AC[0] >> 5;
    bit = D_003065AC[0] % 32;

    p = &D_0048BFA0[word];
    if (!(*p & (1 << bit))) {
        return;
    }
    if ((u32)((func_005445D0(c->pos) >> 8) - 0x43) >= 2) {
        return;
    }
    switch (e->unk5) {
    case 0:
        bit = 0x15;
        word = c->variant * 2;
        break;
    case 1:
        bit = 0xD;
        word = c->variant * 2 + 1;
        break;
    case 2:
        bit = 0x11;
        word = c->variant * 2 + 1;
        break;
    }
    flmatGetTrans(&t[0], c->model->joint[bit]);
    t[1] += D_006D5720[word];
    e->ofs[0] = t[0];
    e->ofs[1] = t[1];
    e->ofs[2] = t[2];
    update_sampled_effect(e);
}
#endif
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);

/* Tells whether the action may move on: in step 2 or 5 a press of control 0x20 picks the next step (3 or 6 inside the
   animation's frame window, 10 or 11 outside it); otherwise the actor may break off when it is idle in a zone or when a
   control in mask 0x440 is pressed and its policy allows it. */
s32 select_animation_window_followup_phase_before_narrow_control_interrupt(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    switch (o->act[2]) {
    case 2:
        if (o->unkBCA[3] == 1 && (o->ctrl.pressed & 0x20)) {
            if (!(o->unk1E4 < 14.0f) && o->unk1E4 <= 26.0f) {
                o->act[2] = 3;
                return 1;
            }
            o->act[2] = 10;
            return 1;
        }
        break;
    case 5:
        if (o->ctrl.pressed & 0x20) {
            if (!(o->unk1E4 < 12.0f) && o->unk1E4 <= 24.0f) {
                o->act[2] = 6;
                return 1;
            }
            o->act[2] = 11;
            return 1;
        }
        break;
    }
    if (o->unkCE2 & 0x80) {
        if (!(o->ctrl.cur & 0x440)) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
            return 1;
        }
    }
    return 0;
}

/* A 4x4 matrix as 16 words. */
typedef struct AnchorMtx {
    s32 w[16];
} AnchorMtx;

/* The model bank of a source actor. */
typedef struct AnchorSrcBank {
    u8 pad00[0x870];
    AnchorMtx *mtx;         /* 0x870: the pose matrix */
} AnchorSrcBank;

/* The model bank of an owner: one destination matrix pointer per job slot. */
typedef struct AnchorBank {
    u8 pad00[0x81C];
    AnchorMtx *dst[1];      /* 0x81C: indexed by the job's slot */
} AnchorBank;

/* The actor whose pose is copied. */
typedef struct AnchorSrc {
    u8 pad00[0x34];
    AnchorSrcBank *bank;    /* 0x034 */
    u8 pad38[0x92 - 0x38];
    u16 yaw;                /* 0x092 */
    u8 pad94[0xB4 - 0x94];
    f32 push[3];            /* 0x0B4 */
} AnchorSrc;

typedef struct AnchorOwner {
    u8 pad00[0x24];
    AnchorSrc *src;         /* 0x024 */
    u8 pad28[0x34 - 0x28];
    AnchorBank *bank;       /* 0x034 */
    u8 pad38[0xF7 - 0x38];
    s8 flagF7;              /* 0x0F7 */
    u8 padF8[0x1E4 - 0xF8];
    f32 frame;              /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 state;              /* 0x1F2 */
    u8 pad1F4[0xD32 - 0x1F4];
    s8 done;                /* 0xD32 */
} AnchorOwner;

typedef struct AnchorJob {
    u8 pad00[3];
    u8 slot;                /* 0x03 */
    u8 pad04[4];
    u8 step;                /* 0x08 */
    u8 pad09[0x24 - 0x9];
    AnchorSrc *src;         /* 0x24 */
    AnchorOwner *owner;     /* 0x28 */
} AnchorJob;

extern Vec3 D_006D5490;
extern f32 D_00239E18;      /* 2 pi */
void flmatScale33(f32 s, f32 *m);

/* Copies the source actor's pose matrix into the owner's two matrix slots, scaling the first by a factor that follows the
   owner's animation frame, then offsets the second by the source's push turned to its yaw. */
void task_copy_anchor_matrices_and_apply_motion_window_scale_for_f7_candidate(AnchorJob *job) {
    Vec3 off = D_006D5490;
    AnchorOwner *o = job->owner;
    AnchorSrc *src = job->src;
    f32 scale = 1.0f;
    f32 *m;
    u16 state;
    f32 frame;

    if (o->state != 0x15E && o->state != 0x15F) {
        job->step = 0xFF;
    }
    switch (job->step) {
    case 0:
        job->step++;
        o->flagF7 = 1;
        src = o->src;
        job->src = src;
    case 1:
        *o->bank->dst[job->slot + 1] = *src->bank->mtx;
        state = o->state;
        frame = o->frame;
        if (state == 0x15E && frame < 24.0f) {
            if (frame < 18.0f) {
                job->step = 0xFF;
                return;
            }
            if (frame <= 22.0f) {
                scale = 0.375f * (frame - 18.0f);
            } else {
                scale = 1.5f + -0.25f * (frame - 22.0f);
            }
        } else if (state == 0x15F && !(frame <= 4.0f)) {
            if (frame <= 6.0f) {
                scale = 1.0f + 0.25f * (frame - 4.0f);
            } else if (frame <= 10.0f) {
                scale = 1.5f + -0.375f * (frame - 6.0f);
            } else {
                job->step = 0xFF;
                return;
            }
        }
        if (scale != 1.0f) {
            flmatScale33(scale, (f32 *)o->bank->dst[job->slot + 1]);
        }
        *o->bank->dst[job->slot] = *src->bank->mtx;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)src->yaw / 65536.0f);
        m = (f32 *)o->bank->dst[job->slot];
        m[12] += off.x * src->push[0];
        m = (f32 *)o->bank->dst[job->slot];
        m[13] += off.y * src->push[1];
        m = (f32 *)o->bank->dst[job->slot];
        m[14] += off.z * src->push[2];
        if (o->done != 0) {
            job->step = 0xFF;
        }
        break;
    default:
        o->done = 1;
        o->flagF7 = 0;
        func_005436F0(job);
        break;
    }
}

#include "shot.h"

typedef struct {
    s16 v[4];
} Rot4;

Shot *func_00551E30(s32 last);
void Shot_Update(Shot *s);
extern s8 D_006D56A0[][5];
extern s8 D_006D56A1[][5];
extern s8 D_006D56A2[][5];
extern u16 D_003065AC[];
extern s16 D_0023BDA4;
extern u8 D_00341EB0[];

/* Creates a shot of weapon `item` for an actor in the current room, flying by the given matrix, position and angles for 180 frames. */
void func_005524F0(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

    if (owner->unk1E2 == D_003065AC[0] && (s = func_00551E30(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56A0[(u8)item][0];
        s->kind += 6;
        s->weapon = weapon;
        s->unk30 = D_006D56A1[(u8)item][0];
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->owner2 = owner;
        s->unk31 = 0x40 - D_0023BDA4;
        s->life = 0xB4;
        *(Vec3 *)s->pos = *(Vec3 *)pos;
        *(Rot4 *)s->rot = *(Rot4 *)rot;
        s->mtx = *(Mat44 *)matrix;
        s->unkC4 = 0;
        s->unkC0 = 0;
        s->unkC8 = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006D56A2[(u8)item][0], 1);
    }
}

typedef struct WalkPose {
    u8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step;                /* 0x008 */
    u8 pad09[0xC - 0x9];
    s16 timer;              /* 0x00C */
    u8 pad0E[0x24 - 0xE];
    struct WalkPose *follow; /* 0x024 */
    u8 pad28[0x38 - 0x28];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x170 - 0x44];
    f32 floorY;             /* 0x170 */
} WalkPose;

extern Vec3 D_006D5638;
extern Vec3 D_006D5648;
Obj250L *construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(void *target, s32 b);
/* Per-frame task: the first step makes the secondary follow work (or frees the effect when none can be made) and sets
   its timer; then it moves by the fixed offset, drops to the floor, places the follow work and counts down. */
void create_secondary_follow_work_then_walk_pose_on_floor_with_fixed_offset(WalkPose *e) {
    Vec3 a = D_006D5638;
    Vec3 b = D_006D5648;
    WalkPose *follow = e->follow;
    u8 kind;
    Obj250L *work;

    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 0;
        work = construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(e, 0);
        if (work == NULL) {
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
            break;
        }
        e->follow = (WalkPose *)work;
        e->timer = 0x4B0;
        break;
    case 1:
        func_003404F0(e->pos, e->pos, &a.x);
        e->pos[1] = e->floorY =Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        func_003404F0(follow->pos, e->pos, &b.x);
        if (--e->timer < 0) {
            e->step++;
        }
        break;
    }
}


/* Creates a shot of weapon `item` in the owner's current room, from a position, matrix and four turn angles, with a kind and a second byte of its own; no contact descriptor is attached. */
void construct_room_local_pose_work_from_preset_without_initial_descriptor_attachment(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

    if (owner->unk1E2 == D_003065AC[0]) {
        if ((s = func_00551E30(1)) != NULL) {
            s->active = 1;
            s->type = 9;
            s->item = item;
            s->kind = D_006D56A0[(u8)item][0];
            s->kind += 6;
            s->weapon = weapon;
            s->unk30 = D_006D56A1[(u8)item][0];
            s->update = Shot_Update;
            s->draw = D_00341EB0;
            s->owner = owner;
            s->owner2 = owner;
            s->unk31 = 0x40 - D_0023BDA4;
            s->life = 180;
            *(Vec3 *)s->pos = *(Vec3 *)pos;
            *(Rot4 *)s->rot = *(Rot4 *)rot;
            s->mtx = *(Mat44 *)matrix;
            s->unkC4 = 0;
            s->unkC0 = 0;
            s->unkC8 = 0;
        }
    }
}
