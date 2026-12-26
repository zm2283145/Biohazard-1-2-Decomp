/* FILE 1 ONLY | online > lobby > web pages > html tags > attribute_readers_f1.c */
/* NETWK.BIN: three attribute readers that only File 1 has as functions of their own: the ALT text of <IMG>, the ALT
   text of <AREA> and the COLOR of <FONT>. File 2 reads the image's ALT text in tag_actions_f2.c; the others are
   not separate functions there.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z69.c, src/lobby/f/lb_z79.c, src/lobby/f/lb_z123.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"


/* <IMG ALT=...>: keeps the image's alternative text, with its entities turned into characters.
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FE6B0
s32 read_image_alt_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgAlt, sizeof(gHtml->imgAlt));
    check_special_character(gHtml->imgAlt);
    return 0;
}

/* tagAct_714: web page, handle HTML tag 714.
   <AREA ALT=...>: keeps the area's alternative text.
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FEA60
s32 tagAct_714(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.alt, sizeof(gHtml->area.alt));
    return 0;
}

/* tagAct_191: web page, handle HTML tag 191.
   <FONT COLOR=...>: keeps the font colour as text.
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FF580
s32 tagAct_191(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->fontAttr.color, sizeof(gHtml->fontAttr.color));
    return 0;
}
