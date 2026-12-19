/* FILE 2 ONLY | game > other characters > other_characters_2_f2.c */
/* Other characters. */

#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "ver.h"

extern NpcRecord D_003614F0[];

void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void func_00600A70(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void Npc_FindWantedTarget(Npc *n);
f32 Char_GetDistance(ActorF2 *o, f32 *p);
/* match: no prototype, the caller passes none of its arguments. */
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorF2 *a);

/* Resets an NPC: sets flags 9 on its record, clears its action and state bytes, enters state 0 and sets the value at
   0x1168 by the word at 0x105C (40 for 9, 20 for 6, otherwise 0).
   File 2 only. */
void func_006A08C0(ActorF2 *a) {
    NpcRecord *npc;

    npc = &D_003614F0[a->unkFD1];
    npc->flags |= 9;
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
    switch (a->unk105C) {
    case 3:
    default:
        a->unk1168 = 0;
        break;
    case 6:
        a->unk1168 = 20;
        break;
    case 9:
        a->unk1168 = 40;
        break;
    }
}

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_006A09C0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_006A09D0(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_006A09E0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Empty function.
   File 2 only. */
void func_006A0A00(void) {
}
#ifdef NON_MATCHING

/* Step 0 enters state 9 and, when its remembered actor is near (under 300) and that actor's row flag 1 is clear, copies that actor's position and enters state 0xC with step 1; step 1 sends the transition message once the flag at 0xFE8 is clear.
   Draft, 4 words: the switch value and the constant 1 sit in each other's registers (a1 and v1 in the original).
   File 2 only. */
void func_006A0AB0(ActorF2 *a) {
    ActorF2 *target;

    switch (a->unkFEE) {
    case 0:
        if (a->unkFD3 != 9) {
            a->act[0] = 2;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->unkFD4 = 0;
        }
        a->visible = 1;
        a->unkFD3 = 9;
        a->unkFE9 = 8;
        Npc_FindWantedTarget(a);
        target = a->unk1040;
        if (target != NULL && !(300.0f <= Char_GetDistance(a,
                target->pos)) && !(gEnemySetsDead[target->unkBB0 * 0x60] & 1)) {
            *(Vec3 *)a->unkFFC = *(Vec3 *)target->pos;
            a->unk1154 = 1;
            if (a->unkFD3 != 0xC) {
                a->act[0] = 2;
                a->act[1] = 0;
                a->act[2] = 0;
                a->act[3] = 0;
                a->unkFD4 = 0;
            }
            a->visible = 1;
            a->unkFD3 = 0xC;
            a->unkFEE = 1;
            a->unkFE8 = 1;
        }
        break;
    case 1:
        if (a->unkFE8 == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a);
            a->unkFEE = 0;
        }
        break;
    }
}
#endif

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_00712FB0(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_00712FC0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Empty function.
   File 2 only. */
void func_00712FE0(void) {
}

/* Marks the NPC's record as not placed, puts it into state 0 unless it is frozen, and hides it.
   File 2 only. */
void func_00713380(ActorF2 *a) {
    D_003614F0[a->unkFD1].unk7 &= 0xFE;
    ActorF2_EnterState(a, 0);
    a->visible = 0;
}

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_00713CB0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_00713CD0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Empty function.
   File 2 only. */
void func_00713CF0(void) {
}
