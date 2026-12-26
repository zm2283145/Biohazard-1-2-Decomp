/* BOTH GAMES | online > lobby > web pages > loading and cache > addresses.c */
/* NETWK.BIN: the addresses of pages: splitting, comparing and joining them.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c. */

/* BsUrlSet (Capcom's name) keeps Monster Hunter 2's name here: its callers in browser_steps declare it with other
   argument types (they pass the browser work's urlWork block, not a BrowserWork). */
#define Browser_SetUrl BsUrlSet

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "open_source_newlib_decls.h"
#include "addresses_decls.h"

s32 strncmp(const char *a, const char *b, u32 n);
void Url_ClearBase(void);

/* match: the URL helpers are static in this file, as in the game, so that their callers keep values in temporary
 * registers across the calls. */
char *Url_ResolveRelative(char *base, char *url, s32 isBase);
static char *bs_url_path();
u32 strlen(const char *s);
static char *bs_url_extension(char *start, char *end);

/* Compares two URLs, as strncmp over a URL's length.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00730A90
// src: MH1 0x005E8890
s32 BsUrlCompare_SS(const char *url, const char *other) {
    return strncmp(url, other, BROWSER_URL_LEN);
}

/* Copies a URL, cut to BROWSER_URL_LEN - 1 characters and always
 * terminated.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x00730AA0
// src: MH1 0x005E88A0
void BsUrlCopy_SS(char *dst, const char *src) {
    strncpy(dst, src, BROWSER_URL_LEN - 1);
    dst[BROWSER_URL_LEN - 1] = 0;
}

/* Points work's URL at url (its callers pass gBrowserWork).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00730AD0
void Browser_SetUrl(BrowserWork *w, char *url) {
    w->url = url;
}

/* BsUrlBaseSet: lobby web browser, URL base set.
   Sets the base address that relative links are read against.
   File 1 JP/US + File 2 only.
   Both games. */
void BsUrlBaseSet(char *url) {
    Url_ClearBase();
    BsUrlCopy_SS((char *)gBrowserWork->baseUrl, url);
}

/* Clears the base address.
   File 1 JP/US + File 2 only.
   Both games. */
void Url_ClearBase(void) {
    memset(gBrowserWork->baseUrl, 0, 0x100);
}

/* Returns the end of a URL's path: its '?', its '#' or its end.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00730B40
// src: MH1 0x005E8940
static char *bs_url_end(char *pos) {
    while (*pos != 0 && *pos != '?' && *pos != '#') {
        pos++;
    }
    return pos;
}

/* Returns the last '/' before end, or NULL when there is none from start on.
   File 1 JP/US + File 2 only.
   Both games. */
static char *Url_FindLastSlash(char *start, char *end) {
    while (*--end != '/') {
        if (end <= start) {
            return 0;
        }
    }
    return end;
}

/* Returns the first '/' from p up to end, or NULL.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00730D60
// src: MH1 0x005E8B50
static char *bs_url_slash(char *pos, char *end) {
    for (; pos < end; pos++) {
        if (*pos == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Returns the first "//" in url up to end, or NULL.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00730DB0
// src: MH1 0x005E8BA0
static char *bs_url_slash_slash(char *pos, char *end) {
    for (; pos + 1 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Returns the first "/./" in url up to end, or NULL.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00730E10
// src: MH1 0x005E8C00
static char *bs_url_dot_slash(char *pos, char *end) {
    for (; pos + 2 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '.' && pos[2] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Returns the first "/../" in url up to end, or NULL.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00730E80
// src: MH1 0x005E8C70
static char *bs_url_dot_dot_slash(char *pos, char *end) {
    for (; pos + 3 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '.' && pos[2] == '.' && pos[3] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* BsUrlParse: lobby web browser, URL parse.
 * Resolves url in place against base, or against the page's
 * base URL when base is NULL or empty: made absolute, "//" collapsed,
 * "/../" and "/./" removed (for other schemes than http, leading "../"
 * are kept). NULL for "javascript:" links and bad URLs.
 * File 1 JP/US + File 2 only.
 * Both games. */
char *BsUrlParse(char *base, char *url)
{
    char *pos;
    char *end;

    if (Url_FindScheme(url) != -1) {
        return NULL;
    }
    if (base == NULL || *base == 0) {
        base = gStrHttpRoot;
    }
    if ((pos = Url_ResolveRelative(base, (char *)gBrowserWork->baseUrl, 1)) == NULL) {
        return NULL;
    }
    url = Url_ResolveRelative(pos, url, 0);
    if (url == NULL) {
        return NULL;
    }
    end = bs_url_end(url);
    /* base is the path from here on */
    base = bs_url_path(url, end);
    if (base == NULL) {
        return NULL;
    }
    while ((pos = bs_url_slash_slash(base, end)) != NULL) {
        memmove(pos, pos + 1, strlen(pos + 1) + 1);
        end = bs_url_end(base);
    }
    switch ((u8)BsUrlSchemeGet(url)) {
    case URL_HTTP:
        while ((pos = bs_url_dot_dot_slash(base, end)) != NULL) {
            if (pos != base) {
                break;
            }
            memmove(pos, pos + 3, strlen(pos + 3) + 1);
            end = bs_url_end(base);
        }
        while ((pos = bs_url_dot_dot_slash(base, end)) != NULL) {
            end = Url_FindLastSlash(base, pos - 1);
            if (end == NULL) {
                return NULL;
            }
            memmove(end, pos + 3, strlen(pos + 3) + 1);
            end = bs_url_end(base);
        }
        break;
    default:
        while ((pos = bs_url_dot_dot_slash(base, end)) != NULL) {
            if (pos != base) {
                end = Url_FindLastSlash(base, pos - 1);
                if (end == NULL) {
                    return NULL;
                }
                memmove(end, pos + 3, strlen(pos + 3) + 1);
            } else {
                base += strlen(gStrParentDir);
            }
            end = bs_url_end(base);
        }
        base = bs_url_path(url);
        break;
    }
    while ((end = bs_url_dot_slash(base, end)) != NULL) {
        memmove(end, end + 2, strlen(end + 2) + 1);
        end = bs_url_end(base);
    }
    return url;
}

