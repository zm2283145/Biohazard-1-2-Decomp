/* FILE 2 ONLY | game > effects > effects_14_f2.c */
/* GAME.BIN, File 2: action handlers and dispatchers between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
void adjust_child_position_relative_to_camera_candidate(f32 dist, RenderWork *rw, RenderChild *part);
void EffectChild_Update(RenderWork *rw);
void func_00620530(RenderWork *p);
void release_render_work_child_matrix_records_candidate(RenderWork *e);
s8 sample_child_transform_into_matrix_work_candidate(RenderWork *rw, RenderChild *part, s16 id);

/* Render work that picks one of sixteen random angles on its first tick, counts down, samples each child's transform
   and sets the angle on the marked child. */
void update_random_angle_effect(RenderWork *rw) {
    s16 left;
    u8 sampled;
    RenderChild **list;
    RenderChild *child;
    s32 i;

    if (rw->state == 0) {
        rw->state = 1;
        rw->visible = 1;
        rw->unk1F8 = (s32)rw->unk1F4->data;
        rw->unk9C = (random_number(1) & 0xF) << 12;
        rw->unkC = rw->unk204 == 0x32;
    }
    left = rw->unkE - 2;
    rw->unkE = left;
    list = rw->list;
    if (left < 0) {
        release_render_work_child_matrix_records_candidate(rw);
        func_00620530(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = sample_child_transform_into_matrix_work_candidate(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0 && rw->unkC == i) {
            child->unk34 = rw->unk9C;
        }
    }
    rw->unk10 += 2;
}

/* Render work that stays hidden for its start delay, then counts down and samples each child's transform, shifting the
   child positions that were sampled by the work's 0xF0 value. */
void tick_child_rotation_effect(RenderWork *rw) {
    RenderChild **list;
    RenderChild *child;
    u8 sampled;
    s32 i;

    if (rw->state == 0) {
        if (--rw->unkC > 0) {
            rw->visible = 0;
            return;
        }
        rw->state++;
        rw->visible = 1;
    }
    rw->unkE -= 2;
    list = rw->list;
    if (rw->unkE < 0) {
        release_render_work_child_matrix_records_candidate(rw);
        func_00620530(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = sample_child_transform_into_matrix_work_candidate(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0) {
            adjust_child_position_relative_to_camera_candidate(rw->unkF0, rw, child);
        }
    }
    rw->unk10 += 2;
}

/* Render work that on its first update picks its start mode and sound from the owner's class, then keeps its offset at
   the owner's point 0x1F0 and runs the delayed sound step. */
void follow_parent_anchor(RenderWork *rw) {
    ActorD *owner = rw->unk28;

    if (rw->unkB == 0) {
        if (owner != NULL) {
            rw->unkB = 1;
            if (rw->unk24->type == 0) {
                rw->unk4 = 1;
                rw->unk23C = 4;
            } else {
                rw->unk4 = 3;
                rw->unk23C = 7;
            }
            rw->unk12 = 0x18;
            rw->unkE -= 2;
            rw->unk10 += 2;
        } else {
            release_render_work_child_matrix_records_candidate(rw);
            func_00620530(rw);
            return;
        }
    }
    *(Vec3 *)rw->ofs = *(Vec3 *)((u8 *)owner + 0x1F0);
    EffectChild_Update(rw);
}
