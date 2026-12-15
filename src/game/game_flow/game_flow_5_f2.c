/* FILE 2 ONLY | game > game flow > game_flow_5_f2.c */
/* Game flow. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "options.h"
#include "ver.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

void Char_SaveStart(DrawObjFull *o);

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))
s32 Npc_GetLifeState(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *cycle);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);
void dispatch_actor_6d6de0_scenario16(Npc *n);
void func_006CA760(Npc *n);
extern u32 D_0048AD90[];
void advance_actor_6d6de0_scenario_sequence_clear_substates(ActorF2 *a, s32 flags);

/* Puts the actor in action 1, substate 0x6C and saves its start state. */
void func_00601780(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o);
}

/* Puts the actor in action 1, substate 0x70 and saves its start state. */
void func_006017F0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o);
}

/* Puts the actor in action 1, substate 0x80 and saves its start state. */
void func_006019E0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o);
}

/* State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to
   state 4 with no health. Either change is sent. */
void func_006B45B0(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        dispatch_actor_6d6de0_scenario16(n);
        tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* Step 0 puts the actor into state 0, then both steps wait for event flag 0x79 and go on with the sequence. */
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(ActorF2 *a) {
    s32 flags;

    switch (a->unkFEE) {
    case 0:
        ActorF2_EnterState(a, 0);
        a->unkFEE++;
    case 1:
        flags = D_0048AD90[3];
        if (flags & 0x02000000) {
            advance_actor_6d6de0_scenario_sequence_clear_substates(a, flags);
        }
        return;
    }
}

/* State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to
   state 4 with no health. Either change is sent. */
void func_006CA6E0(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        func_006CA760(n);
        tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}