/* The last '.' of the path's last segment, or NULL.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E89E0
static char *bs_url_extension(char *base, char *p) {
    while (*--p != '/') {
        if (p <= base) {
            return 0;
        }
        if (*p == '.') {
            return p;
        }
    }
    return 0;
}

/* The path of the address p: after "file://", else from the first '/' after the "//"; NULL when there is none.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E8A50
static char *bs_url_path(char *p, char *end) {
    int st = 0;

    switch ((u8)BsUrlSchemeGet(p)) {
    case 0:
        break;
    case 1:
        return p + 6;
    default:
        for (;;) {
            switch (st) {
            case 0:
                if (p + 1 >= end) {
                    return 0;
                }
                if (p[0] == '/' && p[1] == '/') {
                    st++;
                    p++;
                }
                break;
            case 1:
                if (p >= end) {
                    return 0;
                }
                if (*p == '/') {
                    return p;
                }
                break;
            }
            p++;
        }
    }
    return 0;
}

/* Returns url's file type by its extension, case ignored: URL_TYPE_HTML
 * (".htm", ".html"), _PNG, _BMP, _MMBBIN, or URL_TYPE_NONE.
 * File 1 JP/US + File 2 only.
 * Both games. */
s32 Url_ExtToContentType(char *url)
{
    char *end = bs_url_end(url);
    char *dot = bs_url_extension(url, end);

    if (dot == NULL) {
        return URL_TYPE_NONE;
    }
    if (dot[1] != 0 && dot[2] != 0 && dot[3] != 0 && dot + 4 == end) {
        if ((dot[1] == 'P' || dot[1] == 'p') && (dot[2] == 'N' || dot[2] == 'n') && (dot[3] == 'G' || dot[3] == 'g')) {
            return URL_TYPE_PNG;
        }
        if ((dot[1] == 'B' || dot[1] == 'b') && (dot[2] == 'M' || dot[2] == 'm') && (dot[3] == 'P' || dot[3] == 'p')) {
            return URL_TYPE_BMP;
        }
        if ((dot[1] == 'H' || dot[1] == 'h') && (dot[2] == 'T' || dot[2] == 't') && (dot[3] == 'M' || dot[3] == 'm')) {
            return URL_TYPE_HTML;
        }
    }
    if (dot[1] != 0 && dot[2] != 0 && dot[3] != 0 && dot[4] != 0 && dot + 5 == end) {
        if ((dot[1] == 'H' || dot[1] == 'h') && (dot[2] == 'T' || dot[2] == 't') && (dot[3] == 'M' || dot[3] == 'm') &&
            (dot[4] == 'L' || dot[4] == 'l')) {
            return URL_TYPE_HTML;
        }
    }
    if (dot[1] != 0 && dot[2] != 0 && dot[3] != 0 && dot[4] != 0 && dot[5] != 0 && dot[6] != 0 && dot + 7 == end) {
        if ((dot[1] == 'M' || dot[1] == 'm') && (dot[2] == 'M' || dot[2] == 'm') && (dot[3] == 'B' || dot[3] == 'b') &&
            (dot[4] == 'B' || dot[4] == 'b') && (dot[5] == 'I' || dot[5] == 'i') && (dot[6] == 'N' || dot[6] == 'n')) {
            return URL_TYPE_MMBBIN;
        }
    }
    return URL_TYPE_NONE;
}

/* Makes url absolute in place: a relative url gets base's
 * directory (or base's host, for a url starting with '/') in front; a
 * directory (isBase, no file name) and a bare host get a closing '/'.
 * NULL when base can't be used or the URL grows too long.
 * File 1 JP/US + File 2 only.
 * Both games. */
char *Url_ResolveRelative(char *base, char *url, s32 isBase)
{
    s32 scheme = BsUrlSchemeGet(url);
    char *end;
    s32 len;

    if ((u8)scheme == 0) {
        if (*base != 0) {
            char *pathEnd = bs_url_end(base);
            s32 n;

            if (*url == '/') {
                pathEnd = bs_url_path(base, pathEnd);
            } else {
                pathEnd = Url_FindLastSlash(base, pathEnd);
            }
            if (pathEnd == NULL) {
                return NULL;
            }
            n = pathEnd - base + 1;
            memmove(url + n, url, strlen(url) + 1);
            memcpy(url, base, n);
            scheme = BsUrlSchemeGet(url);
        } else {
            return NULL;
        }
    }
    len = strlen(url);
    end = bs_url_end(url);
    if (bs_url_extension(url, end) == NULL && *end == 0 && isBase) {
        if (len >= 255) {
            return NULL;
        }
        if (end[-1] != '/') {
            end[0] = '/';
            end[1] = 0;
        }
    }
    if ((u8)scheme != URL_FILE) {
        len = strlen(url);
        end = bs_url_end(url);
        if (bs_url_slash(bs_url_slash_slash(url, end) + 2, end) == NULL) {
            if (len >= 255) {
                return NULL;
            }
            if (end[-1] != '/') {
                end[0] = '/';
                end[1] = 0;
            }
        }
    }
    return url;
}
