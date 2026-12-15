/* FILE 1 ONLY | game > effects > effects_9_f1.c */
/* Effects that wait out a delay and then sample their parts every frame, the spinning effect, and the one that drops
   effects on the floor under a character. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "vu0.h"

/* The member of a sampled effect that effect.h does not name yet: the scale of its parts. */
typedef struct {
    u8 pad0[0xCC];
    f32 childScale;         /* 0xCC */
} SampleView;

/* The members of an effect's part used to place it: position, angles and scale. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];             /* 0x24 */
    s16 rot[3];             /* 0x30 */
    u8 pad36[2];
    f32 scale[3];           /* 0x38 */
} ChildPlace;

/* An effect's partIds and parts as one table. */
typedef struct {
    s16 ids[16];
    ChildPlace *parts[16];
} EffectPartTab;

/* The member of a fading effect that effect.h does not name yet: the fade level at 0x214. */
typedef struct {
    u8 pad0[0x214];
    f32 fade;
} FadeEffectView;

/* The members of a spinning effect that effect.h does not name yet: its angles and spins, its velocity and
   acceleration, and its fade level. */
typedef struct {
    u8 pad0[0x90];
    s16 rot[3];
    u8 pad96[0x98 - 0x96];
    s16 spin[3];
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];
    f32 acc[3];
    u8 padD8[0x214 - 0xD8];
    f32 fade;
} SpinView;

void add_delta_clamped_to_channels(Obj250L *e, f32 delta);
void adjust_child_position_relative_to_camera_candidate(f32 range, Obj250L *e, void *part);
void build_render_work_matrix_from_short_angles_and_position_candidate(Obj250L *e);
u16 random_number(s32 n);
s32 func_00620530(Obj250L *p);
f32 func_3400C0(s32 angle);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
s32 sample_child_transform_into_matrix_work_candidate(Obj250L *e, void *part, s32 id);
s32 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s32 id, s32 flags);

extern f32 D_00239CCC;
s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o);
void *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s16 id, s32 variant,
                                                                    s32 flags, void (*update)(Obj250L *e));
void update_sampled_effect_fade_out(Obj250L *e);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* A delayed effect that samples the transform of each of its child parts every frame: waits out its delay, then runs
   until its timer ends, when it restarts, holds or releases itself by its completion mode. */
