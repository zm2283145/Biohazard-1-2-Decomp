#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_BAU_H
#define ADX_BAU_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

Sint32 ADXB_CheckAu(void*);
Sint32 ADXB_DecodeHeaderAu(ADXB, void*, Sint32);
void ADXB_ExecOneAu(ADXB adxb);

#endif

#else
#ifndef ADX_BAU_H
#define ADX_BAU_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

Sint32 ADXB_CheckAu(void*);
Sint32 ADXB_DecodeHeaderAu(ADXB, void*, Sint32);
void ADXB_ExecOneAu(ADXB adxb);

#endif

#endif
