// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_GetVerStr.c */
/* CRI ADX encoder (ADXSJE): its version text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
/* "ADXENC.DLL Ver.1.08 Jul 28 2003" in Outbreak; the symbol is named after DW4's text. */

const char text_ADXENC_DLL_Ver_1_09_Oct_6_2004[] = "ADXENC.DLL Ver.1.08 Jul 28 2003";

/* The encoder's version text. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetVerStr
const char *ADXSJE_GetVerStr(void) {
    return text_ADXENC_DLL_Ver_1_09_Oct_6_2004;
}
