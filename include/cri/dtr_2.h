#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DTR_H
#define DTR_H

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

DTR DTR_Create(SJ sj, SJ sjd);
void DTR_Destroy(DTR dtr);
void DTR_Start(DTR dtr);
void DTR_Stop(DTR dtr);
Sint32 DTR_GetStat(DTR dtr);
void DTR_ExecServer();

#endif

#else
#ifndef DTR_H
#define DTR_H

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

DTR DTR_Create(SJ sj, SJ arg1);
void DTR_Destroy(DTR dtr);
void DTR_Start(DTR dtr);
void DTR_Stop(DTR dtr);
Sint32 DTR_GetStat(DTR dtr);
void DTR_ExecServer();

#endif

#endif
