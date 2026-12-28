/* FILE 2 ONLY | game > other characters > commands > commands_f2.c */
#define UPSTREAM_F2_PORT 1
#include "common.h"
/* Command states of computer-run characters. */

#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "thing.h"
#include "job.h"
#include "options.h"
#include "ver.h"

void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006A45B0(Npc *n);
void func_006A4630(Npc *n);
void func_006A46A0(Npc *n);
void func_006A4670(Npc *n);
void func_006A4650(Npc *n);
void func_006A4660(Npc *n);
void f2_func_006A4680(Npc *n);
void func_006A4690(Npc *n);
void func_006A4B00(Npc *n);
void func_006A4B80(Npc *n);
void func_006A4BF0(Npc *n);
void func_006A4BC0(Npc *n);
void func_006A4BA0(Npc *n);
void func_006A4BB0(Npc *n);
void func_006A4BD0(Npc *n);
void func_006A4BE0(Npc *n);

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
s32 Npc_GetLifeState(Npc *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void func_006A4720(Npc *n);
void f2_func_006A4C70(Npc *n);

extern Vec3 D_0073CBC8;
extern Vec3 D_0073CBD8;
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(void *o);
extern NpcRecord D_003614F0[];

u32 D_0073CBC0[16] = {
    0x00000010U, 0x02E102E1U, 0x4535E000U, 0x00000000U, 0x45834000U, 0x00000000U, 0x4518F000U, 0x00000000U,
    0x43FA0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x41F00000U,
};

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_006A44C0(Npc *n) {
    switch (n->state) {
    case 0:
        func_006A45B0(n);
        break;
    case 1:
        func_006A4630(n);
        break;
    case 2:
        func_006A46A0(n);
        break;
    case 3:
        func_006A4670(n);
        break;
    case 5:
        func_006A4650(n);
        break;
    case 6:
        func_006A4660(n);
        break;
    case 7:
        f2_func_006A4680(n);
        break;
    case 4:
        func_006A4690(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Clears the NPC's counters and command bytes, puts it in action 0 and shows it.
   File 2 only. */
void func_006A45B0(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x8000000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1;
    }
}

/* Shows the actor, sets its state to 2 and steps its retry sequence.
   File 2 only. */
void func_006A4630(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to
   state 4 with no health. Either change is sent.
   File 2 only. */
void func_006A46A0(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        func_006A4720(n);
        tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}

/* Walks the NPC to a fixed goal and, once it is within 20 units, moves the room script on.
   File 2 only. */
void func_006A4820(ActorF2 *n) {
    Vec3 goal;

    goal = D_0073CBC8;
    n->unk113C[0] = goal.x;
    n->unk113C[1] = goal.y;
    n->unk113C[2] = goal.z;
    Npc_WalkTo(n, n->unk113C);
    ActorF2_EnterState(n, 1);
    if (20.0f <= Char_GetDistance(n, n->unk113C)) {
        return;
    }
    advance_room_route_script_phase_and_clear_local_subphase_state_candidate(n);
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_006A4A10(Npc *n) {
    switch (n->state) {
    case 0:
        func_006A4B00(n);
        break;
    case 1:
        func_006A4B80(n);
        break;
    case 2:
        func_006A4BF0(n);
        break;
    case 3:
        func_006A4BC0(n);
        break;
    case 5:
        func_006A4BA0(n);
        break;
    case 6:
        func_006A4BB0(n);
        break;
    case 7:
        func_006A4BD0(n);
        break;
    case 4:
        func_006A4BE0(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Clears the NPC's counters and command bytes, puts it in action 0 and shows it.
   File 2 only. */
void func_006A4B00(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x8000000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1;
    }
}

/* Shows the actor, sets its state to 2 and steps its retry sequence.
   File 2 only. */
void func_006A4B80(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Steps the actor's retry sequence.
   File 2 only. */
void func_006A4BD0(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to
   state 4 with no health. Either change is sent.
   File 2 only. */
void func_006A4BF0(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        f2_func_006A4C70(n);
        tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}

/* Walks the NPC to a fixed goal and, once it is within 20 units, moves the room script on.
   File 2 only. */
void func_006A4D80(ActorF2 *n) {
    Vec3 goal;

    goal = D_0073CBD8;
    n->unk113C[0] = goal.x;
    n->unk113C[1] = goal.y;
    n->unk113C[2] = goal.z;
    Npc_WalkTo(n, n->unk113C);
    ActorF2_EnterState(n, 1);
    if (20.0f <= Char_GetDistance(n, n->unk113C)) {
        return;
    }
    advance_room_route_script_phase_and_clear_local_subphase_state_candidate(n);
}

/* In step 0 hides the NPC, marks its record as not placed (bit 0 of byte 7) and moves to the next step.
   File 2 only. */
void func_006A4E50(ActorF2 *a) {
    NpcRecord *row = &D_003614F0[a->unkFD1];

    switch (a->unkFEE) {
    case 0:
        a->visible = 0;
        row->unk7 &= 0xFE;
        a->unkFEE += 1;
        break;
    case 1:
        break;
    }
}
