/* FILE 2 ONLY | online > lobby > chat > chat_window_draw_f2.c */
/* NETWK.BIN, File 2: drawing the chat window's rows. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "chat_window_draw_decls.h"

#pragma push
#pragma optimization_level 4

char f2_D_005F8C80[16] = {
    32, 0, 0, 0, 0, 0, 0, 0, 32, 32, 0, 0, 0, 0, 0, 0,
};

/* Draws the chat window's rows as File 1's ChatWindow_DrawRows does. mode picks the window: 0 ten rows, 1 five rows,
   2 eleven rows, each at its own height. The gap after the name is half of File 1's.
   File 2 only. */
/* match: the game's code needs the compiler's optimization level 4 for this function, and the first line and the
   row counter set at the end of each half of the if (then the values worked out before the loop sit in a block at
   the function's end, as the original has them) */
void ChatWindow_DrawRowsF2(s32 mode) {
    f32 x;
    f32 top;
    f32 width;
    f32 half;
    f32 z;
    f32 dy;
    f32 len;
    char *text;
    s32 line;
    s32 i;
    s32 rows;
    NetChatLog *log;
    s32 d;
    s32 n;
    s16 keys;

    log = (NetChatLog *)(gScreenWorkMem[0] + BY_GAME(0xD7640, 0xC2100));
    ui_draw_set_size(0x10);
    width = 16.0f;
    width -= D_00239D7C;
    switch (mode) {
    case 0:
        top = 84.0f;
        rows = 10;
        break;
    case 1:
        top = 96.0f;
        rows = 5;
        break;
    case 2:
        top = 100.0f;
        rows = 11;
        break;
    }
    if (gChatFocus[0] != 0) {
        keys = List_ReadUpKey();
        if (keys) {
            for (n = 0; n < keys; n++) {
                if (log->unkE7C != log->unkE78) {
                    d = log->unkE78 - 1;
                    if (d < 0) {
                        d += 50;
                    }
                    log->unkE78 = d;
                }
            }
        } else {
            keys = Chat_ReadScrollKeys();
            if (keys) {
                for (n = 0; n < keys; n++) {
                    d = log->next - log->unkE78;
                    if (d < 0) {
                        d += 50;
                    }
                    if (rows < d) {
                        log->unkE78++;
                        if (log->unkE78 == 50) {
                            log->unkE78 = 0;
                        }
                    }
                }
            }
        }
        line = log->unkE78;
        i = 0;
    } else {
        d = log->next - log->unkE7C;
        if (d < 0) {
            d += 50;
        }
        if (d < rows) {
            log->unkE78 = log->unkE7C;
        } else {
            d = log->next - rows;
            if (d < 0) {
                d += 50;
            }
            log->unkE78 = d;
        }
        line = log->unkE78;
        i = 0;
    }
    for (; i < rows; i++) {
        x = 64.0f;
        z = 0.0f;
        dy = 20.0f * i;
        ((NetFrontWork *)gNetFront)->chatRowFlag[i] = 0;
        if (log->name[line][0] != 0 && log->from[line][0] != 0) {
            ChatLog_SetLineColour(line, 0);
            draw_lobby_text(x, top + dy, z, log->from[line]);
            half = width / 2.0f;
            x += 6.5f * half;
            ui_draw_set_color(0);
            draw_lobby_text(x, top + dy, z, f2_D_005F8C80);
            x += half;
            ChatLog_SetLineColour(line, 1);
            draw_lobby_text(x, top + dy, z, log->name[line]);
            len = strlen(log->name[line]);
            x += len / 2.0f * width;
            ((NetFrontWork *)gNetFront)->chatRowNameEnd[i] = x;
            ui_draw_set_color(0);
            draw_lobby_text(x, top + dy, z, f2_D_005F8C88);
            ((NetFrontWork *)gNetFront)->chatRowFlag[i] = log->unkE80[line];
            x += width;
        }
        text = log->line[line];
        text[0x28] = 0;
        if (text != NULL) {
            ChatLog_SetLineColour(line, 2);
            draw_lobby_text(x, top + dy, z, text);
        }
        line++;
        if (line >= 50) {
            line = 0;
        }
    }
}
#pragma pop
