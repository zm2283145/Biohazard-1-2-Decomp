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
