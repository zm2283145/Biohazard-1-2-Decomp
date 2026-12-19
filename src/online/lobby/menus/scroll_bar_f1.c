/* FILE 1 ONLY | online > lobby > menus > scroll_bar_f1.c */
/* NETWK.BIN, File 1: the scroll bar at the right edge of the lobby's lists. Lobby_RunScrollBar is a widget task: every
   frame it sizes the bar by the share of the list's rows that are shown at once and puts it where the list's top row
   is, easing by the part of a row the list has scrolled (in hundredths). File 2's twin is Lobby_RunScrollBar in
   option_screen_f2.c; it reads the same values from gLobbySelection under other member names. */
#include "capcom/types_4.h"
#include "netwk_widget.h"

#define SCROLL_BAR_X 599            /* its left edge, in screen pixels */
#define SCROLL_BAR_START_Y 48       /* where it starts before its first frame */
#define SCROLL_BAR_WIDTH 16
#define SCROLL_TRACK_TOP 72         /* the top of the track the bar moves in */
#define SCROLL_TRACK_HEIGHT 304     /* the track's height; the bar is that times the share of rows shown */
#define SCROLL_BAR_START_HEIGHT 144

extern s8 D_0062EB09[];             /* the rows shown at once */
extern u8 D_00633E24[];             /* the rows in all */
extern s8 D_0062EB06[];             /* the list's first row shown */
extern s16 D_0062EB14[];            /* the part of a row scrolled so far, in hundredths */

/* Widget task: a scroll bar, its length the share of the rows shown and its top at the first row shown.
   File 1 only. */
void Lobby_RunScrollBar(NetWidget *w) {
    f32 r;
    s32 n;
    s16 step;
    s16 h;
    s32 cur;
    u32 mx;

    switch (w->step) {
    case 0:
        w->step++;
        w->x = SCROLL_BAR_X;
        w->y = SCROLL_BAR_START_Y;
        w->flags |= 0x200;           /* what flag 0x200 means is not known; both lobby widgets here set it first */
        w->unk3C = SCROLL_BAR_WIDTH;
        w->unk3E = SCROLL_BAR_START_HEIGHT;
    case 1:
        cur = D_0062EB09[0];
        mx = D_00633E24[0];
        /* match: mx <= cur instead of cur >= mx keeps the compare in $at */
        if ((s32)mx <= cur) {
            r = 1.0f;
        } else {
            r = (f32)cur / (f32)mx;
        }
        n = mx - cur;
        h = SCROLL_TRACK_HEIGHT * r;
        if (n <= 0) {
            step = 0;
        } else {
            step = (SCROLL_TRACK_HEIGHT - h) / (s16)n;
        }
        w->y = (f32)(step * D_0062EB06[0] + SCROLL_TRACK_TOP) - D_0062EB14[0] / 100.0f * step;
        w->unk3E = h;
        break;
    }
}
