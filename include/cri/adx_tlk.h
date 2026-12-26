#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_TLK_H
#define ADX_TLK_H

#include "cri/cri_adxt_2.h"
#include "cri/cri_xpts.h"

void ADXT_SetDefSvrFreq(Sint32 freq);
void adxt_start_sj(ADXT adxt, SJ sj);
void adxt_start_stm(ADXT adxt, const Char8* fname, void* dir, s32 arg3, Sint32 file_sct);

#endif

#else
#ifndef ADX_TLK_H
#define ADX_TLK_H

#include "cri/cri_adxt_2.h"
#include "cri/cri_xpts.h"

void ADXT_SetDefSvrFreq(Sint32 freq);
void adxt_start_sj(ADXT adxt, SJ sj);
void adxt_start_stm(ADXT adxt, const Char8* fname, void* dir, s32 arg3, Sint32 file_sct);

#endif

#endif
