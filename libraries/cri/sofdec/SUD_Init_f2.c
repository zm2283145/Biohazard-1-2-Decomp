// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > SUD_Init_f2.c */
/* CRI SUD: starting the library.
   From a matched decomp.me scratch (decomp.me/scratch/6vhCt). */
#define sud_dummy sud_version_ptr

typedef int Sint32;
typedef char Char8;

extern Char8* volatile sud_dummy;
extern Sint32 sud_init_cnt;

Char8* sud_GetVersionStr();

/* Stores the library's version text. Only the first call does it. */
// src: DECOMPME 6vhCt.c SUD_Init
void SUD_Init(void) {
    if (sud_init_cnt <= 0) {
        sud_dummy = sud_GetVersionStr();
        sud_init_cnt++;
    }
}
