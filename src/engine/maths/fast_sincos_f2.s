# Capcom's fast sine and cosine on VU0 (the flPS2 library); the version giving both is in run6_cap_rotation.c.
# These two were written in assembly: each branches with `j` into its own middle and splits an address load around other instructions, which the C compiler's assembler cannot
# express. Their names carry File 1's addresses. Each function has its own section, placed at its address by
# tools/build.py like the C functions.

.set noat
.set noreorder

# Returns the sine of $f12 (radians).
.section .text.func_0018EDB0, "ax"
.align 2
.globl func_0018EDB0
.type func_0018EDB0, @function
func_0018EDB0:
    lwc1 $f0, %gp_rel(gSinCosMinusPi)($gp)
    c.le.s $f12, $f0
    bc1t .L0018F1B0
    lui $v0, %hi(gSinCosFold)
    lwc1 $f0, %gp_rel(gSinCosPi)($gp)
    c.lt.s $f12, $f0
    bc1t .L0018F1F8
    nop
.L0018F1B0:
    addiu $v0, $v0, %lo(gSinCosFold)
    mfc1 $t0, $f12
    lqc2 $vf6, 0x0($v0)
    qmtc2.ni $t0, $vf4
    slt $t0, $zero, $t0
    ctc2.ni $t0, $vi2
    vmulx.x $vf7, $vf4, $vf6x
    vftoi0.x $vf7, $vf7
    vmtir $vi1, $vf7x
    viaddi $vi3, $vi0, -0x2
    viadd $vi1, $vi1, $vi2
    viand $vi1, $vi1, $vi3
    vmfir.x $vf7, $vi1
    vitof0.x $vf7, $vf7
    vmuly.x $vf7, $vf7, $vf6y
    vsub.x $vf7, $vf4, $vf7
    qmfc2.ni $t0, $vf7
    mtc1 $t0, $f12
.L0018F1F8:
    lui $v1, %hi(gSinCosSeries)
    addiu $v1, $v1, %lo(gSinCosSeries)
    mtc1 $zero, $f0
    nop
    c.lt.s $f12, $f0
    lui $at, (0x3FC90FDB >> 16)
    ori $v0, $at, (0x3FC90FDB & 0xFFFF)
    bc1f .L0018F230
    mtc1 $v0, $f0
    vnop
    add.s $f12, $f0, $f12
    j D_0018EE58
    addi $a3, $zero, 0x1
    vnop
.L0018F230:
    sub.s $f12, $f0, $f12
    addu $a3, $zero, $zero
.size func_0018EDB0, . - func_0018EDB0

# The rest of the routine above: File 2's symbol list starts a second piece here, and the code runs on into it.
.section .text.D_0018EE58, "ax"
.align 2
.globl D_0018EE58
.type D_0018EE58, @function
D_0018EE58:
    mfc1 $t0, $f12
    nop
    qmtc2.ni $t0, $vf6
    vmulx.x $vf7, $vf6, $vf6x
    lqc2 $vf5, 0x0($v1)
    vmulx.xyzw $vf5, $vf5, $vf6x
    vmulaw.x $ACC, $vf6, $vf0w
    vmulx.x $vf8, $vf7, $vf7x
    vsub.zw $vf6, $vf0, $vf0
    vmulx.x $vf9, $vf7, $vf8x
    vmulx.x $vf10, $vf8, $vf8x
    vmaddaw.x $ACC, $vf7, $vf5w
    vmaddaz.x $ACC, $vf8, $vf5z
    vmadday.x $ACC, $vf9, $vf5y
    vmaddx.x $vf6, $vf10, $vf5x
    vmul.x $vf7, $vf6, $vf6
    vsubx.w $vf7, $vf0, $vf7x
    .word 0x4B8703BD # vsqrt $Q, $vf7w
    bnez $a3, .L0018F298
    vwaitq
    vnop
    b .L0018F29C
    vaddq.x $vf6, $vf0, $Q
    vnop
.L0018F298:
    vsubq.x $vf6, $vf0, $Q
.L0018F29C:
    qmfc2.ni $t0, $vf6
    mtc1 $t0, $f0
    jr $ra
    nop
.size D_0018EE58, . - D_0018EE58

# Returns the cosine of $f12 (radians).
.section .text.func_0018EED0, "ax"
.align 2
.globl func_0018EED0
.type func_0018EED0, @function
func_0018EED0:
    lwc1 $f0, %gp_rel(gSinCosMinusPi)($gp)
    c.le.s $f12, $f0
    bc1t .L0018F2D0
    lui $v0, %hi(gSinCosFold)
    lwc1 $f0, %gp_rel(gSinCosPi)($gp)
    c.lt.s $f12, $f0
    bc1t .L0018F318
    nop
.L0018F2D0:
    addiu $v0, $v0, %lo(gSinCosFold)
    mfc1 $t0, $f12
    lqc2 $vf6, 0x0($v0)
    qmtc2.ni $t0, $vf4
    slt $t0, $zero, $t0
    ctc2.ni $t0, $vi2
    vmulx.x $vf7, $vf4, $vf6x
    vftoi0.x $vf7, $vf7
    vmtir $vi1, $vf7x
    viaddi $vi3, $vi0, -0x2
    viadd $vi1, $vi1, $vi2
    viand $vi1, $vi1, $vi3
    vmfir.x $vf7, $vi1
    vitof0.x $vf7, $vf7
    vmuly.x $vf7, $vf7, $vf6y
    vsub.x $vf7, $vf4, $vf7
    qmfc2.ni $t0, $vf7
    mtc1 $t0, $f12
.L0018F318:
    lui $v1, %hi(gSinCosSeries)
    addiu $v1, $v1, %lo(gSinCosSeries)
    mtc1 $zero, $f0
    nop
    c.lt.s $f12, $f0
    lui $at, (0x3FC90FDB >> 16)
    ori $v0, $at, (0x3FC90FDB & 0xFFFF)
    bc1f .L0018F34C
    mtc1 $v0, $f0
    vnop
    j D_0018EF70
    add.s $f12, $f0, $f12
    vnop
.L0018F34C:
    sub.s $f12, $f0, $f12
.size func_0018EED0, . - func_0018EED0

# The rest of the routine above: File 2's symbol list starts a second piece here, and the code runs on into it.
.section .text.D_0018EF70, "ax"
.align 2
.globl D_0018EF70
.type D_0018EF70, @function
D_0018EF70:
    mfc1 $t0, $f12
    nop
    qmtc2.ni $t0, $vf6
    vmulx.x $vf7, $vf6, $vf6x
    lqc2 $vf5, 0x0($v1)
    vmulx.xyzw $vf5, $vf5, $vf6x
    vmulaw.x $ACC, $vf6, $vf0w
    vmulx.x $vf8, $vf7, $vf7x
    vsub.yzw $vf6, $vf0, $vf0
    vmulx.x $vf9, $vf7, $vf8x
    vmulx.x $vf10, $vf8, $vf8x
    vmaddaw.x $ACC, $vf7, $vf5w
    vmaddaz.x $ACC, $vf8, $vf5z
    vmadday.x $ACC, $vf9, $vf5y
    vmaddx.x $vf6, $vf10, $vf5x
    vnop
    qmfc2.ni $t1, $vf6
    mtc1 $t1, $f0
    jr $ra
    nop
.size D_0018EF70, . - D_0018EF70
