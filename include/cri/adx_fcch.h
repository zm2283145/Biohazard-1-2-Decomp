#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_FCCH_H
#define ADX_FCCH_H

#include "cri/cri_xpts.h"

void ADXF_Ocbi(Sint8* buf, Sint32 bsize);

#endif

#else
#ifndef ADX_FCCH_H
#define ADX_FCCH_H

#include "cri/cri_xpts.h"

void ADXF_Ocbi(Sint8* buf, Sint32 bsize);

#endif

#endif