void update_sampled_effect(Obj250L *e) {
    EffectPartTab *tab;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->unk8[1]) {
        case 0:
            if (--e->unkC >= 0) {
                return;
            }
            e->unk1 = 1;
            e->unk8[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
        case 1:
            e->unkE -= 2;
            tab = (EffectPartTab *)e->partIds;
            if (e->unkE < 0) {
                if (e->unk1FF == 2) {
                    e->unk8[1]++;
                } else {
                    e->unk8[0] = 0;
                    e->unk8[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            release_render_work_child_matrix_records_candidate(e);
                        }
                        func_00620530(e);
                    } else {
                        e->unkE = e->unk240;
                        e->unk10 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, tab->parts[i], tab->ids[i]);
            }
            e->unk10 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that gives its second part a random roll (its third angle, in sixteenths of a turn) while it samples
   the parts every frame; at the end of its timer it restarts, holds or releases itself by its completion mode. */
void update_sampled_effect_random_heading(Obj250L *e) {
    ChildPlace *part;
    EffectPartTab *tab;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 0;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->unk8[1]) {
        case 0:
            if (--e->unkC >= 0) {
                return;
            }
            e->unk1 = 1;
            e->unk8[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            e->unk9C = (random_number(1) & 0xF) << 12;
        case 1:
            e->unkE -= 2;
            tab = (EffectPartTab *)e->partIds;
            if (e->unkE < 0) {
                if (e->unk1FF == 2) {
                    e->unk8[1]++;
                } else {
                    e->unk8[0] = 0;
                    e->unk8[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            release_render_work_child_matrix_records_candidate(e);
                        }
                        func_00620530(e);
                    } else {
                        e->unkE = e->unk240;
                        e->unk10 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = tab->parts[i];
                if (sample_child_transform_into_matrix_work_candidate(e, part, tab->ids[i]) != 0) {
                    if (i == 1) {
                        part->rot[2] = e->unk9C;
                    }
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->unk10 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that scales all its parts by one random value and moves them 45 toward the camera while it samples
   them every frame; releases itself when its timer ends. */
void update_sampled_effect_random_scale(Obj250L *e) {
    SampleView *v = (SampleView *)e;
    ChildPlace *part;
    EffectPartTab *tab;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->unk8[1]) {
        case 0:
            if (--e->unkC >= 0) {
                return;
            }
            e->unk1 = 1;
            e->unk8[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            e->unk9C = (random_number(1) & 0xF) << 12;
            v->childScale = func_3400C0((s16)((random_number(1) & 0xF) << 12)) / 2.0f;
        case 1:
            e->unkE -= 2;
            tab = (EffectPartTab *)e->partIds;
            if (e->unkE < 0) {
                if (e->flags & 0x2000) {
                    release_render_work_child_matrix_records_candidate(e);
                }
                func_00620530(e);
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = tab->parts[i];
                if (sample_child_transform_into_matrix_work_candidate(e, part, tab->ids[i]) != 0) {
                    part->scale[0] = part->scale[1] = part->scale[2] = v->childScale;
                    adjust_child_position_relative_to_camera_candidate(45.0f, e, part);
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->unk10 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that samples its child parts while it holds, then waits and fades the child scalars down before it
   releases itself. */
void update_sampled_effect_fade_out(Obj250L *e) {
    FadeEffectView *v = (FadeEffectView *)e;
    EffectPartTab *tab;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        if (--e->unkC >= 0) {
            break;
        }
        e->unk8[0]++;
        e->unk1 = 1;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        if (e->unk23E & 0x80) {
            e->unk92 = random_number(1);
            e->unk23E |= 2;
        }
    case 1:
        tab = (EffectPartTab *)e->partIds;
        if (e->unkE < 0) {
            e->unk8[0] = 2;
            break;
        }
        for (i = 0; i < e->nparts; i++) {
            e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, tab->parts[i], tab->ids[i],
                e->unk23E);
        }
        e->unkE -= 2;
        e->unk10 += 2;
        break;
    case 2:
        if (--e->unk12 < 0) {
            e->unk8[0] = 3;
        }
        break;
    case 3:
        v->fade -= e->unkF0;
        if (v->fade < 0.0f) {
            if (e->flags & 0x2000) {
                release_render_work_child_matrix_records_candidate(e);
            }
            func_00620530(e);
            break;
        }
        add_delta_clamped_to_channels(e, -e->unkF0);
        break;
    }
}

/* A delayed effect that starts spinning in a random direction once its delay is over and moves under its acceleration,
   until it has faded out or run for too long. */
void update_spinning_effect(Obj250L *e) {
    SpinView *v = (SpinView *)e;
    f32 m[16];

    if (e->unk8[0] == 0) {
        if (--e->unkC < 0) {
            e->unk1 = 1;
            e->unk8[0] = 1;
            func_340310(0, random_number(1) & 0xFFFF, 0, m);
            flvecApplyMat33_2(v->vel, m);
            flvecApplyMat33_2(v->acc, m);
            v->rot[0] = v->spin[1] = random_number(1);
            v->rot[1] = v->spin[2] = random_number(1);
            v->rot[2] = v->spin[0] = random_number(1);
            build_render_work_matrix_from_short_angles_and_position_candidate(e);
            return;
        }
        e->unk1 = 0;
        return;
    }
    v->rot[0] += v->spin[0];
    v->rot[1] += v->spin[1];
    v->rot[2] += v->spin[2];
    e->pos.x += v->vel[0];
    e->pos.y += v->vel[1];
    e->pos.z += v->vel[2];
    v->vel[0] += v->acc[0];
    v->vel[1] += v->acc[1];
    v->vel[2] += v->acc[2];
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    if (--e->unk12 < 0) {
        v->fade -= e->unkF0;
        if (v->fade < 0.0f || e->unk12 < -1000) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
        }
    }
}

/* While its owner is in danger (status bit 2), drops a short-lived effect on the floor under the owner every 30 to 37
   frames and plays a sound, if the owner is in the current room and its action allows it; releases itself when the
   owner or the status is gone. */
void tick_owner_floor_effect(Obj250L *e) {
    DrawObjFull *owner = e->target;
    Obj250L *child;
    f32 pos[3];
    s32 frames;

    if (owner != NULL && (owner->unkBA0 & 2)) {
        if ((admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(owner) & 0xFF) &&
            owner->unk1E2 == D_00306590.unk1C) {
            frames = e->unkC - 1;
            e->unkC = frames;
            if ((s16)frames < 0) {
                pos[0] = owner->unk38[0];
                pos[2] = owner->unk38[2];
                pos[1] = 5.0f + owner->unk170;
                child = create_child_render_work_and_optional_parent_matrix_candidate(
                    NULL, pos, 0xFFFF, 7, -1, 0x1A193, update_sampled_effect_fade_out);
                if (child != NULL) {
                    child->unk12 = 0x5A;
                    child->unkF0 = D_00239CCC;
                }
                e->unkC = (random_number(1) & 7) + 0x1E;
                request_class0_actor_sound(owner, 0x16);
            }
        }
    } else {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
    }
}
