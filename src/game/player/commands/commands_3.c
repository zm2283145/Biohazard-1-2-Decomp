/* BOTH GAMES | game > player > commands > commands_3.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records D_003614F0. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ENTITY_ID_IS_INT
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

/* An NPC's turn in a conversation (at 0x10A4). */
typedef struct {
    s8 state;           /* 0x0 */
    u8 unk1[7];
    s16 timer;          /* 0x8 */
    u8 unkA[2];
    s16 wait;           /* 0xC */
} NpcCycle;
extern Npc *gNpcList;             /* the list */
extern DrawObjFull gPlayers[];
extern DrawObjFull *gEnemyList;     /* the things */
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, u8 id, u8 *b, u8 player);   /* (marks.c: s32s) */
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
void *Talk_FindTalker(s32 a, u16 model, s32 b);
s32 Talk_IsSpeaker(s32 a, u16 model);
f32 Char_GetDistance(Npc *n, f32 *pos);

/* Both games. */
void publish_zero_actor_transition_payload_candidate(u8 slot) {
    u8 b[4];

    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    enqueue_four_byte_entity_payload_for_matching_registry_owner(1, slot, b, gGame.playerNo);
}

/* Steps NPC n's conversation turn b: waits for a speaker as its model (Talk_FindTalker) and the
   length of its line (0xDBC), asks to talk (0xDA8), holds while Talk_IsSpeaker says so, then
   waits again.
   Both games. */
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *b) {
    void *m;

    switch (b->state) {
    case 0:
        b->timer = 0;
        m = Talk_FindTalker(1, n->npcModel, 3);
        if (m != NULL) {
            b->timer = FIELD(m, s16, VER(0xDBC, 0xDCC)) / 2 + VER(0x10, 0x1E);
            b->state = 1;
        } else if (b->wait == 0) {
            if (n->visible != 0) {
                FIELD(n, u8, VER(0xDA8, 0xDAC)) = 1;
            }
            b->wait = 8;
        } else {
            b->wait--;
        }
        break;
    case 1:
        if (b->timer == 0) {
            b->timer = 0;
            b->state = 0;
            m = Talk_FindTalker(1, n->npcModel, 3);
            if (m != NULL) {
                b->timer = FIELD(m, s16, VER(0xDBC, 0xDCC)) + VER(0x10, 0x1E);
                b->state = 2;
            }
        } else {
            b->timer--;
        }
        break;
    case 2:
        b->state = 3;
        FIELD(n, u8, VER(0xDA8, 0xDAC)) = 1;
        break;
    case 3:
        b->timer--;
        if (Talk_IsSpeaker(1, n->npcModel) == 0) {
            b->state = 4;
        }
        break;
    case 4:
        if (--b->timer < 0) {
            b->state = 0;
            b->timer = 0;
            b->wait = 8;
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c. */
/* An NPC's life: 2 dead (0xBA0 & 0x20), 1 dying once its action is 3 or later, else 0.
   File 1 only. */
s32 Npc_GetLifeState(Npc *n) {
    s32 f = n->status;

    if (f & 0x20) {
        return 2;
    }
    if (f & 0x200) {
        return n->act[0] >= 3;
    }
    return 0;
}

/* The NPC's state becomes s (0xFCF), its steps from the start.
   Both games. */
void Npc_SetState(Npc *n, s8 s) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->state = s;
}

/* Whether player p will do: 2 not (gone, hidden or down: 0xBA0 & 0x1E0), 1 the NPC is held
   (0xBA0 & 0x80000), 0 yes. */
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p);

/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c. */
/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c.
   File 1 only. */
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->status & 0x80000) {
            return 1;
        }
        return (p->status & 0x1E0) ? 2 : 0;
    }
    return 2;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Finds what the NPC looks for (0xFCD's way, 0xFF6) into 0x1024: 0 the player numbered, 1 the
   character, 2 the NPC of that model, 3 the thing of that kind, 4/5 the nearest/farthest player
   in its room (within 0xFD8), 6/7 NPCs and 8/9 things the same way, 10 its target.
   File 1 only. */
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
                    d = Char_GetDistance(n, q->pos);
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
                d = Char_GetDistance(n, q->pos);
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
            if (p->active) {
                d = Char_GetDistance(n, p->pos);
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
                d = Char_GetDistance(n, p->pos);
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
                d = Char_GetDistance(n, p->pos);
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
                d = Char_GetDistance(n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 10:
        best = (DrawObjFull *)n->unk24;
        break;
    }
    n->found = best;
}

/* Queues a pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request (0x1138, 0x1139).
   Both games. */
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind) {
    n->unk1138 = 1;
    n->unk1139 = kind;
}

/* Empty (a debug hook).
   Both games. */
void actor_command_post_update_original_noop(Npc *n) {
}

/* Plays the NPC's queued pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request (0x1139), once.
   Both games. */
void flush_queued_actor_control_publication_candidate(Npc *n) {
    if (n->unk1138) {
        n->unk1138 = 0;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, n->unk1139);
    }
}

/* Queues message 1 for id with the bytes 1, 1, b, c for our player.
   Both games. */
void publish_actor_transition_pair_payload_candidate(u8 id, s32 b, s32 c) {
    u8 m[4];

    m[2] = b;
    m[3] = c;
    m[0] = 1;
    m[1] = 1;
    enqueue_four_byte_entity_payload_for_matching_registry_owner(1, id, m, gGame.playerNo);
}
