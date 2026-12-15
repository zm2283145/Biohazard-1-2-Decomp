// cc: ee-gcc2.96 -O2 -G0 -g
/* BOTH GAMES | libraries > cri > not identified > func_00171D40.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/htci/sfmpvp_ConsumePsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00387818 htci_root_dir
#include "http/types_5.h"
char * func_001C7F58__as_strcpy(char *, const char *) __asm__("strcpy");
extern char *func_001C7F58__as_strcpy(char *, const char *);
typedef struct {
    s8 first;
    s8 second;
} PathPrefix;
extern PathPrefix D_00387818;
extern PathPrefix D_0021EDD0;


// src: PES6 src/middleware/cri/htci/sfmpvp_ConsumePsc.c sfmpvp_ConsumePsc
void sfmpvp_ConsumePsc(s8 *path) __asm__("htCiSetRootDir");
void sfmpvp_ConsumePsc(s8 *path) {
    if (path == 0) {
        D_00387818.first = 0;
    } else {
        if (((*path) != '/') && ((*path) != '\\'))
            D_00387818 = D_0021EDD0;
        else
            D_00387818.first = 0;
        func_001C7F58__as_strcpy((char *)(&D_00387818), (const char *)path);
    }
}
