// cc: ee-gcc2.96 -O1 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_0015ACA0.gcc_o1_f2.c */
/* File 2's memory card library (libmc2): the card's page and block sizes.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c. */

int func_001878A0(int port, void *info);

/* Reads the sizes of the card in a slot into info; 0 when the card does not answer. */
// src: DMC3 src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c func_0015ACD0
int func_00186B30(int port, void *info) {
    int result;
    result = func_001878A0(port, info);
    return result;
}
