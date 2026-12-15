// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > Dk271AF8.c */
/* Sony's device library (libdev): the states of the two vector units and their VIFs, and pausing, resetting and
   feeding the VIFs.
   From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission):
   src/Dk271AF8.cpp. */

#include "sdk/common_2.h"

typedef int u128 __attribute__((mode(TI)));

#define HWREG(a) (*(volatile u32 *)(a))
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))

/* VIF0's registers, as the snapshot below stores them. */
typedef struct {
    u32 row[4]; /* 0x00 */
    u32 col[4]; /* 0x10 */
    u32 mask;   /* 0x20 */
    u32 code;   /* 0x24 */
    u32 stat;   /* 0x28 */
    u16 itop;   /* 0x2C */
    u16 itops;  /* 0x2E */
    u16 mark;   /* 0x30 */
    u16 num;    /* 0x32 */
    u8 err;     /* 0x34 */
    u8 cl;      /* 0x35: the two halves of CYCLE */
    u8 wl;      /* 0x36 */
    u8 mode;    /* 0x37 */
} Vif0Regs; /* size 0x38 */

/* The same for VIF1, which also has the double buffer's registers. */
typedef struct {
    u32 row[4]; /* 0x00 */
    u32 col[4]; /* 0x10 */
    u32 mask;   /* 0x20 */
    u32 code;   /* 0x24 */
    u32 stat;   /* 0x28 */
    u16 itop;   /* 0x2C */
    u16 itops;  /* 0x2E */
    u16 base;   /* 0x30 */
    u16 ofst;   /* 0x32 */
    u16 top;    /* 0x34 */
    u16 tops;   /* 0x36 */
    u16 mark;   /* 0x38 */
    u16 num;    /* 0x3A */
    u8 err;     /* 0x3C */
    u8 cl;      /* 0x3D: the two halves of CYCLE */
    u8 wl;      /* 0x3E */
    u8 mode;    /* 0x3F */
} Vif1Regs; /* size 0x40 */

int classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate(void);
int classify_VIF1_status_by_low_state_stall_and_interrupt_masks_candidate(void);
void sceVu0MemReadQ(void *dst, unsigned int addr);

/* Sets whether VU0 stops on the D bit (FBRST bit 2). */
// src: BOKURA src/Dk271AF8.cpp func_00271D48
void set_or_clear_VU_control_vi28_bit_two_on_argument_equals_one(s32 a) {
    u32 r;

    CFC2(r, vi28);
    if (a == 1) r |= 4;
    else r &= ~4;
    CTC2(r, vi28);
}

/* Sets whether VU0 stops on the T bit (FBRST bit 3). */
// src: BOKURA src/Dk271AF8.cpp func_00271D78
void set_or_clear_VU_control_vi28_bit_three_on_argument_equals_one(s32 a) {
    u32 r;

    CFC2(r, vi28);
    if (a == 1) r |= 8;
    else r &= ~8;
    CTC2(r, vi28);
}

/* VU0's state: 1 stopped by the D bit, 2 by the T bit, 3 by a forced break, 4 running, 0 idle. */
// src: BOKURA src/Dk271AF8.cpp func_00271DC8
int classify_VU0_status_bits_in_priority_two_four_eight_one_candidate(void) {
    u32 r;
    CFC2(r, vi29);
    if (r & 2) return 1;
    if (r & 4) return 2;
    if (r & 8) return 3;
    if (r & 1) return 4;
    return 0;
}

/* 1 while VU0 or VU1 runs. */
// src: BOKURA src/Dk271AF8.cpp func_00272100
int sceVuCheckBusy(void) {
    u32 r;

    CFC2(r, vi29);
    if ((r & 0xF) == 1) return 1;
    if ((r & 0xF00) == 0x100) return 1;
    return 0;
}

/* VU1's state: 1 stopped by the D bit, 2 by the T bit, 3 by a forced break, 4 running, 0 idle. */
// src: BOKURA src/Dk271AF8.cpp func_00272300
int classify_VU1_status_bits_in_priority_200_400_800_100_candidate(void) {
    u32 r;
    int ret;
    CFC2(r, vi29);
    if (r & 0x200) ret = 1;
    else if (r & 0x400) ret = 2;
    else if (r & 0x800) ret = 3;
    else if (r & 0x100) ret = 4;
    else ret = 0;
    return ret;
}

/* Halts VIF0: mode 0 is a forced break (FBRST bit 1), mode 1 a stop (bit 2). Returns 0 in states 0 and 1. */
// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode) {
    int s = classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003810) = 2;
    else if (mode == 1) HWREG(0x10003810) = 4;
    return 1;
}

/* Cancels VIF0's stall (FBRST bit 3). Returns 0 and does nothing unless VIF0 is in state 1. */
// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void) {
    if (classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate() != 1) return 0;
    HWREG(0x10003810) = 8;
    return 1;
}

/* VIF0's state: 0 idle, 1 stopped, 2 waiting for a vector unit or the GIF, 3 stalled on an error, 4 at work. */
// src: BOKURA src/Dk271AF8.cpp func_00272758
int classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate(void) {
    u32 s = HWREG(0x10003800);
    if (!(s & 3)) return 0;
    if (s & 0x700) return 1;
    if (s & 0xC) return 2;
    if (s & 0x3000) return 3;
    return 4;
}

