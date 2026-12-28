/* BOTH GAMES | online > lobby > web pages > reading html > entities_in_text.c */
/* NETWK.BIN: replaces the HTML entities in a text by the one character each stands for. File 1 has five of them
   ("&lt;", "&gt;", "&quot;", "&amp;", "&nbsp;"); File 2 adds the numeric forms of the two quotes ("&#034;", "&#34;",
   "&#039;", "&#39;"). File 2 calls it text_token_expand. */
#include "common.h"
#include "capcom/libc.h"
#include "capcom/lobby_net.h"
#include "entities_in_text_decls.h"

#ifdef VERSION_F2
#define check_special_character text_token_expand
#define ENTITY_COUNT 9
#elif defined(VERSION_F1_US)
#define ENTITY_COUNT 9     /* US File 1 has File 2's nine */
#else
#define ENTITY_COUNT 5
#endif


char *gEntityNames[ENTITY_COUNT] = {
    "lt;", "gt;", "quot;", "amp;", "nbsp;",
#if defined(VERSION_F2) || defined(VERSION_F1_US)  /* US File 1: the loop runs nine; its table is not checked yet */
    "#034;", "#34;", "#039;", "#39;",
#endif
};
#ifdef VERSION_F2
/* File 2 only. */
char gEntityChars[9] = { 0x3C, 0x3E, 0x22, 0x26, 0x20, 0x22, 0x22, 0x27, 0x27 };
#else
#endif

char gStrAmpersand[16] = {
    38, 0, 0, 0, 0, 0, 0, 0, 35, 48, 48, 48, 48, 48, 48, 0,
};

/* Replaces each entity in s by its character, in place.
   File 1 JP/US + File 2 only.
   Both games. */
void check_special_character(char *s) {
    char *p;
    char *e;
    char *q;
    int i;

    while ((p = (char *)strstr((u8 *)s, gStrAmpersand)) != 0) {
        s = p + 1;
        for (i = 0; i < ENTITY_COUNT; i++) {
            e = gEntityNames[i];
            if (strncmp(p + 1, e, strlen(e)) == 0) {
                *p = gEntityChars[i];
                q = p + strlen(e);
                do {
                    q++;
                    p++;
                    *p = *q;
                } while (*q != 0);
                break;
            }
        }
    }
}
