#ifndef ADX_BAIF_H
#define ADX_BAIF_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

Sint32 ADXB_CheckAiff(void*);
Sint32 ADXB_DecodeHeaderAiff(ADXB, void*, Sint32);
void ADXB_ExecOneAiff(ADXB adxb);

#endif
