// cc: ee-gcc2.9-991111 -O2 -G0
/* Sony's memory card library as the PAL games have it. It is a later release than the one in the Japanese and US games:
   a semaphore keeps two calls from using the shared buffers at once, and a second one is signalled when the card's IOP
   module has finished. Each call returns at once; sceMcSync waits for its result. The names of the functions are those
   of the SDK. The names of the data are ours. */
#include "sdk/libdbc/ee_kernel_types.h"

#define NULL 0
#define UNCACHED 0x20000000
#define MC_ALIGN __attribute__((aligned(64)))

enum {
    MC_FUNC_GET_INFO = 1,
    MC_FUNC_OPEN = 2,
    MC_FUNC_CLOSE = 3,
    MC_FUNC_SEEK = 4,
    MC_FUNC_READ = 5,
    MC_FUNC_WRITE = 6,
    MC_FUNC_FLUSH = 10,
    MC_FUNC_MKDIR = 11,
    MC_FUNC_CHDIR = 12,
    MC_FUNC_GET_DIR = 13,
    MC_FUNC_SET_INFO = 14,
    MC_FUNC_DELETE = 15,
    MC_FUNC_FORMAT = 16,
    MC_FUNC_UNFORMAT = 17,
    MC_FUNC_ENT_SPACE = 18,
    MC_FUNC_RENAME = 19,
    MC_FUNC_PRIORITY = 20,
    MC_FUNC_SLOT_MAX = 21,
    MC_FUNC_NEW_CARD = 0x35,
    MC_FUNC_INIT = 0xFE
};

enum {
    MC_NOT_STARTED = -100,
    MC_OLD_MCSERV = -120,
    MC_OLD_MCMAN = -121,
    MC_SEMA_FAILED = -200,
    MC_NO_NAME = -210
};

typedef struct McClient {
    int packet[9];
    void *serve;
} McClient;

/* What most calls send. */
typedef struct McArgs {
    int fd;
    int port;
    int slot;
    int size;
    int origin;                 /* sceMcSeek: the offset. sceMcGetInfo: the free space is wanted. */
    int head;                   /* sceMcWrite: bytes sent in data. sceMcSeek: the origin. sceMcGetInfo: the type is wanted. */
    void *buffer;
    void *end;
    char data[16];
} McArgs;

/* What the calls that take a file name send. */
typedef struct McNameArgs {
    int port;
    int slot;
    int mode;
    int most;
    void *table;
    char name[1024];
} McNameArgs;

/* A directory entry. */
typedef struct McEntry {
    char created[8];
    char modified[8];
    unsigned int size;
    unsigned short attributes;
    unsigned short reserve1;
    unsigned int reserve2;
    unsigned int pdaNumber;
    char name[32];
} McEntry;

/* The ends of a read that do not fill a cache line, which the IOP sends apart. */
typedef struct McReadEnd {
    int size1;
    int size2;
    char *to1;
    char *to2;
    char from1[64];
    char from2[64];
} McReadEnd;

typedef struct McInfoEnd {
    int type;
    int free;
    int pad[34];
    int format;
} McInfoEnd;

typedef struct McResult {
    int value;
    int mcserv;
    int mcman;
    int pad[12];
    int sema;
} McResult;

extern int gMcFunction;         /* the call under way, MC_FUNC_*; 0: none */
extern int gMcBusy;             /* the semaphore that is free when no call is under way */
extern int gMcDone;             /* the semaphore signalled when a call has finished */
extern McClient gMcClient;
extern int *gMcTypeOut;
extern int *gMcFreeOut;
extern int *gMcFormatOut;
extern McEntry gMcEntry;
extern McArgs gMcArgs;
extern McNameArgs gMcNameArgs;
extern char gMcEnd[0xC0];
extern char gMcFolder[0x400];
extern McResult gMcResult;

int sceMcSync(int mode, int *function, int *result);
int CreateSema(SemaParam *param);
int DeleteSema(int sema);
int SignalSema(int sema);
int iSignalSema(int sema);
int WaitSema(int sema);
int PollSema(int sema);
void FlushCache(int mode);
void sceSifInitRpc(int mode);
int sceSifBindRpc(McClient *client, unsigned int id, int mode);
int sceSifCallRpc(McClient *client, int function, int mode, void *send, int sendSize, void *receive, int receiveSize,
                  void *end, void *endArg);
void sceSifWriteBackDCache(void *start, int size);
int scePrintf(const char *format, ...);
char *strncpy(char *to, const char *from, unsigned int size);
unsigned int strlen(const char *text);
void *memcpy(void *to, const void *from, unsigned int size);

