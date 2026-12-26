/* FILE 2 ONLY | include > message_pictures_and_loading_f2.h */
#ifndef MESSAGE_PICTURES_AND_LOADING_F2_H
#define MESSAGE_PICTURES_AND_LOADING_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* A picture that is loaded: whose, and which. */
typedef struct {
    u8 key;             /* 0x00 */
    u8 unk1[3];
    void *who;          /* 0x04 */
} LoadedPicture;

/* Where the next picture goes, and its two numbers. */
typedef struct {
    u8 *at;             /* 0x00 */
    u16 a;              /* 0x04 */
    u16 b;              /* 0x06 */
} PictureSlot;

/* A text of the pack: its number, its title and its name. */
typedef struct {
    u8 unk0;
    u8 id;              /* 0x01 */
    u8 unk2[6];
    u8 title[0x20];     /* 0x08 */
    u8 name[0x30];      /* 0x28 */
} PackRow;

/* The start of the pack of texts. */
typedef struct {
    u8 unk0[4];
    s32 count;          /* 0x04 */
    s32 rows;           /* 0x08 */
} PackHead;

/* The text on the loading screen. */
typedef struct {
    s32 on;             /* 0x00 */
    s32 count;          /* 0x04 */
    s32 length;         /* 0x08 */
    s32 index;          /* 0x0C */
    u8 *keys;           /* 0x10 */
    u8 *subs;           /* 0x14 */
    u8 *names;          /* 0x18 */
    u8 *texts;          /* 0x1C */
    u16 *glyphs;        /* 0x20 */
    u16 *next;          /* 0x24 */
    u8 name[0x40];      /* 0x28 */
    u8 text[0x80];      /* 0x68 */
} LoadingText;

extern u16 gOptionsScenario[];
extern PictureSlot D_0070F670[];
extern char D_0070F570[];
extern const char D_0070B910[];
extern const char D_0070B930[];
extern const char D_0070B950[];
extern const char D_0070B970[];
extern u8 *D_313824[];
extern u8 *D_31388C[];
extern u8 D_3137DE[];
extern s32 D_0024B174;
extern s32 D_0024B170;
extern LoadedPicture D_0070F770[];
extern s32 D_0024B23C;
extern PackHead *D_0024B238;
extern LoadingText D_007209B0;
extern s32 D_00767028[];
extern s32 D_00767040[];
extern s8 D_4912C8[];

s32 sprintf(char *out, const char *fmt, ...);
void Frame_RunSystemFrames(s32);

void Char_LoadFaceMotion();
void LoadingText_Show(u8 id, u8 sub, s32 unused, s32 how);

#endif
