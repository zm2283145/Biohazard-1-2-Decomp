#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > job.h */
#ifndef JOB_H
#define JOB_H

#include "common.h"

/* Per player, ten timed jobs (gJobs[3][10], 0x110 bytes each; GAME.BIN's frame.c runs
   them). */
typedef struct Job {
    u8 active;          /* 0x00 */
    u8 slot;            /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 unk3;
    s8 step;            /* 0x04 */
    union {
        u8 unk5;
        s8 markerSet;   /* 0x05: the interaction has already queued a reaction */
    };
    s8 count;           /* 0x06 */
    union {
        u8 unk7[5];
        struct {
            u8 pad7;
            s8 hasClaim; /* 0x08: release the claimed slot when the interaction ends */
            u8 pad9[3];
        } interaction;
    };
    s16 unkC;                        /* 0xC / 0xC */
    union {
        u8 unkE[14];
        s16 round;      /* 0x0E: how many times a job that repeats has done its step */
    };
    void (*fn)(struct Job *j); /* 0x1C */
    u8 unk20[0x60 - 0x20];
    s32 args[5];        /* 0x60: the script op's (Scr_SetupEvent) */
    u8 unk74[0x100 - 0x74];
    u8 player;          /* 0x100 */
    u8 unk101[0x110 - 0x101];
} Job;

extern Job gJobs[3][10];

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > job.h */
#ifndef JOB_H
#define JOB_H

#include "common.h"

/* Per player, ten timed jobs (gJobs[3][10], 0x110 bytes each; GAME.BIN's frame.c runs
   them). */
typedef struct Job {
    u8 active;          /* 0x00 */
    u8 slot;            /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 unk3;
    s8 step;            /* 0x04 */
    union {
        u8 unk5;
        s8 markerSet;   /* 0x05: the interaction has already queued a reaction */
    };
    s8 count;           /* 0x06 */
    union {
        u8 unk7[5];
        struct {
            u8 pad7;
            s8 hasClaim; /* 0x08: release the claimed slot when the interaction ends */
            u8 pad9[3];
        } interaction;
    };
    s16 unkC;                        /* 0xC / 0xC */
    union {
        u8 unkE[14];
        s16 round;      /* 0x0E: how many times a job that repeats has done its step */
    };
    void (*fn)(struct Job *j); /* 0x1C */
    u8 unk20[0x60 - 0x20];
    s32 args[5];        /* 0x60: the script op's (Scr_SetupEvent) */
    u8 unk74[0x100 - 0x74];
    u8 player;          /* 0x100 */
    u8 unk101[0x110 - 0x101];
} Job;

extern Job gJobs[3][10];

#endif

#else
#ifndef JOB_H
#define JOB_H

#include "common.h"

/* Per player, ten timed jobs (gJobs[3][10], 0x110 bytes each; GAME.BIN's frame.c runs
   them). */
typedef struct Job {
    u8 active;          /* 0x00 */
    u8 slot;            /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 unk3;
    s8 step;            /* 0x04 */
    union {
        u8 unk5;
        s8 markerSet;   /* 0x05: the interaction has already queued a reaction */
    };
    s8 count;           /* 0x06 */
    union {
        u8 unk7[5];
        struct {
            u8 pad7;
            s8 hasClaim; /* 0x08: release the claimed slot when the interaction ends */
            u8 pad9[3];
        } interaction;
    };
    s16 unkC;                        /* 0xC / 0xC */
    u8 unkE[14];
    void (*fn)(struct Job *j); /* 0x1C */
    u8 unk20[0x60 - 0x20];
    s32 args[5];        /* 0x60: the script op's (Scr_SetupEvent) */
    u8 unk74[0x100 - 0x74];
    u8 player;          /* 0x100 */
    u8 unk101[0x110 - 0x101];
} Job;

extern Job gJobs[3][10];

#endif

#endif
