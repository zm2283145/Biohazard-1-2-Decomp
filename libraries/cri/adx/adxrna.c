// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxrna.c */
/* CRI ADX sound output: calls passed on to the PS2 output library PS2RNA.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c. */
#define ADXMSG_PrintErr scePrintf
#include "cri/adxrna.h"
#include "cri/adxmsg.h"


void ADXPS2_StartAux(void) __asm__("ADXPS2_BeginDolbyDigital");
void ADXPS2_StopAux(void) __asm__("ADXPS2_EndDolbyDigital");

char D_0021C9A8[40] = "ADXRNA_GetStat: not implemented\n";

/* Sets up the voices of the sound processor for nste stereo and nmono mono players. */
// src: DW4 src/cri/adxrna.c ADXPS2_SetupVoice
void ADXPS2_SetupVoice(int nste, int nmono) {
    PS2RNA_SetupVoice(nste, nmono);
}

/* How many samples of channel ch wait on the EE side to be sent. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjtmp
unsigned int ADXPS2_GetNumDataSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_DATA) >> 1;
}

/* How many samples the EE side of channel ch still has room for. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjtmp
unsigned int ADXPS2_GetNumRoomSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_FREE) >> 1;
}

/* How many samples of channel ch are on the IOP side. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjiop
unsigned int ADXPS2_GetNumDataSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_DATA) >> 1;
}

/* How many samples the IOP side of channel ch still has room for. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjiop
unsigned int ADXPS2_GetNumRoomSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_FREE) >> 1;
}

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

/* Starts the output library. */
// src: DW4 src/cri/adxrna.c ADXRNA_Init
void ADXRNA_Init(void) {
    PS2RNA_Init();
}

/* Ends the output library. */
// src: DW4 src/cri/adxrna.c ADXRNA_Finish
void ADXRNA_Finish(void) {
    PS2RNA_Finish();
}

/* Empty: the PS2 version registers no error function. */
// src: DW4 src/cri/adxrna.c ADXRNA_EntryErrFunc
void ADXRNA_EntryErrFunc(AdxErrFunc func, void *obj) {
}

/* Makes an output for maxnch channels that reads the joints sjo. */
// src: DW4 src/cri/adxrna.c ADXRNA_Create
Ps2Rna *ADXRNA_Create(SfdSj **sjo, int maxnch) {
    return PS2RNA_Create(sjo, maxnch);
}

/* Stops an output and frees it. */
// src: DW4 src/cri/adxrna.c ADXRNA_Destroy
void ADXRNA_Destroy(Ps2Rna *rna) {
    PS2RNA_SetPlaySw(rna, 0);
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_Destroy(rna);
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

/* Switches the playing on or off. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetPlaySw
void ADXRNA_SetPlaySw(Ps2Rna *rna, int sw) {
    PS2RNA_SetPlaySw(rna, sw);
}

/* The time played, as a sample count and a rate. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetTime
void ADXRNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale) {
    PS2RNA_GetTime(rna, ncount, tscale);
}

/* How much sound waits in the output. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetNumData
int ADXRNA_GetNumData(Ps2Rna *rna) {
    return PS2RNA_GetNumData(rna);
}

/* How much more sound the output has room for. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetNumRoom
int ADXRNA_GetNumRoom(Ps2Rna *rna) {
    return PS2RNA_GetNumRoom(rna);
}

/* Not made for the PS2: prints that and stops for good. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetStat
void ADXRNA_GetStat(void) {
    ADXMSG_PrintErr(D_0021C9A8 /* "ADXRNA_GetStat: not implemented\n" */);
    for (;;) {
    }
}

/* One server step of every output. */
// src: DW4 src/cri/adxrna.c ADXRNA_ExecServer
void ADXRNA_ExecServer(void) {
    PS2RNA_ExecServer();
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

/* Sets the sample rate of an output. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetSfreq
void ADXRNA_SetSfreq(Ps2Rna *rna, int sfreq) {
    PS2RNA_SetSfreq(rna, sfreq);
}
