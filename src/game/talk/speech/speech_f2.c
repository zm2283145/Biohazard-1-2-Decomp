/* FILE 2 ONLY | game > talk > speech > speech_f2.c */
/* Choosing, saying and showing spoken lines. */

#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "object.h"
#include "script.h"
extern u8 D_0048AEA5[];

/* Memory the File 2 symbol lists do not name, read by absolute address. */
#define D_00490105 (*(u8 *)D_0048AEA5)
void func_00693D30(ActorF2 *a, s32 mode);
s32 func_00692E90(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind, s32 arg);

typedef struct {
    s16 id; /* 0x00 */
    s8 kind; /* 0x02 */
} TalkRef;
extern s32 *D_007604DC[];
extern s32 *D_007604C8[];
extern s32 *D_007604CC[];
extern s32 *D_007604B8[];
extern u8 D_007604F4[];
#define D_00313828 (*(u8 **)&D_00306608)
TalkRef *func_00692990(s32 who, s32 i, s32 alt);

s8 D_00730690[128] = {
    0, 0, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 21, 22, 0, 0, 23, 24, 25, 26, 27, 28, 29,
    30, 31, 32, 33, 34, 21, 22, 23, 24, 0, 0, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 21, 22, 23, 24, 25,
    26, 0, 0, 27, 28, 29, 30, 31, 32, 33, 34, 21, 22, 23, 24, 25, 26, 27, 28, 0, 0, 29, 30, 31, 32, 33, 34,
    21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 0, 0, 31, 32, 33, 34, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
    31, 32, 0, 0, 33, 34, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 0, 0,
};

/* File 2 only. */
static inline s32 S32Val(s32 v) {
    return v;
}

typedef struct {
    u8 pad0[0xE4];
    s32 key[32]; /* 0xE4 */
} TalkTable;

typedef struct {
    s16 id; /* 0x00 */
    s16 unk2; /* 0x02 */
} PoolSlot;

typedef struct {
    u8 padBC0[0xDC0];
    s32 unkDC0; /* 0xDC0 */
    s32 unkDC4; /* 0xDC4 */
    s32 unkDC8; /* 0xDC8 */
    s16 unkDCC; /* 0xDCC */
    s16 unkDCE; /* 0xDCE */
    u8 unkDD0; /* 0xDD0 */
    u8 unkDD1; /* 0xDD1 */
    s16 unkDD2; /* 0xDD2 */
    u8 unkDD4; /* 0xDD4 */
    u8 unkDD5; /* 0xDD5 */
    u8 unkDD6; /* 0xDD6 */
    u8 unkDD7; /* 0xDD7 */
} ActorTalkF2;

extern u32 D_24AFCC;
extern DrawObjFull gPlayers[];
extern s32 D_007195A4[];
extern u8 gTalkWork[];
extern PoolSlot D_00717B20[];
extern s32 D_24B1C8;
extern s32 D_24B1C4;
void *memset(void *p, s32 c, u32 n);
void func_00694970(ActorF2 *a, TalkRef *t);
void choose_speech_history_key(s32 id);
void zero_scene_auxiliary_sixteen_record_pool(void);
extern s8 D_00730690[];

/* Reads the current room's entry of a table in the room script: Options.script + 0x60 holds offsets to rows, ending in
   -1, and the byte at 0x490105 picks the row. -1 when there is no table or no such row.
   File 2 only. */
s8 func_00692860(void) {
    u8 *base;
    s32 n;
    s32 *table;
    u8 index;

    base = gOptions.script;
    table = *(s32 **)(base + 0x60);
    if (table == NULL) { return -1; }
    for (n = 0; table[n] != -1; n++) { }
    index = D_00490105;
    if (n < index) {
        return -1;
    }
    return *(s8 *)(base + table[index] + gOptions.room);
}

/* Returns the talk entry for speaker `kind` (8: the room's own) and line `index`, from the second table set when `second`
   is set; NULL when the speaker or line has none.
   File 2 only. */
/* match: the value through a call keeps the speaker block as the first operand of the last sum. */
#if 0
TalkRef *func_00692990(s32 kind, s32 index, s32 second) {
    s32 *table;
    TalkRef *r;

    if (kind == 8) {
        if (second != 0) {
            table = D_007604DC[0];
        } else {
            table = D_007604C8[0];
        }
        if (table == NULL) {
            r = NULL;
        } else if ((kind = table[index]) == 0) {
            r = NULL;
        } else {
            r = (TalkRef *)((s32)D_00313828 + 0x50000 + kind);
        }
    } else {
        kind = D_007604F4[kind];
        if (kind == 0xFF) {
            r = NULL;
        } else {
        if (second != 0) {
            table = D_007604CC[kind];
        } else {
            table = D_007604B8[kind];
        }
        if (table == NULL) {
            r = NULL;
        } else if ((index = table[index]) == 0) {
            r = NULL;
        } else {
            r = (TalkRef *)((s32)D_00313828 + 0x6000 + kind * 0x12800 + S32Val(index));
        }
        }
    }
    return r;
}
#endif

