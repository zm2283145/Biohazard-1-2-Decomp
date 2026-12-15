/* FILE 1 ONLY | game > effects > effects_11_f1.c */
/* Effects: a drifting spark or fragment, fading an effect's parts, and an effect that plays a sound as it starts. */

#include "common.h"
#include "savedtarget.h"
#include "effect.h"
#include "rwork.h"
#include "actorm.h"

/* A drifting thing (a spark or fragment) as its flight step sees it: it turns, moves, speeds up and fades. */
typedef struct {
    u8 pad0[1];
    s8 visible;             /* 0x001 */
    u8 pad2[6];
    u8 step;                /* 0x008 */
    u8 pad9[3];
    s16 life;               /* 0x00C: frames left before it starts to fade */
    u8 padE[0x38 - 0xE];
    f32 pos[3];             /* 0x038 */
    f32 prevPos[3];         /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];             /* 0x090 */
    u8 pad96[2];
    s16 rotSpeed[3];        /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];             /* 0x0C0 */
    f32 accel[3];           /* 0x0CC */
    u8 padD8[0xF0 - 0xD8];
    f32 fadeStep;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 fade;               /* 0x214 */
} DriftThing;

/* The members of a followed character that the child effect reads. */
typedef struct EffectFollowed {
    u8 pad00[2];
    u8 type; /* 0x02 */
    u8 kind; /* 0x03 */
    u8 pad04[0x38 - 0x4];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x1F0 - 0x44];
    f32 unk1F0[3]; /* 0x1F0: the point the child follows */
} EffectFollowed;

s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, f32 *kind);
s32 func_00620530(void *effect);
void release_render_work_child_matrix_records_candidate(void *effect);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(EffectFollowed *t, s32 id, f32 *pos);
void request_class1_actor_sound_bank13(EffectFollowed *t, s32 id);
void attenuate_spatial_sound_and_request(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
s8 sample_child_transform_into_matrix_work_candidate(EffectChild *e, s32 part, s32 id);
void EffectChild_Update(EffectChild *e);

/* Moves a drifting spark or fragment one frame (turning, moving and speeding up); after its life it fades out, and it
   ends when it has faded or hits the scene. */
void integrate_saved_origin_effect_and_delayed_fade_without_matrix_rebuild_candidate(DriftThing *t) {
    f32 normal[4];
    f32 hit[3];
    f32 kind[1];

    t->rot[0] += t->rotSpeed[0];
    t->rot[1] += t->rotSpeed[1];
    t->rot[2] += t->rotSpeed[2];
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->pos[0] += t->vel[0];
    t->pos[1] += t->vel[1];
    t->pos[2] += t->vel[2];
    t->vel[0] += t->accel[0];
    t->vel[1] += t->accel[1];
    t->vel[2] += t->accel[2];
    if (--t->life < 0) {
        t->fade -= t->fadeStep;
        if (t->fade < 0.0f) {
            t->fade = 0.0f;
            t->step = 2;
            t->visible = 0;
        }
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(t->prevPos, t->pos, hit, normal, 0, 0, kind) != 0) {
        t->step = 2;
        t->visible = 0;
    }
}

/* match: optimization level 4, for the registers. */
#pragma push
#pragma optimization_level 4
/* Adds delta to every channel of an effect's parts and keeps each channel between 0 and 1. */
void add_delta_clamped_to_channels(RenderWork *e, f32 delta) {
    s16 block;
    RenderChild **list = e->list;
    RenderChild *part;
    BankData *bank;
    s32 i;
    u32 j;
    f32 v;

    for (i = 0; i < e->count; i++) {
        part = list[i + 8];
        bank = e->unk1F4->data;
        block = bank->map[part->unk2][part->unk1];
        for (j = 0; j < bank->entries[block].count; j++) {
            v = part->scalar[j] + delta;
            part->scalar[j] = v;
            if (v < 0.0f) {
                part->scalar[j] = 0.0f;
            } else if (!(v <= 1.0f)) {
                part->scalar[j] = 1.0f;
            }
        }
    }
}
#pragma pop

/* An effect that plays a sound: hidden until its delay ends, it plays its variant's sound once after the sound delay,
   samples each part's transform every frame, and is released when its time (unkE) runs out. */
void EffectChild_Update(EffectChild *e) {
    EffectFollowed *target;
    s16 *ids;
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
                request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(e->target, e->soundId,
                    e->pos);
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
    ids = e->unk114;
    for (i = 0; i < e->count; i++) {
        /* match: the part table is read relative to the id table */
        e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, *(s32 *)((u8 *)ids + i * 4 + 0x20), ids[i]);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}
