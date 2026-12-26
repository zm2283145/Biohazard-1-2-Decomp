#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > message.h */
#ifndef MESSAGE_H
#define MESSAGE_H

#include "common.h"

/* A text window of the message screen: the speaker line and the text line. */
typedef struct {
    u8 pad0[0x28];
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindow;

/* The in-game message queue: scripts and the game queue messages (Msg_Queue), the game task
   shows them (Msg_ShowNext). 16 entries, read at gMsgQueueReadPos, written at gMsgQueueWritePos. */
typedef struct {
    u16 v[8];           /* kind (1 talk, 3 an item's, ...), the text (two bytes), who says it, the item */
} EventMsg;

extern EventMsg gMsgQueue[16];
extern s16 gMsgQueueWritePos;          /* write position */
extern s16 gMsgQueueReadPos;          /* read position */

/* A message's set of positions (0x8C bytes). */
typedef struct {
    s8 type;            /* 0x00: 0-2 its moves play */
    s8 unk1;
    s8 loaded;          /* 0x02: its character is loaded */
    s8 unk3;
    s32 id;            /* 0x04: (its character, a DrawObjFull *) */
    s32 n;              /* 0x08 */
    u16 a[16][2];       /* 0x0C */
    u16 b[16][2];       /* 0x4C */
} MsgSet;

/* The message being shown (inside a 0xB10-byte work area). */
typedef struct {
    s8 step;            /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 sub2;            /* 0x02 */
    s8 sub3;            /* 0x03 */
    s32 done;           /* 0x04 */
    s32 frames;         /* 0x08: time the message has been up, in 60ths of a second */
    u8 unkC[4];
    s32 count;          /* 0x10: entries in the loaded messages (MsgFile_Append's counts[0]) */
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 n2;             /* 0x1A: counts[2] */
    s16 unk1C;
    s16 n3;             /* 0x1E: counts[3] */
    s16 unk20;
    s16 unk22;
    s8 scene;           /* 0x24: the scene now (D_0023BD60's entries set it) */
    s8 ended;           /* 0x25: a bit per move list ended; 3 both */
    u8 unk26[2];
    u8 room2[3];        /* 0x28: the room it plays in */
    u8 room[3];         /* 0x2B: the room it's shown in (Options.scenario, unk1C, unk1E) */
    s8 unk2E;           /* 0x2E */
    u8 kind;            /* 0x2F */
    u8 a;               /* 0x30: the text */
    u8 b;               /* 0x31 */
    u8 who;             /* 0x32: the speaker's character */
    u8 unk33;
    s32 who2;           /* 0x34 */
    u8 unk38[4];
    s32 owner;          /* 0x3C: who has the item (player + 1), then its place in the list + 1 */
    s32 item;           /* 0x40 */
    u8 unk44[4];
    s32 status[0x28];   /* 0x48: the listed players' status (unkBA0) */
    u8 pl[8];           /* 0xE8: the listed players' numbers */
    u8 chr[8];          /* 0xF0: the listed players' characters */
    u8 unkF8[0x12C - 0xF8];
    s32 n;              /* 0x12C: players listed */
    void *objs;         /* 0x130: the message's 8 characters (DrawObjFull, in the work area) */
    void *things;       /* 0x134: its 16 things (0x11A0 bytes each) */
    MsgSet sets[16];    /* 0x138 */
    u8 unk9F8[0xB10 - 0x9F8];
} MsgWork;

extern MsgWork gMsgWork;
extern MsgWork *gMsgWorkPtr;    /* the message being played (gMsgWork) */

/* The loaded messages' first table (0x18 bytes an entry, 0xFFFF time ends it): cues by time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when (MsgWork.frames) */
    s16 unk4;
    s16 fx;             /* 0x06: the room dm file's entry */
    s32 dur;            /* 0x08 */
    u8 unkC[0xC];
} MsgCue;

extern MsgCue *gNextMsgCue;      /* the next cue (NULL: none) */

