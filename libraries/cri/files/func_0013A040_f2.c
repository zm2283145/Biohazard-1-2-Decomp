// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_0013A040_f2.c */
/* CRI DVCI disc files: comparing two file names.
   From a matched decomp.me scratch (decomp.me/scratch/qYgNt). */
#define dvci_stricmp compare_equal_length_filenames_with_ASCII_case_and_slash_equivalence_candidate

typedef char s8;
typedef signed int Sint32;
typedef char Char8;

Sint32 dvci_charicmp(s8, s8);

/* Compares two file names, with case and kind of slash ignored. 0 when they are the same, -1 when not. */
// src: DECOMPME qYgNt.c dvci_stricmp
Sint32 dvci_stricmp(const Char8* a, const Char8* b) {
    Sint32 len_a = strlen(a);
    Sint32 i;

    if (len_a != strlen(b)) {
        return -1;
    }

    for (i = 0; i < len_a; i++) {
        if (dvci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }

    return 0;
}
