/* FILE 1 ONLY | online > disc check > dnas_connect_f1.c */
/* NETDNAS.BIN (File 1): the wrapper that runs DNAS authentication for the game, one step per call (an older form than
   File 2's func_006AF0B0). */
#include "dnas2.h"

/* What sceDNAS2InitNoHDD is given: 0x14 bytes. */
typedef struct DnasInitArg {
    s32 unk0;
    void *unk4;
    s32 unk8;
    void *unkC;
    s32 unk10;
} DnasInitArg;

typedef struct NetInfo {
    u8 unk0[8];
    s32 unk8;
} NetInfo;

extern s32 *CurDevice;
extern NetInfo *gPadInputPorts;
extern u8 D_0023B8F0[8];
extern s8 D_0023C0B8;
extern s32 D_0023C238;     /* calls spent in the current step */
extern s32 D_0023C240;     /* the DNS client was set up here */
extern s32 D_0023C244;     /* last error */
extern char MyDomain[];
extern u8 D_00764CE0[];
extern char D_0080C730[]; /* proxy "host:port" */
extern u8 D_0080C830[];   /* the last status seen */
extern u8 D_0080C840[];   /* the copy of D_00764CE0 DNAS is given */
extern char D_0068B858[];
extern char D_0068B967[];

void *memset(void *dst, int c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
int memcmp(const void *a, const void *b, u32 n);
void *strncpy(void *dst, const void *src, u32 n);
u32 strlen(const char *s);
int atoi(const char *s);
s32 sceCdDiskReady(s32 mode);
s32 sceCdStandby(void);
s32 sceCdSync(s32 mode);
s32 CpInetDnsDispose(void);
s32 CpInetDnsInitialize(char *domain, s32 primary, s32 secondary);
s32 CpInetInterfaceProblemEnable(s32 on);
void CpInetHttpResolvCacheInitialize(void);
void CpInetHttpInitialize(void);
void InetDnsSetAll(void);
s32 sceDNAS2InitNoHDD(DnasInitArg *arg, s32 arg1, void *arg2, void *arg3, s32 arg4);
s32 sceDNAS2AuthInstall(void);
s32 sceDNAS2AuthNetStart(void);
s32 sceDNAS2Shutdown(void);
s32 sceDNAS2Abort(void);
s32 sceDNAS2GetStatus(DnasStatus *status);
s32 sceDNAS2SetProxy(s32 mode, const char *host, u16 port);

/* One step of the connection: 1 when done, -1 once it has failed and cleaned up, 0 otherwise. `step` is the state,
   `time` the seconds spent so far and `progress` the 0 to 100 shown to the player.
   File 1 only. */
s32 func_007437E0(s8 *step, s16 *time, s16 *progress, s8 install) {
    DnasInitArg arg;
    DnasStatus status;
    char *p;

    switch (*step) {
    case 0:
        D_0023C244 = 0;
        D_0023C240 = 0;
        if (*CurDevice == 2 && gPadInputPorts->unk8 == 0x4300) {
            D_0023C240 = 1;
        }
        if (D_0023C240 != 0) {
            CpInetDnsDispose();
        }
        CpInetInterfaceProblemEnable(0);
        *step = 15;
        *progress = 0;
        D_0023C238 = 0;
        break;
    case 15:
        if (D_0023C238 % 15 == 0) {
            (*progress)++;
        }
        if (D_0023C238++ >= 60) {
            D_0023C238 = 0;
            *step = 16;
        }
        break;
    case 16:
        if (sceCdStandby() == 1) {
            *step = 17;
        }
        break;
    case 17:
        if (sceCdSync(1) == 0) {
            *step = 1;
        }
        break;
    case 1:
        if (D_0023C240 != 0) {
            CpInetDnsInitialize(MyDomain, 0x79F3D5CA, 0);
        }
        if (install == 0) {
            CpInetHttpResolvCacheInitialize();
            CpInetHttpInitialize();
        }
        sceCdDiskReady(0);
        memcpy(D_0080C840, D_00764CE0, 0x10000);
        (*step)++;
        *progress = 5;
        break;
    case 2:
        memset(D_0080C830, 0, 0x10);
        memset(&arg, 0, sizeof(arg));
        arg.unk0 = 1;
        arg.unkC = D_0080C840;
        arg.unk10 = 0x10000;
        arg.unk4 = D_0023B8F0;
        arg.unk8 = 8;
        D_0023C244 = sceDNAS2InitNoHDD(&arg, 0x30, 0, 0, 0);
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        (*step)++;
        *progress = 10;
        break;
    case 3:
        if (D_0023C0B8 != 0) {
            /* match: the cast repeats the sign extension */
            if ((s8)(s32)D_0023C0B8 & 2) {
                strncpy(D_0080C730, D_0068B858, 0x100);
            } else {
                strncpy(D_0080C730, D_0068B967, 0x100);
            }
            p = D_0080C730 + strlen(D_0080C730) - 1;
            do {
                if (*p == ':') {
                    break;
                }
                p--;
            } while (D_0080C730 < p);
            if (D_0080C730 < p) {
                *p = 0;
                D_0023C244 = sceDNAS2SetProxy(1, D_0080C730, atoi(p + 1));
            }
        }
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        (*step)++;
        *progress = 20;
        break;
    case 4:
        if (install == 0) {
            D_0023C244 = sceDNAS2AuthNetStart();
        } else {
            D_0023C244 = sceDNAS2AuthInstall();
        }
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        *step = 10;
        *progress = 30;
        break;
    case 10:
        memset(&status, 0, sizeof(status));
        D_0023C244 = sceDNAS2GetStatus(&status);
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        if (memcmp(D_0080C830, &status, sizeof(status)) != 0) {
            if (*progress < 80) {
                *progress += 10;
            }
            if (status.unk0 == 5) {
                memcpy(D_0080C830, &status, sizeof(status));
                *step = 100;
                break;
            }
            if (status.unk0 == 6 || status.unk0 == 7) {
                D_0023C244 = status.unk4;
                *step = 99;
                break;
            }
        }
        memcpy(D_0080C830, &status, sizeof(status));
        if (*time > 60) {
            D_0023C244 = sceDNAS2Abort();
            *step = 90;
        }
        break;
    case 90:
        memset(&status, 0, sizeof(status));
        D_0023C244 = sceDNAS2GetStatus(&status);
        if (status.unk0 == 2) {
            D_0023C244 = 127;
            *step = 99;
        }
        break;
    case 99:
        *step = 0;
        sceDNAS2Shutdown();
        CpInetInterfaceProblemEnable(1);
        if (D_0023C240 != 0) {
            CpInetDnsDispose();
            *step = 98;
        } else {
            return -1;
        }
        break;
    case 98:
        *step = 0;
        InetDnsSetAll();
        return -1;
    case 100:
        *step = 127;
        D_0023C244 = sceDNAS2Shutdown();
        CpInetInterfaceProblemEnable(1);
        if (D_0023C240 != 0) {
            CpInetDnsDispose();
            *step = 101;
        }
        if (*progress < 90) {
            *progress = 90;
        }
        break;
    case 101:
        *step = 127;
        InetDnsSetAll();
        break;
    case 127:
        *step = 0;
        if (*progress < 100) {
            *progress = 100;
        }
        return 1;
    }
    return 0;
}
