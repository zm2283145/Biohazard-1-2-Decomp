/* BOTH GAMES | online > lobby > web pages > reading html > parser.c */
/* NETWK.BIN: reads a page's HTML: finds each tag in the tag tables and runs what it does, on one pass that
   measures the tables and one that draws the page.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_parse.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_s23.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */

#define gCharClass gParserCharClass
#define gToUpper gParserToUpper

/* match: grow_page_size_to_u16 takes its two values as u16 here and as s32 where it is defined; only this gives the
   original's code. */
#define Page_ExtendU16 grow_page_size_to_u16

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "html_tag_handlers.h"
#include "capcom/lobby_net.h"
#include "open_source_newlib_decls.h"
#include "parser_decls.h"

s32 strncmp(const void *a, const void *b, u32 n);
u8 *strstr(const void *s, const void *sub);
HtmlKeyword gGameStyleKeywords[12] = {
    { "MOUSE", 5, 1, { 0, 0 } },
    { "SCROLL", 6, 2, { 0, 0 } },
    { "TITLE", 5, 3, { 0, 0 } },
    { "BACK", 4, 4, { 0, 0 } },
    { "FORWARD", 7, 5, { 0, 0 } },
    { "CANCEL", 6, 6, { 0, 0 } },
    { "RELOAD", 6, 7, { 0, 0 } },
    { "LINK_U", 6, 8, { 0, 0 } },
    { "X_SHOW", 6, 9, { 0, 0 } },
    { "CHOICE_MV", 9, 10, { 0, 0 } },
    { "EXIT", 4, 0, { 0, 0 } },
    { "FRONT_LABEL", 11, 11, { 0, 0 } },
};

/* The exit number of the page (<GAME-STYLE> EXIT). */
#define PAGE_EXIT_NO (gBrowserWork->exitArgs)
HtmlKeyword gPageCommentKeywords[42] = {
    { "TOP-SIGNUP", 11, 1, { 0, 0 } },
    { "TOP-SELFPAGE", 13, 2, { 0, 0 } },
    { "INP-SIGNUP", 11, 3, { 0, 0 } },
    { "COMP-SIGNUP", 12, 4, { 0, 0 } },
    { "INP-LOGIN", 10, 5, { 0, 0 } },
    { "INP-PWCHANGE", 13, 6, { 0, 0 } },
    { "CMP-PWCHANGE", 13, 7, { 0, 0 } },
    { "INPUT-PWS", 10, 8, { 0, 0 } },
    { "INPUT-IDS", 10, 9, { 0, 0 } },
    { "INPUT-ID", 9, 10, { 0, 0 } },
    { "INPUT-PWD", 10, 11, { 0, 0 } },
    { "CLOSE-PAGE", 11, 12, { 0, 0 } },
    { "CRS-GAME-START", 15, 13, { 0, 0 } },
    { "CRS-GAME-START", 15, 14, { 0, 0 } },
    { "CRS-LBS-INFO-GET", 17, 16, { 0, 0 } },
    { "CRS-GAME-END", 13, 17, { 0, 0 } },
    { "CRS-TOP", 8, 18, { 0, 0 } },
    { "CRS-MENU", 9, 19, { 0, 0 } },
    { "CRS-COURSE-REGSTRATION-TOP", 27, 20, { 0, 0 } },
    { "CRS-COURSE-REGSTRATION-INPUT", 29, 21, { 0, 0 } },
    { "CRS-COURSE-REGSTRATION-CHK", 27, 22, { 0, 0 } },
    { "CRS-COURSE-REGSTRATION-CMP", 27, 23, { 0, 0 } },
    { "CRS-COURSE-CANCEL-CHANGE-TOP", 29, 24, { 0, 0 } },
    { "CRS-COURSE-CHANGE-INPUT", 24, 25, { 0, 0 } },
    { "CRS-COURSE-CHANGE-CHK", 22, 26, { 0, 0 } },
    { "CRS-COURSE-CHANGE-CMP", 22, 27, { 0, 0 } },
    { "CRS-COURSE-CANCEL-INPUT", 24, 28, { 0, 0 } },
    { "CRS-COURSE-CANCEL-CHK", 22, 29, { 0, 0 } },
    { "CRS-COURSE-CANCEL-CMP", 22, 30, { 0, 0 } },
    { "CRS-MMBBCHARGE-LIST-INPUT", 26, 31, { 0, 0 } },
    { "CRS-MMBBCHARGE-LIST-DISP", 25, 32, { 0, 0 } },
    { "CRS-ERROR", 10, 33, { 0, 0 } },
    { "INPUT-SFIELD", 13, 40, { 0, 0 } },
    { "COMP-LOGIN", 11, 41, { 0, 0 } },
    { "KEICAN-MMBB", 12, 42, { 0, 0 } },
    { "CANCAN-MMBB", 12, 43, { 0, 0 } },
    { "CHG-IMG-BUTTON-1", 17, 44, { 0, 0 } },
    { "CHG-IMG-BUTTON-2", 17, 45, { 0, 0 } },
    { "CHG-IMG-BUTTON-3", 17, 46, { 0, 0 } },
    { "CHG-IMG-BUTTON-4", 17, 47, { 0, 0 } },
    { "\203\206\201[\203U\202h\202c", 11, 98, { 0, 0 } },
    { "\220\263\202\265\202\242\202l\202l\202a\202a\203\215\203O\203C\203\223\202h\202c", 27, 99, { 0, 0 } },
};

u8 gCharClass[256] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x04, 0x00, 0x00, 0x04, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x06, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00,
};

u8 gToUpper[256] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x20, 0x0B, 0x0C, 0x20, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F,
    0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F,
    0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F,
    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF,
    0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
    0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF,
    0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF,
};
char *strcpy(char *dst, const char *src);
void Page_SetStyle(u16 flags, char *msg, u8 mode, u8 scroll);
void Page_ExtendU16(u16 x, u16 y);

void start_parse_pass(s8 measure);

/* match: these functions are built at -O4; the game's -O3 gives other code. */
#pragma push
#pragma optimization_level 4

#ifdef VERSION_F2
extern u8 D_005F2748[];
extern u8 D_005F2758[];
extern u8 D_005F2768[];
extern u8 D_005F2778[];
extern u8 D_005F2788[];
extern u8 D_005F2798[];
extern u8 D_005F27A8[];
extern u8 D_005F2828[];
extern u8 D_005F2838[];
extern u8 D_005F2848[];
extern u8 D_005F2858[];
extern u8 D_005F2868[];
extern u8 D_005F2878[];
extern u8 D_005F2888[];
extern u8 D_005F2898[];
extern u8 D_005F28A8[];
extern u8 D_005F28B8[];
extern u8 D_005F28C8[];
extern u8 D_005F28D8[];
extern u8 D_005F28E8[];
extern u8 D_005F28F8[];
extern u8 D_005F2908[];
extern u8 D_005F2918[];
extern u8 D_005F2928[];
extern u8 D_005F2938[];
extern u8 D_005F2968[];
extern u8 D_005F2978[];
extern u8 D_005F29A8[];
extern u8 D_005F29B8[];
extern u8 D_005F29C8[];
extern u8 D_005F29E8[];
extern u8 D_005F29F8[];
extern u8 D_005F2A08[];
extern u8 D_005F2A28[];
extern u8 D_005F2AA8[];
extern u8 D_005F2AB8[];
extern u8 D_005F2AC8[];
extern u8 D_005F2AE8[];
extern u8 D_005F2B78[];
extern u8 D_005F2BC8[];
extern u8 D_005F2BD8[];
extern u8 D_005F2C08[];
extern u8 D_005F2C28[];
extern u8 f2_D_005F27B8[];
extern u8 f2_D_005F27C8[];
extern u8 f2_D_005F27D8[];
extern u8 f2_D_005F27E8[];
extern u8 f2_D_005F27F8[];
extern u8 f2_D_005F2808[];
extern u8 f2_D_005F2818[];
extern u8 f2_D_005F29D8[];
extern u8 f2_D_005F2A18[];
extern u8 f2_D_005F2A38[];
extern u8 f2_D_005F2A48[];
extern u8 f2_D_005F2A58[];
extern u8 f2_D_005F2A68[];
extern u8 f2_D_005F2A78[];
extern u8 f2_D_005F2A88[];
extern u8 f2_D_005F2AF8[];
extern u8 f2_D_005F2B08[];
extern u8 f2_D_005F2B18[];
extern u8 f2_D_005F2B28[];
extern u8 f2_D_005F2B48[];
extern u8 f2_D_005F2B58[];
extern u8 f2_D_005F2B68[];
extern u8 f2_D_005F2B98[];
extern u8 f2_D_005F2BA8[];
extern u8 f2_D_005F2BE8[];
extern u8 f2_D_005F2BF8[];

s32 add_ampersand_entity();

s32 add_apostrophe_entity();

s32 add_greater_than_entity();

s32 add_less_than_entity();

s32 add_nbsp_entity();

s32 add_quote_entity();

s32 discard_text_read();

s32 end_definition_list_tag();

s32 end_form_tag();

s32 end_heading_tag();

s32 end_paragraph_tag();

s32 finish_cell_tag();

s32 finish_font_tag();

s32 finish_form_tag();

s32 finish_meta_tag();

s32 finish_rule_tag();

s32 ignore_tag();

s32 ignore_tag_end();

s32 lay_out_text_for_tag();

s32 read_area_coords_attribute();

s32 read_base_href_attribute();

s32 read_cell_align_attribute();

s32 read_cell_bgcolor_attribute();

s32 read_cell_colspan_attribute();

s32 read_cell_height_attribute();

s32 read_cell_nowrap_attribute();

s32 read_cell_rowspan_attribute();

s32 read_cell_valign_attribute();

s32 read_cell_width_attribute();

s32 read_form_method_attribute();

s32 read_image_alt_attribute();

s32 read_input_alt_attribute();

s32 read_input_maxlength_attribute();

s32 read_input_value_attribute();

s32 read_link_href_attribute();

s32 read_meta_content_attribute();

s32 read_meta_http_equiv_attribute();

s32 read_rule_size_attribute();

s32 read_table_bgcolor_attribute();

s32 read_table_border_attribute();

s32 read_table_bordercolor_attribute();

s32 read_table_cellpadding_attribute();

s32 read_table_cellspacing_attribute();

s32 read_table_height_attribute();

s32 read_table_width_attribute();

s32 start_bold_tag();

s32 start_cell_tag();

s32 start_center_tag();

s32 start_definition_list_tag();

s32 start_definition_tag();

s32 start_heading_cell_tag();

s32 start_html_tag();

s32 start_image_with_attributes_tag();

s32 start_option_tag();

s32 start_option_with_attributes_tag();

s32 start_paragraph_tag();

s32 start_row_tag();

s32 start_row_with_attributes_tag();

s32 start_rule_tag();

s32 start_rule_with_attributes_tag();

s32 start_term_tag();

s32 tagAct_028();

s32 tagAct_029();

s32 tagAct_031();

s32 tagAct_034();

s32 tagAct_037();

s32 tagAct_038();

s32 tagAct_039();

s32 tagAct_040();

s32 tagAct_042();

s32 tagAct_044();

s32 tagAct_047();

s32 tagAct_052();

s32 tagAct_053();

s32 tagAct_100();

s32 tagAct_101();

s32 tagAct_102();

s32 tagAct_106();

s32 tagAct_120();

s32 tagAct_121();

s32 tagAct_122();

s32 tagAct_123();

s32 tagAct_124();

s32 tagAct_125();

s32 tagAct_130();

s32 tagAct_133();

s32 tagAct_1401();

s32 tagAct_1402();

s32 tagAct_1403();

s32 tagAct_141();

s32 tagAct_142();

s32 tagAct_144();

s32 tagAct_150();

s32 tagAct_160();

s32 tagAct_172();

s32 tagAct_182();

s32 tagAct_191();

s32 tagAct_192();

s32 tagAct_193();

s32 tagAct_200();

s32 tagAct_201();

s32 tagAct_202();

s32 tagAct_203();

s32 tagAct_210();

s32 tagAct_300();

s32 tagAct_304();

s32 tagAct_319();

s32 tagAct_3401();

s32 tagAct_602();

s32 tagAct_603();

s32 tagAct_604();

s32 tagAct_700();

s32 tagAct_701();

s32 tagAct_710();

s32 tagAct_711();

s32 tagAct_713();

