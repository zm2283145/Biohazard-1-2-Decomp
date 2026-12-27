// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_GetVersionStr.c */
/* CRI SFX: its version text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */

char sfx_ver_str[56] = "\nCRI SFX/PS2EE Ver.1.30 Build:Jul 29 2003 15:13:54\n";

/* The library's version text. */
// src: DW4 src/cri/sfx.c sfx_GetVersionStr
char *sfx_GetVersionStr(void) {
    return sfx_ver_str /* "\nCRI SFX/PS2EE Ver.1.30 Build:Jul 29 2003 15:13:54\n" */;
}
