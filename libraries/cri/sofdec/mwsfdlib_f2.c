// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdlib_f2.c */
/* CRI HTCI host files: the root folder.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdlib.c. */

extern char htci_root_dir[];

/* The root folder that htCiSetRootDir sets. */
// src: FZERO src/rel/movie_module/mwsfdlib.c fn_12_38DBC
char *func_0013C758(void) {
    return htci_root_dir;
}
