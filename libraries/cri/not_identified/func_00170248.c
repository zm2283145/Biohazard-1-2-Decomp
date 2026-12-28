// cc: ee-gcc2.96 -O2 -G0 -g -fdata-sections
/* BOTH GAMES | libraries > cri > not identified > func_00170248.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/dvci/func_00170248.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00387260 dvg_ci_root_dir
#define func_00170248 dvCiSetRootDir
#include "http/types_5.h"
typedef struct {
    s8 a, b;
} T2;
s32 func_001C80F0__as_strlen(s8 *) __asm__("strlen");
void func_00121430__as_strcat(s8 *, s8 *) __asm__("strcat");
extern s8 D_00387260[];

extern void func_00121430__as_strcat(s8 *, s8 *);
extern s32 func_001C80F0__as_strlen(s8 *);

s8 D_0021E8F0[16] = {
    92, 0, 0, 0, 0, 0, 0, 0, 59, 49, 0, 0, 0, 0, 0, 0,
};

// src: PES6 src/middleware/cri/dvci/func_00170248.c func_00170248
void func_00170248(s8 *s) {
    if (s == 0) {
        D_00387260[0] = 0;
        return;
    }
    if (s[0] != '/' && s[0] != '\\') {
        *(T2 *)D_00387260 = *(T2 *)D_0021E8F0;
    } else {
        D_00387260[0] = 0;
    }
    func_00121430__as_strcat(D_00387260, s);
    {
        s8 c = s[func_001C80F0__as_strlen(s) - 1];
        if (c == '/' || c == '\\') {
            D_00387260[func_001C80F0__as_strlen(D_00387260) - 1] = 0;
        }
    }
}
