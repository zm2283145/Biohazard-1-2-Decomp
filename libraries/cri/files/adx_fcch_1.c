// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > adx_fcch_1.c */
/* CRI: htCiSetFileSystem64 passes both arguments on to SRD. */

void SRD_SetFilesystem64(void *a, int b);

void htCiSetFileSystem64(void *a, int b) {
    SRD_SetFilesystem64(a, b);
}