/* The loaded messages' second table (0x28 bytes an entry): things to do at a time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when (MsgWork.frames); 0xFFFF once done */
    s32 kind;           /* 0x04: 0 nothing, 1 set the scene flags below, 2 the backdrop */
    u16 bits[8];        /* 0x08: (1) 8 x 16 flags */
    u16 a[2];           /* 0x18: (1) two words */
    u16 b[2];           /* 0x1C */
    u8 unk20[8];
} MsgAction;

extern MsgAction *D_0023BD6C;

/* The third table (0x28 bytes an entry): pad vibrations at a time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when; 0xFFFF once done */
    s32 arg;            /* 0x04: the vibration (start_pad0_vibration) */
    u8 unk8[0x20];
} MsgCall;

extern MsgCall *gMsgCallList;

void Msg_Queue(EventMsg *m);

/* The loaded message's sections (0x10 bytes an entry, 0xFFFF time ends it): which room light and which list of moves
   to run from the given time. Section is a guess at the game's word. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 section;        /* 0x04: the section's number, stored in MsgWork.scene */
    u8 unk6[6];
    u8 kind;            /* 0x0C */
    u8 unkD[3];
} MsgSection;

/* Per section, two lists of moves (0x38 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x38 - 4];
} MsgMove;

/* Per set, 7 lists of moves (0x24 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x24 - 4];
} MsgSetMove;

/* One of a message's 16 things (0x11A0 bytes). */
typedef struct {
    s8 on;              /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 type;            /* 0x02: 10 */
    u8 unk3[8 - 3];
    u8 loaded[8];       /* 0x08: set to 1 for each of 8 slots when its model is loaded */
    u8 unk10[0x18 - 0x10];
    s16 rot[3];         /* 0x18 */
    u8 unk1E[2];
    f32 x;              /* 0x20 */
    f32 y;              /* 0x24 */
    f32 z;              /* 0x28 */
    u8 unk2C[0x70 - 0x2C];
    u8 model[0x878 - 0x70];     /* 0x70: its model (released with release_model_and_node_ownership) */
    s32 modelLoaded;    /* 0x878: not 0 once the model has parts */
    u8 unk87C[0x1170 - 0x87C];
    u16 motionHandle;   /* 0x1170: its motion set, 0 for none */
    u8 unk1172[0x1178 - 0x1172];
    void *placed;       /* 0x1178: the move that placed it */
    s32 unk117C;        /* 0x117C */
    u16 id;             /* 0x1180 */
    u8 unk1182[0x118C - 0x1182];
    s32 flags;          /* 0x118C: 1 unk117C set, 2 placed */
    u8 unk1190[0x1198 - 0x1190];
    s32 taken;          /* 0x1198: claimed by Msg_ClaimActorSlot */
    s32 unk119C;        /* 0x119C */
} MsgThing;

/* A thing's move (0x24 bytes, like MsgSetMove). */
typedef struct {
    u8 unk0;
    u8 op;              /* 0x01: 0 place, 1 show/hide, 2 unk117C, 3 attach */
    u16 time;           /* 0x02 */
    union {
        s32 a;          /* 0x04 */
        f32 x;          /* (op 0) where it is put */
    };
    union {
        s32 b;          /* 0x08 */
        f32 y;
    };
    f32 z;              /* 0x0C */
    s16 ang[3];         /* 0x10: degrees */
    u8 unk16[0x20 - 0x16];
    s32 who;            /* 0x20: (3) a thing (b != 0) or a set */
} MsgThingMove;

/* A message's effects (0x24 bytes an entry, MsgWork.unk2E of them; 0xFFFF time once done). */
typedef struct {
    f32 x, y, z;
} MsgFxPos;

typedef struct {
    s16 x, y, z, w;
} MsgFxRot;

typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04: 0x8000: a sound (unk6) */
    s16 unk6;           /* 0x06 */
    MsgFxPos pos;       /* 0x08 */
    MsgFxRot rot;       /* 0x14 */
    u8 unk1C[4];
    s16 n;              /* 0x20: 1: on nothing */
    s16 unk22;          /* 0x22 */
} MsgEffect;

