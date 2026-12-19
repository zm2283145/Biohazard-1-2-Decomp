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
#endif
extern u8 gEventFlagOwners[];         /* per item: who has it (player + 1) */
extern u32 gEventFlags[];
extern u32 D_0048AC10[];        /* the scene flags */
extern u16 D_0048BDE0[];     /* the current room */
#ifdef VERSION_F2
extern u8 D_0049010C[];      /* per player */
#endif
extern DrawObjFull gPlayers[];
s32 FlagBank_Test(u16 id);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

/* The same test as BIT through a word pointer: the event conditions use one form for the items' flags and the
   other for the scene flags.
   Both games. */
static inline u32 TestBit(const u32 *bits, u16 i) {
    const u32 *w = &bits[i >> 5];

    return *w & (1 << (i & 0x1F));
}

/* Whether one of event e's two conditions holds now: always (0), an item held by this player (2, 7, 12), a
   scene flag (3, 4, 13, 14), a flag bank bit (5), the current room (6: File 1 needs the room word to equal the
   argument, File 2 only to have all its bits set), difficulty 3 (11), this character being in play (15: gives
   0 when out of the game, 1 when in) or, in File 2, the four players' counts reaching the argument (16).
   Both games. */
s32 test_event_condition(RoomEvent *e, u8 cond);
s32 test_event_condition(RoomEvent *e, u8 cond) {
    s32 me;

    switch (cond) {
    case 0:
        return 1;
    case 2:
        if (gEventFlagOwners[e->arg[0]] == gGame.playerNo + 1) {
            return 1;
        }
        break;
    case 3:
        if (TestBit(gEventFlags, e->arg[0])) {
            return 1;
        }
        break;
    case 4:
        if (BIT(D_0048AC10, e->arg[0])) {
            return 1;
        }
        break;
    case 5:
        if (FlagBank_Test(e->arg[0]) != 0) {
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
        me = gGame.playerNo + 1;
        if (gEventFlagOwners[e->arg[0]] == me && gEventFlagOwners[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 11:
        if (gGame.difficulty == 3) {
            return 1;
        }
        break;
    case 12:
        me = gGame.playerNo + 1;
        if (gEventFlagOwners[e->arg[0]] == me || gEventFlagOwners[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 13:
        if (BIT(D_0048AC10, e->arg[0]) && BIT(D_0048AC10, e->arg[1])) {
            return 1;
        }
        break;
    case 14:
        if (TestBit(gEventFlags, e->arg[0]) && TestBit(gEventFlags, e->arg[1])) {
            return 1;
        }
        break;
    case 15:
        if (Char_IsOutOfGame(&gPlayers[gGame.playerNo], 0) != 0 ||
#ifdef VERSION_F2
            (gPlayers[gGame.playerNo].status & 0x20)) {
#else
            (gPlayers[gGame.playerNo].status & 0x80)) {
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

/* Takes a free node, clears it and adds it to the end of the log; NULL when none is free.
   Both games. */
RecordNode *alloc_record_node(void) {
    RecordNode *n;

    if (gRecordFreeCount == 0) {
        return NULL;
    }
    gRecordFreeCount--;
    n = gRecordFreeStack[gRecordFreeCount];
    memset(n, 0, sizeof(RecordNode));
    if (gRecordFirst == NULL) {
        D_0023BD34 = n;
        gRecordFirst = n;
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

/* Makes room in the log: raises the dropped level by one (up to 9) and releases every record at or below it,
   the lowest levels first. 0 when no more can be dropped.
   Both games. */
s32 drop_low_level_records(void);
s32 drop_low_level_records(void) {
    RecordNode *n;
    RecordNode *next;

    if (D_0023BD2C >= 9) {
        return 0;
    }
    if (gRecordFreeCount == RECORD_POOL_SIZE) {
        return 0;
    }
    n = gRecordFirst;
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

/* Logs event id at the time played so far, at level 9. Log_EventRecordWithValues logs an id with two values.
   Both games. */
void log_event_record(u16 id);
void log_event_record(u16 id) {
    RecordNode *n;
    u32 frames;

    for (;;) {
        if (gRecordFreeCount) {
            n = alloc_record_node();
            if (n == NULL) {
                return;
            }
            n->used = 1;
            n->time = gGame.playFrames;
            frames = n->time;
            if (frames > MAX_RECORD_FRAMES) {
                frames = MAX_RECORD_FRAMES;
            }
            n->time = frames;
            n->id = id;
            n->level = 9;
            return;
        }
        if (D_0023BD2C >= 9 || drop_low_level_records() == 0) {
            return;
        }
    }
}

extern s8 D_00359350[];         /* per event: its level */
extern u16 gOptionsRoom[];

/* Logs event id now with two values, unless the log already dropped its level. File 2 logs only the
   first 0x28 events this way.
   Both games. */
void Log_EventRecordWithValues(u16 id, u16 a, u16 b) {
    RecordNode *n;
    u32 frames;

#ifdef VERSION_F2
    if (id >= 0x28) {
        return;
    }
#endif
    for (;;) {
        if (gRecordFreeCount) {
            if (D_0023BD2C > D_00359350[id]) {
                return;
            }
            n = alloc_record_node();
            if (n == NULL) {
                return;
            }
            n->used = 2;
            n->time = gGame.playFrames;
            frames = n->time;
            if (frames > MAX_RECORD_FRAMES) {
                frames = MAX_RECORD_FRAMES;
            }
            n->time = frames;
            n->id = id;
            n->level = D_00359350[id];
            n->unk12 = a;
            n->unk14 = b;
            n->unk10 = gOptionsRoom[0];
            return;
        }
        if (D_0023BD2C >= 9 || drop_low_level_records() == 0) {
            return;
        }
    }
}

extern u32 D_00389698[];        /* events done */
extern s32 D_003896A0[];        /* [0]: points */

/* Marks event e done and adds its points to the score.
   Both games. */
void award_scenario_event(RoomEvent *e) {
    D_00389698[e->id >> 5] |= 1 << (e->id & 0x1F);
    D_003896A0[0] += e->points;
}

/* Once a frame: the scenario's events whose two conditions hold now, awarded once.
   Both games. */
void func_0034B260(void) {
    RoomEvent *e = D_00359AF0[D_00359AC0[gOptions.scenario]][0];
    u8 *done;
    s32 i;

    for (i = 0; e->cond[0] != EVENT_LIST_END; e++, i++) {
        done = &D_0035D430[i];
        if (*done == 0 && test_event_condition(e, e->cond[0]) == 1 && test_event_condition(e, e->cond[1]) == 1) {
            award_scenario_event(e);
            *done = 1;
            log_event_record(e->id);
        }
    }
}

extern s8 D_0035D3F0[];         /* each of the second table's events done */
void is_session_offline(void);

/* The scenario's second event table, when something calls for op: awards its events with condition 1 on op.
   Both games. */
void trigger_scenario_event(s32 op) {
    u16 id;
    RoomEvent *e;
    s32 i;

    is_session_offline();
    id = op;
    e = D_00359AF0[D_00359AC0[gOptions.scenario]][1];
    for (i = 0; e->cond[0] != EVENT_LIST_END; e++, i++) {
        if (D_0035D3F0[i] == 0) {
            switch (e->cond[0]) {
            case 1:
                if (e->arg[0] == id) {
                    award_scenario_event(e);
                    D_0035D3F0[i] = 1;
                    log_event_record(e->id);
                }
                break;
            }
        }
    }
}

/* Takes n out of the log's list and back among the free nodes; 0 when all of them are free already.
   Both games. */
s32 release_record_node(RecordNode *n) {
    if (gRecordFreeCount == RECORD_POOL_SIZE) {
        return 0;
    }
    gRecordFreeStack[gRecordFreeCount] = n;
    gRecordFreeCount++;
    if (gRecordFirst == n) {
        if (n->next == NULL) {
            D_0023BD34 = NULL;
            gRecordFirst = NULL;
        } else {
            n->next->prev = NULL;
            gRecordFirst = n->next;
        }
        return 1;
    }
    if (D_0023BD34 == n) {
        if (n->prev == NULL) {
            D_0023BD34 = NULL;
            gRecordFirst = NULL;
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
