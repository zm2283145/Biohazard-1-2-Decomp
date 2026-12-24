/* BOTH GAMES | include > line_of_text_decls.h */
#ifndef LINE_OF_TEXT_DECLS_H
#define LINE_OF_TEXT_DECLS_H

#include "common.h"
#include "capcom/html.h"

extern u8 BFontSizeN[][8]; /* [bold][font size]: the width of a full-width character */
extern u8 BFontSizeH[][8]; /* and of a half-width one */
void pos_cr(HtmlPen *pen, HtmlLine **linePtr);
void tag_button_x_over_check_t(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr);
u16 get_center_data(HtmlLine *line);
void Disp_Text(HtmlLine *line);
void tagprintf(u8 *text, HtmlLine **line);
void tagoutprintf_cr(HtmlLine **line);
void Disp_Text_t(HtmlLine *line);
void tagprintf_t(u8 *text, HtmlLine **line);

#endif