/* Per light (MsgWork.unk1C of them), two lists of changes (0x30 bytes an entry). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x30 - 4];
} MsgLightMove;

/* A message's camera cuts (0x10 bytes an entry, MsgWork.unk20 of them). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04 */
    u8 flag;            /* 0x06 */
    u8 unk7;
    f32 a;              /* 0x08 */
    f32 b;              /* 0x0C */
} MsgCut;

/* A message's room light changes (0x28 bytes an entry, MsgWork.unk22 of them): at the time, the room light of the
   kind. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 kind;            /* 0x04 */
    u8 unk5[0x28 - 5];
} MsgRoomLight;

extern MsgThing *D_00360104[];     /* the message's 16 things */

/* Playing a message (src/game/game_flow/messages/). */
s32 Msg_LoadResources(void);
s32 Msg_LoadShown(s32 mode);   /* defined in game_flow/game_setup/event_messages.c */
void Msg_ClearActors(void);
void Msg_ReleaseForNext(void);
s32 Msg_AllSeenToEnd(void);
void Msg_RunNothing(void);
s32 *Msg_FindCameraChunk(s32 idx);
void Msg_Play(void);
s32 Msg_PlayQueued(void);
void Msg_BeginNext(void);
void Msg_ResumeStream(void);
void Msg_StopStream(void);
#ifndef VERSION_F2 /* File 2 has its own in msg_reserve_characters_f2.c */
void Msg_AddReservedCharacter(u8 v);
s32 Msg_IsCharacterReserved(s32 v);
#endif
void Msg_SetCharacterLists(void *src, s8 n);
s32 Msg_TestLocalAck(void);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > message.h */
#ifndef MESSAGE_H
#define MESSAGE_H

#include "common.h"

/* A text window of the message screen: the speaker line and the text line. */
typedef struct {
    u8 pad0[0x28];
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindow;

/* The in-game message queue: scripts and the game queue messages (Msg_Queue), the game task
   shows them (Msg_ShowNext). 16 entries, read at gMsgQueueReadPos, written at gMsgQueueWritePos. */
typedef struct {
    u16 v[8];           /* kind (1 talk, 3 an item's, ...), the text (two bytes), who says it, the item */
} EventMsg;

extern EventMsg D_003839B0[16];
extern s16 gMsgQueueWritePos;          /* write position */
extern s16 gMsgQueueReadPos;          /* read position */

/* A message's set of positions (0x8C bytes). */
typedef struct {
    s8 type;            /* 0x00: 0-2 its moves play */
    s8 unk1;
    s8 loaded;          /* 0x02: its character is loaded */
    s8 unk3;
    s32 id;            /* 0x04: (its character, a DrawObjFull *) */
    s32 n;              /* 0x08 */
    u16 a[16][2];       /* 0x0C */
    u16 b[16][2];       /* 0x4C */
} MsgSet;

/* The message being shown (inside a 0xB10-byte work area). */
typedef struct {
    s8 step;            /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 sub2;            /* 0x02 */
    s8 sub3;            /* 0x03 */
    s32 done;           /* 0x04 */
    s32 frames;         /* 0x08: time the message has been up, in 60ths of a second */
    u8 unkC[4];
    s32 count;          /* 0x10: entries in the loaded messages (MsgFile_Append's counts[0]) */
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 n2;             /* 0x1A: counts[2] */
    s16 unk1C;
    s16 n3;             /* 0x1E: counts[3] */
    s16 unk20;
    s16 unk22;
    s8 scene;           /* 0x24: the scene now (D_0023BD60's entries set it) */
    s8 ended;           /* 0x25: a bit per move list ended; 3 both */
    u8 unk26[2];
    u8 room2[3];        /* 0x28: the room it plays in */
    u8 room[3];         /* 0x2B: the room it's shown in (Options.scenario, unk1C, unk1E) */
    s8 unk2E;           /* 0x2E */
    u8 kind;            /* 0x2F */
    u8 a;               /* 0x30: the text */
    u8 b;               /* 0x31 */
    u8 who;             /* 0x32: the speaker's character */
    u8 unk33;
    s32 who2;           /* 0x34 */
    u8 unk38[4];
    s32 owner;          /* 0x3C: who has the item (player + 1), then its place in the list + 1 */
    s32 item;           /* 0x40 */
    u8 unk44[4];
    s32 status[0x28];   /* 0x48: the listed players' status (unkBA0) */
    u8 pl[8];           /* 0xE8: the listed players' numbers */
    u8 chr[8];          /* 0xF0: the listed players' characters */
    u8 unkF8[0x12C - 0xF8];
    s32 n;              /* 0x12C: players listed */
    void *objs;         /* 0x130: the message's 8 characters (DrawObjFull, in the work area) */
    void *things;       /* 0x134: its 16 things (0x11A0 bytes each) */
    MsgSet sets[16];    /* 0x138 */
    u8 unk9F8[0xB10 - 0x9F8];
} MsgWork;

extern MsgWork gMsgWork;
extern MsgWork *gMsgWorkPtr;    /* the message being played (gMsgWork) */

/* The loaded messages' first table (0x18 bytes an entry, 0xFFFF time ends it): cues by time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when (MsgWork.frames) */
    s16 unk4;
    s16 fx;             /* 0x06: the room dm file's entry */
    s32 dur;            /* 0x08 */
    u8 unkC[0xC];
} MsgCue;

