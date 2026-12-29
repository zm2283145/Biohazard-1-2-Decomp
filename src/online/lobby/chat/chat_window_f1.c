/* FILE 1 ONLY | online > lobby > chat > chat_window_f1.c */
/* NETWK.BIN, File 1: adding a message to the chat window and the markers beside its rows. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* Whether the byte starts a two-byte Japanese (Shift-JIS) character.
   File 1 only. */
static inline s32 IsLead0(s8 c) {
    return ((u8)c >= 0x80 && (u8)c < 0xA0) || ((u8)c >= 0xE0 && (u8)c < 0x100);
}

void advance_chat_window_line(void);
inline s32 IsLead0(s8 c);

/* Adds a chat message to the window: a line of at most 64 columns counting the sender's name, the rest on the next
   line.
   File 1 only. */
void ChatLog_AddMessage(char *from, char *name, char *text, s32 a, s32 b, s32 c, s32 d) {
    char buf[0x30];
    NetChatLog *log = (NetChatLog *)(gScreenWorkMem[0] + BY_GAME(0xD7640, 0xC2100));
    s32 width;
    s32 room;
    s32 n;

    strcpy(log->from[log->next], from);
    strcpy(log->name[log->next], name);
    log->unkE80[log->next] = a;
    log->unkEB2[log->next] = b;
    log->unkEE4[log->next] = c;
    log->unkF16[log->next] = d;
#ifdef VERSION_F1_US
    width = strlen(name) + 1 + strlen(text);
    room = 0x46 - (strlen(name) + 1);
    if (width > 0x46) {
        n = 0;
#else
    if (*from != 0) {
        width = strlen(name) + 7 + strlen(text);
        room = 0x40 - (strlen(name) + 0xD);
    } else {
        width = strlen(name) + 1 + strlen(text);
        room = 0x40 - (strlen(name) + 1);
    }
    n = 0;
    if (width > 0x40) {
#endif
        do {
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

/* Makes the widgets that show the button mark beside the chat rows: 10 of them for kind 0, 5 otherwise.
   File 1 only. */
void alloc_chat_row_marker_cbs(u8 kind) {
    s32 i;
    s32 n;

    for (i = 0, n = kind ? 5 : 0xA; i < n; i++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            break;
        }
        t[0] = 1;
        t[1] = 0;
        t[2] = kind;
        t[3] = i;
        *(void (**)(void))(t + 0xC) = (void (*)(void))update_chat_row_markers;
    }
}
