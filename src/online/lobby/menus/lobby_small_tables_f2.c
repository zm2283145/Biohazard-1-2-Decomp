/* FILE 2 ONLY | online > lobby > menus > lobby_small_tables_f2.c */
/* NETWK.BIN: small tables, menu labels and format strings of the online lobby. */
#include "common.h"

/* An HTML attribute and the function that reads it. */
typedef struct {
    u8 *name;
    s32 id;
    s32 unk8;
    void (*read)();
} TagHandler;

void api_allfix();
void api_backbunsetu();
void api_dicclose();
void api_dicopen();
void api_henkan();
void api_khhenkan();
void api_khlong();
void api_khshort();
void api_moveblk();
void api_movekh();
void api_nextbunsetu();
void api_select();
void apis_dicname();
void convert_command_text_to_external_two_byte_romanization();
void finish_row_tag();
void func_005A4990();
void read_row_bgcolor_attribute();
void softkbd_stub_minus_one();
void tagAct_321();
void tagAct_322();

extern char D_0024A808[];
extern char D_0024A810[];
extern char D_0024A818[];
extern char D_0024A820[];
extern char D_0024A828[];
extern char D_0024A830[];
extern char D_0024B36C[];
extern char D_0024B370[];
extern char D_005E14B0[];
extern char D_005E14F0[];
extern char D_005E1520[];
extern char D_005E1560[];
extern char D_005E1580[];
extern char D_005E15A0[];
extern char D_005E15D0[];
extern char D_005E1600[];
extern char D_005E1630[];
extern char D_005E1880[];
extern char D_005E18A0[];
extern char D_005E18C0[];
extern char D_005E18F0[];
extern char D_005E1980[];
extern char D_005E19C0[];
extern char D_005F2B78[];
extern char D_005F2B90[];
extern char D_005F3BB8[];
extern char D_005F6C90[];
extern char D_005F6CB0[];
extern char f2_D_005F2B28[];

char D_005DCFB8[] = "\203t\203\214\203\223\203h\203\212\203X\203g";

char D_005DCFC8[] = "\224\255\214\276\216\322\225\\\216\246\220\330\221\326";

char D_005E1458[] = " \215\304\223\307\202\335\215\236\202\335";

char D_005E1468[] = " \203l\203b\203g\217I\227\271";

char D_005E1478[] = "  \202d\202w\202h\202s";

char D_005E1488[] = "\203A\203h\203\214\203X";

/* Used by BsStrtblGet. */
void *gBrowserMenuLabels[3] = {
    D_005E1458, D_005E1468, D_005E1478,
};

/* Used by BsStrtblGet. */
void *gLoginDialogTexts[11] = {
    D_005E14B0, D_0024B36C, D_0024B370, D_005E14F0, D_005E1520, D_005E1560, D_005E1580, D_005E15A0, D_005E15D0,
    D_005E1600, D_005E1630,
};

/* Used by BsStrtblGet. */
void *gRegisterDialogTexts[7] = {
    D_005E1880, D_0024A808, D_0024A810, D_005E18A0, D_0024A818, D_005E18C0, D_005E18F0,
};

/* Used by BsStrtblGet. */
void *gNetErrorDialogTexts[5] = {
    D_005E1980, D_0024A820, D_005E19C0, D_0024A828, D_0024A830,
};

TagHandler D_005E2230[4] = {
    { (u8 *)D_005F3BB8, 2, 2, finish_row_tag },
    { (u8 *)f2_D_005F2B28, 6, 15, tagAct_321 },
    { (u8 *)D_005F2B90, 7, 15, tagAct_322 },
    { (u8 *)D_005F2B78, 8, 15, read_row_bgcolor_attribute },
};

/* Used by set_num. */
void *D_005E7A28[2] = {
    D_005F6C90, D_005F6CB0,
};

/* Used by read_head. */
char title[] = "ASK Copyright (C) ACCESS CO.,LTD.";

void (*D_005E6E70[63])() = {
    softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one, convert_command_text_to_external_two_byte_romanization,
    convert_command_text_to_external_two_byte_romanization, softkbd_stub_minus_one, softkbd_stub_minus_one,
    api_henkan, api_movekh, api_movekh, api_moveblk, api_moveblk, api_allfix, api_select,
    softkbd_stub_minus_one, softkbd_stub_minus_one, api_dicopen, api_dicclose, func_005A4990, func_005A4990,
    apis_dicname, api_khlong, api_khshort, api_backbunsetu, api_nextbunsetu, api_khhenkan, api_khhenkan,
    api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one, softkbd_stub_minus_one,
    softkbd_stub_minus_one, softkbd_stub_minus_one,
};

/* Used by PlayerList_Build, PlayerList_DrawLine. */
s16 D_005E8118[7] = {
    120, 152, 184, 216, 248, 280, 312,
};

