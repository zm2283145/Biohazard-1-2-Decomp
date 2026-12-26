/* FILE 2 ONLY | game > player > commands > commands_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's own copies of four NPC and player pieces from commands_npc_conversation.c and player_cancel_for_reaction.c.
   File 2's NPC data differs from File 1's (ActorSaved here), so the shared C does not rebuild File 2.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#include "effect.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "game_player_types.h"
#include "game_player_commands_f2_decls.h"
#include "commands_f2_decls.h"

void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, ActorSaved *b);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorSaved *a, s32 kind);
f32 Char_GetFloorDistance(ActorSaved *a, f32 *to);


/* While flag 0x08000000 is clear, marks the actor as resting in the given mode: its action bytes are cleared when the
   mode changes. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: a macro, as the original
   writes it out in each of its places. */
#define SET_RESTING_MODE(a, mode) \
    do { \
        if (!((a)->flags & 0x08000000)) { \
            if ((a)->unkFD3 != (mode)) { \
                (a)->act[0] = 0; \
                (a)->act[1] = 0; \
                (a)->act[2] = 0; \
                (a)->act[3] = 0; \
                (a)->unkFD4 = 0; \
            } \
            (a)->unkFD3 = (mode); \
            (a)->visible = 1; \
        } \
    } while (0)

