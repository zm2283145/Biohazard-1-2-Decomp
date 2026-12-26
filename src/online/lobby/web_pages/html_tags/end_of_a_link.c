/* BOTH GAMES | online > lobby > web pages > html tags > end_of_a_link.c */
/* NETWK.BIN: the end of <A ...>, and </A>, which lays out the link's text.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_link_font_select_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "end_of_a_link_decls.h"

/* tagAct_170: web page, handle HTML tag 170.
   <A ...>'s ">"
   File 1 JP/US only.
   File 1 only. */
// src: MH2 0x00746630
s32 tagAct_170(u8 **cur, u8 *text) {
    return 0;
}

/* </A>: lays out the link's text without its trailing spaces and ends the link.
   File 1 JP/US + File 2 only.
   Both games. */
s32 end_link_tag(u8 **cur, u8 *s) {
    s32 n = strlen(s);

    if (n != 0) {
        while (s[n - 1] == ' ') {
            s[n - 1] = 0;
            if (--n == 0) {
                break;
            }
        }
    }
    tagoutprintf3(s);
    gHtml->link = 0;
    return 0;
}
