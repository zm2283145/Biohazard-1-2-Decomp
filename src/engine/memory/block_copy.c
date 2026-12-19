/* BOTH GAMES | engine > memory > block_copy.c */
/* The Capcom library's fast memory copies and fills in 4, 16, 32 and 64-byte steps (flPS2_Mem_move...,
   flPS2_Clear_Mem...,
   flPS2_Fill_Mem...), and flMemset. Each takes a count of steps, not of bytes. */
#include "common.h"

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
void flPS2_Mem_move64(u128 *src, u128 *dst, s32 n); /* copies n matrices (assembly) */

void flPS2_Mem_move(u32 *src, u32 *dst, u32 count);
/* Copies count words from src to dst; count must be at least 1.
   match: hand-written in the original (no compiler pads a loop this way)
   Both games. */
asm void flPS2_Mem_move(u32 *src, u32 *dst, u32 count) {
    .set noreorder
L_loop:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $a2, $a2, -0x1
    sw $v0, 0x0($a1)
    bnez $a2, L_loop
    addiu $a1, $a1, 0x4
    jr $ra
    nop
}

void flPS2_Mem_move16(u32 *src, u32 *dst, s32 count);
/* Copies count 16-byte blocks (count at least 1) from src to dst, one block per pass.
   match: hand-written in the original (no compiler pads a loop this way)
   Both games. */
