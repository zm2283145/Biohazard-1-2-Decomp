#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_ERRS_H
#define ADX_ERRS_H

#include "cri/cri_xpt_2.h"

void ADXERR_Init();
void ADXERR_Finish();
void ADXERR_CallErrFunc1(Sint8*);
void ADXERR_CallErrFunc2(Sint8*, Sint8*);
void ADXERR_ItoA2(Sint32, Sint32, Sint8*, Sint32);

#endif // ADX_ERRS_H

#else
#ifndef ADX_ERRS_H
#define ADX_ERRS_H

#include "cri/cri_xpt_2.h"

void ADXERR_Init();
void ADXERR_Finish();
void ADXERR_CallErrFunc1(Sint8*);
void ADXERR_CallErrFunc2(Sint8*, Sint8*);
void ADXERR_ItoA2(Sint32, Sint32, Sint8*, Sint32);

#endif // ADX_ERRS_H

#endif
