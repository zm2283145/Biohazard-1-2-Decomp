#ifdef UPSTREAM_F2_PORT
/* Declarations for the compiler's helper library (libgcc): arithmetic the processor cannot do in one step.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/*
 * INCLUDE_ASM(const s32, "unit/path", func) pulls a not-yet-decompiled function
 * from the split assembly into the C translation unit, so the object keeps the
 * original function order. ee-gcc 2.96 emits top-level asm in source order (no
 * unit-at-a-time), and the same ee-as assembles the compiler output and the
 * included body.
 *
 * ee-as cannot read spimdisasm's syntax directly, so configure.py rewrites each
 * split folder into one file under build/eeasm/ (tools/eeas_compat.py), with
 * each body as a macro `__ia_<name>`; ASM_ROOT is that tree for the version
 * being compiled (e.g. "build/eeasm/asm/raidou1/nonmatchings/"). The first use
 * of a folder in a unit includes its file, later uses only expand the macro.
 *
 * M2CTX/PERMUTER (context and permuter builds) and SKIP_ASM (objdiff progress
 * objects: an asm fallback must not count as matched code) drop the asm.
 *
 * A function whose C is func_001149C8 but not exact is kept beside its fallback:
 *
 *     #ifdef NON_MATCHING
 *     void f(void) { ... }
 *     #else
 *     INCLUDE_ASM(const s32, "unit/path", f);
 *     #endif
 *
 * The normal build never defines NON_MATCHING, so it takes the asm and stays
 * byte-identical, and the function still counts as unmatched. The draft is
 * there for the next person, and for a native build of this source, which
 * compiles it; tools/check_nonmatching.py compiles every draft so it cannot
 * rot unnoticed.
 *
 * A bug the original has, which the image therefore depends on, keeps the
 * behaviour and carries the correction behind FIX_BUGS:
 *
 *     // BUG: what is wrong and why it cannot be fixed in place
 *     #ifdef FIX_BUGS
 *     <the correction>
 *     #endif
 *
 * The normal build never defines FIX_BUGS, so it keeps the bug and stays
 * byte-identical. Anything built from this source that is not trying to match,
 * a port for instance, defines it and gets code that does what was meant. A
 * bug that can be corrected without moving the image is simply corrected; the
 * guard is only for the ones the image depends on.
 */
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(SKIP_ASM)

#ifndef ASM_ROOT
#error "ASM_ROOT must be defined by the build (see configure.py)"
#endif

/* Include FOLDER's file unless an earlier use did, then expand the body of
 * NAME (a string, so a name that is also a macro is not expanded). */
#define ASM_BODY(FOLDER, NAME)                         \
    "\t.ifndef .L__ia_" NAME "\n"                      \
    "\t.include \"" ASM_ROOT FOLDER ".s\"\n"           \
    "\t.endif\n"                                       \
    "\t__ia_" NAME "\n"

