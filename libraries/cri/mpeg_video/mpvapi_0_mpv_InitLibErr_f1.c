// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > mpeg video > mpvapi_0_mpv_InitLibErr_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */


void scePrintf(const char *fmt, ...);

/* PS2RNA_ClearOverflow in Outbreak: only prints that it is not implemented. The donor's mpv_InitLibErr has the same
   code for a call that takes its error record. */
// src: DW4 src/cri/mpvapi.c mpv_InitLibErr
void mpv_InitLibErr(void) __asm__("PS2RNA_ClearOverflow");

char D_0021F5E0[40] = {
    "\120\123\062\122\116\101\137\103\154\145\141\162\117\166\145\162\146\154\157\167"
    "\072\040\156\157\164\040\151\155\160\154\145\155\145\156\164\145\144\012"
};

void mpv_InitLibErr(void)  {
    scePrintf(D_0021F5E0 /* "PS2RNA_ClearOverflow: not implemented\n" */);
}
