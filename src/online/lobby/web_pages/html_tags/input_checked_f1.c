/* FILE 1 ONLY | online > lobby > web pages > html tags > input_checked_f1.c */
/* NETWK.BIN: <INPUT CHECKED> and the end of <INPUT ...>. File 1's own; those that both games share are in
   src/.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_form_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/browser.h"

/* <INPUT CHECKED>
   File 1 JP/US only.
   File 1 only. */
// src: MH2 0x00746280
s32 read_input_checked_attribute(u8 **cur, u8 *text) {
    gHtml->input.checked = 1;
    return 0;
}

/* tagAct_140: web page, handle HTML tag 140.
   <INPUT ...>'s ">"
   File 1 JP/US only.
   File 1 only. */
// src: MH2 0x007462A0
s32 tagAct_140(u8 **cur, u8 *text) {
    Layout_InputEnd();
    return 0;
}
