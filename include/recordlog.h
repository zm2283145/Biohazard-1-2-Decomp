#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > recordlog.h */
#ifndef RECORDLOG_H
#define RECORDLOG_H

#include "common.h"

/* An entry of a room's event table (the table ends at cond[0] == EVENT_LIST_END). When both of its conditions
   hold, the event scores its points and is logged; its id is also what the item counts and found bits index. */
#define EVENT_LIST_END 0xFF
typedef struct {
    u8 cond[2];         /* 0x0: both must hold */
    u16 arg[2];         /* 0x2 */
    u16 id;             /* 0x6 */
    u16 points;         /* 0x8 */
} RoomEvent;            /* 0xA */

/* The record log: nodes of 0x18 bytes from a pool of RECORD_POOL_SIZE. */
#define RECORD_POOL_SIZE 0x80
typedef struct RecordNode {
    struct RecordNode *next;    /* 0x00 */
    struct RecordNode *prev;    /* 0x04 */
    u32 time;           /* 0x08: frames played */
    u16 id;             /* 0x0C */
    u8 used;            /* 0x0E */
    s8 level;           /* 0x0F */
    u16 unk10;          /* 0x10 */
    u16 unk12;          /* 0x12 */
    u16 unk14;          /* 0x14 */
    u8 unk16[2];
} RecordNode;

extern RecordNode *gRecordFreeStack[RECORD_POOL_SIZE];    /* the free ones */
extern s16 gRecordFreeCount;          /* free */
extern RecordNode *gRecordLast;  /* last */
extern RecordNode *gRecordFirst;  /* first */

/* An entry of the saved record log: a RecordNode's values. */
typedef struct {
    u32 time;           /* 0x0 */
    u16 id;             /* 0x4 */
    u8 used;            /* 0x6 */
    u8 unk7;
    u16 unk8;
    u16 unk10;          /* 0xA */
    u16 unk12;          /* 0xC */
    u16 unk14;          /* 0xE */
} SavedRecord;          /* 0x10 */

/* Both games. */
static inline void SaveRecordNode(SavedRecord *s, RecordNode *n) {
    s->time = n->time;
    s->id = n->id;
    s->used = n->used;
    s->unk10 = n->unk10;
    s->unk12 = n->unk12;
    s->unk14 = n->unk14;
}

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > recordlog.h */
#ifndef RECORDLOG_H
#define RECORDLOG_H

#include "common.h"

/* An entry of a room's event table (the table ends at cond[0] == EVENT_LIST_END). When both of its conditions
   hold, the event scores its points and is logged; its id is also what the item counts and found bits index. */
#define EVENT_LIST_END 0xFF
typedef struct {
    u8 cond[2];         /* 0x0: both must hold */
    u16 arg[2];         /* 0x2 */
    u16 id;             /* 0x6 */
    u16 points;         /* 0x8 */
} RoomEvent;            /* 0xA */

/* The record log: nodes of 0x18 bytes from a pool of RECORD_POOL_SIZE. */
#define RECORD_POOL_SIZE 0x80
typedef struct RecordNode {
    struct RecordNode *next;    /* 0x00 */
    struct RecordNode *prev;    /* 0x04 */
    u32 time;           /* 0x08: frames played */
    u16 id;             /* 0x0C */
    u8 used;            /* 0x0E */
    s8 level;           /* 0x0F */
    u16 unk10;          /* 0x10 */
    u16 unk12;          /* 0x12 */
    u16 unk14;          /* 0x14 */
    u8 unk16[2];
} RecordNode;

extern RecordNode *gRecordFreeStack[RECORD_POOL_SIZE];    /* the free ones */
extern s16 gRecordFreeCount;          /* free */
extern RecordNode *D_0023BD34;  /* last */
extern RecordNode *gRecordFirst;  /* first */

/* An entry of the saved record log: a RecordNode's values. */
typedef struct {
    u32 time;           /* 0x0 */
    u16 id;             /* 0x4 */
    u8 used;            /* 0x6 */
    u8 unk7;
    u16 unk8;
    u16 unk10;          /* 0xA */
    u16 unk12;          /* 0xC */
    u16 unk14;          /* 0xE */
} SavedRecord;          /* 0x10 */

/* Both games. */
static inline void SaveRecordNode(SavedRecord *s, RecordNode *n) {
    s->time = n->time;
    s->id = n->id;
    s->used = n->used;
    s->unk10 = n->unk10;
    s->unk12 = n->unk12;
    s->unk14 = n->unk14;
}

#endif

#else
#ifndef RECORDLOG_H
#define RECORDLOG_H

#include "common.h"

/* An entry of a room's event table (the table ends at cond[0] == EVENT_LIST_END). When both of its conditions
   hold, the event scores its points and is logged; its id is also what the item counts and found bits index. */
#define EVENT_LIST_END 0xFF
typedef struct {
    u8 cond[2];         /* 0x0: both must hold */
    u16 arg[2];         /* 0x2 */
    u16 id;             /* 0x6 */
    u16 points;         /* 0x8 */
} RoomEvent;            /* 0xA */

/* The record log: nodes of 0x18 bytes from a pool of RECORD_POOL_SIZE. */
#define RECORD_POOL_SIZE 0x80
typedef struct RecordNode {
    struct RecordNode *next;    /* 0x00 */
    struct RecordNode *prev;    /* 0x04 */
    u32 time;           /* 0x08: frames played */
    u16 id;             /* 0x0C */
    u8 used;            /* 0x0E */
    s8 level;           /* 0x0F */
    u16 unk10;          /* 0x10 */
    u16 unk12;          /* 0x12 */
    u16 unk14;          /* 0x14 */
    u8 unk16[2];
} RecordNode;

extern RecordNode *gRecordFreeStack[RECORD_POOL_SIZE];    /* the free ones */
extern s16 gRecordFreeCount;          /* free */
extern RecordNode *D_0023BD34;  /* last */
extern RecordNode *gRecordFirst;  /* first */

/* An entry of the saved record log: a RecordNode's values. */
typedef struct {
    u32 time;           /* 0x0 */
    u16 id;             /* 0x4 */
    u8 used;            /* 0x6 */
    u8 unk7;
    u16 unk8;
    u16 unk10;          /* 0xA */
    u16 unk12;          /* 0xC */
    u16 unk14;          /* 0xE */
} SavedRecord;          /* 0x10 */

/* Both games. */
static inline void SaveRecordNode(SavedRecord *s, RecordNode *n) {
    s->time = n->time;
    s->id = n->id;
    s->used = n->used;
    s->unk10 = n->unk10;
    s->unk12 = n->unk12;
    s->unk14 = n->unk14;
}

#endif

#endif
