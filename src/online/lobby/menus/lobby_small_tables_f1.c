/* FILE 1 ONLY | online > lobby > menus > lobby_small_tables_f1.c */
/* NETWK.BIN: small tables, menu labels and format strings of the online lobby. */
#include "common.h"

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
void api_none();
void api_select();
void apis_dicname();
void convert_command_text_to_external_two_byte_romanization();
void func_005A4990();

extern char D_005F2B40[];
extern char D_005F2B48[];
extern char D_005F2B50[];
extern char D_005F8150[];
extern char D_005F8170[];

/* Used by set_num. */
void *D_005E7A28[2] = {
    D_005F8150, D_005F8170,
};

void (*D_005E8360[63])() = {
    api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none, convert_command_text_to_external_two_byte_romanization,
    convert_command_text_to_external_two_byte_romanization, api_none, api_none, api_henkan, api_movekh,
    api_movekh, api_moveblk, api_moveblk, api_allfix, api_select, api_none, api_none, api_dicopen, api_dicclose,
    func_005A4990, func_005A4990, apis_dicname, api_khlong, api_khshort, api_backbunsetu, api_nextbunsetu,
    api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan,
    api_khhenkan, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none, api_none,
};

u32 D_005E95E0[76] = {
    0, 0, 0, 0, 0x79, 0, 0, 0x25, 0, 0, 0x10068, 0, 0, 0x20068, 0, 0, 0x30068, 0, 0, 0x40068, 0, 0, 0x50068, 0,
    0, 0x60068, 0, 0, 0x70068, 0, 0, 0x80068, 0, 0, 0x69, 0, 0x5aab20, 0x69, 0x100, 0x5aab20, 0x9007a, 0,
    0x5aac10, 0xa007a, 0x100, 0x5aac10, 0xb007a, 0x200, 0x5aac10, 0xc007a, 0x300, 0x5aac10, 0xd007a, 0x400,
    0x5aac10, 0xe007a, 0x500, 0x5aac10, 0xf007a, 0x600, 0x5aac10, 0x10007a, 0x700, 0x5aac10, 0xffff, 0, 0, 0,
    0x7c, 0, 0x5aac00, 0xffff, 0, 0, 0, 0,
};

char D_005FE138[] = "1";

/* Used by draw_message_box_text, from the second entry. */
char *D_005DF1F8[3] = {
    D_005F2B40, D_005F2B48, D_005F2B50,
};
