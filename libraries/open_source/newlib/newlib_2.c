// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_2.c */
/* C library (newlib): memchr and memmove.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_2.c. */

typedef int s32;
typedef unsigned int u32;

/* match: whole functions in asm, as the donor has them. They use the EE's 128-bit instructions, which the compiler
   does not produce from C. The arguments are read from the registers they arrive in ($4 to $6).
   memmove needs only 16-byte copies, but newlib's C for it gave other registers and another order with each compiler
   and option tried (66 instructions against 65 at best). */

void *memchr(const void *s, s32 c, u32 n) __asm__("Libc_Memchr");

/* Finds the first byte c among the n bytes at s; 0 when there is none. */
// src: DOTR src/sdk/newlib_2.c memchr
void *memchr(const void *s, s32 c, u32 n) {
    register s32 r4 __asm__("$4");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	sltiu	$2,$6,0x10\n"
        "	bnez	$2,.L_func_00198618_001986B8\n"
        "	andi	$5,$5,0xFF\n"
        "	andi	$2,$4,0xF\n"
        "	bnez	$2,.L_func_00198618_001986B8\n"
        "	daddu	$7,$4,$0\n"
        "	dsll	$3,$5,8\n"
        "	lui	$2,(0x1010101 >> 16)\n"
        "	ori	$2,$2,(0x1010101 & 0xFFFF)\n"
        "	dsll	$2,$2,16\n"
        "	ori	$2,$2,0x101\n"
        "	dsll	$2,$2,16\n"
        "	ori	$2,$2,0x101\n"
        "	daddu	$10,$3,$5\n"
        "	lui	$3,(0x80808080 >> 16)\n"
        "	ori	$3,$3,(0x80808080 & 0xFFFF)\n"
        "	dsll	$3,$3,16\n"
        "	ori	$3,$3,0x8080\n"
        "	dsll	$3,$3,16\n"
        "	ori	$3,$3,0x8080\n"
        "	pcpyh	$8,$10\n"
        "	pcpyld	$9,$8,$8\n"
        "	daddu	$4,$2,$0\n"
        "	pcpyld	$8,$3,$3\n"
        ".L_func_00198618_00198678:\n"
        "	lq	$2,0x0($7)\n"
        "	pxor	$2,$2,$9\n"
        "	pcpyld	$10,$4,$4\n"
        "	pnor	$3,$0,$2\n"
        "	psubb	$2,$2,$10\n"
        "	pand	$2,$2,$3\n"
        "	pand	$2,$2,$8\n"
        "	pcpyud	$3,$2,$9\n"
        "	or	$2,$2,$3\n"
        "	bnel	$2,$0,.L_func_00198618_001986B8\n"
        "	daddu	$4,$7,$0\n"
        "	addiu	$6,$6,-0x10\n"
        "	sltiu	$2,$6,0x10\n"
        "	beqz	$2,.L_func_00198618_00198678\n"
        "	addiu	$7,$7,0x10\n"
        "	daddu	$4,$7,$0\n"
        ".L_func_00198618_001986B8:\n"
        "	lui	$2,(0xFFFFFFFF >> 16)\n"
        "	addiu	$6,$6,-0x1\n"
        "	ori	$2,$2,(0xFFFFFFFF & 0xFFFF)\n"
        "	beq	$6,$2,.L_func_00198618_001986E8\n"
        "	nop\n"
        "	lui	$3,(0xFFFFFFFF >> 16)\n"
        "	ori	$3,$3,(0xFFFFFFFF & 0xFFFF)\n"
        ".L_func_00198618_001986D4:\n"
        "	lbu	$2,0x0($4)\n"
        "	beq	$2,$5,.L_func_00198618_001986F0\n"
        "	addiu	$6,$6,-0x1\n"
        "	bne	$6,$3,.L_func_00198618_001986D4\n"
        "	addiu	$4,$4,0x1\n"
        ".L_func_00198618_001986E8:\n"
        "	jr	$31\n"
        "	daddu	$2,$0,$0\n"
        ".L_func_00198618_001986F0:\n"
        "	.set	reorder\n"
        : "=r"(r4));
    return (void *)r4;
}