s32 tagAct_714();
#endif

#ifdef VERSION_F2
char D_005F2740[16] =
    "<!--\0\0\0\0"
    "<HTML ";

char D_005F27A0[16] =
    "<TD \0\0\0\0"
    "<TD>";

char D_005F2810[16] =
    "<HR>\0\0\0\0"
    "<A ";

char D_005F2830[48] =
    "</FONT>\0"
    "<CENTER>\0\0\0\0\0\0\0\0"
    "</CENTER>\0\0\0\0\0\0\0"
    "<DL>";

char D_005F2870[16] =
    "</DT>\0\0\0"
    "<DD>";

char D_005F2890[16] =
    "</FORM>\0"
    "<IMG ";

char D_005F28B0[16] =
    "<P>\0\0\0\0\0"
    "</P>";

char f2_D_005F28C0[16] =
    "<B>\0\0\0\0\0"
    "</B>";

char D_005F28D0[112] =
    "<INPUT \0"
    "<SELECT \0\0\0\0\0\0\0\0"
    "<SELECT>\0\0\0\0\0\0\0\0"
    "</SELECT>\0\0\0\0\0\0\0"
    "<OPTION \0\0\0\0\0\0\0\0"
    "<OPTION>\0\0\0\0\0\0\0\0"
    "</OPTION>\0\0\0\0\0\0\0"
    "</A>";

char D_005F2940[16] = "<STRIKE>";

char D_005F2950[16] = "</STRIKE>";

char D_005F2960[16] =
    "<S>\0\0\0\0\0"
    "</S>";

char D_005F2970[16] =
    "<U>\0\0\0\0\0"
    "</U>";

char D_005F2980[16] = "<STRONG>";

char D_005F2990[16] = "</STRONG>";

char D_005F29A0[16] =
    "&LT;\0\0\0\0"
    "&GT;";

char D_005F29B0[16] =
    "&QUOT;\0\0"
    "&AMP;";

char D_005F29C0[16] =
    "&NBSP;\0\0"
    "&#034;";

char D_005F29D0[16] =
    "&#34;\0\0\0"
    "&#039;";

char D_005F29E0[16] =
    "&#39;\0\0\0"
    "</BODY>";

char D_005F29F0[16] =
    "<H1\0\0\0\0\0"
    "<H2";

char D_005F2A00[16] =
    "<H3\0\0\0\0\0"
    "<H4";

char D_005F2A10[16] =
    "<H5\0\0\0\0\0"
    "<H6";

char D_005F2A20[16] =
    "</H1>\0\0\0"
    "</H2>";

char D_005F2A30[16] =
    "</H3>\0\0\0"
    "</H4>";

char D_005F2A90[16] = "</SMALL>";

char D_005F2AA0[16] =
    "<BIG>\0\0\0"
    "</BIG>";

char D_005F2AB0[16] =
    "<SCRIPT\0"
    "<STYLE";

char D_005F2AC0[16] =
    "<MAP\0\0\0\0"
    "</MAP>";

char D_005F2AD0[] = "<AREA";

char f2_D_005F27B0[16] =
    "</TD>\0\0\0"
    "<TR ";

char f2_D_005F27C0[16] =
    "<TR>\0\0\0\0"
    "</TR>";

char f2_D_005F27D0[16] =
    "<TH \0\0\0\0"
    "<TH>";

char f2_D_005F27E0[16] =
    "</TH>\0\0\0"
    "<TABLE ";

char f2_D_005F27F0[32] =
    "<TABLE>\0"
    "</TABLE>\0\0\0\0\0\0\0\0"
    "<HR ";

char f2_D_005F2820[16] =
    "<FONT \0\0"
    "<FONT>";

char f2_D_005F2860[16] =
    "</DL>\0\0\0"
    "<DT>";

char f2_D_005F2880[16] =
    "</DD>\0\0\0"
    "<FORM ";

char f2_D_005F28A0[16] =
    "<IMG>\0\0\0"
    "<BR>";

char f2_D_005F2A40[16] =
    "</H5>\0\0\0"
    "</H6>";

char f2_D_005F2A50[32] =
    "</H>\0\0\0\0"
    "</TITLE>\0\0\0\0\0\0\0\0"
    "<PRE>";

char f2_D_005F2A70[16] =
    "</PRE>\0\0"
    "<DIV";

char f2_D_005F2A80[16] =
    "</DIV>\0\0"
    "<SMALL>";

u32 D_005E1B00[356] = {
    (u32)D_005F2740, 0x00000005U, 0x00000000U, (u32)ignore_tag, (u32)D_005F27A0, 0x00000005U,
    0x00000011U, (u32)tagAct_053, (u32)D_005F27A8, 0x00000005U, 0x00000002U, (u32)start_cell_tag,
    (u32)f2_D_005F27B0, 0x00000006U, 0x00000002U, (u32)Html_TagEndTd, (u32)f2_D_005F27B8, 0x00000005U,
    0x0000000FU, (u32)start_row_with_attributes_tag, (u32)f2_D_005F27C0, 0x00000005U, 0x00000002U, (u32)start_row_tag,
    (u32)f2_D_005F27C8, 0x00000006U, 0x00000002U, (u32)Html_TagEndTr, (u32)f2_D_005F27D0, 0x00000005U,
    0x00000010U, (u32)tagAct_052, (u32)f2_D_005F27D8, 0x00000005U, 0x00000002U,
            (u32)start_heading_cell_tag,
    (u32)f2_D_005F27E0, 0x00000006U, 0x00000002U, (u32)Html_TagEndTd, (u32)f2_D_005F27E8, 0x00000008U,
    0x0000000EU, (u32)start_table_with_attributes_tag, (u32)f2_D_005F27F0, 0x00000008U, 0x00000002U,
            (u32)start_table_tag,
    (u32)f2_D_005F27F8, 0x00000009U, 0x00000002U, (u32)Html_TagEndTable, (u32)f2_D_005F2808, 0x00000005U,
    0x0000000AU, (u32)start_rule_with_attributes_tag, (u32)D_005F2810, 0x00000005U, 0x00000002U, (u32)start_rule_tag,
    (u32)f2_D_005F2818, 0x00000004U, 0x0000000BU, (u32)tagAct_031, (u32)f2_D_005F2820, 0x00000007U,
    0x00000006U, (u32)start_font_with_attributes_tag, (u32)D_005F2828, 0x00000007U, 0x00000002U, (u32)tagAct_193,
    (u32)D_005F2830, 0x00000008U, 0x00000002U, (u32)tagAct_033, (u32)D_005F2838, 0x00000009U,
    0x00000002U, (u32)start_center_tag, (u32)D_005F2848, 0x0000000AU, 0x00000002U, (u32)tagAct_044,
    (u32)D_005F2858, 0x00000005U, 0x00000002U, (u32)start_definition_list_tag, (u32)f2_D_005F2860, 0x00000006U,
    0x00000002U, (u32)end_definition_list_tag, (u32)D_005F2868, 0x00000005U, 0x00000002U, (u32)start_term_tag,
    (u32)D_005F2870, 0x00000006U, 0x00000002U, (u32)lay_out_text_for_tag, (u32)D_005F2878, 0x00000005U,
    0x00000002U, (u32)start_definition_tag, (u32)f2_D_005F2880, 0x00000006U, 0x00000002U, (u32)lay_out_text_for_tag,
    (u32)D_005F2888, 0x00000007U, 0x00000005U, (u32)tagAct_133, (u32)D_005F2890, 0x00000008U,
    0x00000002U, (u32)end_form_tag, (u32)D_005F2898, 0x00000006U, 0x0000000CU, (u32)start_image_with_attributes_tag,
    (u32)f2_D_005F28A0, 0x00000006U, 0x00000002U, (u32)start_image_tag, (u32)D_005F28A8, 0x00000005U,
    0x00000002U, (u32)tagAct_047, (u32)D_005F28B0, 0x00000004U, 0x00000002U, (u32)start_paragraph_tag,
    (u32)D_005F28B8, 0x00000005U, 0x00000002U, (u32)end_paragraph_tag, (u32)f2_D_005F28C0, 0x00000004U, 0x00000002U,
    (u32)start_bold_tag, (u32)D_005F28C8, 0x00000005U, 0x00000002U, (u32)Html_TagEndB, (u32)D_005F28D0,
    0x00000008U, 0x00000007U, (u32)tagAct_034, (u32)D_005F28D8, 0x00000009U, 0x00000008U,
    (u32)tagAct_037, (u32)D_005F28E8, 0x00000009U, 0x00000002U, (u32)tagAct_203,
            (u32)D_005F28F8,
    0x0000000AU, 0x00000002U, (u32)tagAct_201, (u32)D_005F2908, 0x00000009U, 0x00000009U,
            (u32)start_option_with_attributes_tag,
    (u32)D_005F2918, 0x00000009U, 0x00000002U, (u32)start_option_tag, (u32)D_005F2928, 0x0000000AU, 0x00000002U,
    (u32)tagAct_202, (u32)D_005F2938, 0x00000005U, 0x00000002U, (u32)end_link_tag, (u32)D_005F2940,
    0x00000009U, 0x00000002U, (u32)tagAct_038, (u32)D_005F2950, 0x0000000AU, 0x00000002U,
    (u32)tagAct_039, (u32)D_005F2960, 0x00000004U, 0x00000002U, (u32)tagAct_038, (u32)D_005F2968,
    0x00000005U, 0x00000002U, (u32)tagAct_039, (u32)D_005F2970, 0x00000004U, 0x00000002U,
    (u32)tagAct_028, (u32)D_005F2978, 0x00000005U, 0x00000002U, (u32)tagAct_029, (u32)D_005F2980,
    0x00000009U, 0x00000002U, (u32)start_bold_tag, (u32)D_005F2990, 0x0000000AU, 0x00000002U, (u32)Html_TagEndB,
    (u32)D_005F29A0, 0x00000005U, 0x00000002U, (u32)add_less_than_entity, (u32)D_005F29A8, 0x00000005U,
    0x00000002U, (u32)add_greater_than_entity, (u32)D_005F29B0, 0x00000007U, 0x00000002U, (u32)add_quote_entity,
    (u32)D_005F29B8, 0x00000006U, 0x00000002U, (u32)add_ampersand_entity, (u32)D_005F29C0, 0x00000007U,
    0x00000002U, (u32)add_nbsp_entity, (u32)D_005F29C8, 0x00000007U, 0x00000002U, (u32)add_quote_entity,
    (u32)D_005F29D0, 0x00000006U, 0x00000002U, (u32)add_quote_entity, (u32)f2_D_005F29D8, 0x00000007U,
    0x00000002U, (u32)add_apostrophe_entity, (u32)D_005F29E0, 0x00000006U, 0x00000002U, (u32)add_apostrophe_entity,
    (u32)D_005F29E8, 0x00000008U, 0x00000001U, (u32)tagAct_040, (u32)D_005F29F0, 0x00000004U,
    0x00000002U, (u32)tagAct_042, (u32)D_005F29F8, 0x00000004U, 0x00000002U, (u32)tagAct_042,
    (u32)D_005F2A00, 0x00000004U, 0x00000002U, (u32)tagAct_042, (u32)D_005F2A08, 0x00000004U, 0x00000002U,
    (u32)tagAct_042, (u32)D_005F2A10, 0x00000004U, 0x00000002U, (u32)tagAct_042, (u32)f2_D_005F2A18,
    0x00000004U, 0x00000002U, (u32)tagAct_042, (u32)D_005F2A20, 0x00000006U, 0x00000002U,
    (u32)end_heading_tag, (u32)D_005F2A28, 0x00000006U, 0x00000002U, (u32)end_heading_tag, (u32)D_005F2A30,
    0x00000006U, 0x00000002U, (u32)end_heading_tag, (u32)f2_D_005F2A38, 0x00000006U, 0x00000002U,
    (u32)end_heading_tag, (u32)f2_D_005F2A40, 0x00000006U, 0x00000002U, (u32)end_heading_tag,
    (u32)f2_D_005F2A48, 0x00000006U, 0x00000002U, (u32)end_heading_tag, (u32)f2_D_005F2A50, 0x00000005U,
    0x00000002U, (u32)end_heading_tag, (u32)f2_D_005F2A58, 0x00000009U, 0x00000001U, (u32)tagAct_210,
    (u32)f2_D_005F2A68, 0x00000006U, 0x00000002U, (u32)Html_TagPre, (u32)f2_D_005F2A70, 0x00000007U,
    0x00000002U, (u32)Html_TagEndPre, (u32)f2_D_005F2A78, 0x00000005U, 0x00000014U, (u32)tagAct_604,
    (u32)f2_D_005F2A80, 0x00000007U, 0x00000002U, (u32)Html_TagEndDiv, (u32)f2_D_005F2A88, 0x00000008U,
    0x00000002U, (u32)tagAct_602, (u32)D_005F2A90, 0x00000009U, 0x00000002U, (u32)tagAct_033,
    (u32)D_005F2AA0, 0x00000006U, 0x00000002U, (u32)tagAct_603, (u32)D_005F2AA8, 0x00000007U, 0x00000002U,
    (u32)tagAct_033, (u32)D_005F2AB0, 0x00000008U, 0x00000015U, (u32)lay_out_text_for_tag, (u32)D_005F2AB8,
    0x00000007U, 0x00000016U, (u32)lay_out_text_for_tag, (u32)D_005F2AC0, 0x00000005U, 0x00000017U,
    (u32)ignore_tag, (u32)D_005F2AC8, 0x00000007U, 0x00000002U, (u32)tagAct_701, (u32)D_005F2AD0,
    0x00000006U, 0x00000018U, (u32)tagAct_710,
};

