/* FILE 2 ONLY | online > lobby > web pages > html tags > input_checked_f2.c */
/* NETWK.BIN: <INPUT CHECKED>. File 2's own copies: the same C
   as File 1's functions, with File 2's addresses.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_form_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/browser.h"
#include "capcom/libc.h"

/* <INPUT CHECKED>
   File 2 only. */
// src: MH2 0x00746280
s32 read_input_checked_attribute(u8 **cur, u8 *text) {
    gHtml->input.checked = 1;
    return 0;
}
