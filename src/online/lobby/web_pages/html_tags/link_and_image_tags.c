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
#include "html_tag_handlers.h"

void *memset(void *dst, s32 c, u32 n);
s32 strcmp(const char *a, const char *b);
extern char gHtmlShapeRect[];
char *strcpy(char *dst, const char *src);
void Set_AnchorName(char *name);

/* <IMG>: laid out at once
   Both games. */
// src: MH2 0x00745830
// src: MH1 0x005FE5A0
s32 start_image_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    reset_image_record();
    Layout_Image();
    return 0;
}

/* <IMG ...>'s ">": the image is laid out
   File 1 only. */
// src: MH2 0x007459B0
s32 Html_TagImgEnd(u8 **cur, u8 *text) {
    Layout_Image();
    return 0;
}

/* <MAP NAME=...>
   Both games. */
// src: MH1 0x005FE740
s32 start_map_tag(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->mapName, HTML_ATTR_MAX);
    return 0;
}

/* </MAP>: clears the name.
   Both games. */
// src: MH1 0x005FE770
s32 end_map_tag(u8 **cur, u8 *text) {
    memset(gHtml->mapName, 0, sizeof(gHtml->mapName));
    return 0;
}

/* <AREA ...>'s ">": a rectangle is added to the map.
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

/* <A ...>: puts out the text before the link.
   Both games. */
// src: MH1 0x005FF200
s32 start_link_tag(u8 **cur, u8 *text) {
    gHtml->link = HTML_LINK_NONE;
    lay_out_text(text);
    return 0;
}

/* <A HREF=...>: a place in this page when it starts with "#", else another page.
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

/* <A NAME=...>: marks a place in the page that links can go to.
   Both games. */
// src: MH1 0x005FF2B0
s32 read_link_name_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->link = HTML_LINK_NAME;
    Set_AnchorName(buf);
    return 0;
}

/* Clears <IMG>'s attributes: 30 by 30 dots until WIDTH and HEIGHT say otherwise.
   Both games. */
// src: MH1 0x00603E30
void reset_image_record(void) {
    gHtml->imgWidth = gHtml->imgHeight = 30;
    memset(gHtml->imgSrc, 0, sizeof(gHtml->imgSrc));
    memset(gHtml->imgAlt, 0, sizeof(gHtml->imgAlt));
    memset(gHtml->imgUsemap, 0, sizeof(gHtml->imgUsemap));
}

/* <IMG ...>: ends the text before the image and clears the image's attributes.
   Both games. */
s32 start_image_with_attributes_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    reset_image_record();
    return 0;
}

/* <IMG SRC=...>: keeps the name of the image.
   Both games. */
s32 read_image_src_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgSrc, sizeof(gHtml->imgSrc));
    return 0;
}

/* <IMG WIDTH=...>: keeps the width the image is drawn at.
   Both games. */
s32 read_image_width_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->imgWidth = get_numeric_parameter2(value);
    return 0;
}

/* <IMG HEIGHT=...>: keeps the height the image is drawn at.
   Both games. */
s32 read_image_height_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->imgHeight = get_numeric_parameter2(value);
    return 0;
}

/* <IMG USEMAP=...>: keeps the name of the image map the image uses.
   Both games. */
s32 read_image_usemap_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgUsemap, sizeof(gHtml->imgUsemap));
    return 0;
}

/* <AREA ...>: clears the area's attributes before they are read.
   Both games. */
s32 start_area_tag(void) {
    memset(&gHtml->area, 0, sizeof(gHtml->area));
    return 0;
}

/* <AREA SHAPE=...>: keeps the shape of the clickable area.
   Both games. */
s32 read_area_shape_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.shape, sizeof(gHtml->area.shape));
    return 0;
}

/* <AREA HREF=...>: keeps the address the area leads to.
   Both games. */
s32 read_area_href_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.href, sizeof(gHtml->area.href));
    return 0;
}