extern MsgCue *gNextMsgCue;      /* the next cue (NULL: none) */

/* The loaded messages' second table (0x28 bytes an entry): things to do at a time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when (MsgWork.frames); 0xFFFF once done */
    s32 kind;           /* 0x04: 0 nothing, 1 set the scene flags below, 2 the backdrop */
    u16 bits[8];        /* 0x08: (1) 8 x 16 flags */
    u16 a[2];           /* 0x18: (1) two words */
    u16 b[2];           /* 0x1C */
    u8 unk20[8];
} MsgAction;

extern MsgAction *D_0023BD6C;

/* The third table (0x28 bytes an entry): pad vibrations at a time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when; 0xFFFF once done */
    s32 arg;            /* 0x04: the vibration (start_pad0_vibration) */
    u8 unk8[0x20];
} MsgCall;

extern MsgCall *D_0023BD68;

void Msg_Queue(EventMsg *m);

/* The loaded message's sections (0x10 bytes an entry, 0xFFFF time ends it): which room light and which list of moves
   to run from the given time. Section is a guess at the game's word. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 section;        /* 0x04: the section's number, stored in MsgWork.scene */
    u8 unk6[6];
    u8 kind;            /* 0x0C */
    u8 unkD[3];
} MsgSection;

/* Per section, two lists of moves (0x38 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x38 - 4];
} MsgMove;

/* Per set, 7 lists of moves (0x24 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x24 - 4];
} MsgSetMove;

/* One of a message's 16 things (0x11A0 bytes). */
typedef struct {
    s8 on;              /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 type;            /* 0x02: 10 */
    u8 unk3[8 - 3];
    u8 loaded[8];       /* 0x08: set to 1 for each of 8 slots when its model is loaded */
    u8 unk10[0x18 - 0x10];
    s16 rot[3];         /* 0x18 */
    u8 unk1E[2];
    f32 x;              /* 0x20 */
    f32 y;              /* 0x24 */
    f32 z;              /* 0x28 */
    u8 unk2C[0x70 - 0x2C];
    u8 model[0x878 - 0x70];     /* 0x70: its model (released with release_model_and_node_ownership) */
    s32 modelLoaded;    /* 0x878: not 0 once the model has parts */
    u8 unk87C[0x1170 - 0x87C];
    u16 motionHandle;   /* 0x1170: its motion set, 0 for none */
    u8 unk1172[0x1178 - 0x1172];
    void *placed;       /* 0x1178: the move that placed it */
    s32 unk117C;        /* 0x117C */
    u16 id;             /* 0x1180 */
    u8 unk1182[0x118C - 0x1182];
    s32 flags;          /* 0x118C: 1 unk117C set, 2 placed */
    u8 unk1190[0x1198 - 0x1190];
    s32 taken;          /* 0x1198: claimed by Msg_ClaimThingSlot */
    s32 unk119C;        /* 0x119C */
} MsgThing;

