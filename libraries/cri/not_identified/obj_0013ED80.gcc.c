// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013ED80.gcc.c */
/* CRI PS2RNA and SFX: reading back a rate, an offset and a volume.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0013ED80.gcc.c. */
#define func_0013ED88 SFX_GetOutZoffset

/* The sampling frequency set on the PS2RNA handle. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_configured_sampling_frequency_candidate
int get_PS2RNA_configured_sampling_frequency_candidate(char *rna) {
    return *(int *)(rna + 40);
}

/* The offset added to the Z values of the SFX handle's output. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c func_0013ED88
int func_0013ED88(char *sfx) {
    return *(int *)(sfx + 44);
}

/* The output volume set on the PS2RNA handle. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_configured_volume_attenuation_candidate
int get_PS2RNA_configured_volume_attenuation_candidate(char *rna) {
    return *(int *)(rna + 48);
}
