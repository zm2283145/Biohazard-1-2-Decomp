// cc: ee-gcc2.96 -O2 -G8 -fdata-sections
/* FILE 1 ONLY | libraries > cri > sofdec > obj_00177750.gcc_g8_f1.c */
/* CRI Sofdec player: the highest alpha value.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00177750.gcc_g8.c. */
#define func_00175E88 MWSFD_IsEnableHndl
#define func_00176DD8 MWSFSFX_GetSfxHn
#define func_00177750 MWSFD_SetMaxAlpha
#define func_001777B8 MWSFD_GetMaxAlpha
#define func_001798E8 MWSFSVM_Error
#define func_00193338 SFX_SetMaxAlpha
#define flGetMatrixWithoutScale SFX_GetMaxAlpha


int func_00175E88(int ply);
int func_00176DD8(int ply);
void func_001798E8(char *msg);
void func_00193338(int sfx, int alpha);
int flGetMatrixWithoutScale(int sfx);

char D_00221D28[48] = "E304162: MWSFD_GetMaxAlpha: handle is invalid.";

char D_00221D58[48] = "E304161: MWSFD_GetMaxAlpha: handle is invalid.";

/* Sets the highest alpha value of the player's effects.
   @bug: for a handle that is not valid, the error report names MWSFD_GetMaxAlpha. */
// src: DMC3 src/lib/sdk/obj_00177750.gcc_g8.c func_00177750
void func_00177750(int ply, int alpha) {
    if (func_00175E88(ply) == 0) {
        func_001798E8(D_00221D28);
        return;
    }
    func_00193338(func_00176DD8(ply), alpha);
}

/* The highest alpha value of the player's effects; 0, after an error report, when the handle is not valid. */
// src: DMC3 src/lib/sdk/obj_00177750.gcc_g8.c func_001777B8
int func_001777B8(int ply) {
    if (func_00175E88(ply) == 0) {
        func_001798E8(D_00221D58);
        return 0;
    }
    return flGetMatrixWithoutScale(func_00176DD8(ply));
}
