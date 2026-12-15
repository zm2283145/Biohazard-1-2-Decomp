// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00164B80.gcc_o1.c */
/* CRI's MPEG-2 video decoder (M2V): the start-up of its header part.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00164B80.gcc_o1.c. */
#define func_00164C88 M2VHDEC_Init

/* Does nothing but count from 63 down in steps of 32: the loop's body is empty in the original. */
// src: DMC3 src/lib/sdk/obj_00164B80.gcc_o1.c func_00164C88
void func_00164C88() {
    int i;

    for (i = 63; i >= 0; i -= 32) {
    }
}
