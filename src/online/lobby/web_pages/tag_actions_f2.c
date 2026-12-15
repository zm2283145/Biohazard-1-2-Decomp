/* FILE 2 ONLY | online > lobby > web pages > tag_actions_f2.c */
/* NETWK.BIN, File 2: tag actions of the web page reader: attributes read into the parser's work. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"

extern u8 *D_0023C0A8;                        /* the parser's work */
s32 get_tag_in_parameter();
void text_token_expand(u8 *);

/* Web page tag action: does nothing. */
s32 tagAct_ignore(void) {
    return 0;
}

/* Web page tag action: keeps the ALT attribute's text, with its text tokens replaced. */
s32 tagAct_alt_expand(void *tag) {
    get_tag_in_parameter(tag, D_0023C0A8 + 0xBF6, 0x100);
    text_token_expand(D_0023C0A8 + 0xBF6);
    return 0;
}

/* Web page tag action: keeps the ALT attribute's text. */
s32 tagAct_alt_keep(void *tag) {
    get_tag_in_parameter(tag, D_0023C0A8 + 0x1328, 0x100);
    return 0;
}

/* Web page tag action for the end of a tag: does nothing. */
s32 tagAct_end_nothing(void) {
    return 0;
}

/* Web page tag action: keeps the COLOR attribute's text. */
s32 tagAct_color_keep(void *tag) {
    get_tag_in_parameter(tag, D_0023C0A8 + 0x2C3, 0x10);
    return 0;
}
