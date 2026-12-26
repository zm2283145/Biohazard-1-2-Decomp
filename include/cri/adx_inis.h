#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_INIS_H
#define ADX_INIS_H

#include "cri/cri_adxt_2.h"

extern Sint32 adxt_vsync_cnt;
extern ADX_TALK adxt_obj[ADXT_MAX_OBJ];

#endif

#else
#ifndef ADX_INIS_H
#define ADX_INIS_H

#include "cri/cri_adxt_2.h"

extern Sint32 adxt_vsync_cnt;
extern ADX_TALK adxt_obj[ADXT_MAX_OBJ];

#endif

#endif
