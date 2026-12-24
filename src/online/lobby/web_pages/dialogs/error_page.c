/* BOTH GAMES | online > lobby > web pages > dialogs > error_page.c */
/* NETWK.BIN: builds the browser's error page.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_error_page.c.

   BsMakeErrorHtml is not in a step table: Portal_ShowErrorPage (signin_error.c) calls it. */

#include "capcom/common_9.h"
#include "collection_f2.h"

u32 strlen(const char *s);
char gErrorPageHead[332] =
    "<html><head><title>\203G\203\211\201[\211\346\226\312</title></head><body text=\""
    "#000000\" bgcolor=\"#ffffff\"><br><center><table BORDER=\"3\""
    " WIDTH=\"540\" BGCOLOR=\"#FF6600\" ><tr><td><center><font co"
    "lor=\"#FFFFFF\" size=\"5\"><b>\203Q\201[\203\200\212J\216n\217\341\212Q</b></font></cen"
    "ter></td></tr></table></center><br><br><center><table ce"
    "llspacing=\"5\" cellpadding=\"5\" WIDTH=\"560\" ><tr><td>";

char gErrorPageEnd[50] = "<br><br></td></tr></table></center></body></html>";

char gErrorPageEndBack[105] =
    "<br><br></td></tr></table></center><center><A HREF=\"mmbb"
    "://BACK_TO_MENU\">\226\337\202\351</A></center></body></html>";

char gErrorPageCodeLabel[24] = "<br><br>\203G\203\211\201[\216\257\225\312\224\324\215\206:";

/* BsHtmlMemcpy2: lobby web browser, HTML memcpy 2.
 * Copies n bytes to *cursor and moves *cursor to the copy's last byte (a
 * string's terminator, which the next piece overwrites). Returns memcpy's
 * result.
 * File 1 JP/US + File 2 only. */
// src: MH2 0x007417E0
// src: MH1 0x005FDA50
void *BsHtmlMemcpy2(char **cursor, const void *src, s32 n) {
    void *copy = memcpy(*cursor, src, n);

    *cursor += n - 1;
    return copy;
}

/* BsMakeErrorHtml: lobby web browser, make error HTML.
 * Builds the error page in buf: the head, the message, the code's label,
 * the error code, and the end, with a link back to the portal's menu when
 * `back` is set. Each piece's length counts its terminator.
 * File 1 JP/US + File 2 only. */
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
