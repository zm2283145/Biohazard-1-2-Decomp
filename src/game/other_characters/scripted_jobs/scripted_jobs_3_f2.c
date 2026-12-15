/* FILE 2 ONLY | game > other characters > scripted jobs > scripted_jobs_3_f2.c */
/* Scripted jobs of computer-run characters. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "model.h"
#include "item.h"

void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
void func_006F8240(Npc *n);
void func_006F8380(Npc *n);
void func_006F8350(Npc *n);
void func_006F8330(Npc *n);
void func_006F8340(Npc *n);
void func_006F8360(Npc *n);
void func_006F8370(Npc *n);

s32 Npc_GetLifeState(Npc *n);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 tick_actor_related_record_retry_sequence_candidate(Npc *n, void *retry);
void publish_zero_actor_transition_payload_candidate(u8 slot);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
void func_006F8410(Npc *n);

typedef struct {
    u8 pad[0xFFC];
    f32 dst[3];
} WalkView;
#define WALK_DST(n) (((WalkView *)(n))->dst)
/* File 2 tests flag 0x8000000 where File 1 tests 0x80000. */
#define NPC_MODE2(n, m)                     \
    if (!((n)->unkBA0 & 0x8000000)) {       \
        if ((n)->unkFB7 != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->unkFB8[0] = 0;             \
        }                                   \
        (n)->unkFB7 = (m);                  \
        (n)->visible = 1;                   \
    }
s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
f32 Char_GetDistance(Npc *n, f32 *pos);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void func_005F3C90(Npc *n);
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);
void Npc_WalkTo(Npc *n, f32 *to);
s32 refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(Npc *n);

extern DrawObjFull D_00476DD0[];

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it. */
void func_006F80B0(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_actor_command_state_one_and_mark_slot_record_candidate(n);
        break;
    case 1:
        func_006F8240(n);
        break;
    case 2:
        func_006F8380(n);
        break;
    case 3:
        func_006F8350(n);
        break;
    case 5:
        func_006F8330(n);
        break;
    case 6:
        func_006F8340(n);
        break;
    case 7:
        func_006F8360(n);
        break;
    case 4:
        func_006F8370(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* While the NPC is well, runs its own step and its retry record; otherwise sets its state (3 hurt, 4 dead, with event
   flag 0x50 and its health cleared) and tells the others. */
void func_006F8380(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        func_006F8410(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10C0);
    } else {
        if (life == 1) {
            n->unkFCF = 3;
        } else {
            EvFlag_PutAsOurs(0x50, 1);
            n->unkFCF = 4;
            n->unk544 = 0;
            publish_zero_actor_transition_payload_candidate(n->slot);
        }
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
    }
}

/* Sets bit 0 of the actor's flags at 0x546. */
void func_006F8DE0(ActorF2 *a) {
    a->unk546 |= 1;
}

/* Sets where an NPC walks: straight to a point, or by way of the next route point while the way is blocked. */
void Npc_WalkTo(Npc *n, f32 *to) {
    s32 hit;

    switch ((u8)n->unkFD0[3]) {
    case 0:
        /* match: through WALK_DST the function comes out 3 instructions shorter. */
        *(Vec3 *)((f32 *)((s32)n + 0xFFC)) = *(Vec3 *)to;
        if (Coll_IsBlockedOnGrid0(n->unk38, to, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        Nav_NextPoint(WALK_DST(n), to, n->unk38);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->unk38, WALK_DST(n), 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (Char_GetDistance(n, WALK_DST(n)) < 50.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}

/* Has the NPC stop following player unk103E - 1 (state 0) once the two are in different rooms; returns 1. */
s32 func_006F98C0(ActorF2 *n) {
    DrawObjFull *o = &D_00476DD0[n->unk103E - 1];

    if (n->unk1E2 != o->unk1E2) {
        ActorF2_EnterState(n, 0);
        n->unk103E = 0;
    }
    return 1;
}

/* Looks for the player the NPC follows, at most once in eight frames after a change; returns whether it has one. */
s32 refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(Npc *n) {
    s32 p;

    if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
        if (n->unkFCA == 0) {
            n->unkFCD = 4;
            func_005F3C90(n);
            if (n->unk1024 == NULL) {
                p = 0;
                NPC_MODE2(n, 0);
            } else {
                p = n->unk1024->kind + 1;
            }
            /* match: reading unk1021[1] by name here comes out 1 instruction shorter. */
            if (p != *(u8 *)((s32)n + 0x103E)) {
                n->unk1021[1] = p;
                queue_actor_control_publication_mode_candidate(n, 3);
                n->unkFCA = 8;
            }
            if (p == 0) {
                return 0;
            }
        } else {
            n->unkFCA--;
            return 0;
        }
    } else if (n->unk1021[1] == 0) {
        NPC_MODE2(n, 0);
        return 0;
    }
    return 1;
}
