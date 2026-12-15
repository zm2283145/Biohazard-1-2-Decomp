// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > deci2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"
#define DECI2_OPEN 1
#define DECI2_CLOSE 2
#define DECI2_REQ_SEND 3
#define DECI2_POLL 4
#define DECI2_GRP_OPEN 32
#define DECI2_GRP_CLOSE 33
#define DECI2_EX_RECV -5
#define DECI2_EX_SEND -6
#define UNCACHED 0x20000000

int Deci2Call(int call, int *args);

extern char userarea[64];

// src: DW4 src/sony/libkernl/deci2.c sceDeci2Open
int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int event, int param, void *opt))  {
    int args[4];
    args[0] = protocol;
    args[1] = (int)opt;
    args[2] = (int)handler;
    args[3] = (int)userarea | UNCACHED;
    return Deci2Call(DECI2_OPEN, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2Close
int sceDeci2Close(int socket)  {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_CLOSE, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2ReqSend
int sceDeci2ReqSend(int socket, char dest)  {
    int args[4];
    args[0] = socket;
    args[1] = dest;
    return Deci2Call(DECI2_REQ_SEND, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2Poll
void sceDeci2Poll(int socket)  {
    int args[4];
    args[0] = socket;
    Deci2Call(DECI2_POLL, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2GrpOpen
int sceDeci2GrpOpen(unsigned char group, void *opt, void (*handler)(int event, int param, void *opt))  {
    int args[8];
    args[0] = group;
    args[1] = (int)opt;
    args[2] = (int)handler;
    return Deci2Call(DECI2_GRP_OPEN, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2GrpClose
int sceDeci2GrpClose(int socket)  {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_GRP_CLOSE, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2ExRecv
int sceDeci2ExRecv(int socket, void *buf, unsigned short size)  {
    int args[4];
    args[0] = socket;
    args[1] = (int)buf;
    args[2] = size;
    return Deci2Call(DECI2_EX_RECV, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2ExSend
int sceDeci2ExSend(int socket, void *buf, unsigned short size)  {
    int args[4];
    args[0] = socket;
    args[1] = (int)buf;
    args[2] = size;
    return Deci2Call(DECI2_EX_SEND, args);
}
