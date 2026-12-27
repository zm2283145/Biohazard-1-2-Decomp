// cc: ee-gcc2.9-991111-01 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_5.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_5.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_0048AB18 semaid_rpc
#define D_004F5780 USBKB
#define D_004F5820 cdUsbKeybd

extern int D_0048AB18;

extern char D_004F5820[];

extern void WaitSema(int);

extern void SignalSema(int);

extern int SetResult(void);

extern int sceSifCheckStatRpc(void *);

#ifndef VERSION_F2
int SetResult_SetLEDMode();

int SetResult_SetLEDStatus();
#endif
int SetResult_GetInfo();
int SetResult_Read();
void SetResult_GetLocation();
#ifdef VERSION_F2
void func_001DD150();
void func_001DD170();
#endif

#ifdef VERSION_F2
void * const dat_0048AB00[6] = {
    0, (void *const)SetResult_GetInfo, (void *const)SetResult_Read, (void *const)SetResult_GetLocation,
    (void *const)func_001DD150, (void *const)func_001DD170,
};
#else
void * const dat_0048AB00[6] = {
    0, (void *const)SetResult_GetInfo, (void *const)SetResult_Read, (void *const)SetResult_GetLocation,
    (void *const)SetResult_SetLEDStatus, (void *const)SetResult_SetLEDMode,
};
#endif

// src: SYPHON src/lib/usbkb/usbkb_5.c sceUsbKbSync
int sceUsbKbSync(int mode, int *out)  {
    if (D_0048AB18 == -1) return -1;
    switch (mode) {
    case 0:
        WaitSema(D_0048AB18);
        *out = SetResult();
        SignalSema(D_0048AB18);
        return 0;
    case 1:
        if (sceSifCheckStatRpc(D_004F5820) == 0) {
            *out = SetResult();
            return 0;
        }
        return 1;
    }
    return -11;
}

#include "libgcc/types_7.h"

void iSignalSema(int);

// src: SYPHON src/lib/usbkb/usbkb_5.c rpccall_end
void rpccall_end(void)  {
    iSignalSema(D_0048AB18);
}

typedef int (*Fn223410)(void);

/* One keyboard's key repeat state, counted up once per vertical blank while a key is held. */
typedef struct {
    int state;
    int count;
    int unk8;
    int unkC;
} KbdRepeat;

typedef struct {
    char unk0[0x10];
    KbdRepeat repeat;
    char unk20[0x18];
} KbdDevice;

typedef struct {
    int device_count;
    KbdDevice *devices;
    char pad[0x88];
    int mode;
    int f94;
    int f98;
} G223410;

extern G223410 D_004F5780;

extern void * const dat_0048AB00[6];

// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult
int SetResult(void)  {
    int r = 0;
    int m = D_004F5780.mode;
    if (m >= 1 && m <= 5) r = ((Fn223410*)dat_0048AB00)[m]();
    D_004F5780.mode = 0;
    D_004F5780.f98 = 0;
    return r;
}

/* The vertical blank interrupt: advances the repeat counter of every keyboard that is repeating a key. */
// src: SYPHON src/lib/usbkb/usbkb_5.c vblank_e_handler
int vblank_e_handler(void) {
    int i;

    for (i = 0; i < D_004F5780.device_count; i++) {
        KbdRepeat *repeat = &D_004F5780.devices[i].repeat;

        if (repeat->unk8 > 0 && repeat->unkC > 0 && repeat->state != 0 && repeat->state >= 0 && repeat->state < 3) {
            repeat->count++;
        }
    }
    __asm__ __volatile__("sync"); /* match: end of an interrupt handler */
    __asm__ __volatile__("ei");
    return 0;
}
