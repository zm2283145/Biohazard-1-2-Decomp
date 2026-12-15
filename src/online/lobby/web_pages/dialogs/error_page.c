/* BOTH GAMES | online > lobby > web pages > dialogs > error_page.c */
/* NETWK.BIN: builds the browser's error page.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_error_page.c. */

#include "capcom/common_9.h"

void *memcpy(void *dst, const void *src, u32 n);
u32 strlen(const char *s);
extern char gErrorPageHead[];
extern char gErrorPageEnd[];
extern char gErrorPageEndBack[];
extern char gErrorPageCodeLabel[];

/* Copies n bytes to *cursor and moves *cursor to the copy's last byte (a
 * string's terminator, which the next piece overwrites). Returns memcpy's
 * result. */
// src: MH2 0x007417E0
// src: MH1 0x005FDA50
void *BsHtmlMemcpy2(char **cursor, const void *src, s32 n) {
    void *copy = memcpy(*cursor, src, n);

    *cursor += n - 1;
    return copy;
}

/* Builds the error page in buf: the head, the message, the code's label,
 * the error code, and the end, with a link back to the portal's menu when
 * `back` is set. Each piece's length counts its terminator. */
// src: MH2 0x00741830
// src: MH1 0x005FDAA0
void BsMakeErrorHtml(char *buf, char *msg, char *code, s32 back) {
    char *out = buf;

    BsHtmlMemcpy2(&out, gErrorPageHead, 332);
    BsHtmlMemcpy2(&out, msg, strlen(msg) + 1);
    BsHtmlMemcpy2(&out, gErrorPageCodeLabel, 24);
    BsHtmlMemcpy2(&out, code, strlen(code) + 1);
    if (back != 0) {
        BsHtmlMemcpy2(&out, gErrorPageEndBack, 105);
        return;
    }
    BsHtmlMemcpy2(&out, gErrorPageEnd, 50);
}
