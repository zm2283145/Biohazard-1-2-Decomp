// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > lobby > web pages > page layout > centring_and_page_height.c */
/* NETWK.BIN: the offset that centres a line, and the page's bottom.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z116.c, src/lobby/f/lb_z90.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"

/* On the drawing pass, lowers the page's bottom to the pen's when that is further down.
   Both games. */
// src: MH1 0x006018C0
void lower_page_bottom(HtmlPen *pen) {
    s32 bottom;

    if (gHtml->measure == HTML_PASS_DRAW) {
        bottom = pen->h + pen->y;
        if (gHtml->bottom < bottom) {
            gHtml->bottom = bottom;
        }
    }
}

/* The x offset that centres the line while <CENTER> or a centred <DIV> is open, else 0.
   Both games. */
// src: MH1 0x00602900
u16 get_centre_offset(HtmlLine *line) {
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
