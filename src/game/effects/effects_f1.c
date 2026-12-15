/* FILE 1 ONLY | game > effects > effects_f1.c */
/* Effects: releasing them, starting a spinning particle, placing one at a character and the effect that follows its
   owner in some rooms. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"

/* A spinning particle, as its start sets it up (an Obj250L). */
typedef struct {
    u8 pad0[1];
    u8 visible;         /* 0x001 */
    u8 pad2[2];
    u8 kind;            /* 0x004 */
    u8 variant;         /* 0x005 */
    u8 pad6[2];
    u8 state;           /* 0x008 */
    u8 flag9;           /* 0x009 */
    u8 padA[2];
    s16 timer;          /* 0x00C */
    u8 padE[0x32 - 0xE];
    u8 mode;            /* 0x032 */
    u8 pad33[0x38 - 0x33];
    Vec3 pos;           /* 0x038 */
    Vec3 base;          /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    f32 off[3];         /* 0x0D8 */
    u8 padE4[0xF0 - 0xE4];
    f32 fade;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 opacity;        /* 0x214 */
    u8 pad218[0x234 - 0x218];
    s32 spin;           /* 0x234 */
} SpinFx;

/* One channel of a piece: where its keys are, how many and what it drives. */
typedef struct {
    s32 keys;           /* 0x0 */
    s16 unk4;           /* 0x4 */
    s16 type;           /* 0x6 */
} PieceChannel;

typedef struct {
    u8 unk0[4];
    s32 count;          /* 0x4 */
    s32 channel[1];     /* 0x8 */
} PieceChannelList;

typedef struct {
    u8 unk0[0x808];
    u8 *lists;          /* 0x808 */
} PieceSetA;

typedef struct {
    u8 unk0[4];
    s32 channelBase;    /* 0x4 */
} PieceSetB;

typedef struct {
    u8 unk0[0x18];
    u8 *a;              /* 0x18 */
    u8 *b;              /* 0x1C */
} PieceSets;

typedef struct {
    u8 unk0[0x10];
    s16 frame;          /* 0x10 */
    u8 unk12[0x1E2];
    PieceSets *sets;    /* 0x1F4 */
} PieceOwner;

typedef struct {
    u8 unk0[1];
    u8 row;             /* 0x1 */
    u16 block;          /* 0x2 */
    u8 unk4[0x4C];
    f32 scale[1];       /* 0x50 */
} PieceState;

extern f32 D_00239D20;
extern f32 D_00239DA4;
extern u16 D_003065AC[];        /* the room */
extern u32 D_0048ADD0[];        /* flags */
extern s8 D_006D8190[];         /* per room: the height of the effect that follows its owner (0: none) */
extern u8 D_00343030[];

f32 Key_Interpolate(void *keys, s16 frame, s16 n, void *channel);
void build_render_work_matrix_from_short_angles_and_position_candidate(SpinFx *e);
Obj250L *create_render_work_for_resolved_resource_candidate(s32 id);
void dispatch_room_gated_effect_and_initialize_owner_node_matrix_candidate(void *t);
s32 func_00620530(Obj250L *p);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, void *def, void *parts, s32 mask);
void release_render_work_child_matrix_records_candidate(Obj250L *p);
void resolve_global_scene_track_header_and_relative_group_pointer(Obj250L *p, void **out, u16 n);
void rotate_vector_by_low16_turn_angle_about_y_candidate(f32 *v, s32 ang);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);

