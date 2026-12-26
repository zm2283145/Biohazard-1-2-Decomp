#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef LSC_CRS_H
#define LSC_CRS_H

#include "cri/cri_xpts.h"

void LSC_LockCrs(Sint32*);
void LSC_UnlockCrs(Sint32*);

#endif

#else
#ifndef LSC_CRS_H
#define LSC_CRS_H

#include "cri/cri_xpts.h"

void LSC_LockCrs(Sint32*);
void LSC_UnlockCrs(Sint32*);

#endif

#endif
