/* FILE 2 ONLY | game > talk > conditions > conditions_f2.c */
/* Conditions that decide which line or event is allowed. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "rwork.h"
#include "gamecond.h"
#include "job.h"
#include "thing.h"

/* Halfwords of a player that File 2 keeps inside unkD10 and unkD30. */
#define HALF_D18(p) (*(u16 *)&(p)->unkD10[4])
#define HALF_D1A(p) (*(u16 *)&(p)->unkD10[6])
#define HALF_D34(p) (*(u16 *)(p)->unkD30)
s8 test_actor_inventory_resource_predicate_by_selector_candidate(DrawObjFull *p, s32 sel);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *p);
s32 pack_actor_health_d14_and_ba0_status(DrawObjFull *p);
s32 pack_actor_health_d14(DrawObjFull *p);
s32 pack_actor_health_d14_and_ba0_hundred(DrawObjFull *p);

typedef struct CondRec {
    u8 unk0;
    u8 op; /* 0x01 */
    u8 unk2[2];
    s32 value; /* 0x04 */
} CondRec;

extern ActorD gPlayers[];
extern ActorD *gEnemyList;
ActorD *Npc_FindByModel(s32 i);

extern DrawObjFull *gNpcList;     /* the NPCs in use */

#define WORDS_D38(p) ((u32 *)((u8 *)(p) + 0xD38))
#define WORDS_D58(p) ((u32 *)((u8 *)(p) + 0xD58))
s32 func_006BBCB0(void);
s32 get_open_file_page(void);

/* Compares the u16 at 0xD18 of p with val, by the comparison the condition names (==, !=, <, >, <=, >=).
   File 2 only. */
s32 func_005CB440(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return HALF_D18(p) == c->val;
    case 1:
        return HALF_D18(p) != c->val;
    case 2:
        return HALF_D18(p) < c->val;
    case 3:
        return HALF_D18(p) > c->val;
    case 4:
        return HALF_D18(p) <= c->val;
    case 5:
        return HALF_D18(p) >= c->val;
    default:
        return 0;
    }
}

/* Compares the u16 at 0xD1A of p with val, by the comparison the condition names (==, !=, <, >, <=, >=).
   File 2 only. */
s32 func_005CB4F0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return HALF_D1A(p) == c->val;
    case 1:
        return HALF_D1A(p) != c->val;
    case 2:
        return HALF_D1A(p) < c->val;
    case 3:
        return HALF_D1A(p) > c->val;
    case 4:
        return HALF_D1A(p) <= c->val;
    case 5:
        return HALF_D1A(p) >= c->val;
    default:
        return 0;
    }
}

/* Script condition: counts the other visible actors in this actor's room and compares the count with the record's value by the record's operator.
   File 2 only. */
s32 func_005CB690(CondRec *rec) {
    u8 count = 0;
    ActorD *actor;
    u8 i;
    u32 localKind;
    u16 *localRoom;

    localKind = *(u8 *)0x4912BD;
    localRoom = &gPlayers[localKind].room;

    for (i = 0; i < 8; i++) {
        actor = &gPlayers[i];
        if (actor->active != 0) {
            if (actor->visible != 0 && localKind != actor->kind && actor->room == *localRoom) {
                count++;
            }
        }
    }
    switch (rec->op) {
    case 0:
        return count == rec->value;
    case 1:
        return count != rec->value;
    case 2:
        return count < rec->value;
    case 3:
        return count > rec->value;
    case 4:
        return count <= rec->value;
    case 5:
        return count >= rec->value;
    }
    return 0;
}

/* Script condition: compares the record's value with the character of the player the actor talks to (0xDD2); fails for
   an NPC (0xDD7 not negative) and for nobody.
   File 2 only. */
