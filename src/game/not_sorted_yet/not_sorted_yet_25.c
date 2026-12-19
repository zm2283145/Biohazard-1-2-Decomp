/* BOTH GAMES | game > not sorted yet > not_sorted_yet_25.c */
/* GAME.BIN: the route node nearest a point within a group. The symbol list calls it flGetHierarchySI and its callee
   Bone_InitTree (donor names for code of the same shape: Monster Hunter 2's bone-tree set-up compiles to the same
   bytes); here the callee is navnodes.c's node search and navnodes.c passes a position and a group.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/bones.c. */

#define Bone_InitTreeRoot flGetHierarchySI
#include "capcom/anim_curve.h"

s32 Bone_InitTree(EmBone *bones, s32 skelHandle, s32 unused, s32 mode);

#pragma optimization_level 4

/* @note: the donor's types and parameter names; see the file comment.
   Both games. */
// src: MH2 0x002EFDD0
// src: MH1 0x00174800
void Bone_InitTreeRoot(EmBone *bones, s32 skelHandle) {
    Bone_InitTree(bones, skelHandle, 0, 0);
}
