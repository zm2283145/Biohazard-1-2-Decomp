/* BOTH GAMES | offline mode > single_messages.c */
/* Debug labels for offline play and the format strings on the results screen. */
#include "common.h"

char gSingleStarsMsg[] = "***";
char D_0083B118[] = "RO %d";
char D_0083B188[] = "S- %d";

#ifdef VERSION_F2
char gResultsNumberSpaceFmt[] = "%d ";
char gResultsNamePercentFullWidthFmt[] = "%s    %3d\x81\x93";
char gResultsNamePercentFmt[] = "%s    %3d%%";
#else
char D_0083B5E8[] = "RESULTPOINT";
char D_0083B6F8[] = "/";
char D_0083B710[] = "%d";
#endif
