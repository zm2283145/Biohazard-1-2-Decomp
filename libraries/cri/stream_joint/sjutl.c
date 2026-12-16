// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjutl.c */
/* CRI stream joints: splitting chunks, and the tags in a stream (7 characters of id, the length in hexadecimal, then
   the content).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjutl.c. */
#define SJ_TAG_ID_LEN 7
#define SJ_TAG_LEN_OFS 8
#define SJ_TAG_HDR_LEN 16
#include "cri/sj.h"
#include "cri/string_2.h"

char sj_hex_digit[] = "0123456789abcdef";
int sj_hex_value[112] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0,
    0, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Splits a chunk: head gets its first nbyte bytes (all if it is shorter), rest what is left, with no data pointer
   when that is nothing. */
// src: DW4 src/cri/sjutl.c SJ_SplitChunk
void SJ_SplitChunk(SfdSjChunk *ck, int nbyte, SfdSjChunk *head, SfdSjChunk *rest) {
    *head = *ck;
    rest->len = head->len;
    if (nbyte < head->len) {
        head->len = nbyte;
    }
    rest->len -= head->len;
    if (rest->len == 0) {
        rest->data = 0;
    } else {
        rest->data = head->data + head->len;
    }
}

/* Writes the low 28 bits of value as seven lower-case hexadecimal digits, without an end mark. */
// src: DW4 src/cri/sjutl.c sj_val_to_hexstr
void sj_val_to_hexstr(int value, char *text) {
    text[6] = sj_hex_digit[value & 15];
    value >>= 4;
    text[5] = sj_hex_digit[value & 15];
    value >>= 4;
    text[4] = sj_hex_digit[value & 15];
    value >>= 4;
    text[3] = sj_hex_digit[value & 15];
    value >>= 4;
    text[2] = sj_hex_digit[value & 15];
    value >>= 4;
    text[1] = sj_hex_digit[value & 15];
    value >>= 4;
    text[0] = sj_hex_digit[value & 15];
}

/* Reads a number of seven hexadecimal digits. */
// src: DW4 src/cri/sjutl.c sj_hexstr_to_val
int sj_hexstr_to_val(signed char *text) {
    int value;

    value = sj_hex_value[text[0]];
    value = value * 16 + sj_hex_value[text[1]];
    value = value * 16 + sj_hex_value[text[2]];
    value = value * 16 + sj_hex_value[text[3]];
    value = value * 16 + sj_hex_value[text[4]];
    value = value * 16 + sj_hex_value[text[5]];
    value = value * 16 + sj_hex_value[text[6]];
    return value;
}

/* Clears a chunk and makes it a tag with the given id whose content is the rest of the chunk. */
// src: DW4 src/cri/sjutl.c SJ_MakeTag
void SJ_MakeTag(SfdSjChunk *tag, const char *id) {
    memset(tag->data, 0, tag->len);
    strncpy(tag->data, id, SJ_TAG_ID_LEN);
    sj_val_to_hexstr(tag->len - SJ_TAG_HDR_LEN, tag->data + SJ_TAG_LEN_OFS);
}

/* The content of a tag. */
// src: DW4 src/cri/sjutl.c SJ_GetTagContent
void SJ_GetTagContent(char *tag, SfdSjChunk *content) {
    content->data = tag + SJ_TAG_HDR_LEN;
    content->len = sj_hexstr_to_val((signed char *)tag + SJ_TAG_LEN_OFS);
}

/* Looks for the tag id in a chunk, up to the end tag endid if one is given; gives back the tag and its content, or
   0. */
// src: DW4 src/cri/sjutl.c SJ_SearchTag
char *SJ_SearchTag(SfdSjChunk *ck, const char *id, const char *endid, SfdSjChunk *content) {
    char *tag;
    char *end;

    content->data = 0;
    content->len = 0;
    end = ck->data + ck->len;
    for (tag = ck->data; tag < end; tag += sj_hexstr_to_val((signed char *)tag + SJ_TAG_LEN_OFS) + SJ_TAG_HDR_LEN) {
        if (strncmp(tag, id, SJ_TAG_ID_LEN) == 0) {
            SJ_GetTagContent(tag, content);
            break;
        }
        if (endid != 0 && strncmp(tag, endid, SJ_TAG_ID_LEN) == 0) {
            return 0;
        }
    }
    if (tag < end) {
        return tag;
    }
    return 0;
}
