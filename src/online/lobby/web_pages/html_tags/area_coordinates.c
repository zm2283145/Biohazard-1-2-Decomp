/* BOTH GAMES | online > lobby > web pages > html tags > area_coordinates.c */
/* NETWK.BIN: a browser tag whose value is four numbers separated by commas (the corners of an area on the page). */
#define gTagParser D_0023C0A8

#include "common.h"
#include "tag_parser.h"

void get_tag_in_parameter();

#define AREA_VALUE_LEN 256      /* the longest value it reads */

/* match: the file builds only at optimisation level 4, and only with the four reading loops written out one after the
   other (a loop over the four numbers gives 47 instructions instead of 117). */
#pragma optimization_level 4

/* Reads the tag's value, four decimal numbers separated by commas (such as "10,20,110,60"), into the parser's four area
   numbers, storing each as its digits come in; stops, leaving the rest unread, where the value ends early. Capcom's
   function table lists the tag HREF beside this function, but the code reads coordinates, so it may serve the
   coordinates of an area (unknowns.tsv). It always returns 0.
   Both games. */
s32 read_area_coords_attribute(char *tag) {
    u8 value[0x110];      /* match: the frame holds 272 bytes, though only 256 are filled */
    s32 i;
    u16 n;

    get_tag_in_parameter(tag, (char *)value, AREA_VALUE_LEN);
    i = 0;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gTagParser->areaCoords[0] = n;
            n *= 10;
        }
        i++;
    }
    if (value[i] == 0) {
        return 0;
    }
    i++;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gTagParser->areaCoords[1] = n;
            n *= 10;
        }
        i++;
    }
    if (value[i] == 0) {
        return 0;
    }
    i++;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gTagParser->areaCoords[2] = n;
            n *= 10;
        }
        i++;
    }
    if (value[i] == 0) {
        return 0;
    }
    i++;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gTagParser->areaCoords[3] = n;
            n *= 10;
        }
        i++;
    }
    return 0;
}
