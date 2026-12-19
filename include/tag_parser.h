#ifndef TAG_PARSER_H
#define TAG_PARSER_H

#include "common.h"

/* The work of the browser's tag parser (the HTML reader in web_pages/html_tags and page_layout). Most files still see
   it as bytes (D_0023C0A8 as u8 *); the files that include this see it through this struct. */
typedef struct TagParserWork {
    u8 unk0[4];
    s32 len;                    /* 0x004: how many bytes of text it has buffered (tagoutprintf2) */
    u8 unk8[0x1538 - 8];
    u16 areaCoords[4];          /* 0x1538: the four numbers of an area's coordinates (read_area_coords_attribute) */
} TagParserWork;

extern TagParserWork *gTagParser;

#endif