#define INCLUDE_ASM(TYPE, FOLDER, NAME)                        \
    __asm__(".pushsection .text\n"                             \
            "\t.set noat\n"                                    \
            "\t.set noreorder\n"                               \
            ASM_BODY(FOLDER, #NAME)                            \
            "\t.set reorder\n"                                 \
            "\t.set at\n"                                      \
            ".popsection\n")

#define INCLUDE_RODATA(TYPE, FOLDER, NAME)                     \
    __asm__(".pushsection .rodata\n"                           \
            ASM_BODY(FOLDER, #NAME)                            \
            ".popsection\n")

/* Small data not yet defined in C (tools/include_sdata.py places these). */
#define INCLUDE_SDATA(TYPE, FOLDER, NAME)                      \
    __asm__(".pushsection .sdata\n"                            \
            ASM_BODY(FOLDER, #NAME)                            \
            ".popsection\n")

/* N zero bytes of alignment padding ee-gcc put between two small-data objects
 * of one unit, where splat has no object to name (tools/include_sdata.py). */
#define SDATA_PAD(N) __asm__(".pushsection .sdata\n\t.space " #N "\n.popsection\n")

/* Return to .sdata after an INCLUDE_SDATA, which ends in .text, when C-defined
 * small data follows: cc1 still believes it is in .sdata. */
#define SDATA_RESUME() __asm__(".section .sdata\n")

/* Raise this unit's .text alignment to 2^N, for a unit whose original object
 * was aligned more strictly than its own code needs. The retail link pads up
 * to it, so dropping the request moves everything after the unit. */
#define TEXT_ALIGN(N) __asm__(".section .text\n\t.align " #N "\n")

#else

#define INCLUDE_ASM(TYPE, FOLDER, NAME)
#define INCLUDE_RODATA(TYPE, FOLDER, NAME)
#define INCLUDE_SDATA(TYPE, FOLDER, NAME)
#define SDATA_PAD(N)
#define SDATA_RESUME()
#define TEXT_ALIGN(N)

#endif

/* Declaration of a const object defined later in the unit. ee-gcc treats an
 * extern const as read-only data and addresses it differently, so the retail
 * build must keep the plain extern; a native compiler rejects the mismatch. */
#ifdef NON_MATCHING
#define EXTERN_LATE_CONST extern const
#else
#define EXTERN_LATE_CONST extern
#endif

#endif /* INCLUDE_ASM_H */

#else
#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/*
 * INCLUDE_ASM(const s32, "unit/path", func) pulls a not-yet-decompiled function
 * from the split assembly into the C translation unit, so the object keeps the
 * original function order. ee-gcc 2.96 emits top-level asm in source order (no
 * unit-at-a-time), and the same ee-as assembles the compiler output and the
 * included body.
 *
 * ee-as cannot read spimdisasm's syntax directly, so configure.py rewrites each
 * split folder into one file under build/eeasm/ (tools/eeas_compat.py), with
 * each body as a macro `__ia_<name>`; ASM_ROOT is that tree for the version
 * being compiled (e.g. "build/eeasm/asm/raidou1/nonmatchings/"). The first use
 * of a folder in a unit includes its file, later uses only expand the macro.
 *
 * M2CTX/PERMUTER (context and permuter builds) and SKIP_ASM (objdiff progress
 * objects: an asm fallback must not count as matched code) drop the asm.
 *
 * A function whose C is close but not exact is kept beside its fallback:
 *
 *     #ifdef NON_MATCHING
 *     void f(void) { ... }
 *     #else
 *     INCLUDE_ASM(const s32, "unit/path", f);
 *     #endif
 *
 * The normal build never defines NON_MATCHING, so it takes the asm and stays
 * byte-identical, and the function still counts as unmatched. The draft is
 * there for the next person, and for a native build of this source, which
 * compiles it; tools/check_nonmatching.py compiles every draft so it cannot
 * rot unnoticed.
 *
 * A bug the original has, which the image therefore depends on, keeps the
 * behaviour and carries the correction behind FIX_BUGS:
 *
 *     // BUG: what is wrong and why it cannot be fixed in place
 *     #ifdef FIX_BUGS
 *     <the correction>
 *     #endif
 *
 * The normal build never defines FIX_BUGS, so it keeps the bug and stays
 * byte-identical. Anything built from this source that is not trying to match,
 * a port for instance, defines it and gets code that does what was meant. A
 * bug that can be corrected without moving the image is simply corrected; the
 * guard is only for the ones the image depends on.
 */
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(SKIP_ASM)

#ifndef ASM_ROOT
#error "ASM_ROOT must be defined by the build (see configure.py)"
#endif

/* Include FOLDER's file unless an earlier use did, then expand the body of
 * NAME (a string, so a name that is also a macro is not expanded). */
#define ASM_BODY(FOLDER, NAME)                         \
    "\t.ifndef .L__ia_" NAME "\n"                      \
    "\t.include \"" ASM_ROOT FOLDER ".s\"\n"           \
    "\t.endif\n"                                       \
    "\t__ia_" NAME "\n"

#define INCLUDE_ASM(TYPE, FOLDER, NAME)                        \
    __asm__(".pushsection .text\n"                             \
            "\t.set noat\n"                                    \
            "\t.set noreorder\n"                               \
            ASM_BODY(FOLDER, #NAME)                            \
            "\t.set reorder\n"                                 \
            "\t.set at\n"                                      \
            ".popsection\n")

#define INCLUDE_RODATA(TYPE, FOLDER, NAME)                     \
    __asm__(".pushsection .rodata\n"                           \
            ASM_BODY(FOLDER, #NAME)                            \
            ".popsection\n")

/* Small data not yet defined in C (tools/include_sdata.py places these). */
#define INCLUDE_SDATA(TYPE, FOLDER, NAME)                      \
    __asm__(".pushsection .sdata\n"                            \
            ASM_BODY(FOLDER, #NAME)                            \
            ".popsection\n")

/* N zero bytes of alignment padding ee-gcc put between two small-data objects
 * of one unit, where splat has no object to name (tools/include_sdata.py). */
#define SDATA_PAD(N) __asm__(".pushsection .sdata\n\t.space " #N "\n.popsection\n")

/* Return to .sdata after an INCLUDE_SDATA, which ends in .text, when C-defined
 * small data follows: cc1 still believes it is in .sdata. */
#define SDATA_RESUME() __asm__(".section .sdata\n")

/* Raise this unit's .text alignment to 2^N, for a unit whose original object
 * was aligned more strictly than its own code needs. The retail link pads up
 * to it, so dropping the request moves everything after the unit. */
#define TEXT_ALIGN(N) __asm__(".section .text\n\t.align " #N "\n")

#else

#define INCLUDE_ASM(TYPE, FOLDER, NAME)
#define INCLUDE_RODATA(TYPE, FOLDER, NAME)
#define INCLUDE_SDATA(TYPE, FOLDER, NAME)
#define SDATA_PAD(N)
#define SDATA_RESUME()
#define TEXT_ALIGN(N)

#endif

/* Declaration of a const object defined later in the unit. ee-gcc treats an
 * extern const as read-only data and addresses it differently, so the retail
 * build must keep the plain extern; a native compiler rejects the mismatch. */
#ifdef NON_MATCHING
#define EXTERN_LATE_CONST extern const
#else
#define EXTERN_LATE_CONST extern
#endif

#endif /* INCLUDE_ASM_H */

#endif
