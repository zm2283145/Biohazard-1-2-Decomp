#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef RNA_CRS_H
#define RNA_CRS_H

void RNACRS_Lock();
void RNACRS_Unlock();

#endif

#else
#ifndef RNA_CRS_H
#define RNA_CRS_H

void RNACRS_Lock();
void RNACRS_Unlock();

#endif

#endif
