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
