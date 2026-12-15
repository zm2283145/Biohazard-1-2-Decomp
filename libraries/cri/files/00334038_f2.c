// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > files > 00334038_f2.c */
/* CRI HTCI host files: whether a file is being read.
   From God Hand's decomp (god-hand-decomp, MIT): src/cod/00334038.c. */

typedef struct HtCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    char pad3[0x2D];
} HtCiFile;                 /* 0x30 bytes */

extern HtCiFile htg_ci_obj[13];

/* 1 when any open file is being read (state 2), else 0. */
// src: GODHAND src/cod/00334038.c htci_is_exec_hn
int htci_is_exec_hn(void) {
    HtCiFile *file = htg_ci_obj;
    int i;

    for (i = 0; i < 13; i++) {
        if (file->used == 1 && file->state == 2) {
            return 1;
        }
        file++;
    }
    return 0;
}
