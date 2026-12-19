/* BOTH GAMES | online > lobby > web pages > loading and cache > address_schemes.c */
/* NETWK.BIN: the scheme an address starts with (http, file and so on).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_url.c. */
#include "capcom/common_9.h"
#include "netwk_browser.h"

extern char *D_0023B5F8[2];         /* "javascript:" */
u32 strlen(const char *s);
s32 strncmp(const char *a, const char *b, u32 n);
void BsUrlCopy_SS(char *dst, char *src);
extern char *UrlSchemeList[];       /* "file://", "http://", "https://", "memory://", "lbs://", "afs://" */

/* Puts the letters A to Z of p in lower case.
   Both games. */
// src: MH1 0x005E91C0
void _my_tolower(char *p) {
    while (*p != 0) {
        if (*p >= 'A' && *p <= 'Z') {
            *p += 0x20;
        }
        p++;
    }
}

/* The place in D_0023B5F8 of the scheme that url starts with, in any case; -1 for none of them.
   Both games. */
s32 Url_SpecialScheme(char *url) {
    s32 i = 0;
    char **p = D_0023B5F8;

    BsUrlCopy_SS((char *)D_0023C08C->urlLower, url);
    _my_tolower((char *)D_0023C08C->urlLower);
    while (*p != 0) {
        if (strncmp((char *)D_0023C08C->urlLower, *p, strlen(*p)) == 0) {
            break;
        }
        p++;
        i++;
    }
    if (*p != 0) {
        return i;
    }
    return -1;
}

/* The place in list, which a null pointer ends, of the string that url starts with; -1 for none of them.
   Both games. */
s32 bs_url_cmp_list(char **list, char *url) {
    s32 i;

    for (i = 0; *list != 0; list++, i++) {
        if (strncmp(url, *list, strlen(*list)) == 0) {
            break;
        }
    }
    if (*list != 0) {
        return i;
    }
    return -1;
}

/* BsUrlSchemeGet: lobby web browser, URL scheme get.
   url's scheme: 1 to 6 in UrlSchemeList's order, 0 for a relative address.
   Both games. */
// src: MH1 0x005E9350
s32 BsUrlSchemeGet(char *url) {
    return (u8)(bs_url_cmp_list(UrlSchemeList, url) + 1);
}
