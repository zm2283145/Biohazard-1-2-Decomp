/* FILE 2 ONLY | game > partner ai > partner_zone_tables_f2.c */
/* File 2 offline mode partner AI travel-weight and results parameter tables. */

#include "common.h"

s8 D_00838D60[32] = {
    1, 2, 3, 1, 1, 2, 4, 2, 2, 3, 6, 3,
    2, 4, 6, 5, 4, 7, 10, 4, 4, 7, 10, 5,
    4, 6, 15, 5, 0, 0, 0, 0,
};

char gResultsTimeFmt[24] = "%s %c  %02d:%02d:%02d";

char gResultsNumberPaddedFmt[16] = "%1d       ";

char gResultsPointsFmt[16] = "%8d pts.";

char gResultsSpaceStr[16] = " ";
