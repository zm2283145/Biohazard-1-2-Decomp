// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > deci2_f2.c */
/* Sony's kernel library (libkernl): the debug link to the host PC (Deci2).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/deci2.c. */
#define DECI2_CLOSE 2
#define DECI2_GRP_CLOSE 33
#define DECI2_EX_REQ_SEND -7

int Deci2Call(int call, int *args);

/* Closes a debug link socket. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2Close
int sceDeci2Close(int socket) {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_CLOSE, args);
}

/* Closes a group socket of the debug link. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2GrpClose
int sceDeci2GrpClose(int socket) {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_GRP_CLOSE, args);
}

/* The Ex form of a send request: asks to send to dest through a debug link socket. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2ExReqSend
int sceDeci2ExReqSend(int socket, char dest) {
    int args[4];
    args[0] = socket;
    args[1] = dest;
    return Deci2Call(DECI2_EX_REQ_SEND, args);
}
