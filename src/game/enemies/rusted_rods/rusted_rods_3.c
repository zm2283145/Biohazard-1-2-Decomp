/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_3.c */
/* Cluster of rusted steel rods (type 56). */

#include "common.h"
#include "thing.h"

#ifdef VERSION_F2
s32 is_session_submode_1_or_2();
#else
s32 is_session_submode_1_or_2(void);
#endif
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);

/* Online, tells the others about this frame's event (unkC36). */
void func_0055F430(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}
