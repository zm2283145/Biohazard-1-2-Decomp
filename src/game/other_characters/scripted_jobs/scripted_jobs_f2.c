/* FILE 2 ONLY | game > other characters > scripted jobs > scripted_jobs_f2.c */
/* Scripted jobs of computer-run characters. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void tick_actor_saved_transform_restore_sequence_candidate(Thing *t);
void func_00600A70(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);

f32 Char_GetDistance(void *o, f32 *pos);
void Npc_WalkTo(ActorF2 *a, f32 *to);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorF2 *t, s32 a);

extern u32 D_0048FFF4[];
extern u32 D_0048FE80[];
extern u8 D_0074ED30[];
extern u8 D_0074ED34[];
extern u8 D_0074ED38[];
extern f32 D_00249324;

/* Sets unk32 to 0xFF and steps its saved-position restore sequence.
   File 2 only. */
void func_006F8330(Thing *t) {
    t->noHitTimer = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(t);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_006F8340(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_006F8350(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Steps the actor's retry sequence.
   File 2 only. */
void func_006F8360(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Empty function.
   File 2 only. */
void func_006F8370(void) {
}

/* Clears the actor's transition bytes and counts one more transition.
   File 2 only. */
static void func_006F8730(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* In states 0x3F and 0x41 the actor starts a new transition and sends it; state 0x41 also sets flag 0x4000.
   File 2 only. */
void func_006F8750(ActorF2 *a) {
    if (a->room == 0x3F || a->room == 0x41) {
        func_006F8730(a);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
    if (a->room == 0x41) {
        a->unkBB8 |= 0x4000;
    }
}

/* Walks the actor to one of two fixed points (the second while in state 0x41) and holds state 1 while it is not frozen.
   Draft: 5 words differ (the original loads 0x3F into a register it overwrites at once); 8 attempts.
   File 2 only. */
#ifdef NON_MATCHING
void func_006F89F0(ActorF2 *a) {
    u16 i;
    s32 off;

    i = 0;
    switch (a->room) {
    case 0x41:
        i = 1;
        a->unkBB8 |= 0x4000;
        break;
    }
    off = i * 0xC;
    a->unk113C[0] = *(f32 *)(D_0074ED30 + off);
    a->unk113C[1] = *(f32 *)(D_0074ED34 + off);
    a->unk113C[2] = *(f32 *)(D_0074ED38 + off);
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 1);
    if (a->unkBB8 & 0x08000000) {
        a->unkFD3 = 0;
    }
}
#endif

/* Within 20 units of its goal the actor sends a new transition (state 0xD when it is in state 0x41), or sends the
   exit transition 0xA while state 0x3F and global flag 0x400 are set.
   File 2 only. */
void func_006F8AF0(ActorF2 *a) {
    if (a->room == 0x3F && (D_0048FFF4[0] & 0x400)) {
        func_006F8730(a);
        a->unk1168 = 0xA;
        a->unk103E = 0;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        return;
    }
    if (Char_GetDistance(a, a->unk113C) < 20.0f) {
        if (a->room == 0x41) {
            a->unk1014 = 0x4000;
            a->unkFE8 = 1;
            ActorF2_EnterState(a, 0xD);
            func_006F8730(a);
        }
        func_006F8730(a);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* Once the actor's first pose has finished it returns to state 0 and sends a new transition.
   File 2 only. */
void func_006F8C00(ActorF2 *a) {
    if (a->unkFE8 == 0) {
        a->timer0 = 8;
        ActorF2_EnterState(a, 0);
        func_006F8730(a);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* Counts the timer down; when it runs out, sets event flag 0x5D, starts pose 0x65C in state 8 and sends a new
   transition.
   File 2 only. */
void func_006F8C80(ActorF2 *a) {
    s16 c;

    c = a->timer0 - 1;
    a->timer0 = c;
    if (c < 0) {
        EvFlag_PutAsOurs(0x5D, 1);
        a->unkFF0 = 0x65C;
        a->unkFF2 = 0;
        a->unk1167 = 1;
        a->unkFE8 = 1;
        a->unkFD3 = 0xFF;
        ActorF2_EnterState(a, 8);
        func_006F8730(a);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* Starts pose 0x654 in state 8 at a fixed spot while the first pose is not running.
   File 2 only. */
void func_006F8D40(ActorF2 *a) {
    s32 x;

    a->moveFlags = (u16)a->moveFlags | 1;
    if (a->unkFE8 == 0) {
        a->unkFF0 = 0x654;
        a->unkFF2 = 0;
        a->unk1167 = 1;
        a->unkFE8 = 1;
        a->unkFD3 = 0xFF;
        x = 0x3661;
        a->pos[0] = (f32)x;
        a->pos[2] = D_00249324;
        ActorF2_EnterState(a, 8);
    }
}

/* Waits for the global flag 0x10 (set once the actor passes z 6300), then plays its scripted step 0xAD and sends a new
   transition 0xA.
   File 2 only. */
void func_006F91F0(ActorF2 *a) {
    u32 flags;

    flags = D_0048FE80[0];
    if (!(flags & 0x10)) {
        if (!(a->pos[2] <= (f32)0x189C)) {
            D_0048FE80[0] = flags | 0x10;
        }
        if (a->unkBB8 & 0x08000000) {
            a->unkFD3 = 0;
        }
    } else {
        a->unkBB8 |= 0x4000;
        if (a->unkBB8 & 0x08000000) {
            a->act[0] = 1;
            a->act[1] = 0xAD;
            a->act[2] = 0;
            a->act[3] = 0;
        }
    }
    if (a->unkFE8 == 0) {
        ActorF2_EnterState(a, 1);
        func_006F8730(a);
        a->unk1168 = 0xA;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* The same wait for global flag 0x10 without the transition: it returns the actor to state 0.
   File 2 only. */
void func_006F92F0(ActorF2 *a) {
    u32 flags;

    flags = D_0048FE80[0];
    if (!(flags & 0x10)) {
        if (!(a->pos[2] <= (f32)0x189C)) {
            D_0048FE80[0] = flags | 0x10;
        }
        if (a->unkBB8 & 0x08000000) {
            a->unkFD3 = 0;
        }
    } else {
        a->unkBB8 |= 0x4000;
        if (a->unkBB8 & 0x08000000) {
            a->act[0] = 1;
            a->act[1] = 0xAD;
            a->act[2] = 0;
            a->act[3] = 0;
        }
    }
    ActorF2_EnterState(a, 0);
}

/* Starts a fresh transition and sends it when the actor is more than 40 units from the point it saved.
   File 2 only. */
void func_006F93C0(ActorF2 *a) {
    if (!(Char_GetDistance(a, a->unk113C) <= 40.0f)) {
        func_006F8730(a);
        a->unk1168 = 1;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* Returns 1.
   @bug: it tests bit 0x800 of a byte, which is never set.
   File 2 only. */
s32 func_006F9940(u8 *a, u8 *b) {
    return !(b[0x54B] & 0x800);
}
