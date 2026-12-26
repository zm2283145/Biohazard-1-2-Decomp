#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > effect.h */
#ifndef EFFECT_H
#define EFFECT_H

#include "common.h"
#include "object.h"

/* The effects (0x250 bytes): 0xA8 of them in two lists (by list) plus a free list. In a list,
   next/prev link them; in the free list, prev is the next free one. */
typedef struct Obj250L {
    s8 active;            /* 0x000: in use */
    s8 visible;            /* 0x001: visible */
    u8 unk2;            /* 0x002: list + 6 */
    u8 kind;            /* 0x003 */
    u8 unk4;
    u8 unk5;            /* 0x005 */
    u8 unk6;            /* 0x006: its number in the list when made */
    u8 list;            /* 0x007 */
    u8 act[0xC - 8];
    s16 timer0;           /* 0x00C */
    s16 timer1;           /* 0x00E */
    s16 timer2;
    s16 timer3;
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    struct Obj250L *next; /* 0x01C */
    struct Obj250L *prev; /* 0x020 */
    void *target;       /* 0x024 */
    union {
        u8 unk28[0x4];
        struct {
            void *unk_28;            /* 0x28 / 0x28 */
        };
    };
    DrawObjFull *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30;
    u8 nparts;          /* 0x031 */
    u8 unk32[0x38 - 0x32]; /* 0x032: [0] its colour */
    Vec3 pos;           /* 0x038 */
    f32 ofs[3];         /* 0x044: (with mtx) the offset from it */
    Mat44 mtxCopy;        /* 0x050: its own copy of the matrix it follows */
    u8 unk90[2];
    s16 unk92;          /* 0x092 */
    union {
        u8 unk94[0x8];
        struct {
            s16 unk_94;              /* 0x94 / 0x94 */
            u8 unk96[2];
            void *unk98;             /* 0x98 / 0x98 */
        };
    };
    s16 unk9C;          /* 0x09C */
    u8 unk9E[0xA8 - 0x9E];
    f32 scale;          /* 0x0A8 */
    u8 unkAC[0xB4 - 0xAC];
    f32 velocity[3];       /* 0x0B4: its velocity */
    union {
        u8 unkC0[0x28];
        struct {
            s32 unk_C0;              /* 0xC0 / 0xC0 */
            union {
                s32 unkC4;           /* 0xC4 / 0xC4 */
                f32 tumbleSpeed;     /* 0xC4 */
            };
            union {
                s32 unkC8;           /* 0xC8 / 0xC8 */
                f32 riseSpeed;       /* 0xC8 */
            };
            u8 unkCC[4];
            f32 unkD0;               /* 0xD0 / 0xD0 */
            u8 unkD4[4];
            f32 boneOfs[3];          /* 0xD8: where on the bone it rides (Leechman_SpawnLeechEffects) */
            u8 unkE4[4];
        };
    };
    f32 unkE8;          /* 0x0E8 */
    f32 unkEC;          /* 0x0EC */
    f32 unkF0;          /* 0x0F0 */
    u8 unkF4[2];
    s16 unkF6;                       /* 0xF6 / 0xF6 */
    u8 unkF8[28];
    s16 partIds[16];    /* 0x114 */
    void *parts[16];    /* 0x134 */
    union {
        u8 unk174[0x1E4 - 0x174];
        struct {
            u8 pad174[0x24];
            f32 shown;               /* 0x198: how much of it shows, from 0 to 1 */
        };
    };
    f32 unk1E4[3];      /* 0x1E4: where it is drawn (Effect_QueuePictureDraw) */
    Mat44 *mtx;         /* 0x1F0: follows this matrix (pos is then an offset) */
    void *unk1F4;       /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[2];
    u8 unk1FE;                       /* 0x1FE / 0x1FE */
    s8 unk1FF;          /* 0x1FF */
    u32 flags;          /* 0x200 */
    s16 id;             /* 0x204 */
    s16 unk206;         /* 0x206 */
    union {
        u8 unk208[0x2C];
        struct {
            f32 unk_208;             /* 0x208 / 0x208 */
            f32 unk20C;              /* 0x20C / 0x20C */
            f32 unk210;              /* 0x210 / 0x210 */
            f32 unk214;              /* 0x214 / 0x214 */
            union {
                u8 unk218[8];
                struct {
                    f32 swingA;      /* 0x218: how far it has swung */
                    f32 swingB;      /* 0x21C: the same in the other direction */
                };
            };
            f32 unk220;              /* 0x220 / 0x220 */
            f32 unk224;              /* 0x224 / 0x224 */
            u8 unk228[12];
        };
    };
    s32 unk234;         /* 0x234: (on an item) its id */
    u8 unk238[2];
    s16 unk23A;         /* 0x23A */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
    s16 unk240;         /* 0x240 */
    u8 unk242[0x250 - 0x242];
} Obj250L;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > effect.h */
#ifndef EFFECT_H
#define EFFECT_H

