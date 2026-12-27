/* FILE 1 ONLY | game > other characters > commands > npc_models_0x65_0x67_f1.c */
/* File 1's code of NPC models 0x67 and 0x65: their update functions (state machines, see npc_models_0x65_0x67.c) and
   the step functions they call, laid out the way File 1 has the NPC. File 2's are in npc_models_0x65_0x67_f2.c. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "ver.h"
#include "options.h"
#include "scenarios.h"

void Npc67_Init(Npc *n);
void Npc65_Init(Npc *n);
/* match: the original passes the flag word it just read as a second argument, which the callee ignores. */
void Npc67_AdvancePhase(Npc *t, s32 flags);
s32 Npc_GetLifeState(Npc *n);
s32 tick_actor_related_record_retry_sequence_candidate(Npc *n, u8 *c);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
s32 publish_zero_actor_transition_payload_candidate(u8 id);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
s32 flush_queued_actor_control_publication_candidate(Npc *n);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
s32 actor_command_post_update_original_noop(Npc *n);
void Npc67_Start(Npc *n);
void Npc67_UpdateNormal(Npc *n);
void Npc67_Hurt(Npc *n);
void Npc67_RestoreSavedPose(Npc *n);
void Npc67_EndRoute(Npc *n);
void Npc67_RetrySequence(Npc *n);
void Npc67_Dead(Npc *n);
void Npc67_RunRoomScript(Npc *n);
void Npc67_WaitForEventFlag(Npc *t);
void Npc65_Start(Npc *n);
void Npc65_UpdateNormal(Npc *n);
void Npc65_Hurt(Npc *n);
void Npc65_RestoreSavedPose(Npc *n);
void Npc65_EndRoute(Npc *n);
void Npc65_RetrySequence(Npc *n);
void Npc65_Dead(Npc *n);
void Npc65_RunScenarioScript(Npc *t);
void Npc65_RepeatRequest(Npc *t);
void Npc67_WalkToSpot(Npc *n);
void Npc67_FinishRoomScript(Npc *n);

/* The members of an NPC the room scripts read (File 1 offsets). */
typedef struct {
    u8 pad[CHR(0xBA0)];
    s32 bits;        /* 0xBA0: bit 19 keeps the NPC from changing motion */
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 mode;         /* 0xFB7 */
    s8 sub;          /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;          /* 0xFCC */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;        /* 0xFD2 */
    u8 padFD3;
    s16 request;     /* 0xFD4 */
    u8 padFD6[0x1155 - 0xFD6];
    s8 flag1155;     /* 0x1155 */
} ScenarioView;
extern s32 D_0048AD94[];
extern u32 gEventFlags[];

/* Update function of NPC model 0x67: runs the handler of its state (n->state), then the common updates (resources
   and pose, queued control publication, transition message scheduler).
   File 1 only. */
