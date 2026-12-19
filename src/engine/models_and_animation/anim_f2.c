/* FILE 2 ONLY | engine > models and animation > anim_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/engine/models_and_animation/anim.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "model.h"

FlBone *flFindGroupRoot(FlBone *n, u16 id);     /* the first bone of layer id under n, or NULL */
s32 save_layer_pose(FlBone *n, u16 id);

/* Applies save_layer_pose to the first bone of a layer, if the layer exists.
   File 2 only. */
s32 save_motion_layer_pose(FlBone *root, u16 id) {
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        save_layer_pose(n, id);
    }
    return 1;
}
