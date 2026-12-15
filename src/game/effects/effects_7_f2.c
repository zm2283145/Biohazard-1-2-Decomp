/* FILE 2 ONLY | game > effects > effects_7_f2.c */
/* Effects: the one that waits out a delay and then samples its parts every frame. */

#include "common.h"
#include "rwork.h"

void func_00620530(RenderWork *e);
void release_render_work_child_matrix_records_candidate(RenderWork *e);
s8 sample_child_transform_into_matrix_work_candidate(RenderWork *e, RenderChild *part, s16 id);

/* An effect's partIds and parts as one table. */
typedef struct EffectPartTab {
    u16 ids[16];
    RenderChild *parts[16];
} EffectPartTab;

/* A delayed effect that samples the transform of each of its parts every frame: waits out its delay, then runs until
   its timer ends, when it restarts, holds or releases itself by its completion mode. */
void update_sampled_effect(RenderWork *e) {
    EffectPartTab *tab;
    s16 delay;
    s32 i;

    if (e->state == 0) {
        if (e->unk9 == 0) {
            e->unk9 = 1;
            e->visible = 0;
            e->unk1F8 = (s32)e->unk1F4->data;
        }
        delay = e->unkC - 1;
        e->unkC = delay;
        if (delay >= 0) {
            return;
        }
        e->visible = 1;
        e->state = 1;
    }
    /* match: a switch; an if comes out 4 instructions shorter. */
    switch (e->unkA) {
    case 1:
        return;
    }
    e->unkE -= 2;
    if (e->unkE < 0) {
        if (e->unk1FF == 2) {
            e->unkA = 1;
        } else if (e->unk1FF == 1) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
        } else {
            e->state = 0;
            e->unk9 = 0;
            e->unkE = e->unk240;
            e->unk10 = 0;
        }
        return;
    }
    tab = (EffectPartTab *)e->list;
    for (i = 0; i < e->count; i++) {
        e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, tab->parts[i], tab->ids[i]);
    }
    e->unk10 += 2;
}
