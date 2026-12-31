/* BOTH GAMES | online > lobby > chat > chat_window.c */
/* NETWK.BIN: the lobby's chat window: its message log, its row colours and markers, and the word filter. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "chat_window_decls.h"

/* The chat log, kept in the work memory (gScreenWorkMem). */
#define CHAT_LOG ((NetChatLog *)(gScreenWorkMem[0] + BY_GAME(0xD7640, F2_WEST(0xC2100, 0xC8000))))

/* Reads the scroll-down keys of the chat and message lists: down on the pad or the down arrow key gives 1 and the page
   down key gives 5; it repeats after 20 frames and then every 4.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Chat_ReadScrollKeys(void) {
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

#ifdef VERSION_F2
/* Whether the byte starts a two-byte Japanese (Shift-JIS) character.
   File 2 only. */
static inline s32 IsLead0(s8 c) {
    return ((u8)c >= 0x80 && (u8)c < 0xA0) || ((u8)c >= 0xE0 && (u8)c < 0x100);
}

inline s32 IsLead0(s8 c);

/* Adds a chat message to the window, unless PlayerList_MarkSeen says to leave this sender out: a line of at most 66
   columns counting the sender's name, the rest on the next line. File 1's copy is in chat_window_f1.c (64 columns,
   no player list).
   File 2 only. */
void ChatLog_AddMessage(char *from, char *name, char *text, s32 a, s32 b, s32 c, s32 d) {
    char buf[F2_WEST(48, 64)];
#ifdef VERSION_F2_PAL
    u32 ch;
    s32 decode_utf8_character(char *, u32 *);
#endif
    NetChatLog *log = CHAT_LOG;
    s32 width;
    s32 room;
    s32 n;

    if (PlayerList_MarkSeen(from, name, b) != 0) {
        return;
    }
    strcpy(log->from[log->next], from);
    strcpy(log->name[log->next], name);
    log->unkE80[log->next] = a;
    log->unkEB2[log->next] = b;
    log->unkEE4[log->next] = c;
    log->unkF16[log->next] = d;
#if defined(NETFRONT_REGIONAL)
    width = SHOWN_LENGTH(name) + 1 + SHOWN_LENGTH(text);
    room = F2_REG(0x42, 0x3C, 0x31) - (SHOWN_LENGTH(name) + 1);
#else
    if (*from != 0) {
        width = strlen(name) + 7 + strlen(text);
        room = 0x42 - (strlen(name) + 0xD);
    } else {
        width = strlen(name) + 1 + strlen(text);
        room = 0x42 - (strlen(name) + 1);
    }
    n = 0;
#endif
    if (width > F2_REG(0x42, 0x3C, 0x31)) {
#if defined(NETFRONT_REGIONAL)
        n = 0;
#endif
        do {
#ifdef VERSION_F2_PAL
            s32 step = decode_utf8_character(text, &ch);

            if (n + step >= room - 1) {
                break;
            }
            strncpy(buf + n, text, step);
            n += step;
            text += step;
#else
            if (IsLead0(*text)) {
                if (n + 1 >= room) {
                    break;
                }
                buf[n] = *text;
                buf[n + 1] = text[1];
                n += 2;
                text += 2;
            } else {
                buf[n] = *text;
                text++;
                n++;
            }
#endif
        } while (n < room);
        buf[n] = 0;
        strcpy(log->line[log->next], buf);
        advance_chat_window_line();
        log->name[log->next][0] = 0;
        strcpy(log->line[log->next], text);
        advance_chat_window_line();
    } else {
        strcpy(log->line[log->next], text);
        advance_chat_window_line();
    }
}
#endif

/* Empties the chat log.
   File 1 JP/US + File 2 only.
   Both games. */
void clear_chat_log(void) {
    memset(CHAT_LOG, 0, F2_REG(0xF48, 0x10D8, 0x142C));
}

