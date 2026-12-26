#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > message_cue.h */
#ifndef MESSAGE_CUE_H
#define MESSAGE_CUE_H

#include "common.h"

/* The commands a message gives its actors, and the actor they act on (game_flow/messages/message_actors_f*.c). */

/* One of the loaded message's character entries (D_00360E80[i][7]): 0xFFFF in time means unused. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04: 0 a character by id, 3 one of the players listed in the message */
    s16 param;          /* 0x06: the character id (kind 0); 0 for the first free one (kind 3) */
    u8 unk8[2];
    s16 flag;           /* 0x0A */
    u8 unkC[0x24 - 0xC];
} CastEntry;

typedef union {
    s32 i;
    f32 f;
    struct {
        s16 lo, hi;
    } h;
} CueWord;

typedef struct {
    u8 unk0;
    u8 kind;            /* 0x01 */
    u8 unk2[2];
    CueWord w[7];       /* 0x04 */
} CueCommand;

/* The actor of a message as Msg_ApplyActorCommand sees it. File 1 and File 2 lay an actor out differently, so each
   has its own record (the members that are named are the ones the commands use). */
#ifdef VERSION_F2
typedef struct CueActor {
    s8 active; /* 0x000 */
    s8 placed; /* 0x001 */
    u8 variant; /* 0x002 */
    u8 unk3; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    s8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x90 - 0x44];
    u16 angleX; /* 0x090 */
    u16 angleY; /* 0x092 */
    u16 angleZ; /* 0x094 */
    u8 pad096[0xB4 - 0x96];
    f32 scale[3]; /* 0x0B4 */
    u8 padC0[0x54F - 0xC0];
    s8 castsShadow; /* 0x54F */
    u8 pad550[0xB50 - 0x550];
    s8 cueState; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 cueKinds; /* 0xB54: one bit per command kind seen */
    s8 unkB58; /* 0xB58 */
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    s8 unkB5B; /* 0xB5B */
    f32 unkB5C; /* 0xB5C */
    s32 unkB60; /* 0xB60 */
    s32 unkB64; /* 0xB64 */
    s32 unkB68; /* 0xB68 */
    f32 unkB6C; /* 0xB6C */
    f32 unkB70; /* 0xB70 */
    f32 unkB74; /* 0xB74 */
    s32 unkB78; /* 0xB78 */
    s16 unkB7C; /* 0xB7C */
    s16 unkB7E; /* 0xB7E */
    s16 unkB80; /* 0xB80 */
    u8 padB82[0xB84 - 0xB82];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s32 unkB8C; /* 0xB8C */
    s32 unkB90; /* 0xB90 */
    u8 padB94[0xBA3 - 0xB94];
    u8 unkBA3; /* 0xBA3: whether the actor keeps its own size */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 character; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBC8 - 0xBB2];
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBD2 - 0xBCA];
    u16 unkBD2; /* 0xBD2 */
    u8 padBD4[0xC60 - 0xBD4];
    s16 unkC60; /* 0xC60 */
    u8 padC62[0x1100 - 0xC62];
} CueActor;
#else
typedef struct {
    s8 active;              /* 0x0 */
    s8 placed;              /* 0x1 */
    u8 variant;             /* 0x2 */
    u8 unk3;                /* 0x3 */
    u8 pad4[0x8 - 0x4];
    s8 act[4];              /* 0x8 */
    u8 padC[0x38 - 0xC];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x90 - 0x44];
    u16 angleX;             /* 0x90 */
    u16 angleY;             /* 0x92 */
    u16 angleZ;             /* 0x94 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];           /* 0xB4 */
    u8 padC0[0x54D - 0xC0];
    u8 unk54D;              /* 0x54D */
    u8 pad54E[0x553 - 0x54E];
    s8 castsShadow;         /* 0x553 */
    u8 pad554[0xB38 - 0x554];
#ifdef VERSION_F1_PAL
    u8 palB38[0x18];        /* PAL File 1 moves the player's fields after 0xB1C (character.h) */
