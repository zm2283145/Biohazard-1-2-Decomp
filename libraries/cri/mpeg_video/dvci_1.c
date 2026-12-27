// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > dvci_1.c */
/* CRI stream splitter (MPS): its version text. The code is the same as DW4's dvCiGetRootDir.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dvci.c. */

char MPSLIB_version_str[56] = "\nCRI MPS/PS2EE Ver.1.860 Build:Jul 29 2003 15:13:43\n";

// src: DW4 src/cri/dvci.c dvCiGetRootDir

/* The library's version text. */
char *MPS_GetVersionStr(void) {
    return MPSLIB_version_str;
}
