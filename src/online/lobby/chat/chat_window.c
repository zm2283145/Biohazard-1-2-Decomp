/* BOTH GAMES | online > lobby > chat > chat_window.c */
/* NETWK.BIN: the lobby's chat window: its message log, its row colours and markers, and the word filter. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* Reads the scroll-down keys of the chat and message lists: down on the pad or the down arrow key gives 1 and the page
   down key gives 5; it repeats after 20 frames and then every 4.
   Both games. */
s32 func_005A80E0(void) {
    NetPadState *pad = &gNetPad;

    if (gNetPad.unk8 & 0x20002) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x51) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x4E) {
        D_0023C1C0 = 0x14;
        return 5;
    }
    if (D_0023C1C0 != 0) {
        D_0023C1C0--;
        return 0;
    }
    if (pad->unk0 & 0x20002) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x51) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x4E) {
        D_0023C1C0 = 4;
        return 5;
    }
    return 0;
}

/* Empties the chat log.
   Both games. */
void clear_chat_log(void) {
    memset((void *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100)), 0, 0xF48);
}

/* Sets the text colour for one line of the chat log: kind 0 the sender's mark, kind 1 the name (our own stands out),
   kind 2 the message. A digit in the mark picks one of eight colours.
   Both games. */
void func_005A8490(s32 i, u8 kind) {
    u8 *work = (u8 *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100));
    s32 c;                          /* match: held unmasked, each use takes its byte */

    switch (kind) {
    case 0:
        c = work[i + 0xEB2];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            ui_draw_set_color(0x10);
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 1:
        c = work[i + 0xEE4];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            if (strcmp((char *)work + i * 0x10, D_0062FC0C) == 0) {
                ui_draw_set_color(0x15);
            } else {
                ui_draw_set_color(0x11);
            }
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 2:
        c = work[i + 0xF16];
        if (c == 0 || !(D_002193E9[(u8)c] & 4) || D_0062E777[0] != 0) {
            if (D_0062E777[0] == 0) {
                ui_draw_set_color(0);
            } else {
                ui_draw_set_color(0x14);
            }
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    }
}

void mask_dictionary_terms(char *text);

/* Tells whether the text can be sent: 1 once its dictionary terms are masked (mask_dictionary_terms), unless it
   holds only full-width spaces.
   Both games. */
s32 func_005A8E20(char *text) {
    u16 c;
    s32 i;
    s32 found;
    s32 length;

    length = strlen(text);
    found = 0;
    i = 0;
    for (length /= 2; i < length; i++) {
        c = (u16)((u8)text[i * 2] << 8) | (u8)text[i * 2 + 1];
        if (c != 0x8140) {
            found |= 1;
        }
    }
    if (!found) {
        return 0;
    }
    mask_dictionary_terms(text);
    return 1;
}

/* Shows the row's button beside it, lower for the second kind, while the pad hint is up.
   Both games. */
void update_chat_row_markers(s8 *w) {
    if (D_0062EB40[w[3]] == 0) {
        w[1] = 0;
    } else if (read_profile_signed_mode_byte() != 0) {
        w[1] = 1;
        *(s16 *)(w + 0x28) = ((u8)w[2] != 0 ? 0x60 : BY_GAME(0x6D, 0x54)) + w[3] * 20;
        *(s16 *)(w + 0x26) = D_0062EB50[w[3]] + 4;
        *(s16 *)(w + 0x22) = D_0062EB40[w[3]] + BY_GAME(0x5F, 0x63);
    } else {
        w[1] = 0;
    }
}

/* Clears a line that starts with a full-width space; keeps any other.
   Both games. */
void text_censor_entry(u8 *text, s32 size) {
    if (text[0] == 0x81 && text[1] == 0x40) {
        memset(text, 0, size);
    } else {
        mask_dictionary_terms((char *)text);
    }
}

#ifdef NON_MATCHING /* 10 words short: the original leaves the delay slots after the kind tests empty (beqz/beq on kind followed by nop), this compile moves the next instruction into them */
/* Blanks out each listed word found in text with full-width marks, when the word stands at a boundary (text start,
   end, or next to a listed two-byte pair). */
extern s8 D_00218290[];
extern char *D_00218300[];
char *strstr(const char *, const char *);

/* Both games. */
void mask_dictionary_terms(char *text) {
    char *word;
    char *hit;
    char *end;
    s32 w;
    s32 len;
    s32 i;
    s32 j;
    s32 kind;
    s32 textLen;

    for (w = 0, word = D_00218300[0]; *word != 0; word = D_00218300[++w]) {
        while ((hit = strstr(text, word)) != 0) {
            kind = 0;
            if (hit == text) {
                kind = 2;
            } else {
                for (i = 0; D_00218290[i] != 0; i += 2) {
                    if (hit[-2] == D_00218290[i] && hit[-1] == D_00218290[i + 1]) {
                        kind = 1;
                        break;
                    }
                }
            }
            if (kind != 0) {
            len = strlen(word);
            textLen = strlen(text);
            if (kind != 2) {
                end = hit + len;
                kind = 0;
                if (end == text + textLen) {
                    kind = 1;
                } else {
                    for (j = 0; D_00218290[j] != 0; j += 2) {
                        if (D_00218290[j] == end[0] && D_00218290[j + 1] == end[1]) {
                            kind = 1;
                            break;
                        }
                    }
                }
            }
            if (kind != 0) {
                for (i = 0; i < len / 2; i++) {
                    hit[0] = 0x81;
                    hit[1] = 0x96;
                    hit += 2;
                }
                continue;
            }
            }
            break;
        }
    }
}
#endif
