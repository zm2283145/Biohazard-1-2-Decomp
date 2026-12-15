// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdlib_1_f2.c */
/* CRI HTCI host files: the device name.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdlib.c. */

extern char htci_prefix[];

/* The device name that htCiSetAccessName sets. */
// src: FZERO src/rel/movie_module/mwsfdlib.c fn_12_38DBC
char *func_0013C7D0(void) {
    return htci_prefix;
}
