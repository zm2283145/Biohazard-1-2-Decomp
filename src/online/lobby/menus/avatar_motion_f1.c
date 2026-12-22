/* FILE 1 ONLY | online > lobby > menus > avatar_motion_f1.c */
/* NETWK.BIN, File 1: starting a motion on one of the lobby characters' layers, a copy of GAME.BIN's
   configure_actor_animation_track_candidate (game/player/player_3.c). Its own file because online_front_end_small.c
   declares Anim_PoseLayer with its arguments the other way round. */
#include "common.h"
#include "object.h"
#include "options.h"

#define R(o) ((f32 *)(o)->unk4E4)
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;
} AnimRoot;
typedef struct {
    void *anim;
    AnimRoot *root;
} ObjAnim;

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;
    f32 unk4;
    f32 unk8;
    s8 unkC;
    s8 flags;
    s16 motion;
    f32 blendStep;
    f32 blendPos;
    u16 blendFrames;
    u8 unk1A[6];
} ObjLayer;

/* A loaded motion set: the motion ids per (motion, layer). */
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} MotionSet;

extern s16 D_0023BB98;
void find_and_clear_animation_track_links(void *anim, u16 layer);
void *memset(void *, int, unsigned int);
f32 flAbs(f32 x);
void copy_track_node_transforms(DrawObjFull *o, u16 layer);
void flSetMotionEx(void *anim, s32 id, u16 layer);
void Anim_PoseLayer(void *anim, f32 frame, u16 layer); /* frame before layer: the order the call evaluates them in */
void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
u8 blend_avatar_anim_track(DrawObjFull *o, u16 layer);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flGetMotionSetTime(s32 motion);

/* The same code as GAME.BIN's configure_actor_animation_track_candidate, for the lobby's characters: starts motion
   (in ms) on layer of o from frame start, blending over blend frames. 1 when there's no such motion (layer 2's is then
   cleared). The root's travel is scaled by 0xBA8 for the two character kinds, and the odd frame counts are not
   evened while 0x23BB98 is 1.
   File 1 only. */
s32 bind_avatar_animation_track_and_prepare_root_blend(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend) {
    ObjLayer *l = (ObjLayer *)((s32)o + ((u32)layer << 5) + 0x1E4);
    ObjAnim *a = *(ObjAnim **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    if (motion >= 2000) {
        return 1;
    }
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
        id = ms->ids[*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) + layer];
        if (id == 0 && layer == 2) {
            find_and_clear_animation_track_links(a->anim, layer);
            memset(l, 0, sizeof(ObjLayer));
            return 1;
        }
        break;
    }
    if (id == 0) {
        return 1;
    }
    l->motion = motion;
    l->start = start;
    if (gOptions.halfRate) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        copy_track_node_transforms(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    flSetMotionEx(a->anim, id, layer);
    Anim_PoseLayer(a->anim, start, layer);
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            consume_model_root_translation_delta(o, a);
        } else {
            switch (o->type) {
            case 0:
            case 1:
                scale = *(f32 *)((u8 *)o + 0xBA8);
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    blend_avatar_anim_track(o, layer);
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if (D_0023BB98 != 1) {
        if ((s32)l->unk4 % 2 != 0) {
            l->unk4 -= 1.0f;
        }
        if (l->unkC % 2 != 0) {
            l->unkC -= 1.0f;
        }
    }
    return 0;
}
