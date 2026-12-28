/* FILE 2 ONLY | game > other characters > other_characters_f2.c */
#define UPSTREAM_F2_PORT 1
#include "common.h"
/* Other characters. */

#include "common.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "actor_f2.h"
#include "actorm.h"
#include "game.h"

extern void (*D_00717870[])(Job *j);
extern void (*D_00717830[])(Job *j);
void Char_SaveStart(ActorD *a);
void Actor_PlayKindSound();
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006A08C0(Npc *n);
void func_006A09A0(Npc *n);
void func_006A0A10(Npc *n);
void func_006A09E0(Npc *n);
void func_006A09C0(Npc *n);
void func_006A09D0(Npc *n);
void func_006A09F0(Npc *n);
void func_006A0A00(Npc *n);

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void tick_actor_saved_transform_restore_sequence_candidate(Thing *t);
void func_006A0AB0(DrawObjFull *o);
void func_00600A70(void);

/* The flag halfword of a non-player character's entry in D_003614F0. */
typedef struct {
    u8 pad0[0x22];
    u16 flags2; /* 0x22 */
    u8 pad24[0x78 - 0x24];
} SlotRecord;
extern SlotRecord D_003614F0[];

/* A copy of the route's first six values. */
typedef struct {
    f32 v[6];
} RouteCopy;

void Npc_FindWantedTarget();
f32 Char_GetDistance(void *o, f32 *pos);
void Npc_WalkTo(ActorF2 *a, f32 *to);
void Nav_GetNodePos(f32 *out, u8 node);
s32 test_registry_entity_owned_by_current_local_actor(s32 kind, u8 slot);
s32 Npc_SendActionToOthers(ActorF2 *t, s32 a);

extern RouteCopy D_00750E90;
extern u8 D_00750EA8[];
extern Vec3 D_00750EB8;

s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
extern void (*D_00750FA0[])(Job *j, DrawObjFull *p);
extern DrawObjFull gPlayers[];
extern u8 D_0048C019[];

extern u8 Job_Clear[];
void Job_HoldCameraFlag29();
void Job_ResetAndAskOtherToWait();
void Job_ShowTwoCamerasAndPrompt();
void finish_pose_request_clear_two_session_flags_and_recycle_candidate();
void func_00559740();
void func_005598F0();
void func_00559A70();
void func_00559F30();
void func_0055A110();
void func_0055A470();
void func_0055AA30();
void func_0055AD20();
void func_0055AF60();
void func_0055B000();
void func_00714230();
void hold_flag_job_while_character_flagged();
void set_room_offset_from_camera();

void (*D_00717830[16])(Job *j) = {
    (void (*)(Job *j))set_room_offset_from_camera,
    (void (*)(Job *j))func_00559740,
    (void (*)(Job *j))func_005598F0,
    (void (*)(Job *j))func_00559A70,
    (void (*)(Job *j))Job_ShowTwoCamerasAndPrompt,
    (void (*)(Job *j))Job_HoldCameraFlag29,
    (void (*)(Job *j))func_00559F30,
    (void (*)(Job *j))func_0055A110,
    (void (*)(Job *j))func_0055A470,
    (void (*)(Job *j))func_0055AA30,
    (void (*)(Job *j))func_0055AD20,
    (void (*)(Job *j))func_0055AF60,
    (void (*)(Job *j))func_0055B000,
    NULL,
    NULL,
    NULL,
};

void (*D_00717870[16])(Job *j) = {
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
    NULL,
    NULL,
    NULL,
};

void (*D_00750FA0[4])(Job *j, Character *p) = {
    (void (*)(Job *j, Character *p))Job_ResetAndAskOtherToWait,
    (void (*)(Job *j, Character *p))func_00714230,
    (void (*)(Job *j, Character *p))finish_pose_request_clear_two_session_flags_and_recycle_candidate,
    (void (*)(Job *j, Character *p))hold_flag_job_while_character_flagged,
};

/* Runs the job's handler for its kind; offline (is_session_offline) the partners' jobs have a table of their own.
   File 2 only. */
