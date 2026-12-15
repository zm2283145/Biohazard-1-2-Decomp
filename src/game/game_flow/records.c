/* BOTH GAMES | game > game flow > records.c */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "recordlog.h"

/* The scenario's record points (the "events" a room's table lists: conditions met once give
   points and a log entry with the time). */

/* The log keeps times up to this many frames (just under 50 hours at 60 a second). */
#define MAX_RECORD_FRAMES 0xA4C478

extern s8 D_00359AC0[];         /* per room: its event table */
extern RoomEvent *D_00359AF0[][2];
extern u8 D_0035D430[];         /* each event done */
#ifdef VERSION_F2
#define D_0048BBE0 D_00490F44    /* File 2's name for the item holders (charsel.c) */
#endif
extern u8 D_0048BBE0[];         /* per item: who has it (player + 1) */
extern u32 D_0048AD90[];
extern u32 D_0048AC10[];        /* the scene flags */
extern u16 D_0048BDE0[];     /* the current room */
#ifdef VERSION_F2
extern u8 D_0049010C[];      /* per player */
#endif
extern DrawObjFull D_00476DD0[];
s32 test_byte_bank_flag_unbounded(u16 id);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

/* The same test as BIT through a word pointer: the event conditions use one form for the items' flags and the
   other for the scene flags. */
static inline u32 TestBit(const u32 *bits, u16 i) {
    const u32 *w = &bits[i >> 5];

    return *w & (1 << (i & 0x1F));
}

/* Whether one of event e's two conditions holds now: always (0), an item held by this player (2, 7, 12), a
   scene flag (3, 4, 13, 14), a flag bank bit (5), the current room (6), the game's mode (11) or this
   character being in play (15). */
