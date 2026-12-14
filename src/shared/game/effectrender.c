/* GAME.BIN: drawing effects, following model joints and advancing their timers. */

#include "common.h"
#include "thing.h"
#include "scene.h"
#include "effect.h"
#include "actorm.h"

/* Both updates walk the part ids and their matching pointers together. */
typedef struct {
    s16 id[16];
    void *part[16];
} EffectParts;

s32 func_00620530(void *task);
void release_render_work_child_matrix_records_candidate(void *task);
void flmatInit(f32 *m);
void flmatCopy(f32 *dst, f32 *src);
void Thing_RotateVector(Thing *t, f32 *in, f32 *out);
void emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(f32 *pos, s16 *angles);

typedef struct RenderEffect {
    u8 pad0[0xE];
    s16 unkE;           /* 0x00E */
    u8 pad10[0x18 - 0x10];
    void (*draw)(struct RenderEffect *e); /* 0x018 */
    u8 pad1C[0x200 - 0x1C];
    f32 unk200[3];      /* 0x200 */
    u8 pad20C[0x23C - 0x20C];
    u32 flags;          /* 0x23C */
    u8 pad240;
    u8 group;           /* 0x241 */
} RenderEffect;

typedef struct {
    u8 pad0[0x18];
    RenderEffect *effect; /* 0x18 */
} RenderQueueEntry;

extern Light D_003060D8;
extern Vec3 D_006D5C00[];
void *memcpy(void *dst, const void *src, u32 n);
void flSetRenderState(s32 cmd, u32 arg);
void publish_base_lighting_block(void);
void select_top_two_eligible_lights(f32 *p, s32 group);

/* Draws a queued effect with the lighting it needs: a white copy of the first light, or the lights nearest it. */
void render_queued_resource_instance_with_position_state_candidate(RenderQueueEntry *q) {
    Light l;
    RenderEffect *e;

    e = q->effect;
    memcpy(&l, &D_003060D8, sizeof(Light));
    l.w[3] = 1.0f;
    l.w[2] = 1.0f;
    l.w[1] = 1.0f;
    l.w[11] = 1.0f;
    l.w[10] = 1.0f;
    l.w[9] = 1.0f;
    if (e->flags & 0x20000) {
        publish_base_lighting_block();
        select_top_two_eligible_lights(e->unk200, e->group);
        e->draw(e);
        return;
    }
    if (e->flags & 0x1000) {
        memcpy(&l.w[13], &D_006D5C00[e->unkE], sizeof(Vec3));
        flSetRenderState(0x5A, (u32)&l);
    } else {
        publish_base_lighting_block();
    }
    select_top_two_eligible_lights(e->unk200, e->group);
    e->draw(e);
    if (e->flags & 0x1000) {
        publish_base_lighting_block();
    }
}

/* The scalar this update ramps, and the texture sheet it steps. */
typedef struct {
    u8 pad0[0x214];
    f32 ramp;           /* 0x214 */
} RampFx;

typedef struct {
    u8 pad0[0x10];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12 */
    s16 interval;       /* 0x14 */
} SheetGrid;

extern u8 D_0023A7FB[4];
void advance_uv_grid(void *owner, void *grid);
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(Obj250L *p, void *scratch);

