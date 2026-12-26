// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > weapons > aim_pose_and_combo_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's aim: the pose between up and down, and the next blow of a combo. */

#include "common.h"
#include "aim_pose_and_combo_f2.h"

/* Advances the aim's motions and blends them by how far up or down it is; while the weapon comes up the pose is blended
   in.
   Runs when Char_StepAim, Char_StepAimMotion, Char_StepBurstFire and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 Char_StepDirectionalPose(DrawObjFull *o, f32 speed) {
    ModelMotionData *m = (ModelMotionData *)o->model;
    u32 i;
    f32 *w;
    f32 k;
    u8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    for (i = 0; i < (u8)o->layerCount; i++) {
        *(Vec3 *)&o->unk4F0[0xC] = *(Vec3 *)o->rootMove;
        o->motionTracks[i].unk18 = 2;
        o->motionTracks[i].unk10 = 0;
        w = &o->motionTracks[i].weight;
        k = flAbs((f32)o->aimPitch / 8192.0f);
        *w = k;
        if (k > 1.0f) {
            k = 1.0f;
        }
        *w = 1.0f - k;
    }
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 0);
    r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, o->motionTracks[1].weight, 1.0f - o->motionTracks[1].weight);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->motionTracks[0].weight, 1.0f - o->motionTracks[0].weight);
    consume_model_root_translation_delta(o, ((ModelMotionData *)o->model)->blocks);
    for (i = 0; i < (u8)o->layerCount; i++) {
        o->motionTracks[i].unk18 = 0;
    }
    if (o->aimWait != 0) {
        o->aimWait--;
        o->aimBlend += o->aimBlendSpeed;
        blend_layer_motion(*m->blocks, 0, o->aimBlend);
        blend_layer_motion(*m->blocks, 1, o->aimBlend);
        if (o->aimWait == 0) {
            o->aimBlend = 0.0f;
            o->aimBlendSpeed = 0.0f;
        }
    }
    return r;
}
