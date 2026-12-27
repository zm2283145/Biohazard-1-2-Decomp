/* FILE 2 ONLY | engine > starting up > engine_small_tables_f2.c */
/* The main program: small tables and strings. */
#include "common.h"

void func_005D7A70();
void func_005D7B00();
void func_005D7CB0();
void func_005EFB90();
void func_005EFCD0();
void func_006CB1F0();
void func_006CB3E0();
void func_006CB800();
void func_006CB900();
void func_006CB930();
void prot_00();
void prot_01();
void prot_02();
void serialPutchar();

extern char D_00221BB0[];
extern char D_002263F8[];
extern char f2_D_002251A0[];
extern char gGame[];

/* Used by sceGsGetGParam. */
u32 gp[2] = {
    0x20001, 0x30001,
};

/* Used by kvprintf, printfloat, scePrintf. */
void (*putchar_hook[1])() = {
    serialPutchar,
};

void *D_001F1F38[1] = {
    D_00221BB0,
};

void *D_00202A10[1] = {
    f2_D_002251A0,
};

/* Used by DTX_Init, dtx_svr_proc. */
u32 dtx_rpc_id = 0x90000200;

void *D_00210BE8[1] = {
    D_002263F8,
};

/* Used by mwsfcre_CreateSfd. */
s32 mwsfd_packsize = 2048;

/* Used by lever_analog_to_digital. */
u8 gStickDirectionBits[16] = {
    8, 9, 9, 1, 1, 5, 5, 4, 4, 6, 6, 2, 2, 10, 10, 8,
};

/* Used by InetConnectAllCore. */
void (*gNetMsgHandlers[3])() = {
    prot_00, prot_01, prot_02,
};

s16 D_00249AA0[4] = {
    184, 64, 442, 64,
};

s16 D_00249AA8[2] = {
    409, 268,
};

s16 D_00249AAC[2] = {
    96, 22,
};

u32 D_00249AB0 = 0x80806080;

char D_00249AB8[] = "FEDCBAS";

void *D_00249AC0[1] = {
    gGame,
};

void *D_00249AC4[1] = {
    gGame,
};

s16 D_249AC8[4] = {
    -16384, 0, 0, 16384,
};

void (*D_249AD0[2])() = {
    func_005D7A70, func_005D7B00,
};

void (*D_249AD8[1])() = {
    func_005D7CB0,
};

u8 D_00249ADC[4] = {
    3, 5, 0, 0,
};

void (*jtbl_249B48[2])() = {
    func_005EFB90, func_005EFCD0,
};

u8 D_0023AFD8[2] = {
    0, 1,
};

void (*D_0023B248[2])() = {
    func_006CB1F0, func_006CB3E0,
};

void (*D_0024A250[4])() = {
    func_006CB800, func_006CB900, func_006CB930, func_006CB930,
};

/* Used by DeviceLoadDriver2. */
s32 INET_SMAP_LOCATION[20] = {
    8221984, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* The memory card configuration library's version tag, without an ending zero. */
char D_0021D080[16] = "PsIIlibscf  2800";

/* The disc library's version tag, without an ending zero. */
char D_001EDF00[16] = "PsIIlibcdvd 2800";
