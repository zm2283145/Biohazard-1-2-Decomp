/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_47_f1.c */
/* GAME.BIN: per-enemy-type update wrappers: refresh the previous position while in one particular state, run the
   shared step (build_up_alignment_quaternion_for_one_or_two_modes_candidate), then the type's own update. */

#include "actor.h"

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(void *a, void *b, s32 c);
void Licker_BuildMatrixAndMove();

/* The licker's update wrapper: in action 1, step 15 it remembers its position, then rebuilds its up-direction
   alignment and builds its matrix and moves it.
   File 1 only. */
void Licker_AlignAndMove(Actor *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(a->unkD18, a->unkD00, a->unkBA3);
    Licker_BuildMatrixAndMove(a);
}

#include "object.h"
