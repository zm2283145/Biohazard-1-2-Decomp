/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_47_f1.c */
/* GAME.BIN: per-enemy-type update wrappers: refresh the previous position while in one particular state, run the
   shared step (build_up_alignment_quaternion_for_one_or_two_modes_candidate), then the type's own update. */

#include "actor.h"

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(void *a, void *b, s32 c);
void commit_surface_pose(Actor *a);

void refresh_actor_61c3e0_surface_basis_and_commit_pose_candidate(Actor *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(a->unkD18, a->unkD00, a->unkBA3);
    commit_surface_pose(a);
}

#include "object.h"
