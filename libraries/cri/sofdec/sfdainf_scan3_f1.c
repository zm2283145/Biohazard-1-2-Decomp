// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdainf_scan3_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

/* User output element: nothing to shut down. */
// src: DW4 src/cri/sfdainf.c SFUO_Finish
int SFUO_Finish(void)  {
    return 0;
}

/* User output element: nothing to pause. */
// src: DW4 src/cri/sfdainf.c SFUO_Pause
int SFUO_Pause(void)  {
    return 0;
}

/* User output element: nothing to seek. */
// src: DW4 src/cri/sfdainf.c SFUO_Seek
int SFUO_Seek(void)  {
    return 0;
}
