// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_1.c */
/* CRI MPS (an empty start-up) and ADXRNA (the ADX renderer): the pan of a channel.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c. */
#define func_001493A0 MPSGET_Init
#define func_001493A8 ADXRNA_SetOutPan
#define func_0015D820 set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate

void func_0015D820(void *rna, int ch, int pan);

/* Nothing to start. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0
void func_001493A0() {
}

/* Sets the pan of the renderer's channel ch. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8
void func_001493A8(void *rna, int ch, int pan) {
    func_0015D820(rna, ch, pan);
}
