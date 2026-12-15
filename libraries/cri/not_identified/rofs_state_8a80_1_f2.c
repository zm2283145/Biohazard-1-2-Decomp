// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > rofs_state_8a80_1_f2.c */
/* CRI ADX stream decoder: calling a function that can be set from outside.
   From Persona 4's decompilation (Raikaru/Persona4-Decompilation, used with the owner's permission):
   src/sce/rofs_state_8a80.c. */

extern unsigned int D_001FED4C[];
extern unsigned int D_001FED50[];

/* Calls the function that func_0012D730 has set, with its object and value. Always 0. */
// src: P4 src/sce/rofs_state_8a80.c func_004f8aa0
unsigned int func_0012D748(unsigned int value) {
    void (*callback)(unsigned int, unsigned int) = (void (*)(unsigned int, unsigned int))D_001FED4C[0];
    if (callback != 0) {
        callback(D_001FED50[0], value);
    }
    return 0;
}
