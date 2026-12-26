#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef ADX_FS_H
#define ADX_FS_H

#include "capcom/types_6.h"

#include "cri/cri_xpt_2.h"
#include "cri/cri_adxf_2.h"

void adxf_SetCmdHstry(Sint32 ncall, Sint32 fg, intptr_t ptid, intptr_t flid, intptr_t type);
ADXF adxf_CreateAdxFs();
Sint32 adxf_SetAfsFileInfo(ADXF adxf, Sint32 ptid, Sint32 flid);
void ADXF_Close(ADXF adxf);
Char8* ADXF_GetFnameFromPt(Sint32);

#endif // ADX_FS_H

#else
#ifndef ADX_FS_H
#define ADX_FS_H

#include "capcom/types_6.h"

#include "cri/cri_xpt_2.h"
#include "cri/cri_adxf_2.h"

void adxf_SetCmdHstry(Sint32 ncall, Sint32 fg, intptr_t ptid, intptr_t flid, intptr_t type);
ADXF adxf_CreateAdxFs();
Sint32 adxf_SetAfsFileInfo(ADXF adxf, Sint32 ptid, Sint32 flid);
void ADXF_Close(ADXF adxf);
Char8* ADXF_GetFnameFromPt(Sint32);

#endif // ADX_FS_H

#endif
