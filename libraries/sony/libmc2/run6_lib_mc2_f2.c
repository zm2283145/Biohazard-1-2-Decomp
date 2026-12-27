// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > sony > libmc2 > run6_lib_mc2_f2.c */
/* The public calls of File 2's memory card library (libmc2), written from the disassembly. An asynchronous call
   hands one request to the card worker thread; the library takes one request at a time. Built as the rest of the
   library is (libmc2_own.c). */

#include "sdk/libmc2.h"

/* Error codes the calls return. */
#define MC2_ERR_NOT_INITIALISED 0x81018001
#define MC2_ERR_BAD_PORT 0x81018002
#define MC2_ERR_BUSY 0x81010010
#define MC2_ERR_NO_RESOURCE 0x81018003
#define MC2_ERR_NO_THREAD 0x81018004
#define MC2_ERR_BAD_PARAMETER 0x81010016
#define MC2_ERR_NO_FREE_SOCKET 0x81010017
#define MC2_ERR_NAME_TOO_LONG 0x8101005B

/* The first 0x10 bytes of what sceMc2CreateSocket is given; only the two words it checks are known. */
typedef struct Mc2SocketParam {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Mc2SocketParam;

/* The kernel's semaphore and thread parameters (include/kernel.h, which ee-gcc 2.9 cannot compile). */
typedef struct Mc2Sema {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    char *option;
} Mc2Sema;

typedef struct Mc2Thread {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    char *option;
    s32 unk24[15];
} Mc2Thread;

/* What sceDbcSearchPortSpecific is given; only the port and slot are set. */
typedef struct DbcPortQuery {
    s32 unk0;
    s32 unk4;
    s32 port;
    s32 slot;
    s32 unk10[8];
} DbcPortQuery;

extern s32 D_00216010;     /* the library is initialised */
extern s32 D_0026B1A0[];   /* the worker thread, then its wake and done semaphores */
extern s32 D_0026B1AC;     /* the semaphore that guards the request */
extern char D_00229E80[]; /* the two semaphores' and the thread's names, then an error message */
extern char D_0026B1C0[]; /* the worker thread's stack */
extern char _gp[];

s32 CreateSema(Mc2Sema *param);
s32 CreateThread(Mc2Thread *param);
s32 StartThread(s32 id, void *arg);
void func_00181B18(void);
s32 func_001827F8(void);
s32 func_00186AF8(void);
s32 func_00187730(void);
s32 sceMc2End(void);
s32 WaitSema(s32 id);
s32 SignalSema(s32 id);
s32 DeleteSema(s32 id);
s32 TerminateThread(s32 id);
s32 DeleteThread(s32 id);
void scePrintf(const char *format, ...);
u32 strlen(const char *s);
char *strcpy(char *to, const char *from);
s32 sceDbcSearchPortSpecific(DbcPortQuery *query);
s32 func_00181E00(s32 a, s32 b);
s32 func_00182858(s32 socket);
s32 func_001877C0(void);
s32 func_001885A0(Mc2SocketParam *param, void *work);
s32 func_001886F0(s32 socket);
s32 func_00188758(s32 port);
s32 func_001887A0(s32 socket);

char D_00229E80[24] = "sceMc2_sema_main";

char D_00229E98[24] = "sceMc2_sema_start";

char f2_D_00229EB0[16] = "sceMc2_sema_end";

char D_00229EC0[24] = "sceMc2_basic_thread";

char D_00229ED8[40] = "libmc2: TerminateTread faild\n";

/* Creates the library's semaphores and worker thread and opens the card driver; `mode` is not read. File 1's
   symbol list calls this function sceMc2Init. */
s32 func_00180848(s32 mode) {
    Mc2Thread thread;
    Mc2Sema sema;

    if (D_00216010 == 1) {
        sceMc2End();
    }
    D_0026B1A0[0] = -1;
    D_0026B1A0[1] = -1;
    D_0026B1A0[2] = -1;
    D_0026B1AC = -1;
    sema.option = D_00229E80;
    sema.initCount = 1;
    sema.maxCount = 0x7F;
    D_0026B1AC = CreateSema(&sema);
    if (D_0026B1AC < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    sema.initCount = 0;
    sema.maxCount = 0x7F;
    sema.option = D_00229E98;
    D_0026B1A0[1] = CreateSema(&sema);
    if (D_0026B1A0[1] < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    sema.maxCount = 0x7F;
    sema.option = f2_D_00229EB0;
    sema.initCount = 0;
    D_0026B1A0[2] = CreateSema(&sema);
    if (D_0026B1A0[2] < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    D_0026AC80.unk4 = 0;
    thread.entry = func_00181B18;
    thread.stack = D_0026B1C0;
    thread.stackSize = 0xC000;
    thread.gpReg = _gp;
    thread.option = D_00229EC0;
    thread.initPriority = 1;
    D_0026B1A0[0] = CreateThread(&thread);
    if (D_0026B1A0[0] < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_THREAD;
    }
    if (func_00187730() == 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    func_00186AF8();
    func_001827F8();
    StartThread(D_0026B1A0[0], 0);
    D_00216010 = 1;
    return 0;
}

/* Stops the worker thread, deletes its semaphores and closes the library. */
s32 sceMc2End(void) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if (D_0026AC80.unk4 != 0) {
        func_00181E00(0, 0);
    }
    if (D_0026B1A0[0] >= 0) {
        if (TerminateThread(D_0026B1A0[0]) < 0) {
            scePrintf(D_00229ED8);
        }
        DeleteThread(D_0026B1A0[0]);
    }
    if (D_0026B1A0[1] >= 0) {
        DeleteSema(D_0026B1A0[1]);
    }
    if (D_0026B1A0[2] >= 0) {
        DeleteSema(D_0026B1A0[2]);
    }
    if (D_0026B1AC >= 0) {
        DeleteSema(D_0026B1AC);
    }
    func_001877C0();
    D_00216010 = 0;
    return 0;
}

/* Takes a socket for a memory card port and returns its handle. */
s32 sceMc2CreateSocket(Mc2SocketParam *param, void *work) {
    s32 socket;

    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if ((u32)(param->unk4 - 2) >= 2 || param->unk8 != 0) {
        return MC2_ERR_BAD_PARAMETER;
    }
    socket = func_001885A0(param, work);
    if (socket < 0) {
        return MC2_ERR_NO_FREE_SOCKET;
    }
    func_00182858(socket);
    return func_001887A0(socket);
}

/* Gives back the socket of the port with handle `port`. */
s32 sceMc2DeleteSocket(s32 port) {
    s32 socket = func_00188758(port);

    if (socket < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if (D_0026AC80.unk4 != 0) {
        return MC2_ERR_BUSY;
    }
    return func_001886F0(socket) != 0 ? 0 : MC2_ERR_BAD_PORT;
}

/* The handle of the socket on a port and slot. */
s32 sceMc2SearchSocket(s32 port, s32 slot) {
    DbcPortQuery query;
    s32 found;

    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if (D_0026AC80.unk4 != 0) {
        return MC2_ERR_BUSY;
    }
    WaitSema(D_0026B1AC);
    query.port = port;
    query.slot = slot;
    found = sceDbcSearchPortSpecific(&query);
    if (found < 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BAD_PORT;
    }
    SignalSema(D_0026B1AC);
    return found;
}

/* Asks the worker to format the card. */
s32 sceMc2FormatAsync(s32 port) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 3;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker to remove the card's format. */
s32 sceMc2UnformatAsync(s32 port) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 4;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker for the card's type, free space and format state. */
s32 sceMc2GetInfoAsync(s32 port, s32 info) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 2;
    D_0026AC80.unkC = info;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker for one file's directory entry. */
s32 sceMc2SearchFileAsync(s32 port, const char *name, s32 entry) {
    char unused[0x200]; /* match: the original's frame reserves 0x200 bytes it never touches */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xE;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = entry;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker to read `size` bytes of a file from `offset` into `buffer`. */
s32 sceMc2ReadFileAsync(s32 port, const char *name, s32 buffer, s32 offset, s32 size) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 5;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = buffer;
    D_0026AC80.unk10 = offset;
    D_0026AC80.unk14 = size;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker to write `size` bytes from `buffer` into a file at `offset`. */
s32 sceMc2WriteFileAsync(s32 port, const char *name, s32 buffer, s32 offset, s32 size) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 6;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = buffer;
    D_0026AC80.unk10 = offset;
    D_0026AC80.unk14 = size;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker to create a file. */
s32 sceMc2CreateFileAsync(s32 port, const char *name) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 7;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = 0x8417; /* the new file's mode */
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker to delete a file. */
s32 sceMc2DeleteAsync(s32 port, const char *name) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 8;
    strcpy(D_0026AC80.unk41C, name);
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker for up to `count` directory entries from `offset`; `found` gets how many there were. */
s32 sceMc2GetDirAsync(s32 port, const char *name, s32 offset, s32 count, s32 entries, s32 found) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xA;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = offset;
    D_0026AC80.unk10 = count;
    D_0026AC80.unk14 = entries;
    D_0026AC80.unk18 = found;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker to make a directory. */
s32 sceMc2MkdirAsync(s32 port, const char *name) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xB;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = 0x8427; /* the new directory's mode */
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Asks the worker to change a file's mode. */
s32 sceMc2ChmodAsync(s32 port, const char *name, u16 mode) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the socket's handle */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xD;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = mode;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}
