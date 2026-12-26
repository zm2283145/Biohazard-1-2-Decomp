#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_CRS_H
#define ADX_CRS_H

void ADXCRS_Init();
void ADXCRS_Lock();
void ADXCRS_Unlock();

#endif // ADX_CRS_H

#else
#ifndef ADX_CRS_H
#define ADX_CRS_H

void ADXCRS_Init();
void ADXCRS_Lock();
void ADXCRS_Unlock();

#endif // ADX_CRS_H

#endif