/* A thing's move (0x24 bytes, like MsgSetMove). */
typedef struct {
    u8 unk0;
    u8 op;              /* 0x01: 0 place, 1 show/hide, 2 unk117C, 3 attach */
    u16 time;           /* 0x02 */
    union {
        s32 a;          /* 0x04 */
        f32 x;          /* (op 0) where it is put */
    };
    union {
        s32 b;          /* 0x08 */
        f32 y;
    };
    f32 z;              /* 0x0C */
    s16 ang[3];         /* 0x10: degrees */
    u8 unk16[0x20 - 0x16];
    s32 who;            /* 0x20: (3) a thing (b != 0) or a set */
} MsgThingMove;

/* A message's effects (0x24 bytes an entry, MsgWork.unk2E of them; 0xFFFF time once done). */
typedef struct {
    f32 x, y, z;
} MsgFxPos;

typedef struct {
    s16 x, y, z, w;
} MsgFxRot;

typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04: 0x8000: a sound (unk6) */
    s16 unk6;           /* 0x06 */
    MsgFxPos pos;       /* 0x08 */
    MsgFxRot rot;       /* 0x14 */
    u8 unk1C[4];
    s16 n;              /* 0x20: 1: on nothing */
    s16 unk22;          /* 0x22 */
} MsgEffect;

/* Per light (MsgWork.unk1C of them), two lists of changes (0x30 bytes an entry). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x30 - 4];
} MsgLightMove;

/* A message's camera cuts (0x10 bytes an entry, MsgWork.unk20 of them). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04 */
    u8 flag;            /* 0x06 */
    u8 unk7;
    f32 a;              /* 0x08 */
    f32 b;              /* 0x0C */
} MsgCut;

/* A message's room light changes (0x28 bytes an entry, MsgWork.unk22 of them): at the time, the room light of the
   kind. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 kind;            /* 0x04 */
    u8 unk5[0x28 - 5];
} MsgRoomLight;

extern MsgThing *D_00360104[];     /* the message's 16 things */

/* Playing a message (src/game/game_flow/messages/). */
s32 Msg_LoadResources(void);
s32 Msg_LoadShown(s32 mode);   /* defined in game_flow/game_setup/event_messages.c */
void Msg_ClearActors(void);
void Msg_ReleaseForNext(void);
s32 Msg_AllSeenToEnd(void);
void Msg_RunNothing(void);
s32 *Msg_FindCameraChunk(s32 idx);
void Msg_Play(void);
s32 Msg_PlayQueued(void);
void Msg_BeginNext(void);
void Msg_ResumeStream(void);
void Msg_StopStream(void);
void Msg_AddReservedCharacter(u8 v);
s32 Msg_IsCharacterReserved(s32 v);
void Msg_SetCharacterLists(void *src, s8 n);
s32 Msg_TestLocalAck(void);

#endif

#else
#ifndef MESSAGE_H
#define MESSAGE_H

#include "common.h"