s32 func_005CB9C0(CondRecord *r, ActorD *a) {
    s16 slot;

    if (a->unkDD7 >= 0) {
        return 0;
    }
    slot = a->unkDD2;
    if (slot < 0) {
        return 0;
    }
    if (r->invert == 0) {
        return r->value == gPlayers[slot].unkBB0;
    }
    if (r->invert == 1) {
        return r->value != gPlayers[slot].unkBB0;
    }
    return 0;
}

/* The same condition as func_005CB9C0, for the second kind of script record.
   File 2 only. */
s32 func_005CBA60(CondRecord *r, ActorD *a) {
    s16 slot;

    if (a->unkDD7 >= 0) {
        return 0;
    }
    slot = a->unkDD2;
    if (slot < 0) {
        return 0;
    }
    if (r->invert == 0) {
        return r->value == gPlayers[slot].unkBB0;
    }
    if (r->invert == 1) {
        return r->value != gPlayers[slot].unkBB0;
    }
    return 0;
}

/* Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not).
   File 2 only. */
s32 func_005CBB00(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->listenerPlayer < 0) {
        return 0;
    }
    m = p->listener;
    if (m < 0) {
        return 0;
    }
    q = gNpcList;
    while (q != NULL) {
        /* @bug: next is read only for an active one, so an inactive one in the list hangs the game here. */
        if (q->active != 0) {
            if (q->npcModel == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == q->npcModel;
    }
    if (c->not == 1) {
        return c->val != q->npcModel;
    }
    return 0;
}

/* Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not).
   File 2 only. */
s32 func_005CBBB0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->listenerPlayer < 0) {
        return 0;
    }
    m = p->listener;
    if (m < 0) {
        return 0;
    }
    q = gNpcList;
    while (q != NULL) {
        /* @bug: next is read only for an active one, so an inactive one in the list hangs the game here. */
        if (q->active != 0) {
            if (q->npcModel == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == q->npcModel;
    }
    if (c->not == 1) {
        return c->val != q->npcModel;
    }
    return 0;
}

/* Compares the frame count at 0xD2C of p, in seconds, with val, by the comparison the condition names.
   File 2 only. */
s32 func_005CC6C0(TalkCond *c, DrawObjFull *p) {
    u32 seconds = (u32)p->unkD28 / 60;

    switch (c->not) {
    case 0:
        return seconds == (u32)c->val;
    case 1:
        return seconds != (u32)c->val;
    case 2:
        return seconds < (u32)c->val;
    case 3:
        return seconds > (u32)c->val;
    case 4:
        return seconds <= (u32)c->val;
    case 5:
        return seconds >= (u32)c->val;
    default:
        return 0;
    }
}

/* Compares the frame count at 0xD30 of p, in seconds, with val, by the comparison the condition names.
   File 2 only. */
s32 func_005CC760(TalkCond *c, DrawObjFull *p) {
    u32 seconds = (u32)p->unkD2C / 60;

    switch (c->not) {
    case 0:
        return seconds == (u32)c->val;
    case 1:
        return seconds != (u32)c->val;
    case 2:
        return seconds < (u32)c->val;
    case 3:
        return seconds > (u32)c->val;
    case 4:
        return seconds <= (u32)c->val;
    case 5:
        return seconds >= (u32)c->val;
    default:
        return 0;
    }
}

/* Whether byte 0x54B of p is arg (val set), or is not arg (val 0).
   File 2 only. */
s32 func_005CC800(TalkCond *c, DrawObjFull *p) {
    if (c->val != 0) {
        return c->arg == p->motionKind;
    }
    return c->arg != p->motionKind;
}

/* Script condition: compares the record's value with byte 0x54B of the character the actor talks to (a player by 0xDD2,
   or an NPC through Npc_FindByModel when 0xDD7 is not negative). Passes on equal when the word at 4 is set and on
   different when it is clear; fails when there is nobody.
   File 2 only. */
s32 func_005CC840(CondRecordW *r, ActorD *a) {
    ActorD *e;

    if (a->unkDD7 < 0) {
        s16 slot = a->unkDD2;

        if (slot < 0) {
            return 0;
        }
        e = &gPlayers[slot];
    } else {
        e = Npc_FindByModel(a->unkDD2);
        if (e == NULL) {
            return 0;
        }
    }
    if (r->equal != 0) {
        return r->value == e->motionKind;
    }
    return r->value != e->motionKind;
}

/* Compares the u16 at 0xD34 of p with val, by the comparison the condition names (==, !=, <, >, <=, >=).
   File 2 only. */
s32 func_005CC9D0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return HALF_D34(p) == c->val;
    case 1:
        return HALF_D34(p) != c->val;
    case 2:
        return HALF_D34(p) < c->val;
    case 3:
        return HALF_D34(p) > c->val;
    case 4:
        return HALF_D34(p) <= c->val;
    case 5:
        return HALF_D34(p) >= c->val;
    default:
        return 0;
    }
}

