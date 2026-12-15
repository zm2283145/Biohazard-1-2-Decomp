/* FILE 1 ONLY | game > other characters > command steps > command_steps_2_f1.c */
/* Steps of the commands of computer-run characters. */

#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "uiscreen.h"

s32 Npc_GetLifeState(Npc *n);
void admit_actor_6c_command_sequence(Npc *n);
void dispatch_room8_four_demo_phases(Npc *n);
s32 tick_actor_related_record_retry_sequence_candidate(Npc *n, u8 *c);
s32 publish_zero_actor_transition_payload_candidate(u8 id);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
void wait_global4_then_resolve_target_enqueue(Npc *n);
void start_motion_six_then_wait_fcc(Npc *n);
void func_00692560(Npc *n);
void func_00692820(Npc *n);
void func_00692A20(Npc *n);

typedef struct {
    u8 pad[0xBA0];
    s32 bits;        /* 0xBA0 */
    u8 padBA4[0xBB4 - 0xBA4];
    u16 unkBB4;
    u8 padBB6[0xFB7 - 0xBB6];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3;
    s16 request;     /* 0xFD4 */
    u8 padFD6[0x1155 - 0xFD6];
    s8 flag1155;
} ScenarioView;

extern u16 D_003065AA[];
extern s32 D_0048AD94[];

/* Runs the room 8 demo phases while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void classify_command_admission_or_tick_room8(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        dispatch_room8_four_demo_phases(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10A4);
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

/* Room 8 runs one of four demo phase steps by the phase word at 0x1150; room 11 runs its waypoint cycle step. */
void dispatch_room8_four_demo_phases(Npc *n) {
    u16 room = n->unk1E2;

    if (room == 8) {
        switch (n->unk1150) {
        case 0:
            wait_global4_then_resolve_target_enqueue(n);
            return;
        case 1:
            start_motion_six_then_wait_fcc(n);
            return;
        case 2:
            func_00692560(n);
            return;
        case 3:
            func_00692820(n);
            return;
        }
    } else if (room == 11) {
        func_00692A20(n);
    }
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void gate_actor_6c_command_adapter(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        admit_actor_6c_command_sequence(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10A4);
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
