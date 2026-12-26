#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/*
 * INCLUDE_ASM pulls a not-yet-decompiled function's assembly (from splat, numeric
 * registers) into the unit at its original place. The unit is assembled by ee-gcc's
 * own GNU as 2.10-ee, as in the original build; that assembler only knows numeric
 * register names, hence named_regs_for_c_funcs: False in the splat yaml.
 * PERMUTER and SKIP_ASM drop them. SKIP_ASM is the objdiff "base" build (make objdiff,
 * tools/bk/objdiff.py): the unit's C functions only, so objdiff counts the INCLUDE_ASM'd ones unmatched.
 */
#if !defined(PERMUTER) && !defined(SKIP_ASM)
#define INCLUDE_ASM(FOLDER, NAME)                                                 \
    __asm__(".section .text\n"                                                    \
            "\t.set noat\n"                                                       \
            "\t.set noreorder\n"                                                  \
            "\t.include \"" FOLDER "/" #NAME ".s\"\n"                             \
            "\t.set reorder\n"                                                    \
            "\t.set at\n")
/*
 * INCLUDE_RODATA pulls in a .rodata symbol of a unit whose .rodata comes from its object
 * (docs/units.md) and that splat could not attach to a function: splat writes
 * asm/nonmatchings/<unit>/<sym>.s for each one the .cpp names. Place it where the original
 * compile emitted it (usually right after the function that uses it).
 */
#define INCLUDE_RODATA(FOLDER, NAME)                                              \
    __asm__("\t.include \"" FOLDER "/" #NAME ".s\"\n"                             \
            "\t.section .text\n")

#else
#define INCLUDE_ASM(FOLDER, NAME)
#define INCLUDE_RODATA(FOLDER, NAME)
#endif

#endif

#else
#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/*
 * INCLUDE_ASM pulls a not-yet-decompiled function's assembly (from splat, numeric
 * registers) into the unit at its original place. The unit is assembled by ee-gcc's
 * own GNU as 2.10-ee, as in the original build; that assembler only knows numeric
 * register names, hence named_regs_for_c_funcs: False in the splat yaml.
 * PERMUTER and SKIP_ASM drop them. SKIP_ASM is the objdiff "base" build (make objdiff,
 * tools/bk/objdiff.py): the unit's C functions only, so objdiff counts the INCLUDE_ASM'd ones unmatched.
 */
#if !defined(PERMUTER) && !defined(SKIP_ASM)
#define INCLUDE_ASM(FOLDER, NAME)                                                 \
    __asm__(".section .text\n"                                                    \
            "\t.set noat\n"                                                       \
            "\t.set noreorder\n"                                                  \
            "\t.include \"" FOLDER "/" #NAME ".s\"\n"                             \
            "\t.set reorder\n"                                                    \
            "\t.set at\n")
/*
 * INCLUDE_RODATA pulls in a .rodata symbol of a unit whose .rodata comes from its object
 * (docs/units.md) and that splat could not attach to a function: splat writes
 * asm/nonmatchings/<unit>/<sym>.s for each one the .cpp names. Place it where the original
 * compile emitted it (usually right after the function that uses it).
 */
#define INCLUDE_RODATA(FOLDER, NAME)                                              \
    __asm__("\t.include \"" FOLDER "/" #NAME ".s\"\n"                             \
            "\t.section .text\n")

#else
#define INCLUDE_ASM(FOLDER, NAME)
#define INCLUDE_RODATA(FOLDER, NAME)
#endif

#endif

#endif
