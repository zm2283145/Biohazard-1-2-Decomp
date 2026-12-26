#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SJR_CLT_H
#define SJR_CLT_H

#include "cri/cri_xpts.h"

void SJRMT_Init();
void* SJUNI_CreateRmt(Sint32, Sint8*, Sint32);
void SJRMT_Destroy(void*);
void SJRMT_Finish();

#endif

#else
#ifndef SJR_CLT_H
#define SJR_CLT_H

#include "cri/cri_xpts.h"

void SJRMT_Init();
void* SJUNI_CreateRmt(Sint32, Sint8*, Sint32);
void SJRMT_Destroy(void*);
void SJRMT_Finish();

#endif

#endif
