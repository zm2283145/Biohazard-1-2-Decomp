/* BOTH GAMES | online > lobby > web pages > html tags > area_coordinates.c */
/* NETWK.BIN: a browser tag whose value is four numbers separated by commas. */
#include "common.h"

extern u8 *D_0023C0A8;

void get_tag_in_parameter(char *tag, char *value, s32 size);

#pragma optimization_level 4

/* Reads the tag's four numbers into the parser's work at 0x1538; gives up where the value ends early. */
s32 func_0057F3F0(char *tag) {
    u8 value[0x110];      /* match: the frame holds 0x110 bytes, though only 0x100 are filled */
    s32 i;
    u16 n;

    get_tag_in_parameter(tag, (char *)value, 0x100);
    i = 0;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            *(u16 *)(D_0023C0A8 + 0x1538) = n;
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
            *(u16 *)(D_0023C0A8 + 0x153A) = n;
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
            *(u16 *)(D_0023C0A8 + 0x153C) = n;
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
            *(u16 *)(D_0023C0A8 + 0x153E) = n;
            n *= 10;
        }
        i++;
    }
    return 0;
}
