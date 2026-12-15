// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0390_f2.c */
/* CRI SRD sector reads: whether the server runs. */

extern int srd_enter_fg;

/* The flag that is set while the read server runs. */
// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390
int func_00137A30(void) {
    return srd_enter_fg;
}