#endif
    s8 cueState;            /* 0xB38 */
    u8 padB39[0xB3C - 0xB39];
    u32 cueKinds;           /* 0xB3C */
    s8 unkB40;              /* 0xB40 */
    s8 unkB41;              /* 0xB41 */
    s8 unkB42;              /* 0xB42 */
    s8 unkB43;              /* 0xB43 */
    f32 unkB44;             /* 0xB44 */
    s32 unkB48;             /* 0xB48 */
    s32 unkB4C;             /* 0xB4C */
    s32 unkB50;             /* 0xB50 */
    f32 aim[3];             /* 0xB54 */
    s32 unkB60;             /* 0xB60 */
    s16 unkB64;             /* 0xB64 */
    s16 unkB66;             /* 0xB66 */
    s16 unkB68;             /* 0xB68 */
    u8 padB6A[0xB6C - 0xB6A];
    s16 unkB6C;             /* 0xB6C */
    s16 unkB6E;             /* 0xB6E */
    f32 unkB70;             /* 0xB70 */
    s32 unkB74;             /* 0xB74 */
    s32 unkB78;             /* 0xB78 */
    u8 padB7C[0xB8B - 0xB7C];
    u8 unkB8B;              /* 0xB8B */
    u8 padB8C[0xB98 - 0xB8C];
    u8 character;           /* 0xB98 */
    u8 unkB99;              /* 0xB99 */
    u8 padB9A[0xBB4 - 0xB9A];
    u16 unkBB4;             /* 0xBB4 */
#ifdef VERSION_F1_PAL
    u8 padBB6[0xC50 - 0xBB6 - 8]; /* and 8 bytes back after 0xBE4 */
#else
    u8 padBB6[0xC50 - 0xBB6];
#endif
    s16 unkC50;             /* 0xC50 */
    u8 padC52[0xC60 - 0xC52];
} CueActor;
#endif

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > message_cue.h */
#ifndef MESSAGE_CUE_H
#define MESSAGE_CUE_H

#include "common.h"

/* The commands a message gives its actors, and the actor they act on (game_flow/messages/message_actors_f*.c). */

/* One of the loaded message's character entries (D_00360E80[i][7]): 0xFFFF in time means unused. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04: 0 a character by id, 3 one of the players listed in the message */
    s16 param;          /* 0x06: the character id (kind 0); 0 for the first free one (kind 3) */
    u8 unk8[2];
    s16 flag;           /* 0x0A */
    u8 unkC[0x24 - 0xC];
} CastEntry;

typedef union {
    s32 i;
    f32 f;
    struct {
        s16 lo, hi;
    } h;
} CueWord;

typedef struct {
    u8 unk0;
    u8 kind;            /* 0x01 */
    u8 unk2[2];
    CueWord w[7];       /* 0x04 */
} CueCommand;

/* The actor of a message as Msg_ApplyActorCommand sees it. File 1 and File 2 lay an actor out differently, so each
   has its own record (the members that are named are the ones the commands use). */
#ifdef VERSION_F2
typedef struct CueActor {
    s8 active; /* 0x000 */
    s8 placed; /* 0x001 */
    u8 variant; /* 0x002 */
    u8 unk3; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    s8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x90 - 0x44];
    u16 angleX; /* 0x090 */
    u16 angleY; /* 0x092 */
    u16 angleZ; /* 0x094 */
    u8 pad096[0xB4 - 0x96];
    f32 scale[3]; /* 0x0B4 */
    u8 padC0[0x54F - 0xC0];
    s8 castsShadow; /* 0x54F */
    u8 pad550[0xB50 - 0x550];
    s8 cueState; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 cueKinds; /* 0xB54: one bit per command kind seen */
    s8 unkB58; /* 0xB58 */
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    s8 unkB5B; /* 0xB5B */
    f32 unkB5C; /* 0xB5C */
    s32 unkB60; /* 0xB60 */
    s32 unkB64; /* 0xB64 */
    s32 unkB68; /* 0xB68 */
    f32 unkB6C; /* 0xB6C */
    f32 unkB70; /* 0xB70 */
    f32 unkB74; /* 0xB74 */
    s32 unkB78; /* 0xB78 */
    s16 unkB7C; /* 0xB7C */
    s16 unkB7E; /* 0xB7E */
    s16 unkB80; /* 0xB80 */
    u8 padB82[0xB84 - 0xB82];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s32 unkB8C; /* 0xB8C */
    s32 unkB90; /* 0xB90 */
    u8 padB94[0xBA3 - 0xB94];
    u8 unkBA3; /* 0xBA3: whether the actor keeps its own size */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 character; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBC8 - 0xBB2];
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBD2 - 0xBCA];
    u16 unkBD2; /* 0xBD2 */
    u8 padBD4[0xC60 - 0xBD4];
    s16 unkC60; /* 0xC60 */
    u8 padC62[0x1100 - 0xC62];
} CueActor;
#else
typedef struct {
    s8 active;              /* 0x0 */
    s8 placed;              /* 0x1 */
    u8 variant;             /* 0x2 */
    u8 unk3;                /* 0x3 */
    u8 pad4[0x8 - 0x4];
    s8 act[4];              /* 0x8 */
    u8 padC[0x38 - 0xC];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x90 - 0x44];
    u16 angleX;             /* 0x90 */
    u16 angleY;             /* 0x92 */
    u16 angleZ;             /* 0x94 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];           /* 0xB4 */
    u8 padC0[0x54D - 0xC0];
    u8 unk54D;              /* 0x54D */
    u8 pad54E[0x553 - 0x54E];
    s8 castsShadow;         /* 0x553 */
    u8 pad554[0xB38 - 0x554];
