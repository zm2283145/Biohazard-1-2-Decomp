// cc: ee-gcc2.96 -O1 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_0015ACA0.gcc_o1_1_f2.c */
/* File 2's memory card library (libmc2): request 4 to a card.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c. */

int func_00187A78(int port);

/* Sends the card in a slot request 4 and returns the reply's 8 member. */
// src: DMC3 src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c func_0015ACD0
int func_00186B50(int port) {
    int result;
    result = func_00187A78(port);
    return result;
}
