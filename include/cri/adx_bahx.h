#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_BAHX_H
#define ADX_BAHX_H

#include "cri/structs_2.h"

#include "cri/sj_3.h"

void ADXB_SetAc3InSj(ADXB adxb, SJ sj);
void ADXB_SetAhxInSj(ADXB adxb, SJ sj);
Sint32 ADXB_CheckAc3(void*);
Sint32 ADXB_DecodeHeaderAc3(ADXB, void*, Sint32);
void ADXB_ExecOneAc3(ADXB adxb);
void ADXB_ExecOneAhx(ADXB adxb);
void ADXB_SetAc3DecSmpl(ADXB adxb, Sint32 samples);
void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 samples);
void ADXB_Ac3TermSupply(ADXB adxb);
void ADXB_AhxTermSupply(ADXB adxb);

#endif

#else
#ifndef ADX_BAHX_H
#define ADX_BAHX_H

#include "cri/structs_2.h"

#include "cri/sj_3.h"

void ADXB_SetAc3InSj(ADXB adxb, SJ sj);
void ADXB_SetAhxInSj(ADXB adxb, SJ sj);
Sint32 ADXB_CheckAc3(void*);
Sint32 ADXB_DecodeHeaderAc3(ADXB, void*, Sint32);
void ADXB_ExecOneAc3(ADXB adxb);
void ADXB_ExecOneAhx(ADXB adxb);
void ADXB_SetAc3DecSmpl(ADXB adxb, Sint32 samples);
void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 samples);
void ADXB_Ac3TermSupply(ADXB adxb);
void ADXB_AhxTermSupply(ADXB adxb);

#endif

#endif
