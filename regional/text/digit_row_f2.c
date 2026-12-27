/* A row of digits as text, with the chosen one in another colour. US and PAL File 2 have it; nothing calls it. */
#include "common.h"

#ifdef VERSION_F2_US
extern char gDecimalFormat[];       /* "%d", which this shares with the function before it */
#else
#define gDecimalFormat "%d"
#endif

/* Writes "[ 1 2 A ]" to out for count values: 10 and up become letters, and entry `chosen` is in colour 1. */
void write_digit_row(char *out, s16 *values, s32 chosen, s32 count) {
    char spaced[0x10];
    char digit[0x10];
    s32 value;
    s32 i;

    strcpy(out, "<c7>[ ");
    for (i = 0; i < count; i++) {
        if (i == chosen) {
            strcat(out, "<c1>");
        } else {
            strcat(out, "<c7>");
        }
        value = *values++;
        if (value >= 10) {
            sprintf(digit, "%c", value + 'A' - 10);
        } else {
            sprintf(digit, gDecimalFormat, value);
        }
        strcat(digit, " ");
        strcpy(spaced, digit);
        strcat(out, spaced);
    }
    strcat(out, "<c7>]");
}
