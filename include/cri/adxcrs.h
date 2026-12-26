#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI ADXCRS: the critical section the ADX libraries take around shared state; src/cri/adxcrs.c. */
#ifndef DW4_CRI_ADXCRS_H
#define DW4_CRI_ADXCRS_H

#ifdef __cplusplus
extern "C" {
#endif

void ADXCRS_Init(void);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI ADXCRS: the critical section the ADX libraries take around shared state; src/cri/adxcrs.c. */
#ifndef DW4_CRI_ADXCRS_H
#define DW4_CRI_ADXCRS_H

#ifdef __cplusplus
extern "C" {
#endif

void ADXCRS_Init(void);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);

#ifdef __cplusplus
}
#endif

#endif

#endif