char f2_D_005F2B00[48] =
    "NAME\0\0\0\0"
    "</STYLE>\0\0\0\0\0\0\0\0"
    "</SCRIPT>\0\0\0\0\0\0\0"
    "ALIGN";

u32 D_005E20E0[8] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)ignore_tag, (u32)f2_D_005F2B00, 0x00000005U,
    0x00000017U, (u32)tagAct_700,
};

u32 D_005E2100[12] = {
    (u32)D_005F2740, 0x00000005U, 0x00000000U, (u32)ignore_tag, (u32)">", 0x00000002U,
    0x00000016U, (u32)discard_text_read, (u32)f2_D_005F2B08, 0x00000009U, 0x00000002U, (u32)discard_text_read,
};

u32 D_005E2160[8] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)discard_text_read, (u32)f2_D_005F2B28, 0x00000006U,
    0x00000014U, (u32)Html_AttrDivAlign,
};

u32 D_005E2180[4] = {
    (u32)">", 0x00000002U, 0x00000001U, (u32)start_html_tag,
};

u32 D_005E2190[4] = {
    (u32)f2_D_005F2A70, 0x00000007U, 0x00000002U, (u32)Html_TagEndPre,
};

char D_005F2B70[16] =
    "HEIGHT\0\0"
    "BGCOLOR";

char f2_D_005F2B30[16] = "BORDERCOLOR";

char f2_D_005F2B40[48] =
    "BORDER\0\0"
    "CELLPADDING\0\0\0\0\0"
    "CELLSPACING\0\0\0\0\0"
    "WIDTH";

char f2_D_005F2B80[16] = "BACKGROUND";

u32 D_005E21A0[36] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_table_tag, (u32)f2_D_005F2B30, 0x0000000CU,
    0x0000000EU, (u32)read_table_bordercolor_attribute, (u32)f2_D_005F2B40, 0x00000007U, 0x0000000EU,
            (u32)read_table_border_attribute,
    (u32)f2_D_005F2B48, 0x0000000CU, 0x0000000EU, (u32)read_table_cellpadding_attribute, (u32)f2_D_005F2B58,
            0x0000000CU,
    0x0000000EU, (u32)read_table_cellspacing_attribute, (u32)f2_D_005F2B68, 0x00000006U, 0x0000000EU,
            (u32)read_table_width_attribute,
    (u32)D_005F2B70, 0x00000007U, 0x0000000EU, (u32)read_table_height_attribute, (u32)D_005F2B78, 0x00000008U,
    0x0000000EU, (u32)read_table_bgcolor_attribute, (u32)f2_D_005F2B80, 0x0000000BU, 0x0000000EU,
            (u32)tagAct_319,
};

char D_005F2B90[16] =
    "VALIGN\0\0"
    "ROWSPAN";

char D_005F2BA0[16] =
    "COLSPAN\0"
    "NOWRAP";

u32 D_005E2270[40] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_cell_tag, (u32)f2_D_005F2B28, 0x00000006U,
    0x00000010U, (u32)read_cell_align_attribute, (u32)D_005F2B90, 0x00000007U, 0x00000010U,
            (u32)read_cell_valign_attribute,
    (u32)f2_D_005F2B68, 0x00000006U, 0x00000010U, (u32)read_cell_width_attribute, (u32)D_005F2B70, 0x00000007U,
    0x00000010U, (u32)read_cell_height_attribute, (u32)f2_D_005F2B98, 0x00000008U, 0x00000010U,
            (u32)read_cell_rowspan_attribute,
    (u32)D_005F2BA0, 0x00000008U, 0x00000010U, (u32)read_cell_colspan_attribute, (u32)D_005F2B78, 0x00000008U,
    0x00000010U, (u32)read_cell_bgcolor_attribute, (u32)f2_D_005F2BA8, 0x00000007U, 0x00000010U,
            (u32)read_cell_nowrap_attribute,
    (u32)f2_D_005F2B80, 0x0000000BU, 0x00000010U, (u32)tagAct_3401,
};

u32 D_005E2310[40] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_cell_tag, (u32)f2_D_005F2B28, 0x00000006U,
    0x00000011U, (u32)read_cell_align_attribute, (u32)D_005F2B90, 0x00000007U, 0x00000011U,
            (u32)read_cell_valign_attribute,
    (u32)f2_D_005F2B68, 0x00000006U, 0x00000011U, (u32)read_cell_width_attribute, (u32)D_005F2B70, 0x00000007U,
    0x00000011U, (u32)read_cell_height_attribute, (u32)f2_D_005F2B98, 0x00000008U, 0x00000011U,
            (u32)read_cell_rowspan_attribute,
    (u32)D_005F2BA0, 0x00000008U, 0x00000011U, (u32)read_cell_colspan_attribute, (u32)D_005F2B78, 0x00000008U,
    0x00000011U, (u32)read_cell_bgcolor_attribute, (u32)f2_D_005F2BA8, 0x00000007U, 0x00000011U,
            (u32)read_cell_nowrap_attribute,
    (u32)f2_D_005F2B80, 0x0000000BU, 0x00000011U, (u32)tagAct_3401,
};

char f2_D_005F2AF0[16] =
    "HREF\0\0\0\0"
    "ALT";

u32 D_005E23B0[8] = {
    (u32)">", 0x00000002U, 0x00000001U, (u32)ignore_tag, (u32)f2_D_005F2AF0, 0x00000005U,
    0x00000003U, (u32)read_base_href_attribute,
};

char D_005F2BB0[16] = "HTTP-EQUIV";

char D_005F2BC0[16] =
    "CONTENT\0"
    "URL";

u32 D_005E23D0[16] = {
    (u32)">", 0x00000002U, 0x00000001U, (u32)finish_meta_tag, (u32)D_005F2BB0, 0x0000000BU, 0x0000000DU,
    (u32)read_meta_http_equiv_attribute, (u32)D_005F2BC0, 0x00000008U, 0x0000000DU, (u32)read_meta_content_attribute,
            (u32)D_005F2BC8,
    0x00000004U, 0x0000000DU, (u32)tagAct_304,
};

char f2_D_005F2BD0[16] =
    "TEXT\0\0\0\0"
    "LINK";

u32 D_005E2410[20] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_120, (u32)D_005F2B78, 0x00000008U, 0x00000004U,
    (u32)tagAct_121, (u32)f2_D_005F2B80, 0x0000000BU, 0x00000004U, (u32)tagAct_122,
    (u32)f2_D_005F2BD0, 0x00000005U, 0x00000004U, (u32)tagAct_123, (u32)D_005F2BD8, 0x00000005U,
    0x00000004U, (u32)tagAct_124,
};

char D_005F2BE0[16] =
    "ACTION\0\0"
    "METHOD";

u32 D_005E2460[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_form_tag, (u32)D_005F2BE0, 0x00000007U, 0x00000005U,
    (u32)tagAct_130, (u32)f2_D_005F2BE8, 0x00000007U, 0x00000005U, (u32)read_form_method_attribute,
};

char D_005F2BF0[16] =
    "COLOR\0\0\0"
    "SIZE";

u32 D_005E2490[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_font_tag, (u32)D_005F2BF0, 0x00000006U, 0x00000006U,
    (u32)tagAct_191, (u32)f2_D_005F2BF8, 0x00000005U, 0x00000006U, (u32)tagAct_192,
};

char D_005F2C00[16] =
    "TYPE\0\0\0\0"
    "VALUE";

char D_005F2C20[16] =
    "CHECKED\0"
    "SRC";

char f2_D_005F2C10[16] = "MAXLENGTH";

u32 D_005E24C0[44] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_140, (u32)D_005F2C00, 0x00000005U,
    0x00000007U, (u32)tagAct_141, (u32)f2_D_005F2B00, 0x00000005U, 0x00000007U,
            (u32)tagAct_142,
    (u32)D_005F2C08, 0x00000006U, 0x00000007U, (u32)read_input_value_attribute, (u32)f2_D_005F2BF8, 0x00000005U,
    0x00000007U, (u32)tagAct_144, (u32)f2_D_005F2C10, 0x0000000AU, 0x00000007U,
            (u32)read_input_maxlength_attribute,
    (u32)D_005F2C20, 0x00000008U, 0x00000007U, (u32)read_input_checked_attribute, (u32)D_005F2C28, 0x00000004U,
    0x00000007U, (u32)tagAct_1401, (u32)f2_D_005F2B68, 0x00000006U, 0x00000007U,
            (u32)tagAct_1402,
    (u32)D_005F2B70, 0x00000007U, 0x00000007U, (u32)tagAct_1403, (u32)f2_D_005F2AF8, 0x00000004U,
    0x00000007U, (u32)read_input_alt_attribute,
};

u32 D_005E2570[8] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_200, (u32)f2_D_005F2B00, 0x00000005U,
    0x00000008U, (u32)tagAct_150,
};

u32 D_005E25C0[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_rule_tag, (u32)f2_D_005F2BF8, 0x00000005U,
    0x0000000AU, (u32)read_rule_size_attribute, (u32)f2_D_005F2B68, 0x00000006U, 0x0000000AU,
            (u32)tagAct_182,
};

u32 D_005E25F0[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)ignore_tag_end, (u32)f2_D_005F2AF0, 0x00000005U,
    0x0000000BU, (u32)read_link_href_attribute, (u32)f2_D_005F2B00, 0x00000005U, 0x0000000BU,
            (u32)tagAct_172,
};

char f2_D_005F2C40[] = "USEMAP";

u32 D_005E2620[24] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_103, (u32)D_005F2C28, 0x00000004U,
    0x0000000CU, (u32)tagAct_100, (u32)f2_D_005F2B68, 0x00000006U, 0x0000000CU,
            (u32)tagAct_101,
    (u32)D_005F2B70, 0x00000007U, 0x0000000CU, (u32)tagAct_102, (u32)f2_D_005F2AF8, 0x00000004U,
    0x0000000CU, (u32)read_image_alt_attribute, (u32)f2_D_005F2C40, 0x00000007U, 0x0000000CU,
            (u32)tagAct_106,
};

char D_005F2750[16] =
    "<HTML>\0\0"
    "</HTML>";

char D_005F2760[16] =
    "<HEAD>\0\0"
    "</HEAD>";

char D_005F2770[16] =
    "<META \0\0"
    "<TITLE>";

char D_005F2780[16] =
    "<BASE \0\0"
    "<BASE>";

char D_005F2790[16] =
    "<BODY \0\0"
    "<BODY>";

u32 f2_D_005E1A40[48] = {
    (u32)D_005F2740, 0x00000005U, 0x00000000U, (u32)ignore_tag, (u32)D_005F2748, 0x00000007U,
    0x00000013U, (u32)ignore_tag, (u32)D_005F2750, 0x00000007U, 0x00000001U, (u32)start_html_tag,
    (u32)D_005F2758, 0x00000008U, 0x00000001U, (u32)tagAct_040, (u32)D_005F2760, 0x00000007U,
    0x00000001U, (u32)discard_text_read, (u32)D_005F2768, 0x00000008U, 0x00000001U, (u32)discard_text_read,
    (u32)D_005F2770, 0x00000007U, 0x0000000DU, (u32)tagAct_300, (u32)D_005F2778, 0x00000008U,
    0x00000002U, (u32)discard_text_read, (u32)D_005F2780, 0x00000007U, 0x00000003U, (u32)discard_text_read,
    (u32)D_005F2788, 0x00000007U, 0x00000001U, (u32)discard_text_read, (u32)D_005F2790, 0x00000007U, 0x00000004U,
    (u32)discard_text_read, (u32)D_005F2798, 0x00000007U, 0x00000002U, (u32)tagAct_125,
};