#include "common.h"
#include "object.h"

/* The effects (0x250 bytes): 0xA8 of them in two lists (by list) plus a free list. In a list,
   next/prev link them; in the free list, prev is the next free one. */
typedef struct Obj250L {
    s8 active;            /* 0x000: in use */
    s8 visible;            /* 0x001: visible */
    u8 unk2;            /* 0x002: list + 6 */
    u8 kind;            /* 0x003 */
    u8 unk4;
    u8 unk5;            /* 0x005 */
    u8 unk6;            /* 0x006: its number in the list when made */
    u8 list;            /* 0x007 */
    u8 act[0xC - 8];
    s16 timer0;           /* 0x00C */
    s16 timer1;           /* 0x00E */
    s16 timer2;
    s16 timer3;
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    struct Obj250L *next; /* 0x01C */
    struct Obj250L *prev; /* 0x020 */
    void *target;       /* 0x024 */
    union {
        u8 unk28[0x4];
        struct {
            void *unk_28;            /* 0x28 / 0x28 */
        };
    };
    DrawObjFull *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30;
    u8 nparts;          /* 0x031 */
    u8 unk32[0x38 - 0x32]; /* 0x032: [0] its colour */
    Vec3 pos;           /* 0x038 */
    f32 ofs[3];         /* 0x044: (with mtx) the offset from it */
    Mat44 mtxCopy;        /* 0x050: its own copy of the matrix it follows */
    u8 unk90[2];
    s16 unk92;          /* 0x092 */
    union {
        u8 unk94[0x8];
        struct {
            s16 unk_94;              /* 0x94 / 0x94 */
            u8 unk96[2];
            void *unk98;             /* 0x98 / 0x98 */
        };
    };
    s16 unk9C;          /* 0x09C */
    u8 unk9E[0xA8 - 0x9E];
    f32 scale;          /* 0x0A8 */
    u8 unkAC[0xB4 - 0xAC];
    f32 velocity[3];       /* 0x0B4: its velocity */
    union {
        u8 unkC0[0x28];
        struct {
            s32 unk_C0;              /* 0xC0 / 0xC0 */
            union {
                s32 unkC4;           /* 0xC4 / 0xC4 */
                f32 tumbleSpeed;     /* 0xC4 */
            };
            union {
                s32 unkC8;           /* 0xC8 / 0xC8 */
                f32 riseSpeed;       /* 0xC8 */
            };
            u8 unkCC[4];
            f32 unkD0;               /* 0xD0 / 0xD0 */
            u8 unkD4[4];
            f32 boneOfs[3];          /* 0xD8: where on the bone it rides (Leechman_SpawnLeechEffects) */
            u8 unkE4[4];
        };
    };
    f32 unkE8;          /* 0x0E8 */
    f32 unkEC;          /* 0x0EC */
    f32 unkF0;          /* 0x0F0 */
    u8 unkF4[2];
    s16 unkF6;                       /* 0xF6 / 0xF6 */
    u8 unkF8[28];
    s16 partIds[16];    /* 0x114 */
    void *parts[16];    /* 0x134 */
    union {
        u8 unk174[0x1E4 - 0x174];
        struct {
            u8 pad174[0x24];
            f32 shown;               /* 0x198: how much of it shows, from 0 to 1 */
        };
    };
    f32 unk1E4[3];      /* 0x1E4: where it is drawn (Effect_QueuePictureDraw) */
    Mat44 *mtx;         /* 0x1F0: follows this matrix (pos is then an offset) */
    void *unk1F4;       /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[2];
    u8 unk1FE;                       /* 0x1FE / 0x1FE */
    s8 unk1FF;          /* 0x1FF */
    u32 flags;          /* 0x200 */
    s16 id;             /* 0x204 */
    s16 unk206;         /* 0x206 */
    union {
        u8 unk208[0x2C];
        struct {
            f32 unk_208;             /* 0x208 / 0x208 */
            f32 unk20C;              /* 0x20C / 0x20C */
            f32 unk210;              /* 0x210 / 0x210 */
            f32 unk214;              /* 0x214 / 0x214 */
            union {
                u8 unk218[8];
                struct {
                    f32 swingA;      /* 0x218: how far it has swung */
                    f32 swingB;      /* 0x21C: the same in the other direction */
                };
            };
            f32 unk220;              /* 0x220 / 0x220 */
            f32 unk224;              /* 0x224 / 0x224 */
            u8 unk228[12];
        };
    };
    s32 unk234;         /* 0x234: (on an item) its id */
    u8 unk238[2];
    s16 unk23A;         /* 0x23A */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
    s16 unk240;         /* 0x240 */
    u8 unk242[0x250 - 0x242];
} Obj250L;

