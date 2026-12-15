#ifndef ADX_BAU_H
#define ADX_BAU_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

Sint32 ADXB_CheckAu(void*);
Sint32 ADXB_DecodeHeaderAu(ADXB, void*, Sint32);
void ADXB_ExecOneAu(ADXB adxb);

#endif
