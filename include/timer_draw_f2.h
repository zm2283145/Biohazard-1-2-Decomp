#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > timer_draw_f2.h */
#ifndef TIMER_DRAW_F2_H
#define TIMER_DRAW_F2_H

#include "common.h"

/* The clock that is shown. */
typedef struct {
    u8 unk0[5];
    s8 fading;          /* 0x05 */
    u8 unk6;
    s8 fading2;         /* 0x07 */
    u8 unk8[4];
    s16 level;          /* 0x0C */
    s16 step;           /* 0x0E */
    s16 level2;         /* 0x10 */
    s16 step2;          /* 0x12 */
    u8 unk14[0x60 - 0x14];
    s32 counter;        /* 0x60 */
    s32 counterAfter;   /* 0x64 */
    u8 unk68[4];
    u32 afterFlag;      /* 0x6C */
    u32 stopFlag;       /* 0x70 */
} TimerShown;

extern TimerShown *D_388DE0[];
extern s32 D_388DDC[];
extern u32 gWorldState[];
extern u16 D_3137BA[];
extern u8 D_4912BD[];
extern s32 gSessionCounters[][2];
extern s16 gScriptOptions[];

s32 rescache_lookup_current();
void flSetRenderState();
void set_blend_mode();
s32 flReloadTexture();
void SetFilterMode();
void Timer_DrawGlyph(s8, s8, u32);
void Timer_DrawWhiteGlyph(s8, s8);
s32 is_session_offline();
u8 EnemySets_CountListed();

void Timer_Draw(void);

#endif
#endif
