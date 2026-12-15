/* FILE 2 ONLY | online > lobby > menus > message_tags_f2.c */
/* NETWK.BIN, File 2: tag substitution in message text. */
#include "common.h"
#include "capcom/types_4.h"

extern char D_006AE3C0[0x20];
extern char *D_005EBE50[];
void *memset(void *, int, unsigned int);
char *strstr(const char *, const char *);
char *strcat(char *, const char *);
unsigned int strlen(const char *);
char *copy_tag_until_gt(char *src);

/* Copies src to dst, replacing the tags it knows (D_005EBE50): tags 2 to 4 and unknown ones are kept, tag 8 ends
   the text. */
void text_tag_substitute(char *src, char *dst) {
    s32 i;
    s8 done = 0;

    while (!done) {
        if (*src == '<') {
            memset(D_006AE3C0, 0, sizeof(D_006AE3C0));
            src = copy_tag_until_gt(src);
            for (i = 0; i < 11; i++) {
                if (strstr(D_006AE3C0, D_005EBE50[i]) != NULL) {
                    break;
                }
            }
            switch (i) {
            case 0:
            case 1:
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                done = 1;
                break;
            default:
                strcat(dst, D_006AE3C0);
                dst += strlen(D_006AE3C0);
                break;
            }
        } else {
            *dst = *src;
            src++;
            dst++;
        }
    }
}

/* Copies the tag at src into D_006AE3C0, through its closing bracket, and returns the character after it. */
char *copy_tag_until_gt(char *src) {
    char *p = D_006AE3C0;
    s8 done = 0;

    do {
        if (*src == '>') {
            done = 1;
        }
        *p = *src;
        src++;
        p++;
    } while (!done);
    return src;
}
