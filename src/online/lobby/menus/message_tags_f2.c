/* FILE 2 ONLY | online > lobby > menus > message_tags_f2.c */
/* NETWK.BIN, File 2: cleaning the formatting tags out of a message's text.

   A message's text can hold tags in angle brackets, such as <br>. Message_StripTags copies the text and drops the tags
   that only format it; Message_ReadTag reads one tag. */
#include "common.h"
#include "libc/string_3.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"

#define MESSAGE_TAG_COUNT 11        /* the tags in D_005EBE50 */
#define MESSAGE_TAG_END 8           /* the tag that ends the text */

extern char D_006AE3C0[0x20];       /* the tag being read (at most 31 characters and its end) */
extern char *D_005EBE50[];          /* the names of the tags */
char *Message_ReadTag(char *src);

/* Copies the message text src to dst, dropping the tags that only format it (tags 0, 1, 5, 6 and 7) and stopping at
   the end tag (tag 8). Every other tag (2 to 4, 9, 10 and any it does not know) is copied. It appends with strcat and
   never writes the closing 0, so dst must be zeroed before the call.
   File 2 only. */
void Message_StripTags(char *src, char *dst) {
    s32 i;
    s8 done = 0;

    while (!done) {
        if (*src == '<') {
            memset(D_006AE3C0, 0, sizeof(D_006AE3C0));
            src = Message_ReadTag(src);
            for (i = 0; i < MESSAGE_TAG_COUNT; i++) {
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
            case MESSAGE_TAG_END:
                done = 1;
                break;
            default:
                strcat(dst, D_006AE3C0);
                dst += SHOWN_LENGTH(D_006AE3C0);
                break;
            }
        } else {
            *dst = *src;
            src++;
            dst++;
        }
    }
}

/* Copies the tag at src, up to and including its closing bracket, into the tag buffer and returns the character after
   it. @bug: it does not limit the length: a tag longer than 31 characters writes past the 32-byte buffer, and text
   without a closing bracket runs on.
   File 2 only. */
char *Message_ReadTag(char *src) {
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
