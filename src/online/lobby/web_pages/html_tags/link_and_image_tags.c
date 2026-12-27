/* BOTH GAMES | online > lobby > web pages > html tags > link_and_image_tags.c */
/* NETWK.BIN: the tags of links and pictures: <A>, <IMG>, <MAP> and <AREA>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z74.c, src/lobby/f/lb_s16.c, src/lobby/f/lb_z140.c, src/lobby/f/lb_s09.c,
   src/lobby/f/lb_z94.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_image_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */

#define gToUpper gAreaToUpper

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "netwk_lobby_screens.h"
#include "link_and_image_tags_decls.h"

u8 gAreaToUpper[256] = {
    0,    1,    2,    3,    4,    5,    6,    7,    8,    9,    0x20, 0x0B, 0x0C, 0x20, 0x0E, 0x0F, 0x10, 0x11, 0x12,
    0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
    0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B,
    0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E,
    0x5F, 0x60, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51,
    0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83, 0x84,
    0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA,
    0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD,
    0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD0,
    0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xE1, 0xE2, 0xE3,
    0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6,
    0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF,
};

/* <IMG>: laid out at once
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00745830
// src: MH1 0x005FE5A0
s32 start_image_tag(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    reset_image_record();
    Layout_Image();
    return 0;
}

/* tagAct_103: web page, handle HTML tag 103.
   <IMG ...>'s ">": the image is laid out
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x007459B0
s32 tagAct_103(u8 **cur, u8 *text) {
    Layout_Image();
    return 0;
}

/* tagAct_700: web page, handle HTML tag 700.
   <MAP NAME=...>
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FE740
s32 tagAct_700(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->mapName, HTML_ATTR_MAX);
    return 0;
}

/* tagAct_701: web page, handle HTML tag 701.
   </MAP>: clears the name.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FE770
s32 tagAct_701(u8 **cur, u8 *text) {
    memset(gHtml->mapName, 0, sizeof(gHtml->mapName));
    return 0;
}

/* <AREA ...>'s ">": a rectangle is added to the map.
   File 1 JP/US + File 2 only.
   Both games. */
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

/* tagAct_031: web page, handle HTML tag 031.
   <A ...>: puts out the text before the link.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FF200
s32 tagAct_031(u8 **cur, u8 *text) {
    gHtml->link = HTML_LINK_NONE;
    tagoutprintf3(text);
    return 0;
}

/* <A HREF=...>: a place in this page when it starts with "#", else another page.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FF230
s32 read_link_href_attribute(u8 **cur, u8 *text) {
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

/* tagAct_172: web page, handle HTML tag 172.
   <A NAME=...>: marks a place in the page that links can go to.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FF2B0
s32 tagAct_172(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->link = HTML_LINK_NAME;
    Set_AnchorName(buf);
    return 0;
}

/* Clears <IMG>'s attributes: 30 by 30 dots until WIDTH and HEIGHT say otherwise.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00603E30
void reset_image_record(void) {
    gHtml->imgWidth = gHtml->imgHeight = 30;
    memset(gHtml->imgSrc, 0, sizeof(gHtml->imgSrc));
    memset(gHtml->imgAlt, 0, sizeof(gHtml->imgAlt));
    memset(gHtml->imgUsemap, 0, sizeof(gHtml->imgUsemap));
}

/* <IMG ...>: ends the text before the image and clears the image's attributes.
   File 1 JP/US + File 2 only.
   Both games. */
s32 start_image_with_attributes_tag(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    reset_image_record();
    return 0;
}

/* tagAct_100: web page, handle HTML tag 100.
   <IMG SRC=...>: keeps the name of the image.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_100(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgSrc, sizeof(gHtml->imgSrc));
    return 0;
}

/* tagAct_101: web page, handle HTML tag 101.
   <IMG WIDTH=...>: keeps the width the image is drawn at.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_101(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->imgWidth = get_numeric_parameter2(value);
    return 0;
}

/* tagAct_102: web page, handle HTML tag 102.
   <IMG HEIGHT=...>: keeps the height the image is drawn at.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_102(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->imgHeight = get_numeric_parameter2(value);
    return 0;
}

/* tagAct_106: web page, handle HTML tag 106.
   <IMG USEMAP=...>: keeps the name of the image map the image uses.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_106(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgUsemap, sizeof(gHtml->imgUsemap));
    return 0;
}

/* tagAct_710: web page, handle HTML tag 710.
   <AREA ...>: clears the area's attributes before they are read.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_710(void) {
    memset(&gHtml->area, 0, sizeof(gHtml->area));
    return 0;
}

/* tagAct_711: web page, handle HTML tag 711.
   <AREA SHAPE=...>: keeps the shape of the clickable area.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_711(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.shape, sizeof(gHtml->area.shape));
    return 0;
}

/* tagAct_713: web page, handle HTML tag 713.
   <AREA HREF=...>: keeps the address the area leads to.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_713(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.href, sizeof(gHtml->area.href));
    return 0;
}
