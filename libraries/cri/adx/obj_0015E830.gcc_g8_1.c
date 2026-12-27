// cc: ee-gcc2.96 -O2 -G8 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > obj_0015E830.gcc_g8_1.c */
/* CRI PS2RNA: the PCM type and the playing time.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sj/obj_0015E830.gcc_g8.c. */
#define D_005945D8 D_0021F4F0
#define func_0015E818 scePrintf

extern char D_005945D8[];      /* "PS2RNA_SetPcmType: not implemented\n" */

int func_0015E818(const char *fmt, ...);
void MWSFLIB_SetErrCode() __asm__("PS2RNA_SetPcmType");

#ifndef VERSION_F2
char D_0021F4F0[40] = "PS2RNA_SetPcmType: not implemented\n";
#endif

/* Not written by CRI: only prints that it is missing. */
// src: DMC3 src/lib/cri/sj/obj_0015E830.gcc_g8.c MWSFLIB_SetErrCode
void MWSFLIB_SetErrCode() {
    func_0015E818(D_005945D8);
}

/* The playing time as samples and samples per second: always 0 at 48000 Hz here. */
void PS2RNA_GetTime(void *rna, int *ncount, int *tscale) {
    *ncount = 0;
    *tscale = 48000;
}
