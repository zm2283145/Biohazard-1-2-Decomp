/* FILE 2 ONLY | game > effects > effect_random_angle_and_follow_f2.c */
/* Effects (File 2): updates of an effect with a random part angle, of a delayed effect and of one that follows its
   parent. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
void Effect_PushPartTowardCamera(f32 dist, RenderWork *rw, RenderChild *part);
void Effect_UpdateWithSound(RenderWork *rw);
s32 Effect_Free();
void Effect_ReleaseParts();
s32 Effect_SamplePartPose();

/* Render work that picks one of sixteen random angles on its first tick, counts down, samples each child's transform
   and sets the angle on the marked child.
   File 2 only. */
void Effect_UpdateWithRandomPartAngle(RenderWork *rw) {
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
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = Effect_SamplePartPose(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0 && rw->unkC == i) {
            child->unk34 = rw->unk9C;
        }
    }
    rw->unk10 += 2;
}

/* Render work that stays hidden for its start delay, then counts down and samples each child's transform, shifting the
   child positions that were sampled by the work's 0xF0 value.
   File 2 only. */
void Effect_UpdateDelayed(RenderWork *rw) {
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
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = Effect_SamplePartPose(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0) {
            Effect_PushPartTowardCamera(rw->unkF0, rw, child);
        }
    }
    rw->unk10 += 2;
}

/* Render work that on its first update picks its start mode and sound from the owner's class, then keeps its
   offset at the owner's follow point and runs the delayed sound step.
   File 2 only. */
void Effect_FollowParentAndPlaySound(RenderWork *rw) {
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
            Effect_ReleaseParts(rw);
            Effect_Free(rw);
            return;
        }
    }
    *(Vec3 *)rw->ofs = *(Vec3 *)((u8 *)owner + 0x1F0);
    Effect_UpdateWithSound(rw);
}
