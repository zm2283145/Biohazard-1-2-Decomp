/* BOTH GAMES | online > lobby > web pages > html tags > link_and_image_tags.c */
/* NETWK.BIN: the tags of links and pictures: <A>, <IMG>, <MAP> and <AREA>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z74.c, src/lobby/f/lb_s16.c, src/lobby/f/lb_z140.c, src/lobby/f/lb_s09.c,
   src/lobby/f/lb_z94.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_image_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#define gToUpper gAreaToUpper

#include "capcom/common_9.h"
#include "capcom/html.h"

void get_tag_in_parameter(u8 **cur, char *buf, s32 size);
void *memset(void *dst, s32 c, u32 n);
s32 strcmp(const char *a, const char *b);
extern char gHtmlShapeRect[];
void tagoutprintf3(u8 *text);
char *strcpy(char *dst, const char *src);
void Set_AnchorName(char *name);

/* <IMG>: laid out at once */
// src: MH2 0x00745830
// src: MH1 0x005FE5A0
s32 tagAct_105(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    Init_Image();
    Layout_Image();
    return 0;
}

/* <IMG ...>'s ">": the image is laid out */
// src: MH2 0x007459B0
s32 Html_TagImgEnd(u8 **cur, u8 *text) {
    Layout_Image();
    return 0;
}

/* <MAP NAME=...> */
// src: MH1 0x005FE740
s32 tagAct_700(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->mapName, HTML_ATTR_MAX);
    return 0;
}

/* </MAP>: clears the name. */
// src: MH1 0x005FE770
s32 tagAct_701(u8 **cur, u8 *text) {
    memset(gHtml->mapName, 0, sizeof(gHtml->mapName));
    return 0;
}

/* <AREA ...>'s ">": a rectangle is added to the map. */
// src: MH2 0x00745D50
s32 Html_TagAreaEnd(u8 **cur, u8 *text) {
    s32 i;

    for (i = 0; i < 16; i++) {
        gHtml->area.shape[i] = gToUpper[(u8)gHtml->area.shape[i]];
    }
    if (strcmp(gHtml->area.shape, gHtmlShapeRect) == 0) {
        Layout_MapArea();
    }
    return 0;
}

/* <A ...>: puts out the text before the link. */
// src: MH1 0x005FF200
s32 tagAct_031(u8 **cur, u8 *text) {
    gHtml->link = HTML_LINK_NONE;
    tagoutprintf3(text);
    return 0;
}

/* <A HREF=...>: a place in this page when it starts with "#", else another page. */
// src: MH1 0x005FF230
s32 tagAct_171(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if ((u8)buf[0] == '#') {
        gHtml->link = HTML_LINK_LOCAL;
        strcpy(gHtml->anchor, buf);
    } else {
        gHtml->link = HTML_LINK_URL;
        strcpy(gHtml->href, buf);
    }
    return 0;
}

/* <A NAME=...>: marks a place in the page that links can go to. */
// src: MH1 0x005FF2B0
s32 tagAct_172(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->link = HTML_LINK_NAME;
    Set_AnchorName(buf);
    return 0;
}

/* Clears <IMG>'s attributes: 30 by 30 dots until WIDTH and HEIGHT say otherwise. */
// src: MH1 0x00603E30
void Init_Image(void) {
    gHtml->imgWidth = gHtml->imgHeight = 30;
    memset(gHtml->imgSrc, 0, sizeof(gHtml->imgSrc));
    memset(gHtml->imgAlt, 0, sizeof(gHtml->imgAlt));
    memset(gHtml->imgUsemap, 0, sizeof(gHtml->imgUsemap));
}
