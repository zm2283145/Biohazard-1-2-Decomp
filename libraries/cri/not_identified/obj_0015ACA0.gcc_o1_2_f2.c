// cc: ee-gcc2.96 -O1 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_0015ACA0.gcc_o1_2_f2.c */
/* File 2's memory card library (libmc2): request 0xC to a card.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c. */

int func_00187C50(int port);

/* Sends the card in a slot request 0xC and tells whether the reply's 8 member is set; 0 when the connection is down. */
// src: DMC3 src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c func_0015ACD0
int func_00186B70(int port) {
    int result;
    result = func_00187C50(port);
    return result;
}
