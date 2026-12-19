/* FILE 2 ONLY | game > effects > effect_sampled_update_f2.c */
/* Effects: the one that waits out a delay and then samples its parts every frame. */

#include "common.h"
#include "rwork.h"

s32 Effect_Free();
void Effect_ReleaseParts();
s8 Effect_SamplePartPose(RenderWork *e, RenderChild *part, s16 id);

/* An effect's partIds and parts as one table. */
typedef struct EffectPartTab {
    u16 ids[16];
    RenderChild *parts[16];
} EffectPartTab;

/* A delayed effect that samples the transform of each of its parts every frame: waits out its delay, then runs until
   its timer ends, when it restarts, holds or releases itself by its completion mode.
   File 2 only. */
void Effect_UpdateStandard(RenderWork *e) {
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
            Effect_ReleaseParts(e);
            Effect_Free(e);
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
        e->unkF4[i] = Effect_SamplePartPose(e, tab->parts[i], tab->ids[i]);
    }
    e->unk10 += 2;
}