#ifdef VERSION_F1_PAL
    u8 palB38[0x18];        /* PAL File 1 moves the player's fields after 0xB1C (character.h) */
#endif
    s8 cueState;            /* 0xB38 */
    u8 padB39[0xB3C - 0xB39];
    u32 cueKinds;           /* 0xB3C */
    s8 unkB40;              /* 0xB40 */
    s8 unkB41;              /* 0xB41 */
    s8 unkB42;              /* 0xB42 */
    s8 unkB43;              /* 0xB43 */
    f32 unkB44;             /* 0xB44 */
    s32 unkB48;             /* 0xB48 */
    s32 unkB4C;             /* 0xB4C */
    s32 unkB50;             /* 0xB50 */
    f32 aim[3];             /* 0xB54 */
    s32 unkB60;             /* 0xB60 */
    s16 unkB64;             /* 0xB64 */
    s16 unkB66;             /* 0xB66 */
    s16 unkB68;             /* 0xB68 */
    u8 padB6A[0xB6C - 0xB6A];
    s16 unkB6C;             /* 0xB6C */
    s16 unkB6E;             /* 0xB6E */
    f32 unkB70;             /* 0xB70 */
    s32 unkB74;             /* 0xB74 */
    s32 unkB78;             /* 0xB78 */
    u8 padB7C[0xB8B - 0xB7C];
    u8 unkB8B;              /* 0xB8B */
    u8 padB8C[0xB98 - 0xB8C];
    u8 character;           /* 0xB98 */
    u8 unkB99;              /* 0xB99 */
    u8 padB9A[0xBB4 - 0xB9A];
    u16 unkBB4;             /* 0xBB4 */
#ifdef VERSION_F1_PAL
    u8 padBB6[0xC50 - 0xBB6 - 8]; /* and 8 bytes back after 0xBE4 */
#else
    u8 padBB6[0xC50 - 0xBB6];
#endif
    s16 unkC50;             /* 0xC50 */
    u8 padC52[0xC60 - 0xC52];
} CueActor;
#endif

#endif

#else
#ifndef MESSAGE_CUE_H
#define MESSAGE_CUE_H

#include "common.h"

/* The commands a message gives its actors, and the actor they act on (game_flow/messages/message_actors_f*.c). */

/* One of the loaded message's character entries (D_00360E80[i][7]): 0xFFFF in time means unused. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04: 0 a character by id, 3 one of the players listed in the message */
    s16 param;          /* 0x06: the character id (kind 0); 0 for the first free one (kind 3) */
    u8 unk8[2];
    s16 flag;           /* 0x0A */
    u8 unkC[0x24 - 0xC];
} CastEntry;

typedef union {
    s32 i;
    f32 f;
    struct {
        s16 lo, hi;
    } h;
} CueWord;

typedef struct {
    u8 unk0;
    u8 kind;            /* 0x01 */
    u8 unk2[2];
    CueWord w[7];       /* 0x04 */
} CueCommand;

/* The actor of a message as Msg_ApplyActorCommand sees it. File 1 and File 2 lay an actor out differently, so each
   has its own record (the members that are named are the ones the commands use). */
