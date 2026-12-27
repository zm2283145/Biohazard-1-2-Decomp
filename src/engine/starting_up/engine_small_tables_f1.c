/* FILE 1 ONLY | engine > starting up > engine_small_tables_f1.c */
/* The main program: small tables and strings. */
#include "common.h"

void prot_00();
void prot_01();
void prot_02();
void serialPutchar();

extern char D_00218260[];
extern char D_0021AFB0[];
extern char D_0021F7F8[];
extern char D_00231B40[];
extern char D_00231B50[];
extern char D_00231B68[];
extern char D_00231B78[];
extern char D_00231B90[];
extern char D_00231BB0[];
extern char D_00231BD0[];
extern char D_00231BF0[];
extern char D_00231C10[];
extern char D_00231C30[];
extern char D_00232B10[];
extern char D_00232B18[];
extern char D_0023B5B8[];
extern char D_0023B5E8[];
extern char D_005E2568[];
extern char D_005E2F60[];
extern char D_005F3628[];

/* Used by sceGsGetGParam. */
u32 gp[2] = {
    0x20001, 0x30001,
};

/* Used by kvprintf, printfloat, scePrintf. */
void (*putchar_hook[1])() = {
    serialPutchar,
};

void *D_001EDEB8[1] = {
    D_0021AFB0,
};

/* Used by DTX_Init, dtx_svr_proc. */
u32 dtx_rpc_id = 0x90000200;

void *D_0020CB68[1] = {
    D_0021F7F8,
};

void *D_00216770[13] = {
    D_00231B40, D_00231B50, D_00231B68, D_00231B78, D_00231B90, 0, 0, 0, D_00231BB0, D_00231BD0, D_00231BF0,
    D_00231C10, D_00231C30,
};

/* Used by InetConnectAllCore. */
void (*gNetMsgHandlers[3])() = {
    prot_00, prot_01, prot_02,
};

/* Used by get_plain_yes_no_label_unchecked. */
void *D_00239FF8[2] = {
    D_00232B10, D_00232B18,
};

/* Used by get_results_heading_group. */
void *D_0023A078[1] = {
    D_00218260,
};

/* Used by build_model_from_raw_sections, find_asset_handle_at_offset, func_001CFC50 and others. */
s32 gAssetKeyBase = -1;

s32 D_0023AC84 = 32768;

void *gStatusBarLabels[2] = {
    D_005E2568, D_0023B5B8,
};

char D_0023B5C8[] = "\n";

char D_0023B5CC[] = "\n";

char D_0023B5D0[] = "\202\315\202\242";

char D_0023B5D8[] = "\202\242\202\242\202\246";

char D_0023B5E0[] = "\226\337\202\351";

void *gNetErrorDialogTexts[3] = {
    D_005E2F60, D_0023B5E8, D_005F3628,
};

char gEntityChars[] = "<>\"& ";

/* Used by DeviceLoadDriver2. */
s32 INET_SMAP_LOCATION = 8539040;

/* The memory card configuration library's version tag, without an ending zero. */
char D_002176C0[16] = "PsIIlibscf  2800";

/* The disc library's version tag, without an ending zero. */
char D_001E9E80[16] = "PsIIlibcdvd 2800";

extern char D_00231C48[];
extern char D_00231C50[];
extern char D_00231C58[];
extern char D_00231C60[];
extern char D_00231C68[];

/* The first piece of each scenario's name, for saves and the record page. */
char *D_002167B0[8] = {
    D_00231C48, D_00231C50, D_00231C58, D_00231C60, D_00231C68,
};