char D_005F2AE0[16] =
    "SHAPE\0\0\0"
    "COORDS";

u32 f2_D_005E2090[20] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)Html_TagAreaEnd, (u32)D_005F2AE0, 0x00000006U,
    0x00000018U, (u32)tagAct_711, (u32)D_005F2AE8, 0x00000007U, 0x00000018U,
            (u32)read_area_coords_attribute,
    (u32)f2_D_005F2AF0, 0x00000005U, 0x00000018U, (u32)tagAct_713, (u32)f2_D_005F2AF8, 0x00000004U,
    0x00000018U, (u32)tagAct_714,
};

u32 f2_D_005E2130[12] = {
    (u32)D_005F2740, 0x00000005U, 0x00000000U, (u32)ignore_tag, (u32)">", 0x00000002U,
    0x00000015U, (u32)discard_text_read, (u32)f2_D_005F2B18, 0x0000000AU, 0x00000002U, (u32)discard_text_read,
};

char f2_D_005F2C30[16] = "SELECTED";

u32 f2_D_005E2590[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)discard_text_read, (u32)D_005F2C08, 0x00000006U, 0x00000009U,
    (u32)tagAct_160, (u32)f2_D_005F2C30, 0x00000009U, 0x00000009U, (u32)Html_AttrOptionSelected,
};
#endif

char gStrEquals[16] = {
    61, 0, 0, 0, 0, 0, 0, 0, 79, 78, 0, 0, 0, 0, 0, 0,
};

char gStrCsv[16] =
    "<CSV>\0\0\0"
    "#000000";

char gStrBlue[16] =
    "#0000FF\0"
    "#FFFFFF";

char gStrNoBackground[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 62, 0, 0, 0, 0, 0, 0, 0,
};

#ifdef VERSION_F2
u8 D_005F3848[64] = {
    0xD8, 0x2A, 0x5F, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0x60, 0x29, 0x58, 0, 0x28, 0x2B, 0x5F, 0, 6, 0, 0, 0, 0x0F, 0, 0, 0,
    0, 0x2A, 0x58, 0, 0x90, 0x2B, 0x5F, 0, 7, 0, 0, 0, 0x0F, 0, 0, 0, 0x40, 0x2A, 0x58, 0, 0x78, 0x2B, 0x5F, 0, 8, 0,
    0, 0, 0x0F, 0, 0, 0, 0x80, 0x2A, 0x58, 0,
};
#endif

/* The next quoted item into dst (at most max characters, CR and LF dropped), moving the parse position past its
   closing quote; 0 when read, 1 at a tag, -1 at the page's end.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 html_parse.c Html_ReadQuoted
s32 Html_ReadQuotedText(char *dst, s32 max) {
    u8 *src;
    s32 state = 1;
    s32 count;
    s32 ch;

    src = gHtml->cur;
    count = 0;

    while ((ch = *src) != 0) {
        switch (state) {
        case 1:
            if (ch == '"') {
                state = 2;
            } else if (ch == '<') {
                return 1;
            }
            break;
        case 2:
            if (ch == '"') {
                *dst = 0;
                gHtml->cur = src + 1;
                return 0;
            }
            if (ch == '\r') {
                src++;
            }
            if (*src == '\n') {
                src++;
            }
            *dst++ = *src;
            count++;
            if (max < count + 1) {
                *dst = 0;
                state = 3;
            }
            break;
        case 3:
            if (ch == '"') {
                gHtml->cur = src + 1;
                return 0;
            }
            break;
        }
        src++;
    }
    return -1;
}

/* The value of the keyword at text (upper-cased, up to '>') in tbl (size bytes); 0 when none.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00742450
u8 lookup_keyword(u8 *text, HtmlKeyword *tbl, u32 size) {
    u8 buf[32];
    u16 k;
    u16 count;
    u8 ch;

    for (k = 0; k < 30; k++) {
        ch = text[k];
        if (ch == 0) {
            break;
        }
        if (gCharClass[ch] & HTML_CHAR_SJIS_LEAD) {
            buf[k] = ch;
            k++;
            buf[k] = text[k];
        } else {
            if (ch == '>') {
                break;
            }
            buf[k] = gToUpper[ch];
        }
    }
    buf[k] = 0;
    count = size / HTML_KEYWORD_SIZE;
    for (k = 0; k < count; k++) {
        if (strncmp(buf, tbl[k].name, tbl[k].size - 1) == 0) {
            return tbl[k].value;
        }
    }
    return 0;
}

/* Reads a <GAME-STYLE> list, "KEYWORD=ON" ... (enum GameStyleKeyword):
 * what the page lets the player do (HtmlState.pageStyle, a PAGE_STYLE_*
 * bit per keyword), the page's exit number (EXIT=..:n), the back link
 * (BACK=ON:url, or BACK=ON;url;url... chosen by the exit number), the
 * scroll and front label settings.
 * File 1 JP/US + File 2 only.
 * Both games. */
void Html_GameStyle(void) {
    char buf[272];
    u8 kind;
    u8 *eq;
    u8 turnOn;
    u8 *url;
    s32 i;
    u8 ch;

    gHtml->cur += 12;   /* past "<GAME-STYLE>" */
    for (;;) {
        memset(buf, 0, sizeof(buf));
        if (Html_ReadQuotedText(buf, sizeof(buf)) != 0) {
            return;
        }
        kind = Html_LookupKeyword(buf, gGameStyleKeywords, sizeof(gGameStyleKeywords));
        eq = strstr(buf, gStrEquals);
        if (eq == NULL) {
            continue;
        }
        turnOn = 0;
        eq[1] = gToUpper[eq[1]];
        eq[2] = gToUpper[eq[2]];
        if (strncmp(eq + 1, gStrOn, strlen(gStrOn)) == 0) {
            turnOn = 1;
        }
        switch (kind) {
        case GAME_STYLE_MOUSE:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_POINTER) | turnOn;
            break;
        case GAME_STYLE_SCROLL:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_VSCROLL) | (turnOn << 1);
            gHtml->scroll = 0;
            if (turnOn == 1 && eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    gHtml->scroll = ch - '0';
                }
            } else if (turnOn == 0 && eq[4] == ':') {
                ch = eq[5];
                if (ch >= '0' && ch <= '9') {
                    gHtml->scroll = ch - '0';
                }
            }
            break;
        case GAME_STYLE_TITLE:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_STATUS_BAR) | (turnOn << 2);
            break;
        case GAME_STYLE_BACK:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_BACK) | (turnOn << 3);
            memset(gHtml->backUrl, 0, sizeof(gHtml->backUrl));
            if (turnOn != 0) {
                if (eq[3] == ':') {
                    memcpy(gHtml->backUrl, eq + 4, 255);
                } else if (eq[3] == ';') {
                    url = eq + 4;
                    for (i = 0; i < PAGE_EXIT_NO; i++) {
                        eq = strstr(url, gStrSemicolon);
                        if (eq == NULL) {
                            return;
                        }
                        url = eq + 1;
                    }
                    for (i = 0; i < 255; i++) {
                        ch = url[i];
                        if (ch == ';' || ch == 0) {
                            break;
                        }
                        gHtml->backUrl[i] = ch;
                    }
                }
            } else if (eq[4] == ':') {
                memcpy(gHtml->backUrl, eq + 5, 255);
            }
            break;
        case GAME_STYLE_FORWARD:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_FORWARD) | (turnOn << 4);
            break;
        case GAME_STYLE_CANCEL:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_CANCEL) | (turnOn << 5);
            break;
        case GAME_STYLE_RELOAD:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_RELOAD) | (turnOn << 6);
            break;
        case GAME_STYLE_LINK_U:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_UNDERLINE_LINKS) | (turnOn << 7);
            break;
        case GAME_STYLE_X_SHOW:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_MSG_ICON) | (turnOn << 8);
            break;
        case GAME_STYLE_CHOICE_MV:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_NO_MSG_ICON) | (turnOn << 9);
            break;
        case GAME_STYLE_EXIT:
            PAGE_EXIT_NO = 0;
            if (eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    PAGE_EXIT_NO = ch - '0';
                }
            }
            break;
        case GAME_STYLE_FRONT_LABEL:
            gHtml->frontLabel = 0;
            if (eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    gHtml->frontLabel = ch - '0';
                }
            }
            break;
        }
    }
}

/* At a '<' or '&' (or inside a tag), looks the upper-cased
 * text up in the tag set: moves *cur past the tag's name, sets the mode
 * (or the comment flag) and calls the tag's handler. 0 when a tag was
 * handled (or an unknown tag skipped), 1 when the text is not a tag, -1
 * on an error.
 * File 1 JP/US + File 2 only.
 * Both games. */
s32 Html_ParseTag(u8 **cur, HtmlTagSet *set, u8 *text) {
    u8 name[16];
    HtmlTag *tag;
    s32 i;
    s32 k;
    u8 *end;

    switch (gHtml->parseState) {
    case 0:
        if (**cur != '<' && **cur != '&') {
            break;
        }
        gHtml->parseState = 1;
        /* falls through: a tag starts here, and is read in the same call */
    case 1:
        tag = set->tags;
        for (k = 0; k < 13 && (*cur)[k] != 0; k++) {
            name[k] = gToUpper[(*cur)[k]];
        }
        for (i = 0; i < set->count; i++, tag++) {
            if (strncmp(name, tag->name, tag->size - 1) == 0) {
                gHtml->tagCount++;
                if (tag->next != 0) {
                    gHtml->mode = tag->next;
                } else {
                    gHtml->inComment = 1;
                }
                *cur += tag->size - 1;
                if (tag->handler(cur, text) < 0) {
                    return -1;
                }
                if (gHtml->mode == 2 || gHtml->mode == 18) {  /* the body, and mode 18 */
                    gHtml->parseState = 0;
                } else {
                    gHtml->parseState = 2;
                }
                return 0;
            }
        }
        gHtml->parseState = 0;
        if (i == set->count && **cur != '&') {
            end = strstr(*cur, ">");
            if (end != NULL) {
                *cur = end + 1;
                return 0;
            }
            *cur += strlen((char *)*cur);
        }
        break;
    default:
        tag = set->tags;
        for (k = 0; k < 13 && (*cur)[k] != 0; k++) {
            name[k] = gToUpper[(*cur)[k]];
        }
        for (i = 0; i < set->count; i++, tag++) {
            if (strncmp(name, tag->name, tag->size - 1) == 0) {
                if (tag->next != 0) {
                    gHtml->mode = tag->next;
                } else {
                    gHtml->inComment = 1;
                }
                *cur += tag->size - 1;
                if (tag->handler(cur, text) < 0) {
                    return -1;
                }
                if (gHtml->mode == 2) {
                    gHtml->parseState = 0;
                }
                return 0;
            }
        }
        break;
    }
    return 1;
}

/* Reads a comment of the page. <!--MMBB-FLAG-PASS-n-->: with 2 or 3
 * the page skips to <!--/MMBB-FLAG-PASS-->. On the second measuring pass (measure 1), a
 * <GAME-STYLE> before the comment's end; on the drawing pass, the page
 * keyword at the comment's start (PAGE_KW_*: the page's kind in pageKind,
 * an access key in accessKey, the <CSV> kind in csvKind) and, with a
 * <CSV> kind, a <CSV> block before the comment's end.
 * File 1 JP/US + File 2 only.
 * Both games. */
