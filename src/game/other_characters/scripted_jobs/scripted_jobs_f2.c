/* FILE 2 ONLY | game > other characters > scripted jobs > scripted_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's scripted computer-run character: its states (copies of File 1's in scripted_jobs.c) and the phases of one
   character's scripted job in rooms 0x3F and 0x41 (63 and 65; the scenario is not shown here). The table of those
   phases is still in assembly, so nothing in our C calls the phase steps by name. In File 2 ActorF2_EnterState sets the
   character's way (how it moves: 0 stand, 1 walk, 8 play a scripted motion, 0xD turn to a given facing); see
   ../command_steps/command_steps.c. Places are given as (across, height, along) in game units.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "crow_actions.h"
#include "gamedecl.h"
#include "npc_fixed_route_f2.h"

/* An NPC's conversation turn (NpcCycle), at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void tick_actor_saved_transform_restore_sequence_candidate(Thing *t);
void func_00600A70(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);

f32 Char_GetDistance(void *o, f32 *pos);
void Npc_WalkTo(Npc *a, f32 *to);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorF2 *t, s32 a);

extern u32 D_0048FE80[];
extern u8 D_0074ED30[];
extern u8 D_0074ED34[];
extern u8 D_0074ED38[];
extern f32 D_00249324;

Vec3 D_0074ED50[6] = {
    {7630.0f, 1500.0f, 3806.0f}, {7213.0f, 1600.0f, 3796.0f}, {6793.0f, 1600.0f, 4216.0f},
    {6753.0f, 1600.0f, 5565.0f}, {6843.0f, 1600.0f, 6555.0f}, {7000.0f, 1600.0f, 7563.0f},
};

/* State 5 (File 1's set_no_hit_timer_and_restore_saved_pose): makes the character impossible to hit (no-hit timer
   0xFF) and restores its saved pose step by step. File 2's scripted-character update (func_006F80B0) runs it every
   frame while the character is in this state.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_006F8330(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    tick_actor_saved_transform_restore_sequence_candidate(t);
}

/* State 6 (File 1's Npc_StepRoomTransfer): walks the character along its route into the next room. File 2's
   scripted-character update (func_006F80B0) runs it every frame while the character is in this state.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_006F8340(Npc *n) {
    func_00600A70(n);
}

/* State 3 (File 1's step_wait_for_life_to_settle): waits for the character's life to settle. File 2's
   scripted-character update (func_006F80B0) runs it every frame while the character is in this state.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_006F8350(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* State 7 (File 1's step_conversation_turn_with_cycle): runs the character's conversation turn. File 2's
   scripted-character update (func_006F80B0) runs it every frame while the character is in this state.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_006F8360(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* State 4 (File 1's Npc_StepDead), a dead character: does nothing. File 2's scripted-character update
   (func_006F80B0) runs it every frame while the character is in this state.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_006F8370(void) {
}

/* File 2's Job_AdvanceNpcStep: moves a scripted character on to the next phase of its job (its phase number, byte
   0x1168) and clears the phase's own step counters. The phase steps below call it.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
static void func_006F8730(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* File 2: one phase of the scripted character's job. In room 0x3F or 0x41 it moves on to the next phase (func_006F8730)
   and tells the other players; in room 0x41 it also sets its status bit 0x4000 (its use is not known yet). Runs every
   frame while the job is in this phase; elsewhere it waits.
   Games: File 2 only.
   Versions: Japanese.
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

/* File 2: one phase of the scripted character's job: walks the character (way 1) to one of two set places ((7830, 1500,
   3550), or in room 0x41 (13955, 400, 3480), which also sets its status bit 0x4000; D_0074ED30). When it is held
   (status bit 0x08000000: a scripted action running) its way is set back to 0. Runs every frame while the job is in
   this phase.
   Not finished: a first draft that does not rebuild the original yet (5 instructions differ), so the game uses the
   original's code.
   Games: File 2 only.
   Versions: Japanese.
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
    Npc_WalkTo((Npc *)a, a->unk113C);
    ActorF2_EnterState(a, 1);
    if (a->unkBB8 & 0x08000000) {
        a->unkFD3 = 0;
    }
}
#endif

/* File 2: one phase of the scripted character's job, every frame. In room 0x3F, once event flag 0x2A is set (bit 0x400
   of D_0048FFF4, word 1 of the event flags) it jumps to phase 10 and tells the others. Otherwise, within 20 game units
   of its goal it moves on to the next phase and tells the other players. In room 0x41 it first turns to face 0x4000 (a
   quarter turn; 0x10000 is a full turn; way 0xD) and moves on two phases, not one (it calls func_006F8730 twice).
   Games: File 2 only.
   Versions: Japanese.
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

/* File 2: one phase of the scripted character's job, every frame: once its turn or motion has finished (byte 0xFE8 back
   to 0), it stands (way 0), starts an 8-frame wait (about a quarter of a second) in timer0, moves on to the next phase
   and tells the other players.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_006F8C00(ActorF2 *a) {
    if (a->unkFE8 == 0) {
        a->timer0 = 8;
        ActorF2_EnterState(a, 0);
        func_006F8730(a);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* File 2: one phase of the scripted character's job, every frame: counts its wait (timer0, frames at 30 a second) down;
   then sets event flag 0x5D, plays scripted motion 0x65C (way 8; what it looks like is not known yet), moves on to the
   next phase and tells the other players.
   Games: File 2 only.
   Versions: Japanese.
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

/* File 2: one phase of the scripted character's job, every frame: walls do not stop it (move flag 1). While no motion
   of its own is running (byte 0xFE8 is 0), it is put at a set place (across 13921, along 3490.6 game units; D_00249324)
   and plays scripted motion 0x654 (way 8; what it looks like is not known yet).
   Games: File 2 only.
   Versions: Japanese.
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

/* Until the global flag 0x10 is set, walks the actor along six fixed points, to the nearest one when its way is
   blocked, and on to action 0xD at the end; with the flag set it plays its scripted step 0xAD.
   Runs when Npc_RunRoomStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Npc_WalkFixedRoute(ActorF2 *a) {
    WaitingNpc *w = (WaitingNpc *)a;
    s32 hit;
    f32 far;
    f32 d;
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
    ActorF2_EnterState(a, 1);
    if (w->wait == 0) {
        *(Vec3 *)a->unkFFC = D_0074ED50[a->unk103E];
        if ((Coll_IsBlockedOnGrid0(a->pos, a->unkFFC, 0x4FFFF, 0, &hit) == 1 || (a->wallFlags & 1)) && a->unk103E > 1) {
            s32 i;
            s32 best;
            best = 0;
            far = 10000;
            for (i = 0; i < 6; i++) {
                d = Char_GetDistance(a, &D_0074ED50[i].x);
                if (far > d) {
                    far = d;
                    best = i;
                }
            }
            *(Vec3 *)a->unkFFC = D_0074ED50[best];
            w->wait = 60;
            a->unk103E = best;
        } else if (Char_GetDistance(a, a->unkFFC) < 20.0f) {
            a->unk103E++;
            if (a->unk103E > 5) {
                func_006F8730(a);
                a->unk1168 = 0xC;
                pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
            } else {
                a->unk1014 = (s16)get_yaw_between_points(a->pos, &D_0074ED50[a->unk103E].x);
                if (flAbs((u16)a->unk1014 - a->rot[1]) < 1024.0f) {
                    a->unkFE8 = 1;
                    ActorF2_EnterState(a, 0xD);
                    func_006F8730(a);
                    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
                }
            }
        } else {
            s32 best;
            s32 i;
            far = Char_GetDistance(a, a->unkFFC);
            best = 0;
            for (i = 0; i < 6; i++) {
                d = Char_GetDistance(a, &D_0074ED50[i].x);
                if (far > d) {
                    far = d;
                    best = i;
                }
            }
            if (best > a->unk103E) {
                *(Vec3 *)a->unkFFC = D_0074ED50[best];
                a->unk103E = best;
            }
        }
    } else {
        w->wait--;
        if (Char_GetDistance(a, a->unkFFC) < 20.0f) {
            w->wait = 0;
        }
    }
}

/* File 2: one phase of the scripted character's job, every frame. Until player flag 0x84 is set (bit 0x10 of
   D_0048FE80, word 4 of the first flag bank) it waits, and sets that flag itself once it is past 6300 game units along
   the room; while it waits a held character's way is set back to 0. Once the flag is set it sets its status bit 0x4000,
   and a held character (status bit 0x08000000) is put into step 0xAD of action 1 (what that step shows is not known
   yet). Every frame, waiting or not, once its motion has ended (byte 0xFE8 back to 0) it walks (way 1), jumps to phase
   10 and tells the others.
   Games: File 2 only.
   Versions: Japanese.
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

/* File 2: one phase of the scripted character's job, every frame: the same wait for player flag 0x84 as func_006F91F0
   (it sets the flag past 6300 game units along the room; then a held character goes to action 1 step 0xAD), but it then
   stands (way 0) and does not change phase.
   Games: File 2 only.
   Versions: Japanese.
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

/* File 2: one phase of the scripted character's job, every frame: when the character is more than 40 game units from
   the place it was going to (its goal, kept from byte 0x113C), it goes back to phase 1 (to walk there again) and tells
   the others.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_006F93C0(ActorF2 *a) {
    if (!(Char_GetDistance(a, a->unk113C) <= 40.0f)) {
        func_006F8730(a);
        a->unk1168 = 1;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* File 2: answers whether bit 0x800 of a character's motion kind (the byte at 0x54B of its record) is clear; like File
   1's motion_kind_bit_29_clear. Code still in assembly calls it.
   @bug: one byte never holds bit 0x800, so it always answers 1 and the test does nothing.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 func_006F9940(u8 *a, u8 *b) {
    return !(b[0x54B] & 0x800);
}