/* Compares word arg of the array at 0xD38 of p with val, by the comparison the condition names (==, !=, <, >, <=, >=).
   File 2 only.
   */
/* match: the word is read into a local for == and != (the original's xor operand order). */
s32 func_005CCFD0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = WORDS_D38(p)[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = WORDS_D38(p)[c->arg];

        return f != c->val;
    }
    case 2:
        return WORDS_D38(p)[c->arg] < c->val;
    case 3:
        return WORDS_D38(p)[c->arg] > c->val;
    case 4:
        return WORDS_D38(p)[c->arg] <= c->val;
    case 5:
        return WORDS_D38(p)[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* The same for the array at 0xD58 of p.
   File 2 only. */
/* match: the word is read into a local for == and !=, as above. */
s32 func_005CD0C0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = WORDS_D58(p)[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = WORDS_D58(p)[c->arg];

        return f != c->val;
    }
    case 2:
        return WORDS_D58(p)[c->arg] < c->val;
    case 3:
        return WORDS_D58(p)[c->arg] > c->val;
    case 4:
        return WORDS_D58(p)[c->arg] <= c->val;
    case 5:
        return WORDS_D58(p)[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Packs a character's state into one number: 0x100 plus its range of the u16 at 0xD18 (below 400, below 600 or above),
   plus 3, 6 or 9 for its health (below 20%, below 50% or above; nothing below 2%), with 0x10 for status 1 or 0x20 for
   status 2.
   File 2 only. */
s32 pack_actor_health_d14_and_ba0_status(DrawObjFull *o) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)o->hp / (f32)o->maxHp));
    if (FIELD(o, u16, 0xD18) < 400) {
        r = 0x100;
    } else if (FIELD(o, u16, 0xD18) < 600) {
        r = 0x101;
    } else {
        r = 0x102;
    }
    /* match: the status is read in both arms; read once after them, two instructions go. */
    if (pct < 2) {
        w = o->status;
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = o->status;
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

/* Packs a character's state into one number: 0x200 plus its range of the u16 at 0xD18 (below 200, below 800 or above),
   plus 3, 6 or 9 for its health (below 20%, below 50% or above; nothing below 2%), with 0x10 for status 1 or 0x20 for
   status 2.
   File 2 only. */
s32 pack_actor_health_d14(DrawObjFull *o) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)o->hp / (f32)o->maxHp));
    if (FIELD(o, u16, 0xD18) < 200) {
        r = 0x200;
    } else if (FIELD(o, u16, 0xD18) < 800) {
        r = 0x201;
    } else {
        r = 0x202;
    }
    /* match: the status is read in both arms; read once after them, two instructions go. */
    if (pct < 2) {
        w = o->status;
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = o->status;
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

/* Packs a character's state into one number: 0x300 plus its range of the u16 at 0xD18 (below 400, below 800 or above),
   plus 3, 6 or 9 for its health (below 20%, below 50% or above; nothing below 2%), with 0x10 for status 1 or 0x20 for
   status 2.
   File 2 only. */
s32 pack_actor_health_d14_and_ba0_hundred(DrawObjFull *o) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)o->hp / (f32)o->maxHp));
    if (FIELD(o, u16, 0xD18) < 400) {
        r = 0x300;
    } else if (FIELD(o, u16, 0xD18) < 800) {
        r = 0x301;
    } else {
        r = 0x302;
    }
    /* match: the status is read in both arms; read once after them, two instructions go. */
    if (pct < 2) {
        w = o->status;
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = o->status;
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

/* Whether p's packed state (its counter at 0xD18 by 300 and 700, its health and its status; 0x40 added when one of
   the item tests 2, 3 and 4 passes) is val.
   File 2 only. */
s32 func_005CD590(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    state = pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Whether p's packed state (its counter at 0xD18 by 400 and 600, its health and its status; 0x40 added when one of
   the item tests 2, 3 and 4 passes) is val.
   File 2 only. */
s32 func_005CD640(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    state = pack_actor_health_d14_and_ba0_status(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Whether p's packed state (its counter at 0xD18 by 200 and 800, its health and its status; 0x40 added when one of
   the item tests 2, 3 and 4 passes) is val.
   File 2 only. */
s32 func_005CD6F0(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    state = pack_actor_health_d14(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Whether p's packed state (its counter at 0xD18 by 400 and 800, its health and its status; 0x40 added when one of
   the item tests 2, 3 and 4 passes) is val.
   File 2 only. */
s32 func_005CD7A0(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    hasItem |= test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    state = pack_actor_health_d14_and_ba0_hundred(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_005CDB80(void) {
    return 0;
}

/* Script condition: whether an active, visible enemy of the record's kind is in the list (those with flag 1 at 0xCB0 do
   not count).
   File 2 only. */
s32 f2_func_005CDB90(CondRecord *r) {
    ActorD *e = gEnemyList;
    s32 found = 0;

    for (; e != NULL; e = e->next) {
        if (e->active != 0 && e->visible != 0 && !(e->unkCB0 & 1) && e->kind == r->value) {
            found = 1;
        }
    }
    if (r->invert == 0) {
        /* match: the original builds the negated test from the plain one. */
        return found != 0;
    }
    return !(found != 0);
}

/* Script condition: the same test on the high 16 bits of the word.
   File 2 only. */
s32 func_005CDC10(CondRecord *r) {
    s32 id = get_open_file_page();
    s32 ok;

    if (id != -1) {
        if (r->invert == 0) {
            ok = (u16)((u32)id >> 16) == r->value;
        } else {
            ok = (u16)((u32)id >> 16) != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* Script condition: compares the record's value with what func_006BBCB0 returns; fails when that is negative.
   File 2 only. */
s32 func_005CDC80(CondRecord *r) {
    s32 id = func_006BBCB0();
    s32 ok;

    if (id >= 0) {
        if (r->invert == 0) {
            ok = id == r->value;
        } else {
            ok = id != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* Whether the halfword at 0x3B31FC is val (or not, with `not` set); never while it is 0, nor for a computer-controlled
   partner.
   File 2 only. */
/* match: the casts give the original's two masks of the value already loaded. */
s32 func_005CDCE0(TalkCond *c, DrawObjFull *p) {
    s32 now = *(u16 *)0x3B31FC;

    if (now != 0) {
        if (p->type == 0 && p->isNpc != 0) {
            return 0;
        }
        if (c->not == 0) {
            return (u16)now == c->val;
        }
        return (u16)now != c->val;
    }
    return 0;
}

/* Script condition: compares the record's value with the low 16 bits of the word get_open_file_page returns; fails
   when
   there is none (-1).
   File 2 only. */
s32 func_005CDD50(CondRecord *r) {
    s32 id = get_open_file_page();
    s32 ok;

    if (id != -1) {
        if (r->invert == 0) {
            ok = (u16)id == r->value;
        } else {
            ok = (u16)id != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}