asm void flPS2_Mem_move16(u32 *src, u32 *dst, s32 count) {
    .set noreorder
L_loop:
    lw $v0, 0x0($a0)
    lw $v1, 0x4($a0)
    lw $t0, 0x8($a0)
    lw $t1, 0xC($a0)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $t0, 0x8($a1)
    sw $t1, 0xC($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x10
    bnez $a2, L_loop
    addiu $a1, $a1, 0x10
    jr $ra
    nop
}

/* A 16-byte block moved as two doublewords. */
typedef struct {
    u64 lo;
    u64 hi;
} Block16;

void flPS2_Mem_move16_8A(Block16 *src, Block16 *dst, s32 count);
/* Copies count 16-byte blocks (count is at least 1), moving each as two doublewords.
   match: hand-written in the original (no compiler pads a loop this way)
   Both games. */
asm void flPS2_Mem_move16_8A(Block16 *src, Block16 *dst, s32 count) {
    .set noreorder
L_loop:
    ld $v0, 0x0($a0)
    ld $v1, 0x8($a0)
    sd $v0, 0x0($a1)
    sd $v1, 0x8($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x10
    bnez $a2, L_loop
    addiu $a1, $a1, 0x10
    jr $ra
    nop
}

/* Copies n 16-byte units from src to dst; n must be at least 1.
   Both games. */
/* match: hand-written in the original (no compiler pads a loop this way) */
asm void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n) {
    .set noreorder
L_loop:
    addiu $a2, $a2, -0x1
    lq $v0, 0x0($a0)
    addiu $a0, $a0, 0x10
    sq $v0, 0x0($a1)
    bnez $a2, L_loop
    addiu $a1, $a1, 0x10
    jr $ra
    nop
}

void flPS2_Mem_move32(u32 *src, u32 *dst, s32 count);
/* Copies count 32-byte blocks (count at least 1) from src to dst, one block per pass.
   match: hand-written in the original (no compiler pads a loop this way)
   Both games. */
asm void flPS2_Mem_move32(u32 *src, u32 *dst, s32 count) {
    .set noreorder
L_loop:
    lw $v0, 0x0($a0)
    lw $v1, 0x4($a0)
    lw $t0, 0x8($a0)
    lw $t1, 0xC($a0)
    lw $t2, 0x10($a0)
    lw $t3, 0x14($a0)
    lw $t4, 0x18($a0)
    lw $t5, 0x1C($a0)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $t0, 0x8($a1)
    sw $t1, 0xC($a1)
    sw $t2, 0x10($a1)
    sw $t3, 0x14($a1)
    sw $t4, 0x18($a1)
    sw $t5, 0x1C($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x20
    bnez $a2, L_loop
    addiu $a1, $a1, 0x20
    jr $ra
    nop
}

/* Copies count 32-byte blocks (count is at least 1), moving each as four doublewords.
   Both games. */
/* match: hand-written in the original (no compiler pads a loop this way) */
asm void flPS2_Mem_move32_8A(u64 *src, u64 *dst, s32 count) {
    .set noreorder
L_loop:
    ld $v0, 0x0($a0)
    ld $v1, 0x8($a0)
    ld $t0, 0x10($a0)
    ld $t1, 0x18($a0)
    sd $v0, 0x0($a1)
    sd $v1, 0x8($a1)
    sd $t0, 0x10($a1)
    sd $t1, 0x18($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x20
    bnez $a2, L_loop
    addiu $a1, $a1, 0x20
    jr $ra
    nop
}

void flPS2_Mem_move32_16A(u128 *src, u128 *dst, s32 count);
/* Copies count blocks of two 16-byte units from src to dst; count must be at least 1.
   match: hand-written in the original (no compiler pads a loop this way)
   Both games. */
asm void flPS2_Mem_move32_16A(u128 *src, u128 *dst, s32 count) {
    .set noreorder
L_loop:
    lq $v0, 0x0($a0)
    lq $v1, 0x10($a0)
    sq $v0, 0x0($a1)
    sq $v1, 0x10($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x20
    bnez $a2, L_loop
    addiu $a1, $a1, 0x20
    jr $ra
    nop
}

/* Copies count 64-byte blocks (count is at least 1), moving each as four quadwords.
   Both games. */
/* match: hand-written in the original (no compiler pads a loop this way) */
asm void flPS2_Mem_move64(u128 *src, u128 *dst, s32 count) {
    .set noreorder
L_loop:
    lq $v0, 0x0($a0)
    lq $v1, 0x10($a0)
    lq $t0, 0x20($a0)
    lq $t1, 0x30($a0)
    sq $v0, 0x0($a1)
    sq $v1, 0x10($a1)
    sq $t0, 0x20($a1)
    sq $t1, 0x30($a1)
    addiu $a2, $a2, -0x1
    addiu $a0, $a0, 0x40
    bnez $a2, L_loop
    addiu $a1, $a1, 0x40
    jr $ra
    nop
}

/* Zeroes count words starting at dst; count must be at least 1.
   Both games. */
/* match: hand-written in the original (no compiler pads a loop this way) */
asm void flPS2_Clear_Mem(u32 *dst, u32 count) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sw $zero, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x4
    jr $ra
    nop
}

/* Zeroes count quadwords starting at dst; count must be at least 1.
   Both games. */
/* match: hand-written in the original (no compiler pads a loop this way) */
asm void flPS2_Clear_Mem16_16A(u128 *dst, s32 count) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sq $zero, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x10
    jr $ra
    nop
}

void flPS2_Fill_Mem(u32 *dst, s32 count, u32 value);
/* Stores a 32-bit value into count consecutive words (count is at least 1).
   match: hand-written in the original (no compiler pads a loop this way)
   Both games. */
asm void flPS2_Fill_Mem(u32 *dst, s32 count, u32 value) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sw $a2, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x4
    jr $ra
    nop
}

/* Stores a quadword pattern into count quadwords (count is at least 1).
   Both games. */
/* match: hand-written in the original (no compiler pads a loop this way) */
asm void flPS2_Fill_Mem16_16A(u128 *dst, s32 count, u128 value) {
    .set noreorder
L_loop:
    addiu $a1, $a1, -0x1
    sq $a2, 0x0($a0)
    bnez $a1, L_loop
    addiu $a0, $a0, 0x10
    jr $ra
    nop
}

/* flMemset: Capcom's low-level library, memset.
   Fills size bytes at p with value.
   Both games. */
void flMemset(void *p, u8 value, s32 size) {
    u8 *dst = p;
    s32 i;

    for (i = 0; i < size; i++) {
        *dst++ = value;
    }
}

/* flMemcpy: Capcom's low-level library, memcpy.
   Copies n bytes. match: the empty `if` on each byte read keeps the source pointer's old value in a register of its own
   before every step (`move a3, a1; lb t1, 0(a3); addiu a1, a3, 1`), as in plMemmove; a plain copy loop doesn't.
   Both games. */
// src: MH2 0x0017FEB0
// src: MH1-SYM 0x0016F680
void flMemcpy(void *dst, void *src, s32 n) {
    s32 i;
    s8 *dstCursor = dst;
    s8 *srcCursor = src;
    s8 value;

    for (i = 0; i < n; i++) {
        if (value = *srcCursor++) {
        }
        *dstCursor++ = value;
    }
}
