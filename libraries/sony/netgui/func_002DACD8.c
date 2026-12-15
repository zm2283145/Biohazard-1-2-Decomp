// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > netgui > func_002DACD8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DACD8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002DACD8 sceNetcnfifDataDump
#define printf scePrintf

extern void printf(const char *, ...);

extern char D_005FE170[];
extern char D_005FE190[];
extern char D_005FE1B0[];
extern char D_005FE1D0[];
extern char D_005FE1F0[];
extern char D_005FE210[];
extern char D_005FE230[];
extern char D_005FE250[];
extern char D_005FE270[];
extern char D_005FE290[];
extern char D_005FE2B0[];
extern char D_005FE2D0[];
extern char D_005FE2F0[];
extern char D_005FE310[];
extern char D_005FE330[];
extern char D_005FE350[];
extern char D_005FE370[];
extern char D_005FE390[];
extern char D_005FE3B0[];
extern char D_005FE3D0[];
extern char D_005FE3F0[];
extern char D_005FE410[];
extern char D_005FE430[];
extern char D_005FE450[];
extern char D_005FE470[];
extern char D_005FE490[];
extern char D_005FE4B0[];
extern char D_005FE4D0[];
extern char D_005FE4F0[];
extern char D_005FE510[];
extern char D_005FE530[];
extern char D_005FE550[];
extern char D_005FE570[];
extern char D_005FE590[];
extern char D_005FE5B0[];
extern char D_005FE5D0[];
// src: PES6 src/sdk/netcnfif/func_002DACD8.c func_002DACD8
void func_002DACD8(char *p) {
    printf(D_005FE170 /* "-----------------------\n" */);
    printf(D_005FE190 /* "attach_ifc       : \"%s\"\n" */, p);
    printf(D_005FE1B0 /* "attach_dev       : \"%s\"\n" */, p + 0x100);
    printf(D_005FE1D0 /* "dhcp_host_name   : \"%s\"\n" */, p + 0x200);
    printf(D_005FE1F0 /* "address          : \"%s\"\n" */, p + 0x300);
    printf(D_005FE210 /* "netmask          : \"%s\"\n" */, p + 0x400);
    printf(D_005FE230 /* "gateway          : \"%s\"\n" */, p + 0x500);
    printf(D_005FE250 /* "dns1_address     : \"%s\"\n" */, p + 0x600);
    printf(D_005FE270 /* "dns2_address     : \"%s\"\n" */, p + 0x700);
    printf(D_005FE290 /* "phone_numbers1   : \"%s\"\n" */, p + 0x800);
    printf(D_005FE2B0 /* "phone_numbers2   : \"%s\"\n" */, p + 0x900);
    printf(D_005FE2D0 /* "phone_numbers3   : \"%s\"\n" */, p + 0xA00);
    printf(D_005FE2F0 /* "auth_name        : \"%s\"\n" */, p + 0xB00);
    printf(D_005FE310 /* "auth_key         : \"%s\"\n" */, p + 0xC00);
    printf(D_005FE330 /* "peer_name        : \"%s\"\n" */, p + 0xD00);
    printf(D_005FE350 /* "vendor           : \"%s\"\n" */, p + 0xE00);
    printf(D_005FE370 /* "product          : \"%s\"\n" */, p + 0xF00);
    printf(D_005FE390 /* "chat_additional  : \"%s\"\n" */, p + 0x1000);
    printf(D_005FE3B0 /* "outside_number   : \"%s\"\n" */, p + 0x1100);
    printf(D_005FE3D0 /* "outside_delay    : \"%s\"\n" */, p + 0x1200);
    printf(D_005FE3F0 /* "ifc_type         : \"%d\"\n" */, *(int *)(p + 0x1300));
    printf(D_005FE410 /* "mtu              : \"%d\"\n" */, *(int *)(p + 0x1304));
    printf(D_005FE430 /* "ifc_idle_timeout : \"%d\"\n" */, *(int *)(p + 0x1308));
    printf(D_005FE450 /* "dev_type         : \"%d\"\n" */, *(int *)(p + 0x130C));
    printf(D_005FE470 /* "phy_config       : \"%d\"\n" */, *(int *)(p + 0x1310));
    printf(D_005FE490 /* "dialing_type     : \"%d\"\n" */, *(int *)(p + 0x1314));
    printf(D_005FE4B0 /* "dev_idle_timeout : \"%d\"\n" */, *(int *)(p + 0x1318));
    printf(D_005FE4D0 /* "dhcp             : \"%d\"\n" */, *(unsigned char *)(p + 0x1320));
    printf(D_005FE4F0 /* "dns1_nego        : \"%d\"\n" */, *(unsigned char *)(p + 0x1321));
    printf(D_005FE510 /* "dns2_nego        : \"%d\"\n" */, *(unsigned char *)(p + 0x1322));
    printf(D_005FE530 /* "f_auth           : \"%d\"\n" */, *(unsigned char *)(p + 0x1323));
    printf(D_005FE550 /* "auth             : \"%d\"\n" */, *(unsigned char *)(p + 0x1324));
    printf(D_005FE570 /* "pppoe            : \"%d\"\n" */, *(unsigned char *)(p + 0x1325));
    printf(D_005FE590 /* "prc_nego         : \"%d\"\n" */, *(unsigned char *)(p + 0x1326));
    printf(D_005FE5B0 /* "acc_nego         : \"%d\"\n" */, *(unsigned char *)(p + 0x1327));
    printf(D_005FE5D0 /* "accm_nego        : \"%d\"\n" */, *(unsigned char *)(p + 0x1328));
    printf(D_005FE170 /* "-----------------------\n" */);
}
