/* FILE 2 ONLY | online > lobby > chat > chat_line_f2.c */
/* NETWK.BIN, File 2: the chat line of the lobby and the chat log's line widgets (File 1's
   run_chat_line in the shared online_results_and_rankings_short.c keeps its text and flags elsewhere). */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"

extern s8 D_0062DE03[], D_0062DE04[], gChatFocus[];
extern char D_0062E354[];
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];
s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);
s32 SoftKeyboard_move();
s32 Chat_CanSend(char *);
void Chat_Send(u8, char *, s32);
void SoftKeyboard_exit(void);
void request_bank1_sound_no_owner(s32, s32);
void request_bank12_sound_by_event(s32);
s32 input_pressed(s32);

void update_chat_row_markers(NetWidget *);

/* Sends the typed line as a chat message; the first byte of the lobby's work says where to.
   File 2 only. */
static inline void SendChat(void) {
    Chat_Send(gNetFront[0], D_0062E354, (u16)strlen(D_0062E354));
}

/* Runs the lobby's chat line each frame. While the on-screen keyboard is open it returns 1: when the keyboard
   returns 0 with a line typed, the line is sent and the keyboard closes; when it returns 1 (entered), the line is
   first passed through the banned-word mask and sent unless it is blank; a cancel just closes the keyboard.
   Otherwise one button shows or hides the chat window and cancel hides it; it returns 1 when cancel hid the window,
   else whether the window is shown.
   File 2 only. */
s32 run_chat_line(void) {
    if (D_0062DE03[0] != 0) {
        if (D_0062DE04[0] == 0) {
            D_0062DE04[0]++;
            memset(D_0062E354, 0, 0x80);
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(0, 0, 0x21, D_0062E354);
            request_bank1_sound_no_owner(0, 0x42);
        } else {
            if (!SoftKeyboard_alive_check()) {
                D_0062DE03[0] = 0;
                D_0062DE04[0] = 0;
                return 1;
            }
            switch ((s8)SoftKeyboard_move(D_0062E354, gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
            case 0:
                if (strlen(D_0062E354) != 0) {
                    SendChat();
                    memset(D_0062E354, 0, 0x80);
                    D_0062DE03[0] = 0;
                    D_0062DE04[0] = 0;
                    SoftKeyboard_exit();
                }
                break;
            case 1:
                if (Chat_CanSend(D_0062E354) != 0 && strlen(D_0062E354) != 0) {
                    SendChat();
                }
                D_0062DE03[0] = 0;
                D_0062DE04[0] = 0;
                /* fallthrough */
            case -1:
                SoftKeyboard_exit();
                break;
            }
        }
        return 1;
    }
    if (input_pressed(0x100) != 0) {
        gChatFocus[0] ^= 1;
        if (gChatFocus[0] == 0) {
            request_bank12_sound_by_event(2);
        } else {
            request_bank12_sound_by_event(1);
        }
    } else if (gChatFocus[0] != 0 && input_pressed(PAD_BACK) != 0) {
        gChatFocus[0] = 0;
        request_bank12_sound_by_event(2);
        return 1;
    }
    return gChatFocus[0];
}

/* Makes the chat log's line widgets: 10, 5 or 11 by side.
   File 2 only. */
void ChatLog_SpawnLineObjs(s32 side) {
    NetWidget *w;
    s32 i;
    s32 n;

    switch (side) {
    case 0:
        n = 10;
        break;
    case 1:
        n = 5;
        break;
    case 2:
        n = 11;
        break;
    }
    for (i = 0; i < n; i++) {
        w = allocate_first_free_overlay_callback();
        if (w == 0) {
            break;
        }
        w->inUse = 1;
        w->drawn = 0;
        w->channel = side;
        w->unk3 = i;
        w->task = update_chat_row_markers;
    }
}
