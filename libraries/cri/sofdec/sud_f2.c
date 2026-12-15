// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sud_f2.c */
/* CRI SUD: starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c. */

extern int sud_init_cnt;
extern char *volatile sud_version_ptr;

char *sud_GetVersionStr(void);

/* Stores the library's version text. Only the first call does it. */
// src: DW4 src/cri/sud.c SUD_Init
void SUD_Init(void) {
    if (sud_init_cnt <= 0) {
        sud_version_ptr = sud_GetVersionStr();
        sud_init_cnt++;
    }
}
