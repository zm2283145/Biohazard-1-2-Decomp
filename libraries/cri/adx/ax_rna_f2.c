// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > ax_rna_f2.c */
/* CRI DVCI disc files: the size of a file.
   From fzero-gx-decomp (CC0): src/dol/adx/ax_rna.c. */

int dvci_getfilesize32(const char *fname);

/* The size of a file on the disc, as a 32-bit number. */
// src: FZERO src/dol/adx/ax_rna.c AXRNA_EntryErrFunc
int func_00139E28(const char *fname) {
    return dvci_getfilesize32(fname);
}