/* Sets up a spinning particle: random spin speeds, a delay of 5, and a random drift direction and push. */
void func_0055F580(SpinFx *e) {
    f32 t;

    e->visible = 1;
    e->state = 1;
    e->flag9 = 0;
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    e->base = e->pos;
    if (e->kind < 2) {
        e->rotVel[1] = random_number(1);
    } else {
        e->rotVel[1] = 0;
    }
    e->rotVel[0] = random_number(1);
    e->rotVel[2] = random_number(1);
    e->timer = 5;
    e->fade = D_00239DA4;
    e->acc[0] = 0.0f;
    e->acc[1] = D_00239D20;
    e->acc[2] = 0;
    e->vel[1] = 5.0f;
    if (e->variant == 0) {
        e->vel[0] = 5.0f;
        e->vel[2] = 0.0f;
        if (random_number(1) & 1) {
            e->acc[0] = -e->acc[0];
            e->vel[0] = -e->vel[0];
        }
    } else if (e->mode != 5) {
        t = random_number(1) & 3;
        e->vel[2] = -3.0f - t;
        t -= 1.5f; /* match: one variable carries the value through all three steps */
        e->vel[1] += t;
        t /= 10.0f;
        e->vel[0] = t;
    }
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void func_0055F840(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_and_pool_slot_candidate_0055FAF0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_and_pool_slot_candidate_005B92F0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Places an effect at an actor's position, or at one of its model's joints, plus the offset turned by the actor's
   heading and raised by 3. */
#ifdef NON_MATCHING   /* 1 word: the add of the joint index and the model pointer has its two operands swapped */
void offset_effect_position_from_actor_or_model_node_candidate(f32 *out, DrawObjFull *actor, s32 node, f32 x, f32 z) {
    Vec3 off = {0};
    u8 n;

    if (x != 0.0f || z != 0.0f) {
        off.x = x;
        off.y = 0.0f;
        off.z = z;
        rotate_vector_by_low16_turn_angle_about_y_candidate(&off.x, actor->unk92);
    }
    n = node & 0xFF;
    if (n != 0xFF) {
        u8 *joints = (u8 *)(n * 4 + (s32)actor->model);
        out[0] = off.x + (*(Mat44 **)(joints + 0x820))->m[3][0];
        out[2] = off.z + (*(Mat44 **)(joints + 0x820))->m[3][2];
    } else {
        out[0] = actor->unk38[0] + off.x;
        out[2] = actor->unk38[2] + off.z;
    }
    out[1] += 3.0f;
}
#endif

/* Samples each type-11 channel of a piece and stores one minus its value over 16, times scale. */
void sample_and_scale_piece_type_eleven_channels_by_supplied_float(PieceOwner *o, PieceState *st, f32 scale) {
    PieceSets *sets = o->sets;
    u8 *b = sets->b;
    PieceSetA *a = (PieceSetA *)sets->a;
    u32 i = 0;
    s32 off = ((s16 (*)[16])((u8 *)a + 0x1024))[st->block][st->row] * 0x98;

    for (; i < ((PieceChannelList *)(off + (s32)a->lists))->count; i++) {
        PieceChannelList *l = (PieceChannelList *)(off + (s32)a->lists);
        PieceChannel *c;
        void *keys;
        c = (PieceChannel *)(b + ((PieceSetB *)b)->channelBase);
        c += l->channel[i];
        keys = b + c->keys;
        if (c->type == 11) {
            f32 *out = &st->scale[i];
            *out = 1.0f - Key_Interpolate(keys, o->frame, c->unk4, c) / 16.0f;
            *out = *out * scale;
        }
    }
}

/* Starts effect 0x23 on an owner, unless flag 0x40000 is set or the current room has no height for it. */
void allocate_room_gated_owner_effect_type10_variant_candidate(void *owner, s32 mode) {
    Obj250L *fx;
    void *out[2];
    f32 gate = D_006D8190[D_003065AC[0]];

    if (!(mode & 0x40) && !(D_0048ADD0[0] & 0x40000) && gate != 0.0f && owner != NULL) {
        if ((fx = create_render_work_for_resolved_resource_candidate(0x23)) != NULL) {
            if (mode & 0x80) {
                fx->unk5 = 0;
                mode = (u8)((mode == 0x81) ? 5 : 8);
            } else {
                fx->unk5 = 1;
                mode = (u8)((mode == 0x41) ? 5 : 8);
            }
            fx->kind = 0x10;
            fx->unk1 = 0;
            fx->update = dispatch_room_gated_effect_and_initialize_owner_node_matrix_candidate;
            fx->draw = D_00343030;
            fx->unk4 = mode;
            fx->mtx = &fx->unk50;
            fx->flags = 0x1A593;
            fx->target = owner;
            select_render_work_resource_variant_candidate(fx, 0x23, 0);
            resolve_global_scene_track_header_and_relative_group_pointer(fx, out, fx->unk206);
            initialize_render_work_child_matrix_records_candidate(fx, out[0], out[1], -1);
        }
    }
}