/* Sets the text colour for one line of the chat log: kind 0 the sender's mark, kind 1 the name (our own stands out),
   kind 2 the message. A digit in the mark picks one of eight colours.
   File 1 JP/US + File 2 only.
   Both games. */
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
extern char D_0062FC14[];
#endif
void ChatLog_SetLineColour(s32 i, u8 kind) {
    u8 *work = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD7640, F2_WEST(0xC2100, 0xC8000)));
    s32 c;                          /* match: held unmasked, each use takes its byte */

    switch (kind) {
    case 0:
        c = work[i + 0xEB2 + F2_REG(0, 0x190, 0x4E4)];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            ui_draw_set_color(0x10);
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 1:
        c = work[i + 0xEE4 + F2_REG(0, 0x190, 0x4E4)];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            /* the sender's id in Japan; its name on File 2's US and PAL discs */
            if (strcmp((char *)work + i * US_F1(0x11, 0x10) + US_F1(0x320, 0), US_F1(D_0062FC14, D_0062FC0C)) == 0) {
                ui_draw_set_color(0x15);
            } else {
                ui_draw_set_color(0x11);
            }
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 2:
        c = work[i + 0xF16 + F2_REG(0, 0x190, 0x4E4)];
        if (c == 0 || !(D_002193E9[(u8)c] & 4) || gChatFocus[0] != 0) {
            if (gChatFocus[0] == 0) {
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
   File 1 JP/US + File 2 only.
   Both games. */
s32 Chat_CanSend(char *text) {
#ifndef VERSION_F1_US
    u16 c;
#endif
    s32 i;
    s32 found;
    s32 length;

    length = strlen(text);
    found = 0;
    i = 0;
#ifdef VERSION_F1_US
    for (; i < length; i++) {
        if ((u8)text[i] != ' ') {
            found |= 1;
        }
    }
#else
    for (length /= 2; i < length; i++) {
        c = (u16)((u8)text[i * 2] << 8) | (u8)text[i * 2 + 1];
        if (c != 0x8140) {
            found |= 1;
        }
    }
#endif
    if (!found) {
        return 0;
    }
    mask_dictionary_terms(text);
    return 1;
}

/* Shows the row's button beside it, lower for the second kind, while the pad hint is up.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
void Text_CensorEntry(u8 *text, s32 size) {
    if (text[0] == 0x81 && text[1] == 0x40) {
        memset(text, 0, size);
    } else {
        mask_dictionary_terms((char *)text);
    }
}

#include "chat_window_decls.h"

/* Scans the text for each word in the banned-word list and replaces every match that stands at the start of the
   text or between the listed separator characters with full-width asterisks.
   match: three forms the compiled code proves, where the original's own spelling cannot be told.
   (1) The word loop stands in an outer loop on the same test that runs once (`while ... { for ... return; }`): the
   original tests the first word in a block at the function's end, entered by a jump, which is where a loop's test
   goes; an `if` puts that test at the top. A `for (; test;)` outside, a `while` inside, or a hand-written
   `goto check` with the check at the end compile the same.
   (2) Inside the search loop the text's address and the word's address each pass through a number once: here the
   two strlen arguments. The compiler moves such a conversion out of the loops as a register move, which later
   falls away; what stays is the empty block it stood in (the jump after the first-word test) and three empty
   delay slots. Any one use of the text with any one use of the word gives the same code (the comparisons
   `hit == text` and `end == text + textLen`, or strstr's arguments).
   (3) The byte after the match is read through its address taken as a number, as Page_Click reads its objects:
   the original adds the 1 in a register outside the separator loop instead of in the load.
   The second separator loop shares the first one's counter; the masking loop has its own.
   File 1 JP/US + File 2 only.
   Both games. */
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

    w = 0;
    word = D_00218300[0];
    while (*word != 0) {
        for (; *word != 0; word = D_00218300[++w]) {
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
                    len = strlen((char *)(u32)word);
                    textLen = strlen((char *)(u32)text);
                    if (kind != 2) {
                        end = hit + len;
                        kind = 0;
                        if (end == text + textLen) {
                            kind = 1;
                        } else {
                            for (i = 0; D_00218290[i] != 0; i += 2) {
#ifdef VERSION_F2_PAL
                                if (D_00218290[i] == end[0] && D_00218290[i + 1] == end[1]) {
#else
                                if (D_00218290[i] == end[0] && D_00218290[i + 1] == *(char *)((u32)&end[1])) {
#endif
                                    kind = 1;
                                    break;
                                }
                            }
                        }
                    }
                    if (kind != 0) {
                        for (j = 0; j < len / 2; j++) {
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
        return;
    }
}
