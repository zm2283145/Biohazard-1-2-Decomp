#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SJ_ERR_H
#define SJ_ERR_H

#include "cri/cri_xpts.h"

void SJERR_CallErr(const Char8* msg);

#endif

#else
#ifndef SJ_ERR_H
#define SJ_ERR_H

#include "cri/cri_xpts.h"

void SJERR_CallErr(const Char8* msg);

#endif

#endif
