// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_3.c */
/* CRI Sofdec player (an empty seamless start) and MPS: the kind of a start code.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c. */
#define func_001493A0 MWSFSEE_StartFnameSub2
#define func_001493A8 MPS_GetStartCodeKind
#define func_0015D820 MPSDEL_CheckDelim

int func_0015D820(unsigned char *p);

/* An empty function in the original. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0
void func_001493A0() {
}

/* Which kind of MPEG start code stands at p. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8
int func_001493A8(unsigned char *p) {
    return func_0015D820(p);
}
