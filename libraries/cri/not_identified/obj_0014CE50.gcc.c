// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014CE50.gcc.c */
/* CRI ADX encoder (ADXSJE): the start of the loop.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014CE50.gcc.c. */
#define func_0014CE70 ADXSJE_SetLpStartOfst

/* Sets where the loop starts, in bytes. */
// src: DMC3 src/lib/sdk/obj_0014CE50.gcc.c func_0014CE70
void func_0014CE70(char *enc, int ofst) {
    *(int *)(enc + 116) = ofst;
}
