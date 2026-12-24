/* BOTH GAMES | include > html_math.h */
/* The one small helper the page layout files share. */
#ifndef HTML_MATH_H
#define HTML_MATH_H

#include "capcom/html.h"

/* Raises *dst to value when value is larger: how the layout keeps the widest and tallest it has seen.
   Both games. */
static inline void Html_MaxU16(u16 *dst, s32 value) {
    if (*dst < value) {
        *dst = value;
    }
}

#endif
