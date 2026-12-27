// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > timer_draw_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* The clock on File 2's screen. */

#include "common.h"
#include "timer_draw_f2.h"

/* Draws the clock of the scenario: minutes, seconds and hundredths, or a sign that fades in and out when it has

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0xC]; s32 v[1]; } f_D_388DDC;
    struct { u8 _pad[0x10]; TimerShown *v[1]; } f_D_388DE0;
} gJobHooks;
#undef D_388DDC
#define D_388DDC (gJobHooks.f_D_388DDC.v)
#undef D_388DE0
#define D_388DE0 (gJobHooks.f_D_388DE0.v)
   stopped. In the extra scenarios also how many enemies are left.
   File 2 only. */
void Timer_Draw(void) {
    s32 tex;
    u32 total;
    u32 left;
    TimerShown *j;
    s32 which;
    s32 t;
    s32 min;
    s32 sec;
    s32 cent;
    u32 color;

    j = D_388DE0[0];
    if (j != NULL && D_388DDC[0] != 0) {
        tex = rescache_lookup_current(0x2604);
        flSetRenderState(0x6C, 1);
        set_blend_mode(4, 5);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        SetFilterMode(0);
        if (!((1 << (j->stopFlag & 0x1F)) & gWorldState[j->stopFlag >> 5])) {
            if (D_3137BA[0] == 0x1A) {
                if (j->fading2 == 0) {
                    j->level2 += 0x10;
                    if (j->level2 > 0xFF) {
                        j->fading2 = 1;
                        j->level2 = 0xFF;
                    }
                } else {
                    j->level2 -= 0x10;
                    if (j->level2 < 0) {
                        j->fading2 = 0;
                        j->level2 = 0;
                    }
                }
                color = (j->level2 << 24) | 0xFFFFFF;
                j->level2 += j->step2;
                if (j->level2 & 0x100) {
                    j->step2 = -j->step2;
                    j->level2 += j->step2;
                }
                Timer_DrawGlyph(0, 0xC, color);
            } else {
                if (((1 << (j->afterFlag & 0x1F)) & gWorldState[j->afterFlag >> 5]) == 0) {
                    which = j->counter;
                } else {
                    which = j->counterAfter;
                }
                if (which > 7) {
                    return;
                }
                switch (D_3137BA[0]) {
                case 0x1B:
                case 0x1D:
                case 0x1E:
                    t = gSessionCounters[is_session_offline() == 1 ? D_4912BD[0] : 0][which];
                    break;
                default:
                    t = gScriptOptions[which];
                    break;
                }
                min = t / 1800;
                sec = t % 1800 / 30;
                cent = t % 30 * 100 / 30;
                if (min > 99) {
                    min = 99;
                }
                if (min < 0) {
                    min = 0;
                }
                if (sec > 59) {
                    sec = 59;
                }
                if (sec < 0) {
                    sec = 0;
                }
                if (cent > 99) {
                    cent = 99;
                }
                if (cent < 0) {
                    cent = 0;
                }
                Timer_DrawGlyph(0, min / 10, 0xC0FFFFFF);
                Timer_DrawGlyph(1, min % 10, 0xC0FFFFFF);
                Timer_DrawGlyph(2, 10, 0xC0FFFFFF);
                Timer_DrawGlyph(3, sec / 10, 0xC0FFFFFF);
                Timer_DrawGlyph(4, sec % 10, 0xC0FFFFFF);
                Timer_DrawGlyph(5, 10, 0xC0FFFFFF);
                Timer_DrawGlyph(6, cent / 10, 0xC0FFFFFF);
                Timer_DrawGlyph(7, cent % 10, 0xC0FFFFFF);
            }
        } else {
            if (j->fading == 0) {
                j->level += 0x10;
                if (j->level > 0xFF) {
                    j->fading = 1;
                    j->level = 0xFF;
                }
            } else {
                j->level -= 0x10;
                if (j->level < 0) {
                    j->fading = 0;
                    j->level = 0;
                }
            }
            color = (j->level << 24) | 0xE01010;
            j->level += j->step;
            if (j->level & 0x100) {
                j->step = -j->step;
                j->level += j->step;
            }
            Timer_DrawGlyph(0, 0xB, color);
        }
        if ((1 << D_3137BA[0]) & 0x68000000) {
            EnemySets_CountListed(&total, &left);
            cent = total - left;
            Timer_DrawWhiteGlyph(0, (u32)cent / 10);
            Timer_DrawWhiteGlyph(1, (u32)cent % 10);
            Timer_DrawWhiteGlyph(2, 10);
        }
        flSetRenderState(0x6C, 0);
    }
    D_388DDC[0] = 0;
}
