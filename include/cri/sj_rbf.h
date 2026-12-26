#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SJ_RBF_H
#define SJ_RBF_H

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

void* SJRBF_GetBufPtr(SJ sj);
Sint32 SJRBF_GetBufSize(SJ sj);
Sint32 SJRBF_GetXtrSize(SJ sj);

#endif

#else
#ifndef SJ_RBF_H
#define SJ_RBF_H

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

void* SJRBF_GetBufPtr(SJ sj);
Sint32 SJRBF_GetBufSize(SJ sj);
Sint32 SJRBF_GetXtrSize(SJ sj);

#endif

#endif
