// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libcdvd > text_00260000_s8_w4.c */
/* From Kingdom Hearts' decomp (ShayVD/kh1-decomp, MIT; its licence is in LICENSE beside this file): src/sdk/gcc991111/text_00260000_s8_w4.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_0046C610 SCE_CD_debug
#define D_0046C620 cb_semid
#define D_0046C624 Init_seq
#define D_0046C628 _sceCd_ncmd_semid
#define D_0046C62C _sceCd_scmd_semid
#define D_0046C634 _sceCd_ee_read_mode
#define D_0046C638 _ncmd_bind
#define D_0046C63C _icmd_bind
#define D_0046C640 _sf_bind
#define D_0046C644 _scmd_dr_bind
#define D_0046C648 _scmd_bind
#define D_0046C64C _it_bind
#define D_0046C650 D_001E9ED4
#define D_0046D800 _sceCd_scmdrdata
#define D_00493218 D_00219238
#define D_00493238 D_00219258
#define D_00673350 my_thid
#define D_00673568 cdit
#define D_006735C0 _i_mode
#define func_00260738 sceSifWriteBackDCache
#define func_00269830 cmd_sem_init
#define func_002698c8 cdvd_exit
#define func_00269a18 PowerOffCB
#include "sdk/common_7.h"

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

void scePrintf(const char *fmt, ...);

void sceSifInitRpc(s32 mode);

s32 sceSifBindRpc(void *client, u32 rpc, s32 mode);

s32 sceSifCallRpc(void *client, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize, void *end_func, void *end_para);

s32 GetThreadId(void);

void func_00260738(void *addr, s32 size);

void func_00269830(void);

void func_002698c8(void);

void func_00269a18(void);

s32 sceCdSyncS(s32 mode);

#define VS(x) (*(volatile s32 *)&(x))
#define UNC(x) (*(s32 *)((u32)&(x) | 0x20000000))

typedef struct { u8 pad[0x24]; void *server; } SifClient;

extern s32 D_0046C610, D_0046C620, D_0046C624, D_0046C628, D_0046C62C, D_0046C634, D_0046C638, D_0046C63C, D_0046C640, D_0046C644, D_0046C648, D_0046C64C, D_0046C650;

extern s32 D_00673350;

extern u8 D_00673568[];

extern s32 D_006735C0;

extern s32 D_0046D800[];

extern char D_00493218[], D_00493238[];

s32 _it_bind = -1;

char D_00219238[32] = "Libcdvd bind err %d CD_Init %d\n";

char D_00219258[16] = "Libcdvd Exit\n";

s32 D_001E9ED4 = 0;

s32 cb_semid = -1;

s32 Init_seq = 0;

unsigned int _sceCd_rcmd_semid[2] = {
    0xFFFFFFFFU, 0x00000000U,
};

// src: KH1 src/sdk/gcc991111/text_00260000_s8_w4.c sceCdInit
s32 sceCdInit(s32 mode)  {
    s32 r, b, j;
    s32 v3, v1, v2;
    s32 *res;
    if (sceCdSyncS(1)) return 0;
    sceSifInitRpc(0);
    j = GetThreadId();

    VS(D_0046C624) = 1;
    D_00673350 = j;
    D_0046C640 = -1;
    D_0046C638 = -1;
    D_0046C648 = -1;
    D_0046C644 = -1;
    VS(D_0046C64C) = -1;
    D_0046C63C = -1;
    D_0046C634 = 0;
    D_0046C650++;

    while (1) {
        if ((b = sceSifBindRpc(D_00673568, 0x80000592, 0)) < 0) {
            if (D_0046C610 > 0) scePrintf(D_00493218, b, D_0046C650);
            j = 0x100000;
            while (--j != -1);
            continue;
        }
        if (((SifClient *)D_00673568)->server) {
            D_006735C0 = mode;
            D_0046C64C = 0;
            func_00260738(&D_006735C0, 4);
            res = D_0046D800;
            if (sceSifCallRpc(D_00673568, 0, 0, &D_006735C0, 4, res, 16, 0, 0) < 0) {
                VS(D_0046C624) = 0;
                return 0;
            }
            break;
        }
        j = 0x100000;
        while (--j != -1);
    }
    r = 1;
    v1 = UNC(res[1]);
    v2 = UNC(res[2]);
    v3 = UNC(res[3]);
    if (v3 != 255) {
        if (v3 == 254) D_0046C610 = 1;
        else if (v1 / 256 < 2 || v2 / 256 < 2) r = 2;
    }
    VS(D_0046C624) = 0;
    switch (mode) {
    case 0:
    case 1:
        break;
    case 5:
        if (D_0046C610 > 0) scePrintf(D_00493238);
        func_002698c8();
        VS(D_0046C628) = -1;
        VS(D_0046C62C) = -1;
        VS(D_0046C620) = -1;
        goto out;
    }
    func_00269830();
    func_00269a18();
out:
    return r;
}
