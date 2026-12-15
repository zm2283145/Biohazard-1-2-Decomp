#ifndef ADX_BSPS_H
#define ADX_BSPS_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

Sint32 ADXB_CheckSpsd(void*);
Sint32 ADXB_DecodeHeaderSpsd(ADXB, void*, Sint32);
void ADXB_ExecOneSpsd(ADXB adxb);

#endif
