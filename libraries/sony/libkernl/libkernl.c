// cc: ee-gcc2.9-991111-01 -O2 -G0 -DSKIP_ASM -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > libkernl.c */
/* Sony's kernel library (libkernl): waiting for the vertical blank, printing a float, and debug exception handlers.
   From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission):
   src/dds1/sdk/libkernl.c. */

#define _kDebugException D_0011D280
#define debugHandlers _kDebugHandler
#define printfPutchar putchar_hook
#include "sdk/common_3.h"
#include "sdk/sdk_libgcc.h"
#include "sdk/ps2asm.h"
#include "sdk/sdk_libkernl.h"

#define INTC_STAT (*(volatile u32 *)0x1000F000)
#define INTC_VBLANK_START 4

extern void (*printfPutchar)(s32 character);
extern void *debugHandlers[16];
extern char D_0021A648[];

void SetVSyncFlag(volatile u32 *flag, volatile u64 *result);
void kprintf(const char *format, ...);
s32 ftoi(u64 bits);
void _kDebugException();
void *SetVTLBRefillHandler(s32 index, void *handler);
void *SetVCommonHandler(s32 index, void *handler);

void *_kDebugHandler[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_0021A640[16] =
    "0.%d\0\0\0\0"
    "e+%d";

char D_0021A650[8] = "e%d";

/* Waits for the next vertical blank by watching the interrupt controller; clears its flag before and after. */
// src: DDS src/dds1/sdk/libkernl.c VSync
void VSync(void) {
    s32 enabled;

    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    while ((INTC_STAT & INTC_VBLANK_START) == 0) {
    }
    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
}

/* Waits for the next vertical blank as VSync does, or until the kernel sets flag; returns the value the kernel
   stores. */
// src: DDS src/dds1/sdk/libkernl.c VSync2
u64 VSync2(void) {
    volatile u32 flag = 0;
    volatile u64 result;
    s32 enabled;

    SetVSyncFlag(&flag, &result);
    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    while ((INTC_STAT & INTC_VBLANK_START) == 0 && flag == 0) {
    }
    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    return result;
}

/* Prints a float through kprintf as 0.dddddd and a power of ten. */
// src: DDS src/dds1/sdk/libkernl.c printfloat
void printfloat(f64 value) {
    s32 exponent = 0;
    s32 digits;

    if (value < 0.0) {
        value = 0.0 - value;
        printfPutchar('-');
    }
    if (value < 0.1) {
        /* @bug: 0.0 never leaves this loop. */
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = ftoi((u64)(value * 1000000.0));
    kprintf(D_0021A640 /* "0.%d" */, digits);
    if (exponent >= 0) {
        kprintf(D_0021A648 /* "e+%d" */, exponent);
    } else {
        kprintf(D_0021A650 /* "e%d" */, exponent);
    }
}

/* Registers the debug handler of exception index (1 to 13) and returns the one before it, or -1 for a bad index. */
// src: DDS src/dds1/sdk/libkernl.c SetDebugHandler
void *SetDebugHandler(s32 index, void *handler) {
    void *previous;

    if (((u32)index - 1) >= 13) {
        return (void *)-1;
    }

    previous = debugHandlers[index];
    debugHandlers[index] = handler;
    if (((u32)index - 1) < 3) {
        SetVTLBRefillHandler(index, _kDebugException);
    } else {
        SetVCommonHandler(index, _kDebugException);
    }
    return previous;
}
