#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef LSC_INI_H
#define LSC_INI_H

#include "cri/structs_2.h"

extern LSC_OBJ lsc_obj[LSC_MAX_OBJ];

void LSC_Init();
void LSC_Finish();

#endif

#else
#ifndef LSC_INI_H
#define LSC_INI_H

#include "cri/structs_2.h"

extern LSC_OBJ lsc_obj[LSC_MAX_OBJ];

void LSC_Init();
void LSC_Finish();

#endif

#endif
