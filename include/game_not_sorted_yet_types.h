/* BOTH GAMES | include > game_not_sorted_yet_types.h */
#ifndef GAME_NOT_SORTED_YET_TYPES_H
#define GAME_NOT_SORTED_YET_TYPES_H

#include "common.h"

typedef struct {
    s32 w[16];
} Blk40;

typedef struct {
    s32 flag;           /* the event flag */
    s32 seen;           /* the counter last seen */
    s32 unk8;
    s32 row;
    s32 col;
    u8 unk14[0x29 - 0x14];
    s8 unk29;
} BurstArgs;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06 */
    s8 warned;          /* 0x07: the sound for the last stretch was played */
    u8 unk8[0x1A - 8];
    s16 last;           /* 0x1A: the counter at the last burst */
    u8 unk1C[0x60 - 0x1C];
    BurstArgs a;        /* 0x60 */
} BurstJob_11F0;

typedef struct {
    s32 args[5];        /* [0] the event flag, [1] the counter last seen, [3] row, [4] column */
    u8 unk14[0x29 - 0x14];
    s8 unk29;
} BurstTail;

typedef struct {
    s32 id;
    s32 flag;
} CategorySixWork;

typedef struct { u8 v[2]; } ChildKinds;

typedef struct CodeCell {
    u8 style;           /* 0x00: 0x31 selected, 0x37 not */
    u8 unk1;
    u8 hi;              /* 0x02 */
    u8 lo;              /* 0x03 */
    u8 unk4[2];
} CodeCell;

typedef struct CodeLine {
    u8 unk0[8];
    CodeCell cell[4];   /* 0x08 */
} CodeLine;

typedef struct {
    u8 unk0[0x14];
    u8 *info;           /* 0x14: byte 0x16 is a mask of the contact kinds that do nothing */
    u8 unk18;
    u8 flags;           /* 0x19: 0x10 */
    u8 unk1A;
    u8 hit;             /* 0x1B: 0 none, 1 actor grid, 2 scene grid */
    f32 hitPos[3];      /* 0x1C */
    u8 unk28;           /* 0x28: counts the frames with a hit */
    u8 unk29[2];
    u8 hasLast;         /* 0x2B */
    u8 unk2C[4];
    f32 last[3];        /* 0x30: where the point was last time */
} ContactRec;

typedef struct {
    u8 pad0[4];
    u8 kind;                /* 0x04 */
    u8 pad5;
    u8 resource;            /* 0x06 */
    u8 pad7[0x10 - 7];
    s16 wake;               /* 0x10 */
} CounterChild;

typedef struct {
    s32 flag;               /* 0x00: the event flag it sets at the end */
    s32 last;               /* 0x04: the counter's value when it last looked */
    s32 firstResource;      /* 0x08: the resource of the first child */
    s32 row;                /* 0x0C: the counter's room */
    s32 col;                /* 0x10: and its slot */
    u8 pad14[4];
    void *child[2];         /* 0x18 */
    u8 pad20[8];
    u8 children;            /* 0x28: how many it started */
    u8 started;             /* 0x29 */
} CounterData;

typedef struct {
    u8 pad0[0x2F00];
    s16 target[0x80][0x18];     /* 0x2F00: per room and counter, the value the room's file expects */
} CounterTargets;

typedef struct {
    u8 *obj;            /* the item's thing (its muzzle at 0x200, its matrix at 0x1C0) */
    u8 pad[0x3C - 4];
} ItemActorRef;

typedef struct ItemTextTarget {
    u8 unk0[0x3C];
    u8 unk3C;           /* 0x3C */
} ItemTextTarget;

typedef struct {
    u8 pad0[3];
    u8 type;                /* 0x03 */
    s8 step;                /* 0x04: 0 start, 1 move, 2 finish, 0x63 resume */
    s8 savedStep;           /* 0x05 */
    u8 pad6[0xC - 6];
    s16 offset;             /* 0x0C: how far the models are lifted */
    s16 timer;              /* 0x0E */
    u8 pad10[0x60 - 0x10];
    s32 args[3];            /* 0x60: its time, its event flag and the direction */
} LiftJob;

typedef struct LiftedModel {
    s8 active;              /* 0x00 */
    s8 visible;             /* 0x01 */
    u8 pad2[3];
    u8 kind;                /* 0x05 */
    u8 pad6[0x1C - 6];
    struct LiftedModel *next;   /* 0x1C */
    u8 pad20[0x3C - 0x20];
    f32 y;                  /* 0x3C */
    u8 pad40[0xC4 - 0x40];
    f32 baseY;              /* 0xC4 */
} LiftedModel;

typedef struct {
    s8 set;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} MotInfoCopy;

typedef struct {
    s16 v[4];
} MotRefCopy;

typedef struct {
    f32 m[16];
} PoseMat;

typedef struct {
    f32 v[3];           /* 0x00 */
    u16 radius;         /* 0x0C */
    u16 bone;           /* 0x0E: 0xFFFF the actor's own */
} SweepPoint;

typedef struct {
    u8 unk0[4];
    SweepPoint *pt;     /* 0x04 */
} SweepRef;

typedef struct {
    u32 v[8];
} Tbl8;

typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTab;

#endif