#endif

#else
#ifndef EFFECT_H
#define EFFECT_H

#include "common.h"
#include "object.h"

/* The effects (0x250 bytes): 0xA8 of them in two lists (by list) plus a free list. In a list,
   next/prev link them; in the free list, prev is the next free one. */
typedef struct Obj250L {
    s8 active;            /* 0x000: in use */
    s8 visible;            /* 0x001: visible */
    u8 unk2;            /* 0x002: list + 6 */
    u8 kind;            /* 0x003 */
    u8 unk4;
    u8 unk5;            /* 0x005 */
    u8 unk6;            /* 0x006: its number in the list when made */
    u8 list;            /* 0x007 */
    u8 act[0xC - 8];
    s16 timer0;           /* 0x00C */
    s16 timer1;           /* 0x00E */
    s16 timer2;
    s16 timer3;
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    struct Obj250L *next; /* 0x01C */
    struct Obj250L *prev; /* 0x020 */
    void *target;       /* 0x024 */
    union {
        u8 unk28[0x4];
        struct {
            void *unk_28;            /* 0x28 / 0x28 */
        };
    };
    DrawObjFull *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30;
    u8 nparts;          /* 0x031 */
    u8 unk32[0x38 - 0x32]; /* 0x032: [0] its colour */
    Vec3 pos;           /* 0x038 */
    f32 ofs[3];         /* 0x044: (with mtx) the offset from it */
    Mat44 mtxCopy;        /* 0x050: its own copy of the matrix it follows */
    u8 unk90[2];
    s16 unk92;          /* 0x092 */
    union {
        u8 unk94[0x8];
        struct {
            s16 unk_94;              /* 0x94 / 0x94 */
            u8 unk96[2];
            void *unk98;             /* 0x98 / 0x98 */
        };
    };
    s16 unk9C;          /* 0x09C */
    u8 unk9E[0xA8 - 0x9E];
    f32 scale;          /* 0x0A8 */
    u8 unkAC[0xB4 - 0xAC];
    f32 velocity[3];       /* 0x0B4: its velocity */
    union {
        u8 unkC0[0x28];
        struct {
            s32 unk_C0;              /* 0xC0 / 0xC0 */
            s32 unkC4;               /* 0xC4 / 0xC4 */
            s32 unkC8;               /* 0xC8 / 0xC8 */
            u8 unkCC[4];
            f32 unkD0;               /* 0xD0 / 0xD0 */
            u8 unkD4[20];
        };
    };
    f32 unkE8;          /* 0x0E8 */
    f32 unkEC;          /* 0x0EC */
    f32 unkF0;          /* 0x0F0 */
    u8 unkF4[2];
    s16 unkF6;                       /* 0xF6 / 0xF6 */
    u8 unkF8[28];
    s16 partIds[16];    /* 0x114 */
    void *parts[16];    /* 0x134 */
    u8 unk174[0x1E4 - 0x174];
    f32 unk1E4[3];      /* 0x1E4: where it is drawn (Effect_QueuePictureDraw) */
    Mat44 *mtx;         /* 0x1F0: follows this matrix (pos is then an offset) */
    void *unk1F4;       /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[2];
    u8 unk1FE;                       /* 0x1FE / 0x1FE */
    s8 unk1FF;          /* 0x1FF */
    u32 flags;          /* 0x200 */
    s16 id;             /* 0x204 */
    s16 unk206;         /* 0x206 */
    union {
        u8 unk208[0x2C];
        struct {
            f32 unk_208;             /* 0x208 / 0x208 */
            f32 unk20C;              /* 0x20C / 0x20C */
            f32 unk210;              /* 0x210 / 0x210 */
            f32 unk214;              /* 0x214 / 0x214 */
            u8 unk218[8];
            f32 unk220;              /* 0x220 / 0x220 */
            f32 unk224;              /* 0x224 / 0x224 */
            u8 unk228[12];
        };
    };
    s32 unk234;         /* 0x234: (on an item) its id */
    u8 unk238[2];
    s16 unk23A;         /* 0x23A */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
    s16 unk240;         /* 0x240 */
    u8 unk242[0x250 - 0x242];
} Obj250L;

#endif

#endif
