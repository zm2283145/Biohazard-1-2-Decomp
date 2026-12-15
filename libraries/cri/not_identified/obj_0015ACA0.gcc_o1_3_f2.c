// cc: ee-gcc2.96 -O1 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_0015ACA0.gcc_o1_3_f2.c */
/* File 2's memory card library (libmc2): reading a cluster through the cache.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c. */

int func_00187250(int port, char *buf, int cluster);

/* Reads one cluster of the card's file area into buf, from the cluster cache when it is there. */
// src: DMC3 src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c func_0015ACD0
int func_00187390(int port, char *buf, int cluster) {
    int result;
    result = func_00187250(port, buf, cluster);
    return result;
}
