#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > zombie_script_f1.h */
#ifndef ZOMBIE_SCRIPT_F1_H
#define ZOMBIE_SCRIPT_F1_H

#include "common.h"

/* Kind 1 reads a command and up to four operands from the cursor. */
typedef struct {
    u8 pad0[0xAD0];
    u8 link;            /* 0xAD0 */
    u8 padAD1[0xD48 - 0xAD1];
    Vec3 spotPos;       /* 0xD48 */
    u8 padD54[0xD5C - 0xD54];
    s16 *cursor;        /* 0xD5C */
    s16 op;             /* 0xD60 */
    s16 arg0;           /* 0xD62 */
    s16 arg1;           /* 0xD64 */
    s16 arg2;           /* 0xD66 */
    s16 arg3;           /* 0xD68 */
    s16 cmdTarget;      /* 0xD6A */
    Vec3 cmdGoal;       /* 0xD6C */
    u8 flagLatched;     /* 0xD78 */
    u8 cmdSub;          /* 0xD79 */
    u8 cmdLatch;        /* 0xD7A */
    u8 scriptSeq;       /* 0xD7B */
} ZombieStreamView;

/* Walk to (x, y, z), turn to the heading, then wait at the mark. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 heading;
    s16 wait;
} ZombieMark;

extern s8 D_006E4C90[];
extern s16 D_0023AD50[];
extern u8 *gZombieScriptPatterns[2];
extern ZombieMark *gZombieMarks[2];
extern s16 *gZombieScriptsOnline[6];
extern s16 *gZombieScriptsOffline[6];

#endif

#else
#ifndef ZOMBIE_SCRIPT_F1_H
#define ZOMBIE_SCRIPT_F1_H

#include "common.h"
#include "ver.h"

/* Kind 1 reads a command and up to four operands from the cursor. */
typedef struct {
    u8 pad0[0xAD0];
    u8 link;            /* 0xAD0 */
    u8 padAD1[VER(0xD48, 0xD48) - VER(0xAD1, 0xAD1)];
    Vec3 spotPos;       /* 0xD48 */
    u8 padD54[0xD5C - 0xD54];
    s16 *cursor;        /* 0xD5C */
    s16 op;             /* 0xD60 */
    s16 arg0;           /* 0xD62 */
    s16 arg1;           /* 0xD64 */
    s16 arg2;           /* 0xD66 */
    s16 arg3;           /* 0xD68 */
    s16 cmdTarget;      /* 0xD6A */
    Vec3 cmdGoal;       /* 0xD6C */
    u8 flagLatched;     /* 0xD78 */
    u8 cmdSub;          /* 0xD79 */
    u8 cmdLatch;        /* 0xD7A */
    u8 scriptSeq;       /* 0xD7B */
} ZombieStreamView;

/* Walk to (x, y, z), turn to the heading, then wait at the mark. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 heading;
    s16 wait;
} ZombieMark;

extern s8 D_006E4C90[];
extern s16 D_0023AD50[];
extern u8 *D_0023AD58[2];
extern ZombieMark *D_0023AD68[2];
extern s16 *D_006E5160[6];
extern s16 *D_006E5180[6];

#endif

#endif
