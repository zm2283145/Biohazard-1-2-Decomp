// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00179DA0.gcc.c */
/* CRI SFX: the field split switch.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00179DA0.gcc.c. */
#define func_0017A4E8 SFX_SetSplitField
#define func_0017A4F0 SFX_GetSplitField

/* Sets the handle's split-field switch. */
// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4E8
void func_0017A4E8(char *sfx, int sw) {
    *(int *)(sfx + 100) = sw;
}

/* The handle's split-field switch. */
// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4F0
int func_0017A4F0(char *sfx) {
    return *(int *)(sfx + 100);
}
