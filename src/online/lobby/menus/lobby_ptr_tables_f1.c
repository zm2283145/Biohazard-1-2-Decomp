/* FILE 1 ONLY | online > lobby > menus > lobby_ptr_tables_f1.c */
/* NETWK.BIN: initialized lobby command handler, HTML tag, keyboard, and UI pointer tables. */
#include "common.h"
#include "src/online/lobby/menus/lobby_ptr_tables_f1.h"

u32 D_005E19C0[8] = {
    (u32)end_wait_and_reset_browser, (u32)end_wait_and_request_url, (u32)end_wait_and_reload_page,
    (u32)wait_for_cancel_then_quit_one, (u32)wait_for_cancel_then_quit_two, (u32)wait_for_answer_then_show_error,
    (u32)wait_for_cancel_then_show_error, (u32)Page_WaitPostThenLeave,
};

u32 D_005F5240[8] = {
    0x50824F82U, 0x52825182U, 0x54825382U, 0x56825582U, 0x58825782U, 0x00000000U, 0x00000000U, 0x00000000U,
};