s32 test_event_condition(RoomEvent *e, u8 cond);
s32 test_event_condition(RoomEvent *e, u8 cond) {
    s32 me;

    switch (cond) {
    case 0:
        return 1;
    case 2:
        if (D_0048BBE0[e->arg[0]] == D_0048BF60.unk1D + 1) {
            return 1;
        }
        break;
    case 3:
        if (TestBit(D_0048AD90, e->arg[0])) {
            return 1;
        }
        break;
    case 4:
        if (BIT(D_0048AC10, e->arg[0])) {
            return 1;
        }
        break;
    case 5:
        if (test_byte_bank_flag_unbounded(e->arg[0]) != 0) {
            return 1;
        }
        break;
    case 6:
#ifdef VERSION_F2
        /* File 2: every room bit of the argument must be set */
        if ((e->arg[0] & D_0048BDE0[0]) == e->arg[0]) {
#else
        if (D_0048BDE0[0] == e->arg[0]) {
#endif
            return 1;
        }
        break;
    case 7:
        me = D_0048BF60.unk1D + 1;
        if (D_0048BBE0[e->arg[0]] == me && D_0048BBE0[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 11:
        if (D_0048BF60.unkBA == 3) {
            return 1;
        }
        break;
    case 12:
        me = D_0048BF60.unk1D + 1;
        if (D_0048BBE0[e->arg[0]] == me || D_0048BBE0[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 13:
        if (BIT(D_0048AC10, e->arg[0]) && BIT(D_0048AC10, e->arg[1])) {
            return 1;
        }
        break;
    case 14:
        if (TestBit(D_0048AD90, e->arg[0]) && TestBit(D_0048AD90, e->arg[1])) {
            return 1;
        }
        break;
    case 15:
        if (Char_IsOutOfGame(&D_00476DD0[D_0048BF60.unk1D], 0) != 0 ||
#ifdef VERSION_F2
            (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x20)) {
#else
            (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x80)) {
#endif
            return 0;
        }
        return 1;
#ifdef VERSION_F2
    case 16:            /* the four players' counts together reach the argument */
        if (e->arg[0] <= (s16)(D_0049010C[0] + D_0049010C[1] + D_0049010C[2] + D_0049010C[3])) {
            return 1;
        }
        break;
#endif
    }
    return 0;
}


extern s8 D_0023BD2C;
void *memset(void *p, s32 c, u32 n);
s32 release_record_node(RecordNode *n);

/* Takes a free node, clears it and adds it to the end of the log; NULL when none is free. */
RecordNode *alloc_record_node(void) {
    RecordNode *n;

    if (D_0023BD30 == 0) {
        return NULL;
    }
    D_0023BD30--;
    n = D_0035E070[D_0023BD30];
    memset(n, 0, sizeof(RecordNode));
    if (D_0023BD38 == NULL) {
        D_0023BD34 = n;
        D_0023BD38 = n;
        n->prev = NULL;
        n->next = NULL;
    } else {
        n->next = NULL;
        n->prev = D_0023BD34;
        D_0023BD34->next = n;
        D_0023BD34 = n;
    }
    return n;
}

/* Makes room in the log by dropping the oldest entries of the lowest levels (up to 9). */
s32 drop_old_records(void);
s32 drop_old_records(void) {
    RecordNode *n;
    RecordNode *next;

    if (D_0023BD2C >= 9) {
        return 0;
    }
    if (D_0023BD30 == RECORD_POOL_SIZE) {
        return 0;
    }
    n = D_0023BD38;
    while (n != NULL) {
        if ((u8)n->level <= D_0023BD2C) {
            next = n->next;
            if (release_record_node(n) == 0) {
                return 0;
            }
            n = next;
        } else {
            n = n->next;
        }
    }
    D_0023BD2C++;
    return 1;
}

/* Logs event id at the time played so far. */
void log_record_event(u16 id);
void log_record_event(u16 id) {
    RecordNode *n;
    u32 frames;

    for (;;) {
        if (D_0023BD30) {
            n = alloc_record_node();
            if (n == NULL) {
                return;
            }
            n->used = 1;
            n->time = D_0048BF60.unk18;
            frames = n->time;
            if (frames > MAX_RECORD_FRAMES) {
                frames = MAX_RECORD_FRAMES;
            }
            n->time = frames;
            n->id = id;
            n->level = 9;
            return;
        }
        if (D_0023BD2C >= 9 || drop_old_records() == 0) {
            return;
        }
    }
}

extern s8 D_00359350[];         /* per event: its level */
extern u16 D_003065AC[];

/* Logs event id now with two values, unless the log already dropped its level. File 2 logs only the
   first 0x28 events this way. */
void func_0034B7D0(u16 id, u16 a, u16 b) {
    RecordNode *n;
    u32 frames;

#ifdef VERSION_F2
    if (id >= 0x28) {
        return;
    }
#endif
    for (;;) {
        if (D_0023BD30) {
            if (D_0023BD2C > D_00359350[id]) {
                return;
            }
            n = alloc_record_node();
            if (n == NULL) {
                return;
            }
            n->used = 2;
            n->time = D_0048BF60.unk18;
            frames = n->time;
            if (frames > MAX_RECORD_FRAMES) {
                frames = MAX_RECORD_FRAMES;
            }
            n->time = frames;
            n->id = id;
            n->level = D_00359350[id];
            n->unk12 = a;
            n->unk14 = b;
            n->unk10 = D_003065AC[0];
            return;
        }
        if (D_0023BD2C >= 9 || drop_old_records() == 0) {
            return;
        }
    }
}

extern u32 D_00389698[];        /* events done */
extern s32 D_003896A0[];        /* [0]: points */

/* Marks event e done and adds its points to the score. */
void award_room_event(RoomEvent *e) {
    D_00389698[e->id >> 5] |= 1 << (e->id & 0x1F);
    D_003896A0[0] += e->points;
}

/* Once a frame: the room's events whose conditions hold now. */
void func_0034B260(void) {
    RoomEvent *e = D_00359AF0[D_00359AC0[D_00306590.scenario]][0];
    u8 *done;
    s32 i;

    for (i = 0; e->cond[0] != EVENT_LIST_END; e++, i++) {
        done = &D_0035D430[i];
        if (*done == 0 && test_event_condition(e, e->cond[0]) == 1 && test_event_condition(e, e->cond[1]) == 1) {
            award_room_event(e);
            *done = 1;
            log_record_event(e->id);
        }
    }
}

extern s8 D_0035D3F0[];         /* each of the second table's events done */
void is_idle(void);

/* The room's second event table, when something calls for op: its events with condition 1 on op. */
void func_0034B330(s32 op) {
    u16 id;
    RoomEvent *e;
    s32 i;

    is_idle();
    id = op;
    e = D_00359AF0[D_00359AC0[D_00306590.scenario]][1];
    for (i = 0; e->cond[0] != EVENT_LIST_END; e++, i++) {
        if (D_0035D3F0[i] == 0) {
            switch (e->cond[0]) {
            case 1:
                if (e->arg[0] == id) {
                    award_room_event(e);
                    D_0035D3F0[i] = 1;
                    log_record_event(e->id);
                }
                break;
            }
        }
    }
}

/* Takes n out of the log's list and back among the free nodes; 0 when all of them are free already. */
s32 release_record_node(RecordNode *n) {
    if (D_0023BD30 == RECORD_POOL_SIZE) {
        return 0;
    }
    D_0035E070[D_0023BD30] = n;
    D_0023BD30++;
    if (D_0023BD38 == n) {
        if (n->next == NULL) {
            D_0023BD34 = NULL;
            D_0023BD38 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BD38 = n->next;
        }
        return 1;
    }
    if (D_0023BD34 == n) {
        if (n->prev == NULL) {
            D_0023BD34 = NULL;
            D_0023BD38 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BD34 = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}
