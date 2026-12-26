#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_XPND_H
#define ADX_XPND_H

#include "cri/structs_2.h"

void ADXPD_Init();
void ADXPD_Finish();
ADXPD ADXPD_Create();
void ADXPD_Destroy(ADXPD);
void ADXPD_Stop(ADXPD);
void ADXPD_SetCoef(ADXPD, Sint32, Sint16*);
void ADXPD_SetDly(ADXPD, Sint16*, Sint16*);
void ADXPD_SetExtPrm(ADXPD, Sint16, Sint16, Sint16);
void ADXPD_Reset(ADXPD);
Sint32 ADXPD_EntrySte(ADXPD, Sint32, Sint32, Sint32, Sint32);
void ADXPD_Start(ADXPD);
void ADXPD_ExecHndl(ADXPD);
Sint32 ADXPD_GetStat(ADXPD);
Sint32 ADXPD_GetNumBlk(ADXPD adxpd);

#endif // ADX_XPND_H

#else
#ifndef ADX_XPND_H
#define ADX_XPND_H

#include "cri/structs_2.h"

void ADXPD_Init();
void ADXPD_Finish();
ADXPD ADXPD_Create();
void ADXPD_Destroy(ADXPD);
void ADXPD_Stop(ADXPD);
void ADXPD_SetCoef(ADXPD, Sint32, Sint16*);
void ADXPD_SetDly(ADXPD, Sint16*, Sint16*);
void ADXPD_SetExtPrm(ADXPD, Sint16, Sint16, Sint16);
void ADXPD_Reset(ADXPD);
Sint32 ADXPD_EntrySte(ADXPD, Sint32, Sint32, Sint32, Sint32);
void ADXPD_Start(ADXPD);
void ADXPD_ExecHndl(ADXPD);
Sint32 ADXPD_GetStat(ADXPD);
Sint32 ADXPD_GetNumBlk(ADXPD adxpd);

#endif // ADX_XPND_H

#endif
