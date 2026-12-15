#ifndef ADX_BWAV_H
#define ADX_BWAV_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

Sint32 ADXB_CheckWav(void*);
Sint32 ADXB_DecodeHeaderWav(ADXB, void*, Sint32);
void ADXB_ExecOneWav(ADXB adxb);

#endif
