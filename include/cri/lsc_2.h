#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef LSC_H
#define LSC_H

#include "cri/structs_2.h"

#include "cri/adx_stmc.h"
#include "cri/sj_3.h"

LSC LSC_Create(SJ sj);
void LSC_Destroy(LSC lsc);
Sint32 LSC_EntryFileRange(LSC lsc, const Char8* fname, void* dir, Sint32 ofst, Sint32 fnsct);
void LSC_Stop(LSC lsc);
void LSC_SetStmHndl(LSC lsc, ADXSTM);
void LSC_ExecServer();
Sint32 LSC_EntryFname(LSC lsc, const Char8* fname);
Sint8 LSC_GetStat(LSC lsc);

#endif

#else
#ifndef LSC_H
#define LSC_H

#include "cri/structs_2.h"

#include "cri/adx_stmc.h"
#include "cri/sj_3.h"

LSC LSC_Create(SJ sj);
void LSC_Destroy(LSC lsc);
Sint32 LSC_EntryFileRange(LSC lsc, const Char8* fname, void* dir, Sint32 ofst, Sint32 fnsct);
void LSC_Stop(LSC lsc);
void LSC_SetStmHndl(LSC lsc, ADXSTM);
void LSC_ExecServer();
Sint32 LSC_EntryFname(LSC lsc);
Sint8 LSC_GetStat(LSC lsc);

#endif

#endif
