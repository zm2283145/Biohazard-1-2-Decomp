#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_AMP_H
#define ADX_AMP_H

#include "cri/cri_xpts.h"
#include "cri/structs_2.h"

void ADXAMP_Start(ADXAMP);
void ADXAMP_Destroy(ADXAMP amp);
void ADXAMP_Stop(ADXAMP amp);
void ADXAMP_SetSfreq(ADXAMP amp, Sint32 sfreq);

#endif // ADX_AMP_H

#else
#ifndef ADX_AMP_H
#define ADX_AMP_H

#include "cri/cri_xpts.h"
#include "cri/structs_2.h"

void ADXAMP_Start(ADXAMP);
void ADXAMP_Destroy(ADXAMP amp);
void ADXAMP_Stop(ADXAMP amp);
void ADXAMP_SetSfreq(ADXAMP amp, Sint32 sfreq);

#endif // ADX_AMP_H

#endif
