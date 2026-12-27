#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > speech_update_f2.h */
#ifndef SPEECH_UPDATE_F2_H
#define SPEECH_UPDATE_F2_H

#include "common.h"

/* Who speaks. */
typedef struct {
    u8 unk0[0xDC8];
    s32 talks;          /* 0xDC8 */
    u8 unkDCC[0xFBB - 0xDCC];
    u8 unkFBB;
    u8 unkFBC[0x1091 - 0xFBC];
    s8 colour;          /* 0x1091 */
} SpeakingCharacter;

/* What someone says now. */
typedef struct {
    s16 active;         /* 0x00 */
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 timer;          /* 0x08 */
    s8 fade;            /* 0x0A */
    s8 wait;            /* 0x0B */
    u8 alpha;           /* 0x0C */
    s8 unkD;
    s16 shown;          /* 0x0E */
    s16 len;            /* 0x10 */
    s16 unk12;
    u8 *text;           /* 0x14 */
    u8 buf[4];          /* 0x18 */
    u8 letters[0x3C];   /* 0x1C */
    s16 unk58;
    s16 x;              /* 0x5A */
    SpeakingCharacter *who;         /* 0x5C */
    u16 talkEntry;      /* 0x60 */
    s16 chars;          /* 0x62 */
    u8 u64;             /* 0x64 */
    s8 unk65;
    s8 at;              /* 0x66 */
    s8 shownWhole;      /* 0x67 */
    s8 line;            /* 0x68 */
    s8 lines;           /* 0x69 */
    char name[8];       /* 0x6A */
    s8 garbled[0x20];   /* 0x72 */
    s8 colour;          /* 0x92 */
    u8 u93[5];          /* 0x93 */
} SpeechNow;

extern f32 D_00239CF0;
extern const char *D_00249F78;
extern s16 D_0023BF78[2];
extern SpeechNow *D_0075F0C4[][16];

void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
u8 *Talk_FindLine();
s32 Talk_GetLineLength();
s32 start_object_stream();
s32 check_code();
u16 random_number();
void deactivate_queued_messages_by_text(u8 *);
s32 Menu_GetOpenPageNumber(void);
void create_priority1_text_message_alpha(s32, s32, s32, s32, u8 *, u8);

void Speech_Update(SpeechNow *s, s32 ch);

#endif
#endif
