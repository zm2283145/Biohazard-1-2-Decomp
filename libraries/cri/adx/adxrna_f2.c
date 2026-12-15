// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxrna_f2.c */
/* CRI ADX sound output: calls passed on to the PS2 output library PS2RNA.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c. */
#define ADXPS2_RestoreIopSnd func_0012C2D8
#define ADXPS2_SendOutMode func_0012C290
#define ADXPS2_StartAux func_0012C2A8
#define ADXPS2_StopAux func_0012C2C0
#define ADXRNA_SetStartSmpl func_0012C470
#define ADXRNA_Start func_0012C378
#define ADXRNA_Stop func_0012C390
#include "cri/adxrna.h"

/* Sends the output mode (mono, stereo and so on) to the sound processor. */
// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode) {
    PS2RNA_SendOutMode(outmode);
}

/* Switches the auxiliary (Dolby) output on. */
// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void) {
    PS2RNA_StartAux();
}

/* Switches the auxiliary (Dolby) output off. */
// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
void ADXPS2_StopAux(void) {
    PS2RNA_StopAux();
}

/* Sets whether a player uses the auxiliary (Dolby) output. */
// src: DW4 src/cri/adxrna.c ADXPS2_RestoreIopSnd
void ADXPS2_RestoreIopSnd(AdxtObj *adxt, int sw) {
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

/* Starts the output. */
// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void) {
    PS2RNA_Start();
}

/* Stops an output. */
// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna) {
    PS2RNA_Stop(rna);
}

/* Passes a start sample on; PS2RNA has no such setting and only prints that. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void) {
    PS2RNA_SetStartSmpl();
}

/* Sets how many channels an output plays. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch) {
    PS2RNA_SetNumChan(rna, nch);
}
