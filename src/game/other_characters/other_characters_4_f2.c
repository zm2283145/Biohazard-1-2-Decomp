/* FILE 2 ONLY | game > other characters > other_characters_4_f2.c */
/* GAME.BIN (File 2 only): the first states of one non-player character kind (the third of its unit, which clears
   the transition bytes in func_00713EA0 further down). */

#include "common.h"
#include "actor_f2.h"

s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorF2 *t, s32 a);
void func_00713EA0(ActorF2 *a);

extern u32 D_0048FE78[];
extern NpcRecord D_003614F0[];

/* Sets up the actor's record and returns it to state 0; the first transition's length depends on its mode.
   File 2 only. */
void func_00713BB0(ActorF2 *a) {
    NpcRecord *r;

    r = &D_003614F0[a->unkFD1];
    r->flags |= 9;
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
        a->unk1168 = 0x14;
        break;
    case 9:
        a->unk1168 = 0x28;
        break;
    }
}

/* Waits for global flag 0x40 to start the actor's single transition (pose 0x65E), then hides the actor once the
   flag 0x10 it set is seen.
   File 2 only. */
void func_00713D80(ActorF2 *a) {
    u32 flags;

    a->unkBB8 |= 0x4000;
    a->unkBB8 |= 0x10000000;
    a->moveFlags = (u16)a->moveFlags | 2;
    switch (a->unk1168) {
    case 0:
        flags = D_0048FE78[0];
        if (flags & 0x10) {
            a->visible = 0;
        } else if (flags & 0x40) {
            D_0048FE78[0] = flags | 0x10;
            a->unk1178 = 0;
            a->unkFF0 = 0x65E;
            a->unkFF2 = 0;
            a->unk1167 = 1;
            a->unkFE8 = 1;
            ActorF2_EnterState(a, 8);
            func_00713EA0(a);
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        }
        break;
    case 1:
        if (a->unkFE8 == 0) {
            a->visible = 0;
        }
        break;
    }
}
