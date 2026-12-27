/* FILE 2 ONLY | online > lobby > menus > lobby_small_tables_f2.c */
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
void api_select();
void apis_dicname();
void convert_command_text_to_external_two_byte_romanization();
void func_005A4990();
void softkbd_stub_minus_one();

extern char D_005F8150[];
extern char D_005F8170[];

char D_005E1488[] = "\203A\203h\203\214\203X";

/* Used by set_num. */
void *D_005E7A28[2] = {
    D_005F8150, D_005F8170,
};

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

char D_00640035[] = "ID:";

char f2_D_005F31E0[] = "BOTTOM";