/* A text window of the message screen: the speaker line and the text line. */
typedef struct {
    u8 pad0[0x28];
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindow;

/* The in-game message queue: scripts and the game queue messages (Msg_Queue), the game task
   shows them (Msg_ShowNext). 16 entries, read at gMsgQueueReadPos, written at gMsgQueueWritePos. */
typedef struct {
    u16 v[8];           /* kind (1 talk, 3 an item's, ...), the text (two bytes), who says it, the item */
} EventMsg;

extern EventMsg D_003839B0[16];
extern s16 gMsgQueueWritePos;          /* write position */
extern s16 gMsgQueueReadPos;          /* read position */

/* A message's set of positions (0x8C bytes). */
typedef struct {
    s8 type;            /* 0x00: 0-2 its moves play */
    s8 unk1;
    s8 loaded;          /* 0x02: its character is loaded */
    s8 unk3;
    s32 id;            /* 0x04: (its character, a DrawObjFull *) */
    s32 n;              /* 0x08 */
    u16 a[16][2];       /* 0x0C */
    u16 b[16][2];       /* 0x4C */
} MsgSet;

/* The message being shown (inside a 0xB10-byte work area). */
typedef struct {
    s8 step;            /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 sub2;            /* 0x02 */
    s8 sub3;            /* 0x03 */
    s32 done;           /* 0x04 */
    s32 frames;         /* 0x08: time the message has been up, in 60ths of a second */
    u8 unkC[4];
    s32 count;          /* 0x10: entries in the loaded messages (MsgFile_Append's counts[0]) */
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 n2;             /* 0x1A: counts[2] */
    s16 unk1C;
    s16 n3;             /* 0x1E: counts[3] */
    s16 unk20;
    s16 unk22;
    s8 scene;           /* 0x24: the scene now (D_0023BD60's entries set it) */
    s8 ended;           /* 0x25: a bit per move list ended; 3 both */
    u8 unk26[2];
    u8 room2[3];        /* 0x28: the room it plays in */
    u8 room[3];         /* 0x2B: the room it's shown in (Options.scenario, unk1C, unk1E) */
    s8 unk2E;           /* 0x2E */
    u8 kind;            /* 0x2F */
    u8 a;               /* 0x30: the text */
    u8 b;               /* 0x31 */
    u8 who;             /* 0x32: the speaker's character */
    u8 unk33;
    s32 who2;           /* 0x34 */
    u8 unk38[4];
    s32 owner;          /* 0x3C: who has the item (player + 1), then its place in the list + 1 */
    s32 item;           /* 0x40 */
    u8 unk44[4];
    s32 status[0x28];   /* 0x48: the listed players' status (unkBA0) */
    u8 pl[8];           /* 0xE8: the listed players' numbers */
    u8 chr[8];          /* 0xF0: the listed players' characters */
    u8 unkF8[0x12C - 0xF8];
    s32 n;              /* 0x12C: players listed */
    void *objs;         /* 0x130: the message's 8 characters (DrawObjFull, in the work area) */
    void *things;       /* 0x134: its 16 things (0x11A0 bytes each) */
    MsgSet sets[16];    /* 0x138 */
    u8 unk9F8[0xB10 - 0x9F8];
} MsgWork;

extern MsgWork gMsgWork;
extern MsgWork *gMsgWorkPtr;    /* the message being played (gMsgWork) */

/* The loaded messages' first table (0x18 bytes an entry, 0xFFFF time ends it): cues by time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when (MsgWork.frames) */
    s16 unk4;
    s16 fx;             /* 0x06: the room dm file's entry */
    s32 dur;            /* 0x08 */
    u8 unkC[0xC];
} MsgCue;

extern MsgCue *gNextMsgCue;      /* the next cue (NULL: none) */

/* The loaded messages' second table (0x28 bytes an entry): things to do at a time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when (MsgWork.frames); 0xFFFF once done */
    s32 kind;           /* 0x04: 0 nothing, 1 set the scene flags below, 2 the backdrop */
    u16 bits[8];        /* 0x08: (1) 8 x 16 flags */
    u16 a[2];           /* 0x18: (1) two words */
    u16 b[2];           /* 0x1C */
    u8 unk20[8];
} MsgAction;

extern MsgAction *D_0023BD6C;

/* The third table (0x28 bytes an entry): pad vibrations at a time. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02: when; 0xFFFF once done */
    s32 arg;            /* 0x04: the vibration (start_pad0_vibration) */
    u8 unk8[0x20];
} MsgCall;

extern MsgCall *D_0023BD68;

void Msg_Queue(EventMsg *m);

/* The loaded message's sections (0x10 bytes an entry, 0xFFFF time ends it): which room light and which list of moves
   to run from the given time. Section is a guess at the game's word. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 section;        /* 0x04: the section's number, stored in MsgWork.scene */
    u8 unk6[6];
    u8 kind;            /* 0x0C */
    u8 unkD[3];
} MsgSection;