void Npc67_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc67_Init(n);
        break;
    case 1:
        Npc67_Start(n);
        break;
    case 2:
        Npc67_UpdateNormal(n);
        break;
    case 3:
        Npc67_Hurt(n);
        break;
    case 5:
        Npc67_RestoreSavedPose(n);
        break;
    case 6:
        Npc67_EndRoute(n);
        break;
    case 7:
        Npc67_RetrySequence(n);
        break;
    case 4:
        Npc67_Dead(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of Npc67: sets state 2, shows the NPC and runs its retry sequence.
   File 1 only. */
void Npc67_Start(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
}

/* State 2 of Npc67: while the NPC lives, runs its room script and its retry sequence; when it is hurt it goes to
   state 3, when dead to state 4 with no health, and either change is sent.
   File 1 only. */
void Npc67_UpdateNormal(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        Npc67_RunRoomScript(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* State 3 of Npc67, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the
   NPC's command.
   File 1 only. */
void Npc67_Hurt(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* State 5 of Npc67: runs the sequence that puts the NPC back at its saved pose.
   File 1 only. */
void Npc67_RestoreSavedPose(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of Npc67: runs the sequence that takes the NPC to the end of its route and into the next room.
   File 1 only. */
void Npc67_EndRoute(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* State 7 of Npc67: runs the NPC's retry sequence.
   File 1 only. */
void Npc67_RetrySequence(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
}

/* State 4 of Npc67: does nothing.
   File 1 only. */
void Npc67_Dead(Npc *n) {
}

/* In room 0x16 runs the step of Npc67's room script that n->phase selects (0 wait for the event flag, 1 walk to a
   spot, 2 finish, 3 stand); in any other room it just shows the NPC.
   File 1 only. */
void Npc67_RunRoomScript(Npc *n) {

    if (n->room == 0x16) {
        switch (n->phase) {
        case 0:
            Npc67_WaitForEventFlag(n);
            break;
        case 1:
            Npc67_WalkToSpot(n);
            break;
        case 2:
            Npc67_FinishRoomScript(n);
            break;
        case 3:
            if (!(n->status & 0x80000)) {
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
            break;
        }
    } else if (!(n->status & 0x80000)) {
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

/* Phase 0 of Npc67's room script (File 1): shows the NPC; both phases wait for event flag 0x79 (bit 25 of the event
   words) and then go on to the next phase.
   File 1 only. */
void Npc67_WaitForEventFlag(Npc *t) {
    ScenarioView *v = (ScenarioView *)t;
    s32 flags;

    switch (v->phase) {
    case 0:
        if (!(v->bits & 0x80000)) {
            if (v->mode != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 0;
            t->visible = 1;
        }
        v->phase++;
    case 1:
        flags = gEventFlags[3];
        if (flags & 0x02000000) {
            Npc67_AdvancePhase(t, flags);
        }
        return;
    }
}

/* Update function of NPC model 0x65: runs the handler of its state (n->state), then the common updates (resources
   and pose, queued control publication, transition message scheduler).
   File 1 only. */
void Npc65_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc65_Init(n);
        break;
    case 1:
        Npc65_Start(n);
        break;
    case 2:
        Npc65_UpdateNormal(n);
        break;
    case 3:
        Npc65_Hurt(n);
        break;
    case 5:
        Npc65_RestoreSavedPose(n);
        break;
    case 6:
        Npc65_EndRoute(n);
        break;
    case 7:
        Npc65_RetrySequence(n);
        break;
    case 4:
        Npc65_Dead(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of Npc65: sets state 2, shows the NPC and runs its retry sequence.
   File 1 only. */
void Npc65_Start(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
}

/* State 2 of Npc65: while the NPC lives, runs its scenario script and its retry sequence; when it is hurt it goes to
   state 3, when dead to state 4 with no health, and either change is sent.
   File 1 only. */
void Npc65_UpdateNormal(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        Npc65_RunScenarioScript(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* State 3 of Npc65, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the
   NPC's command.
   File 1 only. */
void Npc65_Hurt(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* State 5 of Npc65: runs the sequence that puts the NPC back at its saved pose.
   File 1 only. */
void Npc65_RestoreSavedPose(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of Npc65: runs the sequence that takes the NPC to the end of its route and into the next room.
   File 1 only. */
void Npc65_EndRoute(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* State 7 of Npc65: runs the NPC's retry sequence.
   File 1 only. */
void Npc65_RetrySequence(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
}

/* State 4 of Npc65: does nothing.
   File 1 only. */
void Npc65_Dead(Npc *n) {
}

/* Runs Npc65's scripted sequence in scenario 28 (SCENARIO_THE_HIVE) only.
   File 1 only. */
void Npc65_RunScenarioScript(Npc *t) {
    switch (gOptions.scenario) {
    case SCENARIO_THE_HIVE:
        Npc65_RepeatRequest(t);
        break;
    }
}

/* Npc65's sequence in scenario 28: keeps asking for request 0x64D (motion 8), asking again whenever it ends, and
   goes on to the next phase once bit 0x80 of the event word D_0048AD94 is set.
   File 1 only. */
void Npc65_RepeatRequest(Npc *t) {
    ScenarioView *v = (ScenarioView *)t;
    u8 phase = v->phase;
    switch (phase) {
    case 0:
        v->request = 0x64D;
        v->flag1155 = 1;
        v->fcc = 1;
        v->mode = 0xFF;
        if (!(v->bits & 0x80000)) {
            if (v->mode != 8) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 8;
            t->visible = 1;
        }
        v->phase++;
        break;
    case 1:
        if (D_0048AD94[0] & 0x80) {
            v->phase = phase + 1;
        }
        if (v->fcc == 0) {
            v->request = 0x64D;
            v->flag1155 = 1;
            v->fcc = 1;
            v->mode = 0xFF;
            if (!(v->bits & 0x80000)) {
                if (v->mode != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->sub = 0;
                }
                v->mode = 8;
                t->visible = 1;
            }
        }
        break;
    case 2:
        break;
    }
}
