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
