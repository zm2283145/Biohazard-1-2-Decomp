// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_00139FE8_f2.c */
/* CRI DVCI disc files: comparing two characters of a file name.
   From a matched decomp.me scratch (decomp.me/scratch/jAmuj). */
#define conv_cmp_003DC578 dvci_conv_cmp

typedef char s8;
typedef signed int Sint32;
typedef char Char8;

Char8 conv_cmp_003DC578(s8);

/* Compares two characters of file names, with case and kind of slash ignored. 0 when they are the same, -1 when not. */
// src: DECOMPME jAmuj.c dvci_charicmp
Sint32 dvci_charicmp(Char8 a, Char8 b) {
    if (conv_cmp_003DC578(a) == conv_cmp_003DC578(b)) {
        return 0;
    } else {
        return -1;
    }
}