/* Resets the talk state: clears the talk table, the auxiliary record pool, marks the 32 speech history keys and the
   1000 pool slots unused, zeroes both counters and clears the talk members of every player.
   File 2 only. */
void func_00692AA0(void) {
    s32 i;
    u32 count;
    u32 j;
    ActorTalkF2 *a;

    memset(gTalkWork, 0, 0xA3C);
    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        ((TalkTable *)gTalkWork)->key[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].id = -1;
        D_00717B20[i].unk2 = 0;
    }
    count = D_24AFCC;
    D_24B1C8 = 0;
    D_24B1C4 = 0;
    for (j = 0; j < count; j++) {
        a = (ActorTalkF2 *)&gPlayers[j];
        a->unkDC4 = 0;
        a->unkDC8 = 0;
        a->unkDCC = 0;
        a->unkDCE = 0;
        a->unkDD0 = 0;
        a->unkDD1 = 0;
        a->unkDD2 = 0;
        a->unkDD4 = 0;
        a->unkDD5 = 0;
        a->unkDD6 = 0;
        a->unkDD7 = 0;
        a->unkDC0 = 0;
    }
}

/* Resets the talk state: clears the auxiliary record pool, marks the 32 speech history keys and the 1000 pool slots
   unused, zeroes both counters and clears the talk members of every player.
   File 2 only. */
void func_00692B90(void) {
    s32 i;
    u32 count;
    u32 j;
    ActorTalkF2 *a;

    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        ((TalkTable *)gTalkWork)->key[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].id = -1;
        D_00717B20[i].unk2 = 0;
    }
    count = D_24AFCC;
    D_24B1C8 = 0;
    D_24B1C4 = 0;
    for (j = 0; j < count; j++) {
        a = (ActorTalkF2 *)&gPlayers[j];
        a->unkDC4 = 0;
        a->unkDC8 = 0;
        a->unkDCC = 0;
        a->unkDCE = 0;
        a->unkDD0 = 0;
        a->unkDD1 = 0;
        a->unkDD2 = 0;
        a->unkDD4 = 0;
        a->unkDD5 = 0;
        a->unkDD6 = 0;
        a->unkDD7 = 0;
        a->unkDC0 = 0;
    }
}

/* Picks a random id for the actor: one of six when it carries the value at 0xBC8, one of three when the third argument is a real value, otherwise the table entry for its row and the second argument (-1 when that entry is 0).
   File 2 only. */
s32 func_00692D90(ActorF2 *a, s32 kind, s32 value) {
    s32 id;
    s32 pick;
    s32 idx;
    s32 row;

    if (a->unkBC8 != 0 && (a->unkBC8 & 0xFFFF) - 1 != 0x5A) {
        return random_number(1) % 6 + 0xB8;
    }
    if (value != 0 && ((u16)value - 1) != 0x5A) {
        return random_number(1) % 3 + 0x29;
    }
    pick = random_number(1) & 1;
    idx = (u8)kind * 2; /* match: the sum is built in these steps (operand order of the adds) */
    idx += pick;
    row = a->unkBB0 * 0x10;
    row += idx;
    id = D_00730690[row];
    if (id == 0) {
        id = -1;
    }
    return id;
}

/* Runs the actor's func_00693D30 update: in mode 2 when byte 0xDD0 was raised, which it clears, and in mode 1
   otherwise. In mode 2 our own player also gets 60 frames at 0xDC0 (30 when Options.unkC is set) and sends state
   message 0xB if func_00692E90 finds something.
   File 2 only. */
void func_00693B50(ActorF2 *a) {
    s32 found;
    u8 flag;

    if (a->unkDD0 != 0) {
        func_00693D30(a, 2);
        found = func_00692E90(a);
        if (a->type == 0) {
            if (a->kind == gGamePlayerNo[0] && found != 0) {
                flag = gOptions.halfRate;
                a->unkDC0 = flag != 0 ? 0x1E : 0x3C;
                serialize_actor_state_message_candidate(a, 0xB, flag);
            }
        }
        a->unkDAE = 1;
        a->unkDD0 = 0;
    } else {
        func_00693D30(a, 1);
    }
}

/* Looks through the 3000 talk entries of the local player's character kind and, for each real one of kind 3, passes it
   to func_00694970 and then chooses the speech history key stored for that kind.
   File 2 only. */
void func_006946F0(void) {
    TalkRef *t;
    s32 i;

    D_007195A4[0] = -1;
    for (i = 0; i < 3000; i++) {
        t = func_00692990(((ActorF2 *)&gPlayers[gGamePlayerNo[0]])->kind, i, 0);
        if (t != NULL && t->id >= 0 && t->kind == 3) {
            func_00694970((ActorF2 *)&gPlayers[gGamePlayerNo[0]], t);
            if (*(s32 *)(gTalkWork + t->kind * 4 + 0xC4) != 0) {
                choose_speech_history_key(*(s32 *)(gTalkWork + t->kind * 4 + 0xC4));
            }
        }
    }
}
