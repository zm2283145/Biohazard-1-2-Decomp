/* FILE 1 ONLY | engine > starting up > engine_small_tables_f1.c */
/* The main program: small tables and strings. */
#include "common.h"

void UsbKb_Configure();
void UsbKb_FinishSetup();
void UsbKb_SetLeds();
void UsbKb_SkipStep();
void UsbKb_StartLibrary();
void UsbKb_WaitForKeyboard();
void prot_00();
void prot_01();
void prot_02();
void serialPutchar();

extern char D_00217F80[];
extern char D_00217F90[];
extern char D_00217FB0[];
extern char D_00217FC0[];
extern char D_00217FE0[];
extern char D_00218000[];
extern char D_00218010[];
extern char D_00218020[];
extern char D_00218030[];
extern char D_00218040[];
extern char D_00218070[];
extern char D_00218080[];
extern char D_00218090[];
extern char D_002180A0[];
extern char D_00218260[];
extern char D_0021AFB0[];
extern char D_0021E5A0[];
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
extern char D_00232740[];
extern char D_00232760[];
extern char D_00232B10[];
extern char D_00232B18[];
extern char D_00236620[];
extern char D_00236640[];
extern char D_00236660[];
extern char D_00236680[];
extern char D_002366A0[];
extern char D_002366C0[];
extern char D_002366E0[];
extern char D_00236700[];
extern char D_00236720[];
extern char D_00237E30[];
extern char D_00237E50[];
extern char D_00237E70[];
extern char D_00237E90[];
extern char D_00237EB0[];
extern char D_00237ED0[];
extern char D_00237EF0[];
extern char D_00237F10[];
extern char D_0023A070[];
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

void *D_001FE990[1] = {
    D_0021E5A0,
};

/* Used by DTX_Init, dtx_svr_proc. */
u32 dtx_rpc_id = 0x90000200;

void *D_0020CB68[1] = {
    D_0021F7F8,
};

/* Used by mwsfcre_CreateSfd. */
s32 mwsfd_packsize = 2048;

/* Used by lever_analog_to_digital. */
u8 gStickDirectionBits[16] = {
    8, 9, 9, 1, 1, 5, 5, 4, 4, 6, 6, 2, 2, 10, 10, 8,
};

void *D_00216770[13] = {
    D_00231B40, D_00231B50, D_00231B68, D_00231B78, D_00231B90, 0, 0, 0, D_00231BB0, D_00231BD0, D_00231BF0,
    D_00231C10, D_00231C30,
};

/* Used by get_hdd_install_msg_group. */
void *gHddInstallMessages[16] = {
    D_00217F90, D_00217F80, D_0023A070, D_00217FB0, D_00217FC0, D_00217FE0, D_00218000, D_00218010, D_00218020,
    D_00218030, D_00218040, D_00218040, D_00218070, D_00218080, D_00218090, D_002180A0,
};

/* Used by InetConnectAllCore. */
void (*gNetMsgHandlers[3])() = {
    prot_00, prot_01, prot_02,
};

/* Used by UsbKb_RunSetupStep. */
void (*jtbl_00219060[6])() = {
    UsbKb_SkipStep, UsbKb_StartLibrary, UsbKb_WaitForKeyboard, UsbKb_SetLeds, UsbKb_Configure,
    UsbKb_FinishSetup,
};

/* Used by get_item_use_rejection_text_unchecked. */
void *gPowerOffModes[2] = {
    D_00232740, D_00232760,
};

/* Used by get_plain_yes_no_label_unchecked. */
void *D_00239FF8[2] = {
    D_00232B10, D_00232B18,
};

/* Used by get_results_heading_group. */
void *D_0023A078[1] = {
    D_00218260,
};

/* Used by CnInetMcsInitialize, CnInetMcsReceive. */
s32 _mcs_sock = -1;

/* Used by build_texture_file_name. */
void *D_0023A080[1] = {
    D_00236620,
};

/* Used by build_texture_file_name. */
void *D_0023A084[1] = {
    D_00236640,
};

/* Used by build_texture_file_name. */
void *D_0023A088[1] = {
    D_00236660,
};

/* Used by build_texture_file_name. */
void *D_0023A08C[1] = {
    D_00236680,
};

/* Used by build_texture_file_name. */
void *D_0023A090[1] = {
    D_002366A0,
};

/* Used by build_texture_file_name. */
void *D_0023A094[1] = {
    D_002366C0,
};

/* Used by build_texture_file_name. */
void *D_0023A098[1] = {
    D_002366E0,
};

/* Used by build_texture_file_name. */
void *D_0023A09C[1] = {
    D_00236700,
};

/* Used by build_texture_file_name. */
void *D_0023A0A0[1] = {
    D_00236720,
};

/* Used by build_texture_file_name. */
void *D_0023A0A4[1] = {
    D_00237E30,
};

/* Used by build_texture_file_name. */
void *D_0023A0A8[1] = {
    D_00237E50,
};

/* Used by build_texture_file_name. */
void *D_0023A0AC[1] = {
    D_00237E70,
};

/* Used by build_texture_file_name. */
void *D_0023A0B0[1] = {
    D_00237E90,
};

/* Used by build_texture_file_name. */
void *D_0023A0B4[1] = {
    D_00237EB0,
};

/* Used by build_texture_file_name. */
void *D_0023A0B8[1] = {
    D_00237ED0,
};

/* Used by build_texture_file_name. */
void *D_0023A0BC[1] = {
    D_00237EF0,
};

/* Used by build_texture_file_name. */
void *D_0023A0C0[1] = {
    D_00237F10,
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
