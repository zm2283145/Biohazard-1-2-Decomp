/* FILE 2 ONLY | game > rooms > bone_tree_setup_f2.c */
/* Two ways of building a model's bone tree in File 2, reached through a table. Both call Bone_InitTree, the
   model library's bone tree builder, with a different mode; nothing in C calls them. */

#include "common.h"
#include "actor_steps_f2.h"

/* Builds a bone tree from skeleton `skel` by calling Bone_InitTree with mode 2 (its third argument, which it does not
   use, is 0). What the modes mean is not known: no C function calls this, only a table.
   File 2 only. */
s32 init_bone_tree_mode2(EmBone *bones, s32 skel) {
    return Bone_InitTree(bones, skel, 0, 2);
}

/* Builds a bone tree from skeleton `skel` by calling Bone_InitTree with mode 1; the caller's third argument goes on
   unchanged (Bone_InitTree does not use it). What the modes mean is not known: no C function calls this, only a
   table.
   File 2 only. */
s32 init_bone_tree_mode1(EmBone *bones, s32 skel, s32 unused) {
    return Bone_InitTree(bones, skel, unused, 1);
}