/* Used by PlayerList_DrawCursorMark. */
s16 D_005E8128[7] = {
    124, 156, 188, 220, 252, 284, 316,
};

/* Used by PlayerList_DrawCaptions. */
s16 D_005E8138[7] = {
    120, 152, 184, 216, 248, 280, 312,
};

char D_005EF508[] = "\202\261\202\314\202h\202c";

char D_005EF538[] = "\202g\202m";

char D_005EF748[] = "\223\374  \216\272";

char D_005EF8B8[] = "ID";

char D_005EF9D8[] = "HEADS";

char D_005EFA18[] = "ID:";

char D_005EFA68[] = "\223o\230^\220\330\202\350\221\326\202\246";

char D_005EFA78[] = "\223o\230^\215\317\202\335";

char D_005EFA88[] = " HN\225\317\215X";

char D_005EFAC8[] = "\202\240\202\350";

char D_005EFB18[] = "\202n\202m";

char D_005EFB48[] = "\224\255\214\276\216\322\210\352\227\227";

char D_005EFB58[] = "\223\301\222\350\202\314\220l\202\360\221{\202\267";

char D_005EFB88[] = "\203l\203b\203g\217I\227\271";

char D_005EFB98[] = "\202d\202w\202h\202s";

char D_005EFBA8[] = "\203\213\201[\203\213";

/* Used by draw_id_and_handle_windowsF2. */
char f2_D_005F1268[] = "%s %s";

char f2_D_005F1468[] = "\203p\203X\203\217\201[\203h\202\315";

char D_005F1478[] = "\216Q\211\301\202\265\202\334\201`\202\267";

char D_005F1488[] = "\225\224\211\256\215\354\202\350\202\334\201`\202\267";

char D_005F1498[] = "EASY";

/* Used by Link_Follow. */
char gLinkExit[] = "mmbb://EXIT;";

/* Used by Link_Follow. */
char gLinkArgSeparator[] = ";";

/* Used by Link_Follow. */
char gAnchorMark[] = "#";

char D_005F2508[] = "file://";

char D_005F2AD0[] = "<AREA";

char f2_D_005F2C40[] = "USEMAP";

/* Used by Html_Comment, Html_ParseSome. */
char gStrCommentEnd[] = "-->";

char f2_D_005F31E0[] = "BOTTOM";

/* Used by read_meta_http_equiv_attribute. */
char gHtmlRefreshWord[] = "REFRESH";

/* Used by get_numeric_parameter5. */
char gStrHash[] = "#";

/* Used by PlazaMenu_DrawPlayerCounts. */
char f2_D_005F8DF8[] = "%4d%s(%s%4d%s)";

/* Used by PlazaMenu_DrawLobbyTab. */
char f2_D_005F8E08[] = "%4d\220l";

/* Used by RoomSummary_DrawTexts, draw_room_entry_page. */
char D_005FA508[] = "%s%s";

/* Used by PlayRecord_FillPage. */
char f2_D_005F90C8[] = "%10d\203|\203C\203\223\203g";

/* Used by PlayRecord_FillPage. */
char f2_D_005F90D8[] = "%s=%3d\201\223  ";

/* Used by PlayRecord_FillPage. */
char f2_D_005F90E8[] = "%7d.%03dkm";

/* Used by PlayRecord_FillPage. */
char f2_D_005F90F8[] = "%3d\201\223";

/* Used by draw_friend_list_heading. */
char D_005FA808[] = "%s%4d%s%s%2d%s";

/* Used by draw_friend_list_heading. */
char D_005FA818[] = "%s%4d%s    %s";

/* Used by draw_friend_list_heading. */
char D_005FA828[] = "%s%2d%s";

u8 f2_D_005F92E0[4] = {
    221, 0, 0, 0,
};

/* Used by func_005B8390. */
char f2_D_005F9498[] = "HN:%s";

/* Used by yn_netcnf_work_to_ifc. */
char D_005FB358[] = "*";

char D_005F9D38[] = "\214\210\222\350";

/* Used by yn_connect_font_sub. */
char D_005FC628[] = "\220\332\221\261\213@\212\355:%s/%s";

/* Used by yn_hard_font_sub. */
char D_005FDD78[] = "%s/%s";

/* Used by Yn_PrintSlotLine. */
char D_005FC9A8[] = "%s";

/* Used by PlayerSlot_DrawDetails. */
char D_005FE678[] = "%s%s";

/* Used by WriteMail_TakeSendAnswer. */
char D_005FD1F8[] = "\201yID:%s\201z<BR>";

/* Used by WriteMail_TakeSendAnswer. */
char D_005FD208[] = "<BR><BR>";

char D_005FD218[] = "DUMMY";

/* Used by RoomSlots_DrawMember. */
char D_005FD340[] = "%s%s";

/* Used by RoomSlots_DrawCount. */
char D_005FD348[] = "\207]%02d";