/* Per section, two lists of moves (0x38 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x38 - 4];
} MsgMove;

/* Per set, 7 lists of moves (0x24 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x24 - 4];
} MsgSetMove;

/* One of a message's 16 things (0x11A0 bytes). */
typedef struct {
    s8 on;              /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 type;            /* 0x02: 10 */
    u8 unk3[8 - 3];
    u8 loaded[8];       /* 0x08: set to 1 for each of 8 slots when its model is loaded */
    u8 unk10[0x18 - 0x10];
    s16 rot[3];         /* 0x18 */
    u8 unk1E[2];
    s32 x;              /* 0x20: (floats, copied as words) */
    s32 y;              /* 0x24 */
    f32 z;              /* 0x28 */
    u8 unk2C[0x70 - 0x2C];
    u8 model[0x878 - 0x70];     /* 0x70: its model (released with release_model_and_node_ownership) */
    s32 modelLoaded;    /* 0x878: not 0 once the model has parts */
    u8 unk87C[0x1170 - 0x87C];
    u16 motionHandle;   /* 0x1170: its motion set, 0 for none */
    u8 unk1172[0x1178 - 0x1172];
    void *placed;       /* 0x1178: the move that placed it */
    s32 unk117C;        /* 0x117C */
    u16 id;             /* 0x1180 */
    u8 unk1182[0x118C - 0x1182];
    s32 flags;          /* 0x118C: 1 unk117C set, 2 placed */
    u8 unk1190[0x1198 - 0x1190];
    s32 taken;          /* 0x1198: claimed by Msg_ClaimThingSlot */
    s32 unk119C;        /* 0x119C */
} MsgThing;

/* A thing's move (0x24 bytes, like MsgSetMove). */
typedef struct {
    u8 unk0;
    u8 op;              /* 0x01: 0 place, 1 show/hide, 2 unk117C, 3 attach */
    u16 time;           /* 0x02 */
    s32 a;              /* 0x04 */
    s32 b;              /* 0x08 */
    f32 z;              /* 0x0C */
    s16 ang[3];         /* 0x10: degrees */
    u8 unk16[0x20 - 0x16];
    s32 who;            /* 0x20: (3) a thing (b != 0) or a set */
} MsgThingMove;

/* A message's effects (0x24 bytes an entry, MsgWork.unk2E of them; 0xFFFF time once done). */
typedef struct {
    f32 x, y, z;
} MsgFxPos;

typedef struct {
    s16 x, y, z, w;
} MsgFxRot;

typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04: 0x8000: a sound (unk6) */
    s16 unk6;           /* 0x06 */
    MsgFxPos pos;       /* 0x08 */
    MsgFxRot rot;       /* 0x14 */
    u8 unk1C[4];
    s16 n;              /* 0x20: 1: on nothing */
    s16 unk22;          /* 0x22 */
} MsgEffect;

/* Per light (MsgWork.unk1C of them), two lists of changes (0x30 bytes an entry). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x30 - 4];
} MsgLightMove;

/* A message's camera cuts (0x10 bytes an entry, MsgWork.unk20 of them). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04 */
    u8 flag;            /* 0x06 */
    u8 unk7;
    f32 a;              /* 0x08 */
    f32 b;              /* 0x0C */
} MsgCut;

/* A message's room light changes (0x28 bytes an entry, MsgWork.unk22 of them): at the time, the room light of the
   kind. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 kind;            /* 0x04 */
    u8 unk5[0x28 - 5];
} MsgRoomLight;

extern MsgThing *D_00360104[];     /* the message's 16 things */

/* Playing a message (src/game/game_flow/messages/). */
s32 Msg_LoadResources(void);
s32 Msg_LoadShown(s32 mode);   /* defined in game_flow/game_setup/event_messages.c */
void Msg_ClearActors(void);
void Msg_ReleaseForNext(void);
s32 Msg_AllSeenToEnd(void);
void Msg_RunNothing(void);
s32 *Msg_FindCameraChunk(s32 idx);
void Msg_Play(void);
s32 Msg_PlayQueued(void);
void Msg_BeginNext(void);
void Msg_ResumeStream(void);
void Msg_StopStream(void);
void Msg_AddReservedCharacter(u8 v);
s32 Msg_IsCharacterReserved(s32 v);
void Msg_SetCharacterLists(void *src, s8 n);
s32 Msg_TestLocalAck(void);

#endif

#endif
