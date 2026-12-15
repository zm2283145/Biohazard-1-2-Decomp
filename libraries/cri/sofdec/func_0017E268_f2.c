// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_0017E268_f2.c */
/* CRI SUD, the user data of a movie: the divided fields mark.
   From a matched decomp.me scratch (decomp.me/scratch/NR0ku). */

typedef int Sint32;
typedef Sint32 Bool;

extern char f2_D_00229DB0[];

int strncmp(const char *a, const char *b, unsigned int n);

/* Whether the byte at 0x12 of the user data is "D". 0 without user data. */
// src: DECOMPME NR0ku.c SUD_AnalyTypeDivField
Bool SUD_AnalyTypeDivField(void* usr_data, Sint32 usr_data_size) {
    if (!usr_data || (usr_data_size < 0)) {
        return 0;
    }
    return strncmp(usr_data + 0x12, f2_D_00229DB0 /* "D" */, 1) == 0;
}
