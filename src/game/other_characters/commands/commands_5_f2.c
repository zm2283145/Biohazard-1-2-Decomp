/* FILE 2 ONLY | game > other characters > commands > commands_5_f2.c */
#define UPSTREAM_F2_PORT 1
#include "common.h"
/* Command states of computer-run characters. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "item.h"
#include "gamedecl.h"
#include "game.h"
#include "actord.h"
#include "vu0.h"
#include "enemy.h"

void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void func_00600A70(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Thing *n, void *retry);
void func_006A4CE0(ActorF2 *t);
void func_006A4D80(ActorF2 *t);
void func_006A4E50(ActorF2 *t);
void initialize_idle_and_immediately_advance_scenario29_phase_candidate(ActorF2 *t);
void func_006A4820(ActorF2 *t);
void Npc_StandByThenHide(ActorF2 *t);

void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(ActorF2 *a);

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_006A4650(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_006A4660(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_006A4670(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Steps the actor's retry sequence.
   File 2 only. */
void f2_func_006A4680(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10C0);
}

/* Empty function.
   File 2 only. */
void func_006A4690(void) {
}

/* Runs the handler for the NPC's current phase (three phases).
   File 2 only. */
void func_006A4720(ActorF2 *t) {
    switch (t->unk1168) {
    case 0:
        initialize_idle_and_immediately_advance_scenario29_phase_candidate(t);
        break;
    case 1:
        func_006A4820(t);
        break;
    case 2:
        Npc_StandByThenHide(t);
        break;
    }
}

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_006A4BA0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_006A4BB0(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_006A4BC0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Empty function.
   File 2 only. */
void func_006A4BE0(void) {
}

/* Runs the handler for the NPC's current phase (three phases).
   File 2 only. */
void f2_func_006A4C70(ActorF2 *t) {
    switch (t->unk1168) {
    case 0:
        func_006A4CE0(t);
        break;
    case 1:
        func_006A4D80(t);
        break;
    case 2:
        func_006A4E50(t);
        break;
    }
}

/* Step 0 enters state 0 and moves on to step 1 when the button bit 0x4000 is set; step 1 advances the route script phase.
   File 2 only. */
void func_006A4CE0(ActorF2 *a) {
    switch (a->unkFEE) {
    case 0:
        ActorF2_EnterState(a, 0);
        if (D_0048FFF4[0] & 0x4000) {
            a->unkFEE++;
        }
        break;
    case 1:
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(a);
        break;
    }
}
