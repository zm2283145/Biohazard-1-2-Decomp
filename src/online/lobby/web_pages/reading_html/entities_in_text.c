/* BOTH GAMES | online > lobby > web pages > reading html > entities_in_text.c */
/* NETWK.BIN: replaces the HTML entities in a text by the one character each stands for. File 1 has five of them
   ("&lt;", "&gt;", "&quot;", "&amp;", "&nbsp;"); File 2 adds the numeric forms of the two quotes ("&#034;", "&#34;",
   "&#039;", "&#39;"). File 2 calls it text_token_expand. */
#include "common.h"

#ifdef VERSION_F2
#define check_special_character text_token_expand
#define ENTITY_COUNT 9
#else
#define ENTITY_COUNT 5
#endif

u8 *strstr(const u8 *s, const char *w);
u32 strlen(const void *s);
s32 strncmp(const char *, const char *, s32);

extern char gStrAmpersand[];                   /* "&" */
#ifdef VERSION_F2
char *gEntityNames[ENTITY_COUNT] = {
    "lt;", "gt;", "quot;", "amp;", "nbsp;",
#ifdef VERSION_F2
    "#034;", "#34;", "#039;", "#39;",
#endif
};
#else
char *gEntityNames[ENTITY_COUNT] = {
    "lt;", "gt;", "quot;", "amp;", "nbsp;",
#ifdef VERSION_F2
#endif
};
#endif      /* the text after each "&" */
#ifdef VERSION_F2
#ifdef VERSION_F2
char gEntityChars[9] = { 0x3C, 0x3E, 0x22, 0x26, 0x20, 0x22, 0x22, 0x27, 0x27 };
#else
extern char gEntityChars[9];
#endif                   /* the character for each entry above */
#else
extern char gEntityChars[5];
#endif

/* Replaces each entity in s by its character, in place.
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