/* After the variant delay, ramp from zero to one over 60 frames while stepping a 2 by 4 sheet. */
void apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence(Obj250L *p, SheetGrid *g) {
    s16 age;
    s16 life;

    switch (p->unk8[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, g);
        p->flags |= 0x240;
        p->unkE = p->unk4 * 200;
        g->cols = 2;
        g->rows = 4;
        g->interval = 2;
        g->delay = D_0023A7FB[p->unk4];
        /* fall through */
    case 1:
        life = p->unkE;
        age = p->unkC;
        if (age <= life - 1) {
            ((RampFx *)p)->ramp = 0.0f;
        } else if (age <= life + 0x3C) {
            ((RampFx *)p)->ramp = 256.0f * (f32)(age - life) / 60.0f / 256.0f;
        } else {
            ((RampFx *)p)->ramp = 1.0f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        advance_uv_grid(p, g);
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

/* Variant one plays its sound at the target's position. */
typedef struct EffectFollowed {
    u8 pad00[2];
    u8 type; /* 0x02 */
    u8 kind; /* 0x03 */
    u8 pad04[0x38 - 0x4];
    f32 pos[3]; /* 0x38 */
} EffectFollowed;

void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(EffectFollowed *t, s32 id, f32 *pos);
void request_class1_actor_sound_bank13(EffectFollowed *t, s32 id);
void attenuate_spatial_sound_and_request(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
s8 sample_child_transform_into_matrix_work_candidate(EffectChild *e, void *part, s32 id);

/* The effect and its sound start on separate timers. */
void EffectChild_Update(EffectChild *e) {
    EffectFollowed *target;
    EffectParts *parts;
    s32 i;

    if (e->started == 0) {
        if (--e->delay >= 0) {
            e->visible = 0;
            return;
        }
        e->visible = 1;
        e->started = 1;
        e->sounded = 0;
    }
    if (e->sounded == 0) {
        if (--e->soundDelay < 0) {
            switch (e->variant) {
            case 1:
                target = e->target;
                attenuate_spatial_sound_and_request(target->kind + 8, e->soundId, target->kind, target->pos, 1, 0, 0);
                break;
            case 2:
                request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(e->target, e->soundId, e->pos);
                break;
            case 3:
                request_class1_actor_sound_bank13(e->target, e->soundId);
                break;
            case 0:
                break;
            }
            e->sounded = 1;
        }
    }
    if (e->unkE < 0) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    parts = (EffectParts *)e->unk114;
    for (i = 0; i < e->count; i++) {
        e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, parts->part[i], parts->id[i]);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}

s32 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s32 id, s32 flags);

/* Refreshes the matrix an effect follows, samples each of its parts into the part flags, then steps its two render
   counters by 2. Returns 1 when the countdown wraps. */
s32 sample_joint_effect_children_and_advance_two_step_render_counters(Obj250L *e) {
    f32 **nodes;
    f32 *node;
    EffectParts *parts;
    s32 i;

    if (e->unk1 == 0) {
        return -1;
    }
    nodes = (f32 **)((u8 *)((DrawObjFull *)e->target)->model + 0x820);
    if (e->unk4 != 3) {
        flmatCopy((f32 *)&e->unk50, nodes[e->unk5]);
    } else {
        flmatInit((f32 *)&e->unk50);
        node = nodes[e->unk5];
        *(Vec3 *)e->ofs = *(Vec3 *)&node[0xC];
    }
    parts = (EffectParts *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, parts->part[i], parts->id[i], e->unk23E);
    }
    e->unk10 += 2;
    e->unkE -= 2;
    if (e->unkE < 0) {
        e->unkE = 0x3B;
        e->unk10 = 0x1E;
        return 1;
    }
    return 0;
}

/* Emits a type 1 visual effect at the translation of model node 0x15 (0xE when bit 0 of unkB9B is set), moved ten units
   forward along the actor's heading and facing opposite to it. */
void emit_type_one_visual_effect(Thing *t) {
    f32 pos[3];
    f32 rotated[3];
    f32 fwd[3];
    s16 euler[3];
    Mat44 m;
    s32 flip;
    u8 node;
    s16 yaw;

    flip = t->unkB9B & 1;
    node = flip != 0 ? 0xE : 0x15;
    m = *((Mat44 **)t->model->unk820)[node];
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    fwd[2] = 10.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    Thing_RotateVector(t, fwd, rotated);
    pos[0] += rotated[0];
    pos[1] += rotated[1];
    pos[2] += rotated[2];
    euler[0] = 0;
    yaw = t->rot[1] - 0x8000;
    euler[2] = 0;
    euler[1] = yaw;
    emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(pos, euler);
}