void func_00559620(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_00717870[j->kind](j);
    } else {
        D_00717830[j->kind](j);
    }
}

/* Ends in action 1 step 0x6E. An offline partner waits out the timer at 0x12; a player waits for flag 0x20 in the
   buttons pressed, and any press sets byte 0xD14 to 5. Returns 1 when it switched the action.
   File 2 only. */
s32 func_00601D80(ActorD *a) {
    if (a->unkBB4 != 0) {
        if (a->timer3 != 0) {
            a->timer3--;
        }
        if (a->timer3 == 0) {
            a->act[0] = 1;
            a->act[1] = 0x6E;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            return 1;
        }
        return 0;
    }
    if (a->unkF88 != 0) {
        a->unkD14 = 5;
        Actor_PlayKindSound(a, 0, 0);
    } else {
        a->unkD14 = 1;
    }
    if (a->unkF88 & 0x20) {
        a->act[0] = 1;
        a->act[1] = 0x6E;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    return 0;
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_006A07D0(Npc *n) {
    switch (n->state) {
    case 0:
        func_006A08C0(n);
        break;
    case 1:
        func_006A09A0(n);
        break;
    case 2:
        func_006A0A10(n);
        break;
    case 3:
        func_006A09E0(n);
        break;
    case 5:
        func_006A09C0(n);
        break;
    case 6:
        func_006A09D0(n);
        break;
    case 7:
        func_006A09F0(n);
        break;
    case 4:
        func_006A0A00(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Shows the actor, sets its state to 2 and steps its retry sequence.
   File 2 only. */
void func_006A09A0(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Steps the actor's retry sequence.
   File 2 only. */
void func_006A09F0(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Sets flag 0x10000000 on the actor and runs func_006A0AB0.
   File 2 only. */
void func_006A0A90(DrawObjFull *o) {
    o->status |= 0x10000000;
    func_006A0AB0(o);
}

/* Flags the actor's slot record, clears its counters and puts it in action 0.
   File 2 only. */
void func_00712E00(ActorF2 *a) {
    SlotRecord *r = &D_003614F0[a->unkFD1];

    r->flags2 |= 1;
    a->unkFEF = 0;
    a->unkFEE = 0;
    a->unkFED = 0;
    a->unkFEC = 0;
    a->act[0] = 0;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkFD4 = 0;
    a->unkFD3 = 0;
    a->unkFEB = 1;
    ActorF2_EnterState(a, 0);
    a->unk103E = 0;
    a->unk1168 = 0;
}

/* File 2's second copy of admit_and_publish_actor_command_state_two_then_route_motion_candidate (the shared one
   in scripted_jobs.c is at 0x6F8240): online, for its owner and while the NPC's record leaves byte 3 clear, it puts
   the NPC in state 2, shows it and sends the change; offline it only does the first two; then it steps its retry
   record (0x10C0).
   File 2 only. */
void func_00712EB0(ActorF2 *a) {
    SlotRecord *r = &D_003614F0[a->unkFD1];

    if (is_session_submode_1_or_2() == 1 && FIELD(r, u8, 3) == 0) {
        if (test_registry_entity_owned_by_current_local_actor(1, a->unkFD1)) {
            a->unkFEF = 0;
            a->unkFEE = 0;
            a->unkFED = 0;
            a->unkFEC = 0;
            a->act[3] = 0;
            a->act[2] = 0;
            a->act[1] = 0;
            a->act[0] = 0;
            a->unkFEB = 2;
            FIELD(a, u8, 1) = 1;
            Npc_SendActionToOthers(a, 0);
        }
    } else {
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->unkFEC = 0;
        a->act[3] = 0;
        a->act[2] = 0;
        a->act[1] = 0;
        a->act[0] = 0;
        a->unkFEB = 2;
        FIELD(a, u8, 1) = 1;
    }
    tick_actor_related_record_retry_sequence_candidate((Npc *)a, (NpcCycle *)((u8 *)a + 0x10C0));
}

/* Sets unk32 to 0xFF and steps its saved-position restore sequence.
   File 2 only. */
void func_00712FA0(Thing *t) {
    t->noHitTimer = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(t);
}

/* Steps the actor's retry sequence.
   File 2 only. */
void func_00712FD0(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Clears the actor's transition bytes and counts one more transition.
   File 2 only. */
static void func_007131A0(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* Holds the actor in state 0 facing its link, and starts the next transition once the linked actor has settled.
   File 2 only. */
void func_007131C0(ActorF2 *a) {
    ActorF2_EnterState(a, 0);
    a->unkFF8 = 800.0f;
    a->unkFE9 = 4;
    Npc_FindWantedTarget(a);
    if (a->unk1040 != NULL && a->unk1040->unkBB4 == 0) {
        func_007131A0(a);
    }
}

/* Walks the actor to the first route point; within 20 units it hides, returns to state 0 and starts the next
   transition.
   File 2 only. */
void func_00713260(ActorF2 *a) {
    RouteCopy r;

    r = D_00750E90;
    a->moveFlags |= 1;
    a->unk113C[0] = r.v[0];
    a->unk113C[1] = r.v[1];
    a->unk113C[2] = r.v[2];
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(20.0f <= Char_GetDistance(a, a->unk113C))) {
        a->visible = 0;
        ActorF2_EnterState(a, 0);
        func_007131A0(a);
    }
}

/* When the local player owns the actor's registry entry, steers it to the next route node and sends the new
   transition (1 when a node was found, 2 when the route is finished).
   File 2 only. */
void func_007133F0(ActorF2 *a) {
    s32 node;

    ActorF2_EnterState(a, 0);
    if (test_registry_entity_owned_by_current_local_actor(1, a->unkFD1) != 0) {
        a->unkFF8 = 800.0f;
        a->unkFE9 = 4;
        Npc_FindWantedTarget(a);
        if (a->unk1040 != NULL && a->unk1040->unkBB4 == 0) {
            node = D_00750EA8[a->unk103E];
            func_007131A0(a);
            if (node != 0) {
                Nav_GetNodePos(a->unk113C, node);
                a->unk1168 = 1;
            } else {
                a->unk1168 = 2;
            }
            Npc_SendActionToOthers(a, 1);
        }
    }
}

/* Walks the actor to the current route node; within 40 units it moves on to the next node and sends the transition.
   File 2 only. */
void func_007134E0(ActorF2 *a) {
    Nav_GetNodePos(a->unk113C, D_00750EA8[a->unk103E]);
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        a->unk103E++;
        func_007131A0(a);
        a->unk1168 = 0;
        Npc_SendActionToOthers(a, 1);
    }
}

/* Walks the actor to the fixed point D_00750EB8; within 40 units it starts the next transition and sends it.
   File 2 only. */
void func_007135B0(ActorF2 *a) {
    *(Vec3 *)a->unk113C = D_00750EB8;
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        func_007131A0(a);
        Npc_SendActionToOthers(a, 1);
    }
}

/* Puts an NPC into state 0.
   File 2 only. */
void func_00713670(ActorF2 *n) {
    ActorF2_EnterState(n, 0);
}

/* Shows the actor, sets its state to 2 and steps its retry sequence.
   File 2 only. */
void func_00713C90(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Calls func_00600A70.
   File 2 only. */
void func_00713CC0(void) {
    func_00600A70();
}

/* Steps the actor's retry sequence.
   File 2 only. */
void func_00713CE0(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Moves the job to step 2 when test_selected_control_lock_byte_or_player_BA0_mask80000_candidate passes, sets D_0048C019 to 3 for a player who is not a partner, then runs
   the job's handler for its step.
   File 2 only. */
void func_00714160(Job *j) {
    DrawObjFull *p = &gPlayers[j->player];

    if (test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        j->step = 2;
        FIELD(j, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_00750FA0[j->step](j, p);
}

RouteCopy D_00750E90 = { { 2447.0f, 0.0f, 500.0f, 1140.0f, 0.0f, 7680.0f } };

u8 D_00750EA8[13] = { 1, 2, 4, 5, 6, 7, 8, 10, 12, 14, 15, 16, 17 };
Vec3 D_00750EB8 = { 8160.0f, 9.2f, 9180.0f };