/* Whether player p can be what the NPC looks for: answers 2 for "no" (not there, not shown, or hurt, dying or dead:
   any of status bits 0x20 to 0x100), 1 for "not now" (the NPC is held in a pair: status bit 0x8000000, the pair
   mark), 0 for "yes". Name: worked out from what it does.

   When it runs: when an NPC looks for the player it wants (Npc_FindWantedTarget).
   How the games differ: File 1's pair bit is 0x80000.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->status & 0x8000000) {
            return 1;
        }
        return (p->status & 0x1E0) ? 2 : 0;
    }
    return 2;
}

/* Finds whom the NPC looks for, by its findKind, and keeps it in `found`: the player, character, NPC model or enemy
   with the number findWho (0 to 3), the nearest (4) or furthest (5) fit player in the room, the nearest NPC (6, 7) or
   enemy that is not dead (8, 9), or its target (10).
   Runs when Npc_WaitForCharacterWithin300, refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate, func_007131C0 and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Npc_FindWantedTarget(Npc *n) {
    DrawObjFull *best = NULL;
    s32 i;
    DrawObjFull *p;
    f32 d;
    f32 bd;
    s32 r;

    switch (n->findKind) {
    case 0:
        for (i = 0, p = gPlayers; i < 8; i++, p++) {
            if (p->active && p->room == n->room && p->kind == n->findWho) {
                best = p;
                break;
            }
        }
        break;
    case 1: {
        DrawObjFull *q;
        s32 j;

        for (j = 0, q = gPlayers; j < 8; j++, q++) {
            if (q->active && q->room == n->room && q->character == n->findWho) {
                best = q;
                break;
            }
        }
        break;
    }
    case 2:
        for (p = (DrawObjFull *)gNpcList; p != NULL; p = p->next) {
            if (p->active && p->npcModel == n->findWho) {
                best = p;
                break;
            }
        }
        break;
    case 3:
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active && p->kind == n->findWho) {
                best = p;
                break;
            }
        }
        break;
    case 4: {
        DrawObjFull *q;
        s32 j;

        bd = n->followDistance;
        for (q = gPlayers, j = 0; j < 8; j++, q++) {
            if (q->active && q->room == n->room) {
                r = classify_actor_command_target_active_and_saved_link_policy_candidate(n, q);
                if (r == 0) {
                    d = Char_GetDistance((DrawObjFull *)n, q->pos);
                    if (!(bd <= d)) {
                        bd = d;
                        best = q;
                    }
                } else if (r == 1) {
                    best = &gPlayers[(u16)n->unkC66];
                }
            }
        }
        break;
    }
    case 5: {
        DrawObjFull *q;
        s32 j;

        bd = n->followDistance;
        for (q = gPlayers, j = 0; j < 8; j++, q++) {
            if (q->active && q->room == n->room) {
                d = Char_GetDistance((DrawObjFull *)n, q->pos);
                if (bd < d) {
                    bd = d;
                    best = q;
                }
            }
        }
        break;
    }
    case 8:
        bd = 10000;
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active && !(gEnemySets[p->character].dead & 1)) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 9:
        bd = 0.0f;
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 6:
        bd = 10000;
        for (p = (DrawObjFull *)gNpcList; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 7:
        bd = 0.0f;
        for (p = (DrawObjFull *)gNpcList; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 10:
        best = (DrawObjFull *)n->target;
        break;
    }
    n->found = best;
}

/* Says whether an NPC lives: 2 dead (status bit 0x40, File 2's dead mark), 1 hurt (status bit 0x400, File 2's
   "being hurt" mark, while in the hurt action, action 3, or later; it also clears unkFCC, a byte of the NPC's not
   named yet), else 0 (alive and well). Name: worked out from what it does.

   When it runs: once a frame from File 2's NPC commands and jobs (run_npc_commands_while_alive and others).
   How the games differ: File 1 tests bits 0x20 and 0x200.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Npc_GetLifeState(DrawObjFull *n) {
    s32 f = n->status;

    if (f & 0x40) {
        return 2;
    }
    if (f & 0x400) {
        if (n->act[0] < 3) {
            return 0;
        }
        n->unkFCC = 0;
        return 1;
    }
    return 0;
}

/* State 5 of an NPC (put back at its saved place; the NPC's states: 2 alive, 3 hurt, 4 dead, 5 this): it is set at
   its saved place and walked onto the floor there. You see the person reappear and walk a step. Pieces, by step:
     0   hide it, set it at its saved place and heading, and tell the others; func_34A530 is called with 160 game
         units and that place and heading (assembly, not yet in C)
     1-2 wait 5 frames (the count unkFE0), then show it walking
     3   walk until it is within 20 game units of the place (or held in a pair); tell the others
     4   done: back to state 2 (alive)
     10  done at once: state 2, shown
   unkFEB (set to 2 at the end) is a byte of the NPC's not named yet. Runs once a frame in state 5. Name: worked out
   from what it does.
   Code note: pieces 1, 2 and 3 run on into the next, as in the original.

   How the games differ: File 1's copy is in commands_npc_conversation.c.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void tick_actor_saved_transform_restore_sequence_candidate(ActorSaved *a) {
    f32 distance;

    switch (a->step) {
    case 0:
        a->visible = 0; /* not drawn */
        a->step++;
        a->unk1048 = 0;
        a->flags |= 0x4000;
        a->flags &= ~0x08000000;
        SET_RESTING_MODE(a, 0);
        route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(a->unk1170, a);
        *(Vec3Copy *)a->pos = *(Vec3Copy *)a->savedPos;
        a->yaw = a->savedYaw;
        a->restoreYaw = a->yaw;
        *(Vec3Copy *)a->restorePos = *(Vec3Copy *)a->pos;
        a->unkFE0 = 5;
        func_34A530(160.0f, a->restorePos, a->restoreYaw);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        return;
    case 1:
        a->step++;
    case 2:
        a->flags &= ~0x08000000;
        if (a->unkFE0 != 0) {
            a->unkFE0--;
            return;
        }
        a->step++;
        SET_RESTING_MODE(a, 1);
        a->visible = 1; /* drawn */
    case 3:
        distance = Char_GetFloorDistance(a, a->restorePos);
        if (a->flags & 0x08000000) {
            a->step++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        } else if (distance < 20.0f) {
            a->flags &= ~0x4000;
            a->step++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
            return;
        } else {
            SET_RESTING_MODE(a, 1);
            break;
        }
    case 4:
        a->flags &= ~0x4000;
        a->unkFEB = 2;
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    case 10:
        a->unkFEB = 2;
        a->visible = 1; /* drawn */
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    }
}

/* Drops what a character was doing so a reaction can start: no command is pending, the "script's command" status
   mark (File 2's bit 0x1000) comes off, and when a script held its controls (unkBD0) the buttons are let go. You
   see the character break off and react. Runs from Char_StartReaction and reaction 0 (the first entry of the
   reaction table).
   Name: worked out from what it does.

   How the games differ: File 1 clears status bit 0x200000.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o) {
    D_0048AC10.commandPending = 0;
    o->status &= ~0x1000;
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}
