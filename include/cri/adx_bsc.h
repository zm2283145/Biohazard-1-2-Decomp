#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_BSC_H
#define ADX_BSC_H

#include "capcom/types_6.h"

#include "cri/cri_xpts.h"
#include "cri/structs_2.h"

void ADXB_Init();
ADXB ADXB_Create(Sint32 arg0, void* arg1, Sint32 arg2, Sint32 arg3);
void ADXB_Destroy(ADXB);
void ADXB_Stop(ADXB);
Sint32 ADXB_GetSfreq(ADXB adxb);
Sint32 ADXB_GetNumChan(ADXB adxb);
Sint32 ADXB_GetOutBps(ADXB adxb);
Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);
Sint32 ADXB_GetNumLoop(ADXB adxb);
Sint32 ADXB_GetAinfLen(ADXB adxb);
Sint16 ADXB_GetDefOutVol(ADXB adxb);
void* ADXB_GetPcmBuf(ADXB adxb);
void ADXB_EntryGetWrFunc(ADXB adxb, void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*), void* object);
Sint32 ADXB_GetFormat(ADXB adxb);
Sint32 ADXB_DecodeHeader(ADXB adxb, void* header, Sint32 len);
Sint32 ADXB_GetBlkSmpl(ADXB adxb);
Sint16 ADXB_GetDefPan(ADXB adxb, Sint32 arg1);
Sint32 ADXB_GetStat(ADXB adxb);
void ADXB_ExecHndl(ADXB adxb);
void ADXB_EntryData(ADXB adxb, Sint32 arg1, Sint32 arg2);
void ADXB_Start(ADXB adxb);
Sint32 ADXB_GetDecDtLen(ADXB adxb);
Sint32 ADXB_GetDecNumSmpl(ADXB adxb);
void ADXB_Reset(ADXB adxb);

#endif // ADX_BSC_H

#else
#ifndef ADX_BSC_H
#define ADX_BSC_H

#include "capcom/types_6.h"

#include "cri/cri_xpts.h"
#include "cri/structs_2.h"

void ADXB_Init();
ADXB ADXB_Create(Sint32 arg0, void* arg1, Sint32 arg2, Sint32 arg3);
void ADXB_Destroy(ADXB);
void ADXB_Stop(ADXB);
Sint32 ADXB_GetSfreq(ADXB adxb);
Sint32 ADXB_GetNumChan(ADXB adxb);
Sint32 ADXB_GetOutBps(ADXB adxb);
Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);
Sint32 ADXB_GetNumLoop(ADXB adxb);
Sint32 ADXB_GetAinfLen(ADXB adxb);
Sint16 ADXB_GetDefOutVol(ADXB adxb);
void* ADXB_GetPcmBuf(ADXB adxb);
void ADXB_EntryGetWrFunc(ADXB adxb, void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*), void* object);
Sint32 ADXB_GetFormat(ADXB adxb);
Sint32 ADXB_DecodeHeader(ADXB adxb, void* header, Sint32 len);
Sint32 ADXB_GetBlkSmpl(ADXB adxb);
Sint16 ADXB_GetDefPan(ADXB adxb, Sint32 arg1);
Sint32 ADXB_GetStat(ADXB adxb);
void ADXB_ExecHndl(ADXB adxb);
void ADXB_EntryData(ADXB adxb, Sint32 arg1, Sint32 arg2);
void ADXB_Start(ADXB adxb);
Sint32 ADXB_GetDecDtLen(ADXB adxb);
Sint32 ADXB_GetDecNumSmpl(ADXB adxb);
void ADXB_Reset(ADXB adxb);

#endif // ADX_BSC_H

#endif
