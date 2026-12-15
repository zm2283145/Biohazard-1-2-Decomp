/* FILE 1 ONLY | game > enemies > scissortail > scissortail_3_f1.c */
/* Scissortail (type 36). */

#include "common.h"
#include "thing.h"

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(void *quat, void *normal, s32 mode);
void func_00629B30(Thing *t);

/* Turns it to the surface it clings to (its normal at 0xD00, the quaternion at 0xD18) and rebuilds its matrix. In
   action 1 step 15 the matrix's place is set from its position first. */
void refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 15) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, (s8)t->unkBA3);
    func_00629B30(t);
}