void Html_Comment(void) {
    char id[16];
    s32 skip = 0;
    u8 *pos;
    u8 keyword;
    s32 ch;

    pos = gHtml->cur;
    if (*pos == 'M' && strncmp(pos, gStrFlagPass, 14) == 0) {
        gHtml->cur += 14;   /* past "MMBB-FLAG-PASS" */
        pos = gHtml->cur;
        switch (pos[1]) {
        case '1':
            skip = 0;
            break;
        case '2':
            skip = 1;
            break;
        case '3':
            skip = 1;
            break;
        }
        if (skip) {
            pos = strstr(pos, gStrFlagPassEnd);
            if (pos != NULL) {
                gHtml->cur = pos + 19;  /* at the "-->" that ends the comment */
            }
        }
    } else if (gHtml->measure == HTML_PASS_LAYOUT) {
        while ((ch = *(pos = gHtml->cur)) != 0) {
            if (ch == '-') {
                if (strncmp(pos, gStrCommentEnd, 3) == 0) {
                    return;
                }
            } else if (ch == '<') {
                if (strncmp(pos, gStrGameStyle, 12) == 0) {
                    Html_GameStyle();
                }
                break;
            }
            gHtml->cur++;
        }
    } else if (gHtml->measure == HTML_PASS_DRAW) {
        keyword = lookup_keyword(gHtml->cur, gPageCommentKeywords, sizeof(gPageCommentKeywords));
        switch (keyword) {
        case PAGE_KW_TOP_SIGNUP:
        case 2:
        case PAGE_KW_COMP_SIGNUP:
            gHtml->pageButton = 1;
            /* falls through: these kinds also share the cases below */
        case PAGE_KW_INP_SIGNUP:
        case 5:
        case PAGE_KW_INP_PWCHANGE:
        case PAGE_KW_CMP_PWCHANGE:
        case PAGE_KW_CRS_TOP:
        case PAGE_KW_COMP_LOGIN:
        case PAGE_KW_KEICAN_MMBB:
        case PAGE_KW_CANCAN_MMBB:
            gHtml->pageKind = keyword;
            break;
        case 8:     /* the access keys */
        case 10:
        case 11:
        case 40:
        case 44:
        case 45:
        case 46:
        case 47:
            gHtml->accessKey = keyword;
            break;
        case PAGE_KW_LOGIN_ID:
            if (gHtml->pageKind == PAGE_KW_COMP_SIGNUP) {
                gHtml->accessKey = keyword;
                strncpy(id, (char *)gHtml->cur + gPageCommentKeywords[8].size + 2, 10);
                id[10] = 0;
                Form_SetLoginId((u8 *) id);
            }
            break;
        case PAGE_KW_PAGE_BUTTON:
            gHtml->pageButton = 1;
            break;
        case PAGE_KW_CSV_SESSION:
        case PAGE_KW_CSV_ACCOUNT:
        case PAGE_KW_CSV_SERVERS:
        case PAGE_KW_CSV_RESULT:
            gHtml->csvKind = keyword - (PAGE_KW_CSV_SESSION - CSV_KIND_SESSION);
            break;
        case PAGE_KW_CRS_MENU:
            gHtml->csvKind = CSV_KIND_MENU;
            gHtml->pageKind = keyword;
            break;
        case 20:  /* 20-32: nothing */
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            break;
        case PAGE_KW_CSV_PORTAL:
            gHtml->csvKind = CSV_KIND_PORTAL;
            gHtml->pageKind = keyword;
            break;
        case PAGE_KW_CSV_ADD_USER:
            if (gHtml->csvKind == CSV_KIND_SESSION) {
                gHtml->csvKind = CSV_KIND_ACCOUNT;
            }
            break;
        case PAGE_KW_CSV_ARM:
            gHtml->csvArmed = 1;
            break;
        case PAGE_KW_NONE:
            if (gHtml->csvKind == CSV_KIND_NONE) {
                break;
            }
            while ((ch = *(pos = gHtml->cur)) != 0) {
                if (ch == '-') {
                    if (strncmp(pos, gStrCommentEnd, 3) == 0) {
                        return;
                    }
                } else if (ch == '<') {
                    if (strncmp(pos, gStrCsv, 5) == 0) {
                        Html_Csv(gHtml->csvKind);
                    }
                    break;
                }
                gHtml->cur++;
            }
            break;
        }
    }
}

#pragma pop

/* Sets the parser and the layout up for a pass over the page (HTML_PASS_*), with black text and blue links on
   white.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005F1760
void start_parse_pass(s8 pass) {
    gHtml->parseState = 0;
    gHtml->measure = pass;
    gHtml->lineNo = 0;
    gHtml->link = 0;
    gHtml->mode = 0;
    gHtml->inComment = 0;
    gHtml->textLen = 0;
    gHtml->text[0] = 0;
    gHtml->pen.x = 0;
    gHtml->pen.runX = 0;
    gHtml->pen.y = 0;
    gHtml->pen.runY = 0;
    gHtml->selectWidth = 0;
    gHtml->pen.runW = 0;
    gHtml->pen.lineUsed = 0;
    gHtml->lineLen = 0;
    gHtml->cellCount = 0;
    gHtml->tableDepth = 0;
    gHtml->curCell = 0;
    gHtml->unkD896 = 0;
    gHtml->flags = 0;
    gHtml->pre = 0;
    gHtml->paragraph = 0;
    gHtml->center = 0;
    gHtml->bold = 0;
    gHtml->underline = 0;
    gHtml->strike = 0;
    gHtml->indent = 0;
    strcpy(gHtml->textColor, gStrBlack);
    strcpy(gHtml->linkColor, gStrBlue);
    strcpy(gHtml->bgColor, gStrWhite);
    strcpy(gHtml->background, gStrNoBackground);
    gHtml->fontDepth = 0;
    gHtml->fontSize[gHtml->fontDepth] = HTML_FONT_SIZE_BASE;
    gHtml->fontColor[gHtml->fontDepth] = get_numeric_parameter5(gHtml->textColor);
    gHtml->bgColorValue = get_numeric_parameter5(gHtml->bgColor);
    gHtml->linkColorValue = get_numeric_parameter5(gHtml->linkColor);
    DispFontSize(gHtml->bold);
    memset(&gHtml->meta, 0, sizeof(gHtml->meta));
    gHtml->pageKind = 0;
    gHtml->accessKey = 0;
    gHtml->pageButton = 0;
    gHtml->csvKind = 0;
    gHtml->csvArmed = 0;
    memset(gHtml->mapName, 0, sizeof(gHtml->mapName));
}

/* match: this function comes out at optimisation level 4 only (tried: without it the code differs). */
#pragma push
#pragma optimization_level 4
/* Runs the parser from cur until the page's end (returns 0) or until
 * maxTags tags were handled (1); -1 on an error. Text between tags (in
 * <PRE> with its tabs and newlines) collects in text[], which is laid out
 * when it nears its 128 bytes.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x00744490
s32 Html_ParseSome(u16 maxTags) {
    HtmlTagSet *set;
    s32 kind;
    s32 result;
    u8 ch;

    gHtml->tagCount = 0;
    while (*gHtml->cur != 0) {
        if (gHtml->inComment) {
            Html_Comment();
            gHtml->commentEnd = (char *)strstr(gHtml->cur, gStrCommentEnd /* "-->" */);
            if (gHtml->commentEnd != NULL) {
                gHtml->inComment = 0;
                gHtml->cur = (u8 *)gHtml->commentEnd + 3;
            } else {
                gHtml->cur += strlen((char *)gHtml->cur);
            }
        } else {
            set = &gHtmlModeTags[gHtml->mode];
            kind = set->collectText;
            result = Html_ParseTag(&gHtml->cur, set, gHtml->text);
            if (result != 0) {
                if (result < 0) {
                    Html_CloseTables(&gHtml->cur, gHtml->text);
                    return -1;
                }
                if (kind == 1) {
                    ch = *gHtml->cur;
                    if (ch != '\r') {
                        if (gHtml->pre) {
                            if (ch == '\n') {
                                tagoutprintf4(gHtml->text);
                            } else if (ch == '\t') {
                                /* a tab: four HTML_CHAR_NBSP spaces, if text[] has room */
                                if (gHtml->textLen > HTML_TEXT_FULL - 3) {
                                    tagoutprintf2(gHtml->text);
                                }
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen] = 0;
                            } else {
                                if (gHtml->textLen > HTML_TEXT_FULL) {
                                    tagoutprintf2(gHtml->text);
                                }
                                gHtml->text[gHtml->textLen++] = *gHtml->cur;
                                gHtml->text[gHtml->textLen] = 0;
                            }
                        } else if (ch != '\n') {
                            if (gHtml->textLen > HTML_TEXT_FULL) {
                                tagoutprintf2(gHtml->text);
                            }
                            gHtml->text[gHtml->textLen++] = *gHtml->cur;
                            gHtml->text[gHtml->textLen] = 0;
                        }
                    }
                }
                gHtml->cur++;
            }
        }
        if (gHtml->tagCount >= maxTags) {
            return 1;
        }
    }
    Html_CloseTables(&gHtml->cur, gHtml->text);
    return 0;
}

/* Lays out and draws the page in steps (gHtmlParseStep: 0 start, 1 the measuring pass, 2 the second pass, 3 the page's
   frame, 4 the drawing pass), at most maxTags tags per call. Returns 0 while measuring, 1 while drawing, 2 when done
   (or with no page). At the end of the drawing pass it draws the page button and gives the page's kind
   (Page_SetKind).
   File 1 JP/US + File 2 only.
   Both games. */
s32 Html_Parse(u8 *page, u16 maxTags, u8 inFrame) {
    HtmlLabel label;
    u16 extra;
    u16 labelWidth;

    if (page == NULL) {
        return 2;
    }
    switch (gHtmlParseStep) {
    case 0:
        gHtml = (HtmlState *)gBrowserWork->imgHeap;
        memset(gHtml, 0, sizeof(HtmlState));
        gHtml->pageWidth = PAGE_VIEW_W;   /* the narrowest page */
        gHtml->width = PAGE_VIEW_W;
        gHtml->cur = page;
        start_parse_pass(HTML_PASS_MEASURE);
        gHtml->inFrame = inFrame;
        gHtml->pageStyle = HTML_PAGE_STYLE_DEFAULT;
        gHtmlParseStep = 1;
        /* falls through: the measuring pass starts in the same call */
    case 1:
        if (Html_ParseSome(maxTags) > 0) {
            return 0;
        }
        if (gHtml->pageWidth < PAGE_VIEW_W) {
            gHtml->pageWidth = PAGE_VIEW_W;
        }
        memset(gHtml->lines, 0, sizeof(gHtml->lines));
        gHtml->bottom = 380;      /* 380: the page's least height */
        gHtml->width = gHtml->pageWidth;
        gHtmlParseStep = 2;
        gHtml->cur = page;
        start_parse_pass(HTML_PASS_LAYOUT);
        /* falls through: the layout pass starts in the same call */
    case 2:
        if (Html_ParseSome(maxTags) > 0) {
            return 0;
        }
        gHtmlParseStep = 3;
        gHtml->cur = page;
        start_parse_pass(HTML_PASS_DRAW);
        return 1;
    case 3:
        if (gHtml->inFrame == 0) {
            Html_NewPage();
            Page_SetStyle(gHtml->pageStyle, (char *)gHtml->backUrl, gHtml->frontLabel, gHtml->scroll);
        }
        gHtmlParseStep = 4;
        /* falls through: the drawing pass starts in the same call */
    case 4:
        label = gHtmlLabelInit;
        extra = 0;
        if (Html_ParseSome(maxTags) > 0) {
            return 1;
        }
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->pageButton != 0 && gHtml->inFrame == 0) {
            labelWidth = strlen(label.s) * 8 + 8;
            stockSpButton(16, gHtml->bottom, labelWidth + 16, gHtml->bottom + 20, (u8 *)label.s);
            extra = 40;
        }
        if (gHtml->inFrame == 0) {
            Page_ExtendU16(gHtml->width, gHtml->bottom + extra);
        }
        if (gHtml->measure == HTML_PASS_DRAW) {
            switch (gHtml->pageKind) {
            case PAGE_KW_CRS_TOP:
                Page_SetKind(PAGE_KIND_TOP);
                break;
            case PAGE_KW_CRS_MENU:
                Page_SetKind(PAGE_KIND_MENU);
                break;
            case PAGE_KW_INP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_FORM);
                break;
            case PAGE_KW_COMP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_DONE);
                break;
            case PAGE_KW_INP_PWCHANGE:
                Page_SetKind(PAGE_KIND_PASSWORD_FORM);
                break;
            case PAGE_KW_CMP_PWCHANGE:
                Page_SetKind(PAGE_KIND_PASSWORD_DONE);
                break;
            case PAGE_KW_TOP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_TOP);
                break;
            case PAGE_KW_COMP_LOGIN:
                Page_SetKind(PAGE_KIND_LOGIN_DONE);
                break;
            case PAGE_KW_KEICAN_MMBB:
                Page_SetKind(PAGE_KIND_MMBB_KEICAN);
                break;
            case PAGE_KW_CANCAN_MMBB:
                Page_SetKind(PAGE_KIND_MMBB_CANCAN);
                break;
            }
        }
        break;
    }
    return 2;
}

