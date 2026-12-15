// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc.c */
/* CRI ADXRNA (the ADX renderer): the output balance and volume.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c. */
#define func_001493A0 ADXRNA_SetOutBalance
#define func_001493A8 ADXRNA_SetOutVol
#define func_0015D820 set_PS2RNA_clamped_volume_attenuation_candidate

void func_0015D820(void *rna, int vol);

/* Does nothing: this version has no output balance. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0
void func_001493A0() {
}

/* Sets the renderer's output volume. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8
void func_001493A8(void *rna, int vol) {
    func_0015D820(rna, vol);
}
