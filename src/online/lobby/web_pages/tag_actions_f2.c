/* FILE 2 ONLY | online > lobby > web pages > tag_actions_f2.c */
/* NETWK.BIN, File 2: the page reader's handlers for the ALT and COLOR attributes and for two tags it ignores.
   File 1's copies of the three attribute handlers are in html_tags/attribute_readers_f1.c.

   Every function here is the handler of one tag or attribute in the reader's tag tables: the reader calls it with the
   tag it is reading.

   Functions of this file, by the thing they read:
     ignore_tag             a tag the reader skips
     ignore_tag_end         a closing tag the reader skips
     read_image_alt_attribute  <IMG ALT=...>
     tagAct_714   <AREA ALT=...>
     tagAct_191 <FONT COLOR=...> */

#include "common.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "netwk_f2.h"
#include "online_lobby_web_pages_f2_decls.h"

/* A tag that the page reader reads and ignores.
   File 2 only. */
s32 ignore_tag(void) {
    return 0;
}

/* <IMG ALT=...>: keeps the image's alternative text, with its text tokens replaced.
   File 2 only. */
s32 read_image_alt_attribute(void *tag) {
    get_tag_in_parameter(tag, gHtml->imgAlt, sizeof(gHtml->imgAlt));
    text_token_expand((u8 *)gHtml->imgAlt);
    return 0;
}

/* tagAct_714: web page, handle HTML tag 714.
   <AREA ALT=...>: keeps the area's alternative text.
   File 2 only. */
s32 tagAct_714(void *tag) {
    get_tag_in_parameter(tag, gHtml->area.alt, sizeof(gHtml->area.alt));
    return 0;
}

/* A closing tag that the page reader reads and ignores.
   File 2 only. */
s32 ignore_tag_end(void) {
    return 0;
}

/* tagAct_191: web page, handle HTML tag 191.
   <FONT COLOR=...>: keeps the font colour as text.
   File 2 only. */
s32 tagAct_191(void *tag) {
    get_tag_in_parameter(tag, gHtml->fontAttr.color, sizeof(gHtml->fontAttr.color));
    return 0;
}
