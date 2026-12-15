// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_rnaa.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c. */
#define AXRNA_SetBitPerSmpl get_PS2RNA_configured_sampling_frequency_candidate
#define AXRNA_SetOutPan get_PS2RNA_configured_volume_attenuation_candidate
#define AXRNA_SetOutVol get_PS2RNA_configured_channel_pan_candidate
#ifdef VERSION_F2   /* File 2's names for these */
#define get_PS2RNA_configured_sampling_frequency_candidate func_0013EDA0
#define get_PS2RNA_configured_volume_attenuation_candidate func_0013EDA8
#endif
#include "cri/types_3.h"

extern u32 AXRNA_SetBitPerSmpl(void);
extern u32 AXRNA_SetOutPan(void);
extern struct AXRNAHandle;
extern void AXRNA_SetOutVol(struct AXRNAHandle *, s32);

// ADXRNA_ClearBuf: empty in retail (single blr).
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED80
void ADXRNA_ClearBuf(void) {
}

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDA4
void ADXRNA_GetSfreq(void) {
    AXRNA_SetBitPerSmpl();
}

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDC4
void ADXRNA_GetOutVol(void) {
    AXRNA_SetOutPan();
}

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDE4
void ADXRNA_GetOutPan(struct AXRNAHandle *handle, s32 value) {
    AXRNA_SetOutVol(handle, value);
}
