/* PAL FILE 2 | engine > starting up > boot_arguments_pal_f2.c */
/* What the program that started PAL File 2 passed on: its first arguments, kept as text. A language letter and a
   refresh rate digit answer the two setup screens, so a restarted game does not ask again. */
#include "common.h"

extern char gBootArguments[3][64];
extern char gBootRefreshRate[64];       /* gBootArguments[1] */
extern char gBootLanguage[64];          /* gBootArguments[2] */

/* Returns the language's number from its letter, or -1 when none was passed. */
s32 get_boot_language(void) {
    switch (gBootLanguage[0]) {
    case 'e':
        return 1;
    case 'f':
        return 2;
    case 'g':
        return 3;
    case 'i':
        return 4;
    case 's':
        return 5;
    }
    return -1;
}

/* Returns 0 or 1 as passed for the refresh rate, or -1 when none was. */
s32 get_boot_refresh_rate(void) {
    switch (gBootRefreshRate[0]) {
    case '0':
        return 0;
    case '1':
        return 1;
    }
    return -1;
}

/* Forgets the arguments. */
void clear_boot_arguments(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        gBootArguments[i][0] = 0;
    }
}
