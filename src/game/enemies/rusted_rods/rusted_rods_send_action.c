/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_send_action.c */
/* Cluster of rusted steel rods (type 56): telling the other players about the rods' action in an online session. */

#include "common.h"
#include "thing.h"

#ifdef VERSION_F2
s32 is_session_submode_1_or_2();
#else
s32 is_session_submode_1_or_2(void);
#endif
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);

/* In an online session, tells the other players about the rods' new action.
   Both games. */
void RustedRods_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    }
}
