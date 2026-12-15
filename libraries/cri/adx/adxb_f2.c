// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxb_f2.c */
/* CRI ADX decoder: starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c. */
#define ADXB_Init initialize_ADXB_decoder_pools_and_clear_sixteen_decoder_objects_candidate
#define ADXPD_Init initialize_sixteen_ADX_predictor_context_pool_candidate
#define SKG_Init func_001241D8
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/skg.h"

extern AdxbObj adxb_obj[16];

/* Starts the expander and key parts and clears the 16 decoders. */
// src: DW4 src/cri/adxb.c ADXB_Finish
void ADXB_Init(void) {
    ADXPD_Init();
    SKG_Init();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}
