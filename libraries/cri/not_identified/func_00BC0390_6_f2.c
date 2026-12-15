// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0390_6_f2.c */
/* CRI HTCI host files: the open mode. */

extern int htci_open_mode;

/* The open mode that htCiSetOpenMode sets. */
// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390
int func_0013C7E0(void) {
    return htci_open_mode;
}
