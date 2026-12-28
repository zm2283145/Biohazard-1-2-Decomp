// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin -fdata-sections
/* BOTH GAMES | libraries > open source > newlib > locale.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/locale.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "libc/newlib_reent.h"
#include "cri/string_2.h"
#include "libc/newlib_locale.h"

char empty_locale[] = "";

char D_00219588[] = ".";

char C_locale[] = "C";

char D_00219548[] = "C";

/* The C locale: a point for decimals, no separators or currency, 127 (CHAR_MAX) for "not stated". */
struct lconv lconv = {
    D_00219588, empty_locale, empty_locale, empty_locale, empty_locale,
    empty_locale, empty_locale, empty_locale, empty_locale, empty_locale,
    127, 127, 127, 127, 127, 127, 127, 127,
};

// src: DW4 src/newlib/locale.c _setlocale_r
char *_setlocale_r(struct _reent *ptr, int category, const char *locale) {
    if (locale) {
        if (strcmp(locale, C_locale) && strcmp(locale, empty_locale)) {
            return 0;
        }
        ptr->_current_category = category;
        ptr->_current_locale = locale;
    }
    return C_locale;
}


// src: DW4 src/newlib/locale.c _localeconv_r
struct lconv *_localeconv_r(struct _reent *ptr) {
    return &lconv;
}


// src: DW4 src/newlib/locale.c setlocale
char *setlocale(int category, const char *locale) {
    return _setlocale_r(_REENT, category, locale);
}


// src: DW4 src/newlib/locale.c localeconv
struct lconv *localeconv(void) {
    return _localeconv_r(_REENT);
}
