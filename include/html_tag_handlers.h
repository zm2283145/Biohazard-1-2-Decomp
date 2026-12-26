#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > html_tag_handlers.h */
/* The lobby browser's tag and attribute handlers (src/online/lobby/web_pages/html_tags): what several of its files
   share.
   A handler gets the parse position and the text collected so far and returns 0. */
#ifndef HTML_TAG_HANDLERS_H
#define HTML_TAG_HANDLERS_H

#include "capcom/html.h"

extern char gHtmlRefreshWord[];  /* "REFRESH" (7 characters): <META HTTP-EQUIV=...> asks for a refresh */
extern char gHtmlPostWord[];     /* "POST" (4 characters): <FORM METHOD=...> posts */
extern HtmlKeyword input_type_dat[];

/* The handlers' helpers: reading an attribute's value, and laying out the text read so far. */
void get_tag_in_parameter(u8 **cur, char *buf, s32 size);
s32 get_numeric_parameter2(char *str);
s32 get_numeric_parameter5(char *str);
void DispFontSize(u8 bold);
void tagoutprintf3(u8 *text);
void tagoutprintf4(u8 *text);
void tagoutprintf6(u8 *text);
void get_tag_in_parameter2(u8 **cur, char *buf, s32 size);

/* Replaces the entities in an attribute's text by their characters; File 2 calls it text_token_expand. */
void check_special_character(char *s);
#ifdef VERSION_F2
#define check_special_character text_token_expand
#endif

#endif

#else
/* The lobby browser's tag and attribute handlers (src/online/lobby/web_pages/html_tags): what several of its files share.
   A handler gets the parse position and the text collected so far and returns 0. */
#ifndef HTML_TAG_HANDLERS_H
#define HTML_TAG_HANDLERS_H

#include "capcom/html.h"

extern char gHtmlRefreshWord[];  /* "REFRESH" (7 characters): <META HTTP-EQUIV=...> asks for a refresh */
extern char gHtmlPostWord[];     /* "POST" (4 characters): <FORM METHOD=...> posts */
extern HtmlKeyword input_type_dat[];

/* The handlers' helpers: reading an attribute's value, and laying out the text read so far. */
void get_tag_in_parameter(u8 **cur, char *buf, s32 size);
s32 get_numeric_parameter2(char *str);
s32 get_numeric_parameter5(char *str);
void set_font_widths(u8 bold);
void lay_out_text(u8 *text);
void lay_out_text_and_end_line(u8 *text);
void lay_out_text_and_end_nonempty_line(u8 *text);
void get_tag_in_parameter2(u8 **cur, char *buf, s32 size);

/* Replaces the entities in an attribute's text by their characters; File 2 calls it text_token_expand. */
void check_special_character(char *s);
#ifdef VERSION_F2
#define check_special_character text_token_expand
#endif

#endif

#endif
