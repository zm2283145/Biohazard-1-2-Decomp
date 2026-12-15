// cc: ee-gcc2.96 -O1 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_0015ACA0.gcc_o1_4_f2.c */
/* File 2's memory card library (libmc2): writing a cluster through the cache.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c. */

int func_00186EB8(int port, char *buf, int cluster);

/* Puts one cluster for the card's file area into the cluster cache. */
// src: DMC3 src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c func_0015ACD0
int func_001873B0(int port, char *buf, int cluster) {
    int result;
    result = func_00186EB8(port, buf, cluster);
    return result;
}