/* Copies VIF0's registers into regs while it is idle or stopped; returns 0 in any other state. */
// src: BOKURA src/Dk271AF8.cpp func_002727A8
int snapshot_VIF0_register_fields_for_status_classes_zero_or_one_candidate(Vif0Regs *regs) {
    u32 cycle = HWREG(0x10003840);
    if ((u32)classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate() >= 2) return 0;
    regs->row[0] = HWREG(0x10003900);
    regs->row[1] = HWREG(0x10003910);
    regs->row[2] = HWREG(0x10003920);
    regs->row[3] = HWREG(0x10003930);
    regs->col[0] = HWREG(0x10003940);
    regs->col[1] = HWREG(0x10003950);
    regs->col[2] = HWREG(0x10003960);
    regs->col[3] = HWREG(0x10003970);
    regs->mask = HWREG(0x10003870);
    regs->code = HWREG(0x10003880);
    regs->stat = HWREG(0x10003800);
    regs->itop = HWREG(0x100038D0);
    regs->itops = HWREG(0x10003890);
    regs->mark = HWREG(0x10003830);
    regs->num = HWREG(0x10003860);
    regs->err = HWREG(0x10003820);
    regs->cl = cycle;
    regs->wl = cycle >> 8;
    regs->mode = HWREG(0x10003850);
    return 1;
}

/* Writes quadwords to VIF0's FIFO and returns how many were written. */
// src: BOKURA src/Dk271AF8.cpp func_00272928
int sceDevVif0PutFifo(u128 *p, int n) {
    int i = 0;
    while (n--) {
        /* @bug: this is VIF1's "FIFO full" bit; VIF0's count field ends at bit 27, so the loop never stops early. */
        if (HWREG(0x10003800) & 0x10000000) return i;
        *(volatile u128 *)0x10004000 = *p++;
        i++;
    }
    return i;
}

/* Halts VIF1: mode 0 is a forced break (FBRST bit 1), mode 1 a stop (bit 2). Returns 0 in states 0 and 1. */
// src: BOKURA src/Dk271AF8.cpp func_002729B0
int sceDevVif1Pause(int mode) {
    int s = classify_VIF1_status_by_low_state_stall_and_interrupt_masks_candidate();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003C10) = 2;
    else if (mode == 1) HWREG(0x10003C10) = 4;
    return 1;
}

/* Cancels VIF1's stall (FBRST bit 3). Returns 0 and does nothing unless VIF1 is in state 1. */
// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void) {
    if (classify_VIF1_status_by_low_state_stall_and_interrupt_masks_candidate() != 1) return 0;
    HWREG(0x10003C10) = 8;
    return 1;
}

/* VIF1's state: 0 idle, 1 stopped, 2 waiting for a vector unit or the GIF, 3 stalled on an error, 4 at work. */
// src: BOKURA src/Dk271AF8.cpp func_00272A88
int classify_VIF1_status_by_low_state_stall_and_interrupt_masks_candidate(void) {
    u32 s = HWREG(0x10003C00);
    if (!(s & 3)) return 0;
    if (s & 0x700) return 1;
    if (s & 0xC) return 2;
    if (s & 0x3000) return 3;
    return 4;
}

/* Copies VIF1's registers into regs while it is idle or stopped; returns 0 in any other state. */
// src: BOKURA src/Dk271AF8.cpp func_00272AD8
int snapshot_VIF1_register_fields_for_status_classes_zero_or_one_candidate(Vif1Regs *regs) {
    u32 cycle = HWREG(0x10003C40);
    if ((u32)classify_VIF1_status_by_low_state_stall_and_interrupt_masks_candidate() >= 2) return 0;
    regs->row[0] = HWREG(0x10003D00);
    regs->row[1] = HWREG(0x10003D10);
    regs->row[2] = HWREG(0x10003D20);
    regs->row[3] = HWREG(0x10003D30);
    regs->col[0] = HWREG(0x10003D40);
    regs->col[1] = HWREG(0x10003D50);
    regs->col[2] = HWREG(0x10003D60);
    regs->col[3] = HWREG(0x10003D70);
    regs->mask = HWREG(0x10003C70);
    regs->code = HWREG(0x10003C80);
    regs->stat = HWREG(0x10003C00);
    regs->itop = HWREG(0x10003CD0);
    regs->itops = HWREG(0x10003C90);
    regs->base = HWREG(0x10003CA0);
    regs->ofst = HWREG(0x10003CB0);
    regs->top = HWREG(0x10003CE0);
    regs->tops = HWREG(0x10003CC0);
    regs->mark = HWREG(0x10003C30);
    regs->num = HWREG(0x10003C60);
    regs->err = HWREG(0x10003C20);
    regs->cl = cycle;
    regs->wl = cycle >> 8;
    regs->mode = HWREG(0x10003C50);
    return 1;
}

/* Writes quadwords to VIF1's FIFO until it is full and returns how many were written. */
// src: BOKURA src/Dk271AF8.cpp func_00272CB0
int sceDevVif1PutFifo(u128 *p, int n) {
    int i = 0;
    while (n--) {
        if (HWREG(0x10003C00) & 0x10000000) return i;
        *(volatile u128 *)0x10005000 = *p++;
        i++;
    }
    return i;
}

/* VU1's program counter, read from where VU0 sees VU1's registers (quadword 0x43A). */
unsigned short read_low16_resume_address_from_VU_window_selector_43A_candidate(void) {
    unsigned short q[8];

    sceVu0MemReadQ(q, 0x43A);
    return q[0];
}

/* Resets VIF0 and masks two of its three error reports (ERR bits 1 and 2). */
void sceDevVif0Reset(void) {
    HWREG(0x10003810) = 1;
    HWREG(0x10003820) = 6;
}

/* Resets VIF1 and masks two of its three error reports (ERR bits 1 and 2). */
void sceDevVif1Reset(void) {
    HWREG(0x10003C10) = 1;
    HWREG(0x10003C20) = 6;
}
