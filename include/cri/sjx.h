#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SJX_H
#define SJX_H

#include "capcom/types_6.h"

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

void SJX_Init();
SJX SJX_Create(SJ, void*, Sint32);
void SJX_Destroy(SJX);
void SJX_Finish();
void SJX_ExecServer();

#endif

#else
#ifndef SJX_H
#define SJX_H

#include "capcom/types_6.h"

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

void SJX_Init();
SJX SJX_Create(SJ, void*, Sint32);
void SJX_Destroy(SJX);
void SJX_Finish();
void SJX_ExecServer();

#endif

#endif