#ifdef VERSION_F2
typedef struct CueActor {
    s8 active; /* 0x000 */
    s8 placed; /* 0x001 */
    u8 variant; /* 0x002 */
    u8 unk3; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    s8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x90 - 0x44];
    u16 angleX; /* 0x090 */
    u16 angleY; /* 0x092 */
    u16 angleZ; /* 0x094 */
    u8 pad096[0xB4 - 0x96];
    f32 scale[3]; /* 0x0B4 */
    u8 padC0[0x54F - 0xC0];
    s8 castsShadow; /* 0x54F */
    u8 pad550[0xB50 - 0x550];
    s8 cueState; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 cueKinds; /* 0xB54: one bit per command kind seen */
    s8 unkB58; /* 0xB58 */
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    s8 unkB5B; /* 0xB5B */
    f32 unkB5C; /* 0xB5C */
    s32 unkB60; /* 0xB60 */
    s32 unkB64; /* 0xB64 */
    s32 unkB68; /* 0xB68 */
    f32 unkB6C; /* 0xB6C */
    f32 unkB70; /* 0xB70 */
    f32 unkB74; /* 0xB74 */
    s32 unkB78; /* 0xB78 */
    s16 unkB7C; /* 0xB7C */
    s16 unkB7E; /* 0xB7E */
    s16 unkB80; /* 0xB80 */
    u8 padB82[0xB84 - 0xB82];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s32 unkB8C; /* 0xB8C */
    s32 unkB90; /* 0xB90 */
    u8 padB94[0xBA3 - 0xB94];
    u8 unkBA3; /* 0xBA3: whether the actor keeps its own size */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 character; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBC8 - 0xBB2];
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBD2 - 0xBCA];
    u16 unkBD2; /* 0xBD2 */
    u8 padBD4[0xC60 - 0xBD4];
    s16 unkC60; /* 0xC60 */
    u8 padC62[0x1100 - 0xC62];
} CueActor;
#else
typedef struct {
    s8 active;              /* 0x0 */
    s8 placed;              /* 0x1 */
    u8 variant;             /* 0x2 */
    u8 unk3;                /* 0x3 */
    u8 pad4[0x8 - 0x4];
    s8 act[4];              /* 0x8 */
    u8 padC[0x38 - 0xC];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x90 - 0x44];
    u16 angleX;             /* 0x90 */
    u16 angleY;             /* 0x92 */
    u16 angleZ;             /* 0x94 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];           /* 0xB4 */
    u8 padC0[0x54D - 0xC0];
    u8 unk54D;              /* 0x54D */
    u8 pad54E[0x553 - 0x54E];
    s8 castsShadow;         /* 0x553 */
    u8 pad554[0xB38 - 0x554];
#ifdef VERSION_F1_PAL
    u8 palB38[0x18];        /* PAL File 1 moves the player's fields after 0xB1C (character.h) */
#endif
    s8 cueState;            /* 0xB38 */
    u8 padB39[0xB3C - 0xB39];
    u32 cueKinds;           /* 0xB3C */
    s8 unkB40;              /* 0xB40 */
    s8 unkB41;              /* 0xB41 */
    s8 unkB42;              /* 0xB42 */
    s8 unkB43;              /* 0xB43 */
    f32 unkB44;             /* 0xB44 */
    s32 unkB48;             /* 0xB48 */
    s32 unkB4C;             /* 0xB4C */
    s32 unkB50;             /* 0xB50 */
    f32 aim[3];             /* 0xB54 */
    s32 unkB60;             /* 0xB60 */
    s16 unkB64;             /* 0xB64 */
    s16 unkB66;             /* 0xB66 */
    s16 unkB68;             /* 0xB68 */
    u8 padB6A[0xB6C - 0xB6A];
    s16 unkB6C;             /* 0xB6C */
    s16 unkB6E;             /* 0xB6E */
    f32 unkB70;             /* 0xB70 */
    s32 unkB74;             /* 0xB74 */
    s32 unkB78;             /* 0xB78 */
    u8 padB7C[0xB8B - 0xB7C];
    u8 unkB8B;              /* 0xB8B */
    u8 padB8C[0xB98 - 0xB8C];
    u8 character;           /* 0xB98 */
    u8 unkB99;              /* 0xB99 */
    u8 padB9A[0xBB4 - 0xB9A];
    u16 unkBB4;             /* 0xBB4 */
#ifdef VERSION_F1_PAL
    u8 padBB6[0xC50 - 0xBB6 - 8]; /* and 8 bytes back after 0xBE4 */
#else
    u8 padBB6[0xC50 - 0xBB6];
#endif
    s16 unkC50;             /* 0xC50 */
    u8 padC52[0xC60 - 0xC52];
} CueActor;
#endif

#endif

#endif
