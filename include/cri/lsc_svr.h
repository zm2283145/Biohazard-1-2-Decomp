#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef LSC_SVR_H
#define LSC_SVR_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

void lsc_ExecHndl(LSC lsc);

#endif

#else
#ifndef LSC_SVR_H
#define LSC_SVR_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

void lsc_ExecHndl(LSC lsc);

#endif

#endif