/* Sends Html_Parse back to its first step for the next page.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00744D70
void restart_html_parse(void) {
    gHtmlParseStep = 0;
}

#pragma pop

#ifdef VERSION_F2
extern u32 D_005E1B00[];

extern u32 D_005E20E0[];

extern u32 D_005E2100[];

extern u32 D_005E2160[];

extern u32 D_005E2180[];

extern u32 D_005E2190[];

extern u32 D_005E21A0[];

extern u32 D_005E2270[];

extern u32 D_005E2310[];

extern u32 D_005E23B0[];

extern u32 D_005E23D0[];

extern u32 D_005E2410[];

extern u32 D_005E2460[];

extern u32 D_005E2490[];

extern u32 D_005E24C0[];

extern u32 D_005E2570[];

extern u32 D_005E25C0[];

extern u32 D_005E25F0[];

extern u32 D_005E2620[];

extern u32 f2_D_005E1A40[];

extern u32 f2_D_005E2090[];

extern u32 f2_D_005E2130[];

extern u32 f2_D_005E2590[];
#endif

extern u8 D_005F3848[];

#ifndef VERSION_F2
extern u8 D_005F3858[];

extern u8 D_005F3868[];

extern u8 D_005F3878[];

extern u8 D_005F3888[];

extern u8 D_005F3898[];

extern u8 D_005F38A8[];

extern u8 D_005F38B8[];

extern u8 D_005F38C8[];

extern u8 D_005F38D8[];

extern u8 D_005F38E8[];

extern u8 D_005F38F8[];

extern u8 D_005F3908[];

extern u8 D_005F3918[];

extern u8 D_005F3928[];

extern u8 D_005F3938[];

extern u8 D_005F3948[];

extern u8 D_005F3958[];

extern u8 D_005F3968[];

extern u8 D_005F3978[];

extern u8 D_005F3988[];

extern u8 D_005F3998[];

extern u8 D_005F39A8[];

extern u8 D_005F39B8[];

extern u8 D_005F39C8[];

extern u8 D_005F39D8[];

extern u8 D_005F39E8[];

extern u8 D_005F39F8[];

extern u8 D_005F3A08[];

extern u8 D_005F3A18[];

extern u8 D_005F3A28[];

extern u8 D_005F3A38[];

extern u8 D_005F3A68[];

extern u8 D_005F3A78[];

extern u8 D_005F3AA8[];

extern u8 D_005F3AB8[];

extern u8 D_005F3AC8[];

extern u8 D_005F3AD8[];

extern u8 D_005F3AE8[];

extern u8 D_005F3AF8[];

extern u8 D_005F3B08[];

extern u8 D_005F3B18[];

extern u8 D_005F3B28[];

extern u8 D_005F3B38[];

extern u8 D_005F3B48[];

extern u8 D_005F3B58[];

extern u8 D_005F3B68[];

extern u8 D_005F3B88[];

extern u8 D_005F3B98[];

extern u8 D_005F3BA8[];


extern u8 D_005F3BC8[];

extern u8 D_005F3BD8[];

extern u8 D_005F3BE8[];

extern u8 D_005F3BF8[];

extern u8 D_005F3C08[];

extern u8 D_005F3C28[];

extern u8 D_005F3C38[];

extern u8 D_005F3C48[];

extern u8 D_005F3C58[];

extern u8 D_005F3C78[];

extern u8 D_005F3C88[];

extern u8 D_005F3CA8[];

extern u8 D_005F3CB8[];

extern u8 D_005F3CC8[];

extern u8 D_005F3CD8[];

extern u8 D_005F3CE8[];

extern u8 D_005F3D08[];

s32 add_ampersand_entity();

s32 add_greater_than_entity();

s32 add_less_than_entity();

s32 add_nbsp_entity();

s32 add_quote_entity();

s32 discard_text_read();

s32 end_definition_list_tag();

s32 end_form_tag();

s32 end_heading_tag();

s32 end_paragraph_tag();

s32 finish_cell_tag();

s32 finish_font_tag();

s32 finish_form_tag();

s32 finish_meta_tag();

s32 finish_row_tag();

s32 finish_rule_tag();

s32 lay_out_text_for_tag();

s32 read_area_coords_attribute();

s32 read_base_href_attribute();

s32 read_cell_align_attribute();

s32 read_cell_bgcolor_attribute();

s32 read_cell_colspan_attribute();

s32 read_cell_height_attribute();

s32 read_cell_nowrap_attribute();

s32 read_cell_rowspan_attribute();

s32 read_cell_valign_attribute();

s32 read_cell_width_attribute();

s32 read_form_method_attribute();

s32 read_image_alt_attribute();

s32 read_input_alt_attribute();

s32 read_input_maxlength_attribute();

s32 read_input_value_attribute();

s32 read_link_href_attribute();

s32 read_meta_content_attribute();

s32 read_meta_http_equiv_attribute();

s32 read_row_bgcolor_attribute();

s32 read_rule_size_attribute();

s32 read_table_bgcolor_attribute();

s32 read_table_border_attribute();

s32 read_table_bordercolor_attribute();

s32 read_table_cellpadding_attribute();

s32 read_table_cellspacing_attribute();

s32 read_table_height_attribute();

s32 read_table_width_attribute();

s32 start_bold_tag();

s32 start_cell_tag();

s32 start_center_tag();

s32 start_definition_list_tag();

s32 start_definition_tag();

s32 start_heading_cell_tag();

s32 start_html_tag();

s32 start_image_with_attributes_tag();

s32 start_option_tag();

s32 start_option_with_attributes_tag();

s32 start_paragraph_tag();

s32 start_row_tag();

s32 start_row_with_attributes_tag();

s32 start_rule_tag();

s32 start_rule_with_attributes_tag();

s32 start_term_tag();

s32 tagAct_028();

s32 tagAct_029();

s32 tagAct_031();

s32 tagAct_034();

s32 tagAct_037();

s32 tagAct_038();

s32 tagAct_039();

s32 tagAct_040();

s32 tagAct_042();

s32 tagAct_044();

s32 tagAct_047();

s32 tagAct_052();

s32 tagAct_053();

s32 tagAct_100();

s32 tagAct_101();

s32 tagAct_102();

s32 tagAct_106();

s32 tagAct_120();

s32 tagAct_121();

s32 tagAct_122();

s32 tagAct_123();

s32 tagAct_124();

s32 tagAct_125();

s32 tagAct_130();

s32 tagAct_133();

s32 tagAct_1401();

s32 tagAct_1402();

s32 tagAct_1403();

s32 tagAct_141();

s32 tagAct_142();

s32 tagAct_144();

s32 tagAct_150();

s32 tagAct_160();

s32 tagAct_172();

s32 tagAct_182();

s32 tagAct_191();

s32 tagAct_192();

s32 tagAct_193();

s32 tagAct_200();

s32 tagAct_201();

s32 tagAct_202();

s32 tagAct_203();

s32 tagAct_210();

s32 tagAct_300();

s32 tagAct_304();

s32 tagAct_319();

s32 tagAct_321();

s32 tagAct_322();

s32 tagAct_3401();

s32 tagAct_602();

s32 tagAct_603();

s32 tagAct_604();

s32 tagAct_700();

s32 tagAct_701();

s32 tagAct_710();

s32 tagAct_711();

s32 tagAct_713();

s32 tagAct_714();
#endif

#ifdef VERSION_F2
HtmlTagSet gHtmlModeTags[25] = {
    { (HtmlTag *)f2_D_005E1A40, 12, 0 },
    { (HtmlTag *)f2_D_005E1A40, 12, 0 },
    { (HtmlTag *)D_005E1B00, 89, 1 },
    { (HtmlTag *)D_005E23B0, 2, 0 },
    { (HtmlTag *)D_005E2410, 5, 0 },
    { (HtmlTag *)D_005E2460, 3, 0 },
    { (HtmlTag *)D_005E2490, 3, 0 },
    { (HtmlTag *)D_005E24C0, 11, 0 },
    { (HtmlTag *)D_005E2570, 2, 0 },
    { (HtmlTag *)f2_D_005E2590, 3, 0 },
    { (HtmlTag *)D_005E25C0, 3, 0 },
    { (HtmlTag *)D_005E25F0, 3, 0 },
    { (HtmlTag *)D_005E2620, 6, 0 },
    { (HtmlTag *)D_005E23D0, 4, 0 },
    { (HtmlTag *)D_005E21A0, 9, 0 },
    { (HtmlTag *)D_005F3848, 4, 0 },
    { (HtmlTag *)D_005E2270, 10, 0 },
    { (HtmlTag *)D_005E2310, 10, 0 },
    { (HtmlTag *)D_005E2190, 1, 2 },
    { (HtmlTag *)D_005E2180, 1, 0 },
    { (HtmlTag *)D_005E2160, 2, 0 },
    { (HtmlTag *)f2_D_005E2130, 3, 0 },
    { (HtmlTag *)D_005E2100, 3, 0 },
    { (HtmlTag *)D_005E20E0, 2, 0 },
    { (HtmlTag *)f2_D_005E2090, 5, 0 },
};
#else
char D_005F3840[16] =
    "<!--\0\0\0\0"
    "<HTML ";

char D_005F3850[16] =
    "<HTML>\0\0"
    "</HTML>";

char D_005F3860[16] =
    "<HEAD>\0\0"
    "</HEAD>";

char D_005F3870[16] =
    "<META \0\0"
    "<TITLE>";

char D_005F3880[16] =
    "<BASE \0\0"
    "<BASE>";

char D_005F3890[16] =
    "<BODY \0\0"
    "<BODY>";

u32 D_005E2FC0[48] = {
    (u32)D_005F3840, 0x00000005U, 0x00000000U, (u32)tagAct_000, (u32)D_005F3848, 0x00000007U,
    0x00000013U, (u32)tagAct_000, (u32)D_005F3850, 0x00000007U, 0x00000001U, (u32)start_html_tag,
    (u32)D_005F3858, 0x00000008U, 0x00000001U, (u32)tagAct_040, (u32)D_005F3860, 0x00000007U, 0x00000001U,
    (u32)discard_text_read, (u32)D_005F3868, 0x00000008U, 0x00000001U, (u32)discard_text_read, (u32)D_005F3870,
    0x00000007U, 0x0000000DU, (u32)tagAct_300, (u32)D_005F3878, 0x00000008U, 0x00000002U, (u32)discard_text_read,
    (u32)D_005F3880, 0x00000007U, 0x00000003U, (u32)discard_text_read, (u32)D_005F3888, 0x00000007U, 0x00000001U,
    (u32)discard_text_read, (u32)D_005F3890, 0x00000007U, 0x00000004U, (u32)discard_text_read, (u32)D_005F3898,
    0x00000007U, 0x00000002U, (u32)tagAct_125,
};

char D_005F38A0[16] =
    "<TD \0\0\0\0"
    "<TD>";

char D_005F38B0[16] =
    "</TD>\0\0\0"
    "<TR ";

char D_005F38C0[16] =
    "<TR>\0\0\0\0"
    "</TR>";

char D_005F38D0[16] =
    "<TH \0\0\0\0"
    "<TH>";

char D_005F38E0[16] =
    "</TH>\0\0\0"
    "<TABLE ";

char D_005F38F0[32] =
    "<TABLE>\0"
    "</TABLE>\0\0\0\0\0\0\0\0"
    "<HR ";

char D_005F3910[16] =
    "<HR>\0\0\0\0"
    "<A ";

char D_005F3920[16] =
    "<FONT \0\0"
    "<FONT>";

char D_005F3930[48] =
    "</FONT>\0"
    "<CENTER>\0\0\0\0\0\0\0\0"
    "</CENTER>\0\0\0\0\0\0\0"
    "<DL>";

char D_005F3960[16] =
    "</DL>\0\0\0"
    "<DT>";

char D_005F3970[16] =
    "</DT>\0\0\0"
    "<DD>";

char D_005F3980[16] =
    "</DD>\0\0\0"
    "<FORM ";

char D_005F3990[16] =
    "</FORM>\0"
    "<IMG ";

char D_005F39A0[16] =
    "<IMG>\0\0\0"
    "<BR>";

char D_005F39B0[16] =
    "<P>\0\0\0\0\0"
    "</P>";

char D_005F39C0[16] =
    "<B>\0\0\0\0\0"
    "</B>";

char D_005F39D0[112] =
    "<INPUT \0"
    "<SELECT \0\0\0\0\0\0\0\0"
    "<SELECT>\0\0\0\0\0\0\0\0"
    "</SELECT>\0\0\0\0\0\0\0"
    "<OPTION \0\0\0\0\0\0\0\0"
    "<OPTION>\0\0\0\0\0\0\0\0"
    "</OPTION>\0\0\0\0\0\0\0"
    "</A>";

char D_005F3A40[16] = "<STRIKE>";

char D_005F3A50[16] = "</STRIKE>";

char D_005F3A60[16] =
    "<S>\0\0\0\0\0"
    "</S>";

char D_005F3A70[16] =
    "<U>\0\0\0\0\0"
    "</U>";

char D_005F3A80[16] = "<STRONG>";

char D_005F3A90[16] = "</STRONG>";

char D_005F3AA0[16] =
    "&LT;\0\0\0\0"
    "&GT;";

char D_005F3AB0[16] =
    "&QUOT;\0\0"
    "&AMP;";

char D_005F3AC0[16] =
    "&NBSP;\0\0"
    "</BODY>";

char D_005F3AD0[16] =
    "<H1\0\0\0\0\0"
    "<H2";

char D_005F3AE0[16] =
    "<H3\0\0\0\0\0"
    "<H4";

char D_005F3AF0[16] =
    "<H5\0\0\0\0\0"
    "<H6";

char D_005F3B00[16] =
    "</H1>\0\0\0"
    "</H2>";

char D_005F3B10[16] =
    "</H3>\0\0\0"
    "</H4>";

char D_005F3B20[16] =
    "</H5>\0\0\0"
    "</H6>";

char D_005F3B30[32] =
    "</H>\0\0\0\0"
    "</TITLE>\0\0\0\0\0\0\0\0"
    "<PRE>";

char D_005F3B50[16] =
    "</PRE>\0\0"
    "<DIV";

char D_005F3B60[16] =
    "</DIV>\0\0"
    "<SMALL>";

char D_005F3B70[16] = "</SMALL>";

char D_005F3B80[16] =
    "<BIG>\0\0\0"
    "</BIG>";

char D_005F3B90[16] =
    "<SCRIPT\0"
    "<STYLE";

char D_005F3BA0[16] =
    "<MAP\0\0\0\0"
    "</MAP>";

char D_005F3BB0[] = "<AREA";

u32 D_005E3080[340] = {
    (u32)D_005F3840, 0x00000005U, 0x00000000U, (u32)tagAct_000, (u32)D_005F38A0, 0x00000005U,
    0x00000011U, (u32)tagAct_053, (u32)D_005F38A8, 0x00000005U, 0x00000002U, (u32)start_cell_tag,
    (u32)D_005F38B0, 0x00000006U, 0x00000002U, (u32)Html_TagEndTd, (u32)D_005F38B8, 0x00000005U,
    0x0000000FU, (u32)start_row_with_attributes_tag, (u32)D_005F38C0, 0x00000005U, 0x00000002U, (u32)start_row_tag,
    (u32)D_005F38C8, 0x00000006U, 0x00000002U, (u32)Html_TagEndTr, (u32)D_005F38D0, 0x00000005U,
    0x00000010U, (u32)tagAct_052, (u32)D_005F38D8, 0x00000005U, 0x00000002U, (u32)start_heading_cell_tag,
    (u32)D_005F38E0, 0x00000006U, 0x00000002U, (u32)Html_TagEndTd, (u32)D_005F38E8, 0x00000008U,
    0x0000000EU, (u32)start_table_with_attributes_tag, (u32)D_005F38F0, 0x00000008U, 0x00000002U, (u32)start_table_tag,
    (u32)D_005F38F8, 0x00000009U, 0x00000002U, (u32)Html_TagEndTable, (u32)D_005F3908, 0x00000005U,
    0x0000000AU, (u32)start_rule_with_attributes_tag, (u32)D_005F3910, 0x00000005U, 0x00000002U, (u32)start_rule_tag,
    (u32)D_005F3918, 0x00000004U, 0x0000000BU, (u32)tagAct_031, (u32)D_005F3920, 0x00000007U, 0x00000006U,
    (u32)start_font_with_attributes_tag, (u32)D_005F3928, 0x00000007U, 0x00000002U, (u32)tagAct_193, (u32)D_005F3930,
    0x00000008U, 0x00000002U, (u32)tagAct_033, (u32)D_005F3938, 0x00000009U, 0x00000002U, (u32)start_center_tag,
    (u32)D_005F3948, 0x0000000AU, 0x00000002U, (u32)tagAct_044, (u32)D_005F3958, 0x00000005U, 0x00000002U,
    (u32)start_definition_list_tag, (u32)D_005F3960, 0x00000006U, 0x00000002U, (u32)end_definition_list_tag, (u32)D_005F3968,
    0x00000005U, 0x00000002U, (u32)start_term_tag, (u32)D_005F3970, 0x00000006U, 0x00000002U, (u32)lay_out_text_for_tag,
    (u32)D_005F3978, 0x00000005U, 0x00000002U, (u32)start_definition_tag, (u32)D_005F3980, 0x00000006U, 0x00000002U,
    (u32)lay_out_text_for_tag, (u32)D_005F3988, 0x00000007U, 0x00000005U, (u32)tagAct_133, (u32)D_005F3990,
    0x00000008U, 0x00000002U, (u32)end_form_tag, (u32)D_005F3998, 0x00000006U, 0x0000000CU, (u32)start_image_with_attributes_tag,
    (u32)D_005F39A0, 0x00000006U, 0x00000002U, (u32)start_image_tag, (u32)D_005F39A8, 0x00000005U, 0x00000002U,
    (u32)tagAct_047, (u32)D_005F39B0, 0x00000004U, 0x00000002U, (u32)start_paragraph_tag, (u32)D_005F39B8,
    0x00000005U, 0x00000002U, (u32)end_paragraph_tag, (u32)D_005F39C0, 0x00000004U, 0x00000002U, (u32)start_bold_tag,
    (u32)D_005F39C8, 0x00000005U, 0x00000002U, (u32)Html_TagEndB, (u32)D_005F39D0, 0x00000008U, 0x00000007U,
    (u32)tagAct_034, (u32)D_005F39D8, 0x00000009U, 0x00000008U, (u32)tagAct_037, (u32)D_005F39E8,
    0x00000009U, 0x00000002U, (u32)tagAct_203, (u32)D_005F39F8, 0x0000000AU, 0x00000002U, (u32)tagAct_201,
    (u32)D_005F3A08, 0x00000009U, 0x00000009U, (u32)start_option_with_attributes_tag, (u32)D_005F3A18, 0x00000009U, 0x00000002U,
    (u32)start_option_tag, (u32)D_005F3A28, 0x0000000AU, 0x00000002U, (u32)tagAct_202, (u32)D_005F3A38,
    0x00000005U, 0x00000002U, (u32)end_link_tag, (u32)D_005F3A40, 0x00000009U, 0x00000002U, (u32)tagAct_038,
    (u32)D_005F3A50, 0x0000000AU, 0x00000002U, (u32)tagAct_039, (u32)D_005F3A60, 0x00000004U, 0x00000002U,
    (u32)tagAct_038, (u32)D_005F3A68, 0x00000005U, 0x00000002U, (u32)tagAct_039, (u32)D_005F3A70,
    0x00000004U, 0x00000002U, (u32)tagAct_028, (u32)D_005F3A78, 0x00000005U, 0x00000002U, (u32)tagAct_029,
    (u32)D_005F3A80, 0x00000009U, 0x00000002U, (u32)start_bold_tag, (u32)D_005F3A90, 0x0000000AU, 0x00000002U,
    (u32)Html_TagEndB, (u32)D_005F3AA0, 0x00000005U, 0x00000002U, (u32)add_less_than_entity, (u32)D_005F3AA8,
    0x00000005U, 0x00000002U, (u32)add_greater_than_entity, (u32)D_005F3AB0, 0x00000007U, 0x00000002U, (u32)add_quote_entity,
    (u32)D_005F3AB8, 0x00000006U, 0x00000002U, (u32)add_ampersand_entity, (u32)D_005F3AC0, 0x00000007U, 0x00000002U,
    (u32)add_nbsp_entity, (u32)D_005F3AC8, 0x00000008U, 0x00000001U, (u32)tagAct_040, (u32)D_005F3AD0,
    0x00000004U, 0x00000002U, (u32)tagAct_042, (u32)D_005F3AD8, 0x00000004U, 0x00000002U, (u32)tagAct_042,
    (u32)D_005F3AE0, 0x00000004U, 0x00000002U, (u32)tagAct_042, (u32)D_005F3AE8, 0x00000004U, 0x00000002U,
    (u32)tagAct_042, (u32)D_005F3AF0, 0x00000004U, 0x00000002U, (u32)tagAct_042, (u32)D_005F3AF8,
    0x00000004U, 0x00000002U, (u32)tagAct_042, (u32)D_005F3B00, 0x00000006U, 0x00000002U,
    (u32)end_heading_tag, (u32)D_005F3B08, 0x00000006U, 0x00000002U, (u32)end_heading_tag, (u32)D_005F3B10,
    0x00000006U, 0x00000002U, (u32)end_heading_tag, (u32)D_005F3B18, 0x00000006U, 0x00000002U,
    (u32)end_heading_tag, (u32)D_005F3B20, 0x00000006U, 0x00000002U, (u32)end_heading_tag, (u32)D_005F3B28,
    0x00000006U, 0x00000002U, (u32)end_heading_tag, (u32)D_005F3B30, 0x00000005U, 0x00000002U,
    (u32)end_heading_tag, (u32)D_005F3B38, 0x00000009U, 0x00000001U, (u32)tagAct_210, (u32)D_005F3B48,
    0x00000006U, 0x00000002U, (u32)Html_TagPre, (u32)D_005F3B50, 0x00000007U, 0x00000002U,
    (u32)Html_TagEndPre, (u32)D_005F3B58, 0x00000005U, 0x00000014U, (u32)tagAct_604, (u32)D_005F3B60,
    0x00000007U, 0x00000002U, (u32)Html_TagEndDiv, (u32)D_005F3B68, 0x00000008U, 0x00000002U,
    (u32)tagAct_602, (u32)D_005F3B70, 0x00000009U, 0x00000002U, (u32)tagAct_033, (u32)D_005F3B80,
    0x00000006U, 0x00000002U, (u32)tagAct_603, (u32)D_005F3B88, 0x00000007U, 0x00000002U, (u32)tagAct_033,
    (u32)D_005F3B90, 0x00000008U, 0x00000015U, (u32)lay_out_text_for_tag, (u32)D_005F3B98, 0x00000007U, 0x00000016U,
    (u32)lay_out_text_for_tag, (u32)D_005F3BA0, 0x00000005U, 0x00000017U, (u32)tagAct_000, (u32)D_005F3BA8,
    0x00000007U, 0x00000002U, (u32)tagAct_701, (u32)D_005F3BB0, 0x00000006U, 0x00000018U, (u32)tagAct_710,
};

char D_005F3BC0[16] =
    "SHAPE\0\0\0"
    "COORDS";

char D_005F3BD0[16] =
    "HREF\0\0\0\0"
    "ALT";

u32 D_005E35D0[20] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)Html_TagAreaEnd, (u32)D_005F3BC0, 0x00000006U,
    0x00000018U, (u32)tagAct_711, (u32)D_005F3BC8, 0x00000007U, 0x00000018U, (u32)read_area_coords_attribute,
    (u32)D_005F3BD0, 0x00000005U, 0x00000018U, (u32)tagAct_713, (u32)D_005F3BD8, 0x00000004U, 0x00000018U,
    (u32)tagAct_714,
};

char D_005F3BE0[48] =
    "NAME\0\0\0\0"
    "</STYLE>\0\0\0\0\0\0\0\0"
    "</SCRIPT>\0\0\0\0\0\0\0"
    "ALIGN";

u32 D_005E3620[8] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_000, (u32)D_005F3BE0, 0x00000005U,
    0x00000017U, (u32)tagAct_700,
};

u32 D_005E3640[12] = {
    (u32)D_005F3840, 0x00000005U, 0x00000000U, (u32)tagAct_000, (u32)">", 0x00000002U,
    0x00000016U, (u32)discard_text_read, (u32)D_005F3BE8, 0x00000009U, 0x00000002U, (u32)discard_text_read,
};

u32 D_005E3670[12] = {
    (u32)D_005F3840, 0x00000005U, 0x00000000U, (u32)tagAct_000, (u32)">", 0x00000002U,
    0x00000015U, (u32)discard_text_read, (u32)D_005F3BF8, 0x0000000AU, 0x00000002U, (u32)discard_text_read,
};

u32 D_005E36A0[8] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)discard_text_read, (u32)D_005F3C08, 0x00000006U, 0x00000014U,
    (u32)Html_AttrDivAlign,
};

u32 D_005E36C0[4] = {
    (u32)">", 0x00000002U, 0x00000001U, (u32)start_html_tag,
};

u32 D_005E36D0[4] = {
    (u32)D_005F3B50, 0x00000007U, 0x00000002U, (u32)Html_TagEndPre,
};

char D_005F3C10[16] = "BORDERCOLOR";

char D_005F3C20[48] =
    "BORDER\0\0"
    "CELLPADDING\0\0\0\0\0"
    "CELLSPACING\0\0\0\0\0"
    "WIDTH";

char D_005F3C50[16] =
    "HEIGHT\0\0"
    "BGCOLOR";

char D_005F3C60[16] = "BACKGROUND";

u32 D_005E36E0[36] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_table_tag, (u32)D_005F3C10, 0x0000000CU, 0x0000000EU,
    (u32)read_table_bordercolor_attribute, (u32)D_005F3C20, 0x00000007U, 0x0000000EU, (u32)read_table_border_attribute, (u32)D_005F3C28,
    0x0000000CU, 0x0000000EU, (u32)read_table_cellpadding_attribute, (u32)D_005F3C38, 0x0000000CU, 0x0000000EU, (u32)read_table_cellspacing_attribute,
    (u32)D_005F3C48, 0x00000006U, 0x0000000EU, (u32)read_table_width_attribute, (u32)D_005F3C50, 0x00000007U, 0x0000000EU,
    (u32)read_table_height_attribute, (u32)D_005F3C58, 0x00000008U, 0x0000000EU, (u32)read_table_bgcolor_attribute, (u32)D_005F3C60,
    0x0000000BU, 0x0000000EU, (u32)tagAct_319,
};

char D_005F3C70[16] =
    "VALIGN\0\0"
    "ROWSPAN";

u32 D_005E3770[16] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_row_tag, (u32)D_005F3C08, 0x00000006U, 0x0000000FU,
    (u32)tagAct_321, (u32)D_005F3C70, 0x00000007U, 0x0000000FU, (u32)tagAct_322, (u32)D_005F3C58,
    0x00000008U, 0x0000000FU, (u32)read_row_bgcolor_attribute,
};

char D_005F3C80[16] =
    "COLSPAN\0"
    "NOWRAP";

u32 D_005E37B0[40] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_cell_tag, (u32)D_005F3C08, 0x00000006U, 0x00000010U,
    (u32)read_cell_align_attribute, (u32)D_005F3C70, 0x00000007U, 0x00000010U, (u32)read_cell_valign_attribute, (u32)D_005F3C48,
    0x00000006U, 0x00000010U, (u32)read_cell_width_attribute, (u32)D_005F3C50, 0x00000007U, 0x00000010U, (u32)read_cell_height_attribute,
    (u32)D_005F3C78, 0x00000008U, 0x00000010U, (u32)read_cell_rowspan_attribute, (u32)D_005F3C80, 0x00000008U, 0x00000010U,
    (u32)read_cell_colspan_attribute, (u32)D_005F3C58, 0x00000008U, 0x00000010U, (u32)read_cell_bgcolor_attribute, (u32)D_005F3C88,
    0x00000007U, 0x00000010U, (u32)read_cell_nowrap_attribute, (u32)D_005F3C60, 0x0000000BU, 0x00000010U, (u32)tagAct_3401,
};

u32 D_005E3850[40] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_cell_tag, (u32)D_005F3C08, 0x00000006U, 0x00000011U,
    (u32)read_cell_align_attribute, (u32)D_005F3C70, 0x00000007U, 0x00000011U, (u32)read_cell_valign_attribute, (u32)D_005F3C48,
    0x00000006U, 0x00000011U, (u32)read_cell_width_attribute, (u32)D_005F3C50, 0x00000007U, 0x00000011U, (u32)read_cell_height_attribute,
    (u32)D_005F3C78, 0x00000008U, 0x00000011U, (u32)read_cell_rowspan_attribute, (u32)D_005F3C80, 0x00000008U, 0x00000011U,
    (u32)read_cell_colspan_attribute, (u32)D_005F3C58, 0x00000008U, 0x00000011U, (u32)read_cell_bgcolor_attribute, (u32)D_005F3C88,
    0x00000007U, 0x00000011U, (u32)read_cell_nowrap_attribute, (u32)D_005F3C60, 0x0000000BU, 0x00000011U, (u32)tagAct_3401,
};

u32 D_005E38F0[8] = {
    (u32)">", 0x00000002U, 0x00000001U, (u32)tagAct_000, (u32)D_005F3BD0, 0x00000005U,
    0x00000003U, (u32)read_base_href_attribute,
};

char D_005F3C90[16] = "HTTP-EQUIV";

char D_005F3CA0[16] =
    "CONTENT\0"
    "URL";

u32 D_005E3910[16] = {
    (u32)">", 0x00000002U, 0x00000001U, (u32)finish_meta_tag, (u32)D_005F3C90, 0x0000000BU, 0x0000000DU,
    (u32)read_meta_http_equiv_attribute, (u32)D_005F3CA0, 0x00000008U, 0x0000000DU, (u32)read_meta_content_attribute, (u32)D_005F3CA8,
    0x00000004U, 0x0000000DU, (u32)tagAct_304,
};

char D_005F3CB0[16] =
    "TEXT\0\0\0\0"
    "LINK";

u32 D_005E3950[20] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_120, (u32)D_005F3C58, 0x00000008U, 0x00000004U,
    (u32)tagAct_121, (u32)D_005F3C60, 0x0000000BU, 0x00000004U, (u32)tagAct_122, (u32)D_005F3CB0,
    0x00000005U, 0x00000004U, (u32)tagAct_123, (u32)D_005F3CB8, 0x00000005U, 0x00000004U, (u32)tagAct_124,
};

char D_005F3CC0[16] =
    "ACTION\0\0"
    "METHOD";

u32 D_005E39A0[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_form_tag, (u32)D_005F3CC0, 0x00000007U, 0x00000005U,
    (u32)tagAct_130, (u32)D_005F3CC8, 0x00000007U, 0x00000005U, (u32)read_form_method_attribute,
};

char D_005F3CD0[16] =
    "COLOR\0\0\0"
    "SIZE";

u32 D_005E39D0[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_font_tag, (u32)D_005F3CD0, 0x00000006U, 0x00000006U,
    (u32)tagAct_191, (u32)D_005F3CD8, 0x00000005U, 0x00000006U, (u32)tagAct_192,
};

char D_005F3CE0[16] =
    "TYPE\0\0\0\0"
    "VALUE";

char D_005F3CF0[16] = "MAXLENGTH";

char D_005F3D00[16] =
    "CHECKED\0"
    "SRC";

u32 D_005E3A00[44] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_140, (u32)D_005F3CE0, 0x00000005U,
    0x00000007U, (u32)tagAct_141, (u32)D_005F3BE0, 0x00000005U, 0x00000007U, (u32)tagAct_142,
    (u32)D_005F3CE8, 0x00000006U, 0x00000007U, (u32)read_input_value_attribute, (u32)D_005F3CD8, 0x00000005U, 0x00000007U,
    (u32)tagAct_144, (u32)D_005F3CF0, 0x0000000AU, 0x00000007U, (u32)read_input_maxlength_attribute, (u32)D_005F3D00,
    0x00000008U, 0x00000007U, (u32)read_input_checked_attribute, (u32)D_005F3D08, 0x00000004U, 0x00000007U,
    (u32)tagAct_1401, (u32)D_005F3C48, 0x00000006U, 0x00000007U, (u32)tagAct_1402, (u32)D_005F3C50,
    0x00000007U, 0x00000007U, (u32)tagAct_1403, (u32)D_005F3BD8, 0x00000004U, 0x00000007U, (u32)read_input_alt_attribute,
};

u32 D_005E3AB0[8] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_200, (u32)D_005F3BE0, 0x00000005U, 0x00000008U,
    (u32)tagAct_150,
};

char D_005F3D10[16] = "SELECTED";

u32 D_005E3AD0[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)discard_text_read, (u32)D_005F3CE8, 0x00000006U, 0x00000009U,
    (u32)tagAct_160, (u32)D_005F3D10, 0x00000009U, 0x00000009U, (u32)Html_AttrOptionSelected,
};

u32 D_005E3B00[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)finish_rule_tag, (u32)D_005F3CD8, 0x00000005U, 0x0000000AU,
    (u32)read_rule_size_attribute, (u32)D_005F3C48, 0x00000006U, 0x0000000AU, (u32)tagAct_182,
};

u32 D_005E3B30[12] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_170, (u32)D_005F3BD0, 0x00000005U, 0x0000000BU,
    (u32)read_link_href_attribute, (u32)D_005F3BE0, 0x00000005U, 0x0000000BU, (u32)tagAct_172,
};

char D_005F3D20[] = "USEMAP";

u32 D_005E3B60[24] = {
    (u32)">", 0x00000002U, 0x00000002U, (u32)tagAct_103, (u32)D_005F3D08, 0x00000004U,
    0x0000000CU, (u32)tagAct_100, (u32)D_005F3C48, 0x00000006U, 0x0000000CU, (u32)tagAct_101,
    (u32)D_005F3C50, 0x00000007U, 0x0000000CU, (u32)tagAct_102, (u32)D_005F3BD8, 0x00000004U, 0x0000000CU,
    (u32)read_image_alt_attribute, (u32)D_005F3D20, 0x00000007U, 0x0000000CU, (u32)tagAct_106,
};

HtmlTagSet gHtmlModeTags[25] = {
    { (HtmlTag *)D_005E2FC0, 12, 0 },
    { (HtmlTag *)D_005E2FC0, 12, 0 },
    { (HtmlTag *)D_005E3080, 85, 1 },
    { (HtmlTag *)D_005E38F0, 2, 0 },
    { (HtmlTag *)D_005E3950, 5, 0 },
    { (HtmlTag *)D_005E39A0, 3, 0 },
    { (HtmlTag *)D_005E39D0, 3, 0 },
    { (HtmlTag *)D_005E3A00, 11, 0 },
    { (HtmlTag *)D_005E3AB0, 2, 0 },
    { (HtmlTag *)D_005E3AD0, 3, 0 },
    { (HtmlTag *)D_005E3B00, 3, 0 },
    { (HtmlTag *)D_005E3B30, 3, 0 },
    { (HtmlTag *)D_005E3B60, 6, 0 },
    { (HtmlTag *)D_005E3910, 4, 0 },
    { (HtmlTag *)D_005E36E0, 9, 0 },
    { (HtmlTag *)D_005E3770, 4, 0 },
    { (HtmlTag *)D_005E37B0, 10, 0 },
    { (HtmlTag *)D_005E3850, 10, 0 },
    { (HtmlTag *)D_005E36D0, 1, 2 },
    { (HtmlTag *)D_005E36C0, 1, 0 },
    { (HtmlTag *)D_005E36A0, 2, 0 },
    { (HtmlTag *)D_005E3670, 3, 0 },
    { (HtmlTag *)D_005E3640, 3, 0 },
    { (HtmlTag *)D_005E3620, 2, 0 },
    { (HtmlTag *)D_005E35D0, 5, 0 },
};
#endif

char gStrSemicolon[16] = ";";

char gStrFlagPass[16] = "MMBB-FLAG-PASS";

char gStrFlagPassEnd[24] = "<!--/MMBB-FLAG-PASS-->";

char gStrCommentEnd[] = "-->";

char gStrGameStyle[16] = "<GAME-STYLE>";
