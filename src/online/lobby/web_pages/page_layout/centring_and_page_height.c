// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > lobby > web pages > page layout > centring_and_page_height.c */
/* NETWK.BIN: the offset that centres a line, and the page's bottom.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z116.c, src/lobby/f/lb_z90.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#ifdef VERSION_F1_US
#pragma optimize_for_size on
#endif

/* On the drawing pass, lowers the page's bottom to the pen's when that is further down.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x006018C0
void set_MAX_Y_SIZE(HtmlPen *pen) {
    s32 bottom;

    if (gHtml->measure == HTML_PASS_DRAW) {
        bottom = pen->h + pen->y;
        if (gHtml->bottom < bottom) {
            gHtml->bottom = bottom;
        }
    }
}

/* The x offset that centres the line while <CENTER> or a centred <DIV> is open, else 0.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00602900
u16 get_center_data(HtmlLine *line) {
    s32 offset;
    s32 room;

    offset = 0;
    if (gHtml->center != 0) {
        room = gHtml->width - gHtml->indent;
        if (line->w < room) {
            offset = (room - line->w) / 2;
        }
    }
    return offset;
}