/* Starts the library: makes the semaphores, binds the IOP module and checks the releases of the two modules. */
int sceMcInit(void) {
    SemaParam param;
    int i;
    int result;

    if (gMcBusy < 0) {
        param.option = 0;
        param.initCount = 1;
        param.maxCount = 1;
        gMcBusy = CreateSema(&param);
        param.maxCount = 1;
        param.initCount = 0;
        param.option = 0;
        gMcDone = CreateSema(&param);
    }
    sceMcSync(0, NULL, NULL);
    WaitSema(gMcBusy);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&gMcClient, 0x80000400, 0) < 0) {
            scePrintf("bind error libmc \n");
            while (1) {
            }
        }
        if (gMcClient.serve != 0) {
            break;
        }
        i = 0x100000;
        while (--i) {
        }
    }
    result = sceSifCallRpc(&gMcClient, MC_FUNC_INIT, 0, &gMcArgs, sizeof(gMcArgs), &gMcResult, 12, NULL, NULL);
    SignalSema(gMcBusy);
    if (result < 0) {
        gMcClient.serve = 0;
        return result + MC_NOT_STARTED;
    }
    if (gMcResult.mcserv < 0x20A) {
        scePrintf("libmc: too old release of mcserv.irx\n");
        gMcClient.serve = 0;
        return MC_OLD_MCSERV;
    }
    if (gMcResult.mcman < 0x20E) {
        scePrintf("libmc: too old release of mcman.irx\n");
        gMcClient.serve = 0;
        return MC_OLD_MCMAN;
    }
    return gMcResult.value;
}

int sceMcEnd(void) {
    if (gMcBusy >= 0) {
        DeleteSema(gMcBusy);
        gMcBusy = -1;
        DeleteSema(gMcDone);
    }
    return 1;
}

/* Gives the addresses of the result and of the call under way, for an interrupt handler. */
McClient *sceMcGetRdataAddr(void **result, void **function) {
    *result = &gMcResult;
    *function = &gMcFunction;
    gMcResult.sema = gMcBusy;
    return &gMcClient;
}

static void OnCallEnd(void) {
    iSignalSema(gMcDone);
}

/* Changes the priority of the IOP module's thread. */
int sceMcChangeThreadPriority(int level) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.head = level;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_PRIORITY, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_PRIORITY;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

/* Returns how many slots a port has. Waits for the answer. */
int sceMcGetSlotMax(int port) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.port = port;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_SLOT_MAX, 0, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, NULL, NULL);
    if (result != 0) {
        SignalSema(gMcBusy);
        return result;
    }
    SignalSema(gMcBusy);
    return gMcResult.value;
}