/* Copies n bytes between areas that may overlap and returns dst. */
// src: DOTR src/sdk/newlib_2.c memmove
void *memmove(void *dst, const void *src, u32 n) {
    register s32 r8 __asm__("$8");

    __asm__ __volatile__(
        "	.set	noreorder\n"
        "	daddu	$8,$4,$0\n"
        "	sltu	$2,$5,$8\n"
        "	beqz	$2,.L_func_00198840_00198898\n"
        "	daddu	$3,$8,$0\n"
        "	addu	$7,$5,$6\n"
        "	sltu	$2,$8,$7\n"
        "	beqz	$2,.L_func_00198840_00198898\n"
        "	addiu	$2,$0,-0x1\n"
        "	addu	$3,$8,$6\n"
        "	addiu	$6,$6,-0x1\n"
        "	beq	$6,$2,.L_func_00198840_0019893C\n"
        "	daddu	$5,$7,$0\n"
        "	daddu	$4,$2,$0\n"
        ".L_func_00198840_00198874:\n"
        "	addiu	$5,$5,-0x1\n"
        "	addiu	$3,$3,-0x1\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	sb	$2,0x0($3)\n"
        "	bne	$6,$4,.L_func_00198840_00198874\n"
        "	nop\n"
        "	jr	$31\n"
        "	daddu	$2,$8,$0\n"
        ".L_func_00198840_00198898:\n"
        "	sltiu	$2,$6,0x20\n"
        "	bnel	$2,$0,.L_func_00198840_00198914\n"
        "	addiu	$6,$6,-0x1\n"
        "	or	$2,$5,$3\n"
        "	andi	$2,$2,0xF\n"
        "	bnel	$2,$0,.L_func_00198840_00198914\n"
        "	addiu	$6,$6,-0x1\n"
        "	daddu	$7,$3,$0\n"
        ".L_func_00198840_001988B8:\n"
        "	lq	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x20\n"
        "	addiu	$5,$5,0x10\n"
        "	sltiu	$4,$6,0x20\n"
        "	sq	$3,0x0($7)\n"
        "	addiu	$7,$7,0x10\n"
        "	lq	$2,0x0($5)\n"
        "	addiu	$5,$5,0x10\n"
        "	sq	$2,0x0($7)\n"
        "	beqz	$4,.L_func_00198840_001988B8\n"
        "	addiu	$7,$7,0x10\n"
        "	sltiu	$2,$6,0x8\n"
        "	bnez	$2,.L_func_00198840_00198910\n"
        "	daddu	$3,$7,$0\n"
        ".L_func_00198840_001988F0:\n"
        "	ld	$3,0x0($5)\n"
        "	addiu	$6,$6,-0x8\n"
        "	addiu	$5,$5,0x8\n"
        "	sltiu	$2,$6,0x8\n"
        "	sd	$3,0x0($7)\n"
        "	beqz	$2,.L_func_00198840_001988F0\n"
        "	addiu	$7,$7,0x8\n"
        "	daddu	$3,$7,$0\n"
        ".L_func_00198840_00198910:\n"
        "	addiu	$6,$6,-0x1\n"
        ".L_func_00198840_00198914:\n"
        "	addiu	$2,$0,-0x1\n"
        "	beq	$6,$2,.L_func_00198840_0019893C\n"
        "	daddu	$4,$2,$0\n"
        ".L_func_00198840_00198920:\n"
        "	lbu	$2,0x0($5)\n"
        "	addiu	$6,$6,-0x1\n"
        "	addiu	$5,$5,0x1\n"
        "	sb	$2,0x0($3)\n"
        "	addiu	$3,$3,0x1\n"
        "	bne	$6,$4,.L_func_00198840_00198920\n"
        "	nop\n"
        ".L_func_00198840_0019893C:\n"
        "	.set	reorder\n"
        : "=r"(r8));
    return (void *)r8;
}
