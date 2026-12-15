// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > rofs_state_8a80_f2.c */
/* CRI ADX decoder: calling a function that can be set from outside.
   From Persona 4's decompilation (Raikaru/Persona4-Decompilation, used with the owner's permission):
   src/sce/rofs_state_8a80.c. */

extern unsigned int D_001F1F40[];
extern unsigned int D_001F1F44[];

/* Calls the function that func_00124188 has set, with its object and value. Always 0. */
// src: P4 src/sce/rofs_state_8a80.c func_004f8aa0
unsigned int func_001241A0(unsigned int value) {
    void (*callback)(unsigned int, unsigned int) = (void (*)(unsigned int, unsigned int))D_001F1F40[0];
    if (callback != 0) {
        callback(D_001F1F44[0], value);
    }
    return 0;
}