int sceMcOpen(int port, int slot, const char *name, int mode) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    if (name == NULL || *name == 0) {
        SignalSema(gMcBusy);
        return MC_NO_NAME;
    }
    strncpy(gMcNameArgs.name, name, sizeof(gMcNameArgs.name) - 1);
    gMcNameArgs.port = port;
    gMcNameArgs.mode = mode;
    gMcNameArgs.slot = slot;
    gMcNameArgs.name[sizeof(gMcNameArgs.name) - 1] = 0;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_OPEN, 1, &gMcNameArgs, sizeof(gMcNameArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_OPEN;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcMkdir(int port, int slot, const char *name) {
    int result = sceMcOpen(port, slot, name, 0x40);

    if (result == 0) {
        gMcFunction = MC_FUNC_MKDIR;
    }
    return result;
}

int sceMcClose(int fd) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.fd = fd;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_CLOSE, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_CLOSE;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcSeek(int fd, int offset, int origin) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.fd = fd;
    gMcArgs.origin = offset;
    gMcArgs.head = origin;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_SEEK, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_SEEK;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

/* Copies the two ends of a read to their places. */
static void OnReadEnd(McReadEnd *end) {
    char *to;
    int i;

    end = (McReadEnd *)((unsigned int)end | UNCACHED);
    if (end->size1 != 0) {
        to = end->to1;
        for (i = 0; i < end->size1; i++) {
            *to++ = end->from1[i];
        }
    }
    if (end->size2 != 0) {
        to = end->to2;
        for (i = 0; i < end->size2; i++) {
            *to++ = end->from2[i];
        }
    }
    iSignalSema(gMcDone);
}

int sceMcRead(int fd, void *buffer, int size) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.fd = fd;
    gMcArgs.buffer = buffer;
    gMcArgs.size = size;
    gMcArgs.end = gMcEnd;
    sceSifWriteBackDCache(buffer, size);
    sceSifWriteBackDCache(gMcEnd, sizeof(gMcEnd));
    result = sceSifCallRpc(&gMcClient, MC_FUNC_READ, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnReadEnd, gMcEnd);
    if (result == 0) {
        gMcFunction = MC_FUNC_READ;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

/* The bytes before the first multiple of 16 go in the arguments, because the IOP reads the rest by DMA. */
int sceMcWrite(int fd, const char *buffer, int size) {
    int result;
    int i;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.fd = fd;
    if (size < 17) {
        gMcArgs.head = size;
        gMcArgs.size = 0;
        gMcArgs.buffer = 0;
    } else {
        unsigned int before = (unsigned int)buffer - 16;

        gMcArgs.head = (((unsigned int)buffer - 1) & 0xFFFFFFF0) - before;
        gMcArgs.size = size - gMcArgs.head;
        gMcArgs.buffer = (void *)(buffer + gMcArgs.head);
    }
    for (i = 0; i < (unsigned int)gMcArgs.head; i++) {
        gMcArgs.data[i] = buffer[i];
    }
    FlushCache(0);
    result = sceSifCallRpc(&gMcClient, MC_FUNC_WRITE, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_WRITE;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

/* Looks whether the call under way has finished, or waits for it when mode is 0. Returns 1 when it has, 0 when not, and
   -1 when there is none. */
int sceMcSync(int mode, int *function, int *result) {
    int busy;

    if (gMcFunction == 0) {
        return -1;
    }
    if (PollSema(gMcDone) < 0) {
        busy = 1;
    } else {
        busy = 0;
    }
    if (mode == 0 && busy) {
        WaitSema(gMcDone);
        busy = 0;
    }
    busy = !busy;
    if (function != NULL) {
        *function = gMcFunction;
    }
    if (busy) {
        gMcFunction = 0;
        if (result != NULL) {
            *result = gMcResult.value;
        }
        SignalSema(gMcBusy);
    }
    return busy;
}

static void OnInfoEnd(McInfoEnd *end) {
    end = (McInfoEnd *)((unsigned int)end | UNCACHED);
    if (gMcTypeOut != NULL) {
        *gMcTypeOut = end->type;
    }
    if (gMcFreeOut != NULL) {
        *gMcFreeOut = end->free;
    }
    if (gMcFormatOut != NULL) {
        *gMcFormatOut = end->format;
    }
    iSignalSema(gMcDone);
}

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.port = port;
    gMcArgs.slot = slot;
    gMcArgs.end = gMcEnd;
    if (type != NULL) {
        gMcArgs.head = 1;
    } else {
        gMcArgs.head = 0;
    }
    if (free != NULL) {
        gMcArgs.origin = 1;
    } else {
        gMcArgs.origin = 0;
    }
    if (format != NULL) {
        gMcArgs.size = 1;
    } else {
        gMcArgs.size = 0;
    }
    gMcTypeOut = type;
    gMcFreeOut = free;
    gMcFormatOut = format;
    sceSifWriteBackDCache(gMcEnd, sizeof(gMcEnd));
    result = sceSifCallRpc(&gMcClient, MC_FUNC_GET_INFO, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnInfoEnd, gMcEnd);
    if (result == 0) {
        gMcFunction = MC_FUNC_GET_INFO;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcUdCheckNewCard(void) {
    if (sceSifCallRpc(&gMcClient, MC_FUNC_NEW_CARD, 0, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL) != 0) {
        scePrintf("sceMcUdCheckNewCard RPC faild\n");
        return -1;
    }
    return gMcResult.value;
}

int sceMcGetDir(int port, int slot, const char *name, int mode, int most, McEntry *table) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    if (name == NULL || *name == 0) {
        SignalSema(gMcBusy);
        return MC_NO_NAME;
    }
    gMcNameArgs.port = port;
    gMcNameArgs.slot = slot;
    gMcNameArgs.mode = mode;
    gMcNameArgs.most = most;
    gMcNameArgs.table = table;
    strncpy(gMcNameArgs.name, name, sizeof(gMcNameArgs.name) - 1);
    gMcNameArgs.name[sizeof(gMcNameArgs.name) - 1] = 0;
    if (most >= 0) {
        sceSifWriteBackDCache(table, most * sizeof(McEntry));
    }
    result = sceSifCallRpc(&gMcClient, MC_FUNC_GET_DIR, 1, &gMcNameArgs, sizeof(gMcNameArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_GET_DIR;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

/* Copies the name of the current folder to the caller. */
static void OnChdirEnd(char *out) {
    int size;

    if (out != NULL) {
        char *folder = (char *)((unsigned int)gMcFolder | UNCACHED);

        size = strlen(folder) < 1024 ? strlen(folder) : 1023;
        memcpy(out, (char *)((unsigned int)gMcFolder | UNCACHED), size);
        out[size] = 0;
    }
    iSignalSema(gMcDone);
}

int sceMcChdir(int port, int slot, const char *name, char *folder) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    if (name == NULL || *name == 0) {
        SignalSema(gMcBusy);
        return MC_NO_NAME;
    }
    gMcNameArgs.port = port;
    gMcNameArgs.slot = slot;
    gMcNameArgs.table = gMcFolder;
    strncpy(gMcNameArgs.name, name, sizeof(gMcNameArgs.name) - 1);
    gMcNameArgs.name[sizeof(gMcNameArgs.name) - 1] = 0;
    sceSifWriteBackDCache(gMcFolder, sizeof(gMcFolder));
    result = sceSifCallRpc(&gMcClient, MC_FUNC_CHDIR, 1, &gMcNameArgs, sizeof(gMcNameArgs), &gMcResult, 4, OnChdirEnd, folder);
    if (result == 0) {
        gMcFunction = MC_FUNC_CHDIR;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcFormat(int port, int slot) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.port = port;
    gMcArgs.slot = slot;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_FORMAT, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_FORMAT;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcDelete(int port, int slot, const char *name) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    if (name == NULL || *name == 0) {
        SignalSema(gMcBusy);
        return MC_NO_NAME;
    }
    strncpy(gMcNameArgs.name, name, sizeof(gMcNameArgs.name) - 1);
    gMcNameArgs.name[sizeof(gMcNameArgs.name) - 1] = 0;
    gMcNameArgs.port = port;
    gMcNameArgs.slot = slot;
    gMcNameArgs.mode = 0;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_DELETE, 1, &gMcNameArgs, sizeof(gMcNameArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_DELETE;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcFlush(int fd) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.fd = fd;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_FLUSH, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_FLUSH;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcSetFileInfo(int port, int slot, const char *name, const McEntry *entry, unsigned int valid) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    if (name == NULL || *name == 0) {
        SignalSema(gMcBusy);
        return MC_NO_NAME;
    }
    gMcNameArgs.port = port;
    gMcNameArgs.slot = slot;
    valid &= 7;
    gMcNameArgs.mode = valid;
    gMcEntry = *entry;
    gMcNameArgs.table = &gMcEntry;
    strncpy(gMcNameArgs.name, name, sizeof(gMcNameArgs.name) - 1);
    gMcNameArgs.name[sizeof(gMcNameArgs.name) - 1] = 0;
    FlushCache(0);
    result = sceSifCallRpc(&gMcClient, MC_FUNC_SET_INFO, 1, &gMcNameArgs, sizeof(gMcNameArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_SET_INFO;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcRename(int port, int slot, const char *name, const char *newName) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    if (name == NULL || *name == 0 || newName == NULL) {
        SignalSema(gMcBusy);
        return MC_NO_NAME;
    }
    gMcNameArgs.port = port;
    gMcNameArgs.slot = slot;
    gMcNameArgs.mode = 0x10;
    strncpy(gMcNameArgs.name, name, sizeof(gMcNameArgs.name) - 1);
    gMcNameArgs.name[sizeof(gMcNameArgs.name) - 1] = 0;
    strncpy(gMcEntry.name, newName, sizeof(gMcEntry.name));
    gMcEntry.name[sizeof(gMcEntry.name) - 1] = 0;
    gMcNameArgs.table = &gMcEntry;
    FlushCache(0);
    result = sceSifCallRpc(&gMcClient, MC_FUNC_SET_INFO, 1, &gMcNameArgs, sizeof(gMcNameArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_RENAME;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcUnformat(int port, int slot) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    gMcArgs.port = port;
    gMcArgs.slot = slot;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_UNFORMAT, 1, &gMcArgs, sizeof(gMcArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_UNFORMAT;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}

int sceMcGetEntSpace(int port, int slot, const char *path) {
    int result;

    if (gMcClient.serve == 0) {
        return MC_NOT_STARTED;
    }
    if (PollSema(gMcBusy) < 0) {
        return MC_SEMA_FAILED;
    }
    if (path == NULL || *path == 0) {
        SignalSema(gMcBusy);
        return MC_NO_NAME;
    }
    gMcNameArgs.port = port;
    gMcNameArgs.slot = slot;
    strncpy(gMcNameArgs.name, path, sizeof(gMcNameArgs.name) - 1);
    gMcNameArgs.name[sizeof(gMcNameArgs.name) - 1] = 0;
    result = sceSifCallRpc(&gMcClient, MC_FUNC_ENT_SPACE, 1, &gMcNameArgs, sizeof(gMcNameArgs), &gMcResult, 4, OnCallEnd, NULL);
    if (result == 0) {
        gMcFunction = MC_FUNC_ENT_SPACE;
    } else {
        SignalSema(gMcBusy);
    }
    return result;
}
