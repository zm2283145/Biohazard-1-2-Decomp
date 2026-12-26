/* BOTH GAMES | include > speech_types.h */
#ifndef SPEECH_TYPES_H
#define SPEECH_TYPES_H

/* The talk entries of the characters, the work of picking one, and the speeches being said. */

#include "common.h"
#include "object.h"

/* The character's talk entries (Talk_GetEntry: id, then kind); gTalkWork seen from here. */
typedef struct {
    s16 id;             /* 0x0: (negative: none) */
    s8 kind;            /* 0x2 */
    s8 perPlayer;       /* 0x3: 0 once only, 1 once to each player */
    u8 unk4[4];         /* 0x4: (talk) four conditions of 8 bytes from here (TalkCond_Check) */
    s16 unk8;           /* 0x8 */
    s16 unkA;           /* 0xA */
    u16 replies[4];     /* 0xC: (as a reply set) the entries that answer it */
    u8 unk14[0x24 - 0x14];
    s8 ops[3];          /* 0x24: how each condition joins the ones before (0 and, 1 or, -1 not at all) */
    u8 unk27;
    s8 res[4];          /* 0x28: the conditions' results */
    s32 saidTo;         /* 0x2C: (perPlayer 1) the players it was said to */
} TalkEntry;

typedef struct {
    u8 unk0[0xA8];
    u16 unkA8;          /* 0xA8: (the speech playing on channel 0) its unk60 */
    u16 unkAA;          /* 0xAA: (channel 1) */
    u8 unkAC[0xB4 - 0xAC];
    DrawObjFull *lastSpeaker; /* 0xB4: the last to talk to us */
    DrawObjFull *unkB8; /* 0xB8 */
    u8 unkBC[0xC4 - 0xBC];
    s32 pickedByKind[8]; /* 0xC4: per kind */
    s32 unkE4[0x20];    /* 0xE4 */
    u8 unk164[4];
    u32 said[0x10];     /* 0x168: a bit per talk entry: said this frame */
    s32 since[0x200];   /* 0x1A8: per talk entry, frames it has been said for */
} TalkWork;

/* The speeches being said (16 of 0x98 bytes, D_00718B40), and per channel which are heard
   (D_00718AC0: [0] the one playing). */
typedef struct {
    s16 active;         /* 0x00 */
    s16 unk2;           /* 0x02 */
    s16 unk4;           /* 0x04 */
    s16 unk6;           /* 0x06 */
    s16 timer;          /* 0x08 */
    s8 fade;            /* 0x0A: steps left of the fade in/out */
    s8 wait;            /* 0x0B: frames to the next letter */
    u8 alpha;           /* 0x0C */
    s8 unkD;            /* 0x0D: our own player's */
    s16 shown;          /* 0x0E: bytes of the line shown */
    s16 len;            /* 0x10: bytes of the line */
    u8 unk12[2];
    u8 *text;           /* 0x14 */
    u8 buf[0x40];       /* 0x18: what's drawn (name, then the line) */
    s16 unk58;          /* 0x58 */
    s16 x;              /* 0x5A */
    DrawObjFull *who;   /* 0x5C */
    u16 talkEntry;      /* 0x60: the talk entry */
    s16 chars;          /* 0x62: letters of the line */
    u8 unk64;
    s8 unk65;           /* 0x65: letters garbled */
    s8 at;              /* 0x66: the letter being shown */
    u8 shownWhole;      /* 0x67: shown whole, not garbled */
    s8 line;            /* 0x68 */
    s8 lines;           /* 0x69 */
    char name[8];       /* 0x6A */
    s8 garbled[0x20];   /* 0x72 */
    u8 colour;          /* 0x92: the speaker's colour */
    u8 unk93[0x98 - 0x93];
} Speech;

/* speech.c */
void Speech_Queue(Speech *s, s32 ch);
void Speech_Update(Speech *s, s32 ch);

#endif
