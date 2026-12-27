/* PAL File 2's table of one signed byte for each number, one row for each language. */
#include "common.h"
#include "options.h"

extern s8 *gLanguageByteTables[];

/* The byte of entry n in the player's language. */
s32 get_language_byte(s32 n) {
    return gLanguageByteTables[gOptions.language][n];
}
