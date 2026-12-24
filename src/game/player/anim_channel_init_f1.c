/* FILE 1 ONLY | game > player > anim_channel_init_f1.c */
/* Starts a motion on one layer of a character's first or second model animation bank. */

#include "common.h"
#include "ver.h"
#include "object.h"

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

typedef struct {
    void *anim;
    void *root;
} ObjAnim;

void find_and_clear_animation_track_links(void *anim, u16 layer);
void *memset(void *p, s32 c, u32 n);
f32 flGetMotionSetTime(u32 id);
s8 flGetMotionSetLoopInfo(u32 id, f32 *out);
void flSetMotionEx(void *anim, s32 id, u16 layer);
/* match: declaring start in $f12 before anim in $a0 makes MWCC move start to $f12 before loading anim and layer,
   matching the original instruction order while ABI register assignment ($f12, $a0, $a1) is identical. */
void Anim_PoseLayer(f32 frame, void *anim, u16 layer);

/* Starts motion (a number in motion set `set`) on layer of o's first (which 0) or second model from frame start:
   clears the layer, sets its length and loop frame (not below 0), each rounded down to even, and poses it. Nothing
   when the model or the motion is missing; kind 1 sets with no motion on layer 2 clear that layer's links instead.
   File 1 only. */
void initialize_actor_animation_channel_in_selected_node_bank_candidate(f32 start, DrawObjFull *o, u8 *set, u32 motion,
                                                                        u16 layer, s32 which) {
    void **m = (void **)o->model;
    s32 first = (which != 0) ^ 1;
    void *anim;
    void *m0;
    ObjLayer *l;
    u32 id;

    if (first) {
        anim = ((ObjAnim *)m[0])->anim;
    } else {
        anim = *(void **)m[1];
    }
    if (first) {
        l = (ObjLayer *)((s32)o + ((u32)layer << 5) + 0x1E4);
    } else {
        l = (ObjLayer *)((s32)o + ((u32)layer << 5) + 0x364);
    }
    m0 = m[0];
    switch (set[2]) {
    case 0:
    case 2:
        id = ((u16 *)(set + 4))[layer - set[0] + (motion / 100 * 200 + motion % 100 * set[1])];
        break;
    case 1:
        id = ((u16 *)(set + 4))[*(u16 *)(set + 0xFA4 + (motion & 0x7FFF) * 2) + layer];
        if (id == 0 && layer == 2) {
            find_and_clear_animation_track_links(((ObjAnim *)m0)->anim, layer);
            memset(l, 0, 0x20);
            return;
        }
        break;
    }
    if (anim == NULL) {
        return;
    }
    if (id == 0) {
        return;
    }
    memset(l, 0, 0x20);
    id = (u16)id;
    l->motion = motion;
    l->start = start;
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if ((s32)l->unk4 % 2 != 0) {
        l->unk4 -= 1.0f;
    }
    if (l->unkC % 2 != 0) {
        l->unkC -= 1.0f;
    }
    flSetMotionEx(anim, id, layer);
    Anim_PoseLayer(start, anim, layer);
}
