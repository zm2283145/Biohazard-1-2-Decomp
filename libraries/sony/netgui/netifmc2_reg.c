// cc: ee-gcc2.9-991111 -O2 -G0
/* US AND PAL ONLY | libraries > sony > netgui > netifmc2_reg.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission):
   src/lib/func_002BC828.c .. src/lib/func_002BCA88.c.
   Sony netcnfif memory-card (libmc2) callback glue linked into US and PAL NETWK.BIN. */

#define gNetifMc2Ctx D_006B9640
#define gNetifMc2SocketBuf D_006B9680
#define buf D_006B8640

typedef struct {
    int state;
    int x4;
    int x8;
    int pad[5];
    int x20;
    int x24;
} NetifMc2Ctx;

extern NetifMc2Ctx gNetifMc2Ctx;
extern char gNetifMc2SocketBuf[];
extern char buf[];
extern void *memset(void *s, int c, unsigned int n);
extern int strncmp(const char *a, const char *b, unsigned int n);
extern int sceMc2SearchSocket(int port, int slot);
extern int sceMc2CreateSocket(NetifMc2Ctx *param, void *work);
extern int sceMc2DeleteSocket(int sock);
extern int sceMc2GetInfo(int sock, int info);
extern int sceMc2GetDir(int sock, int path, int start, int max, int *out, int *count);
extern int sceMc2ReadFile(int sock, int path, int buf_addr, int offset, int size);
extern int sceNetcnfifCreateCallbackThread(void *cbs, void *work, int size, int prio);

/* Clears the netifmc2 socket state and marks its port unused (-1). */
// src: SYPHON src/lib/func_002BC828.c initialize_mc2_socket
void initialize_mc2_socket(void) {
    NetifMc2Ctx *s = &gNetifMc2Ctx;

    memset(s, 0, 0x28);
#ifdef VERSION_PAL
    s->x4 = -1;
    s->x24 = 0;
#else
    s->x24 = 0;
    s->x4 = -1;
#endif
}

/* Reuses or creates a libmc2 socket for port a and increments the open count. */
// src: SYPHON src/lib/func_002BC868.c create_mc2_socket
int create_mc2_socket(int a) {
    int r, k;

    r = sceMc2SearchSocket(a, 0);
    if (r >= 0) {
        gNetifMc2Ctx.x20 = r;
    } else if (gNetifMc2Ctx.x4 == -1) {
        gNetifMc2Ctx.state = 2;
        gNetifMc2Ctx.x4 = a;
        gNetifMc2Ctx.x8 = 0;
        k = sceMc2CreateSocket(&gNetifMc2Ctx, gNetifMc2SocketBuf);
        if (k < 0) return -1;
        gNetifMc2Ctx.x20 = k;
    }
    gNetifMc2Ctx.x24++;
    return 0;
}

/* Decrements the open count and deletes the libmc2 socket when it reaches zero. */
// src: SYPHON src/lib/func_002BC910.c delete_mc2_socket
int delete_mc2_socket(void) {
    gNetifMc2Ctx.x24--;
    if (gNetifMc2Ctx.x24 <= 0) {
        if (gNetifMc2Ctx.x4 != -1) {
            sceMc2DeleteSocket(gNetifMc2Ctx.x20);
        }
        initialize_mc2_socket();
    }
    return 0;
}

/* Opens a network configuration file on mc0 or mc1 and writes its byte size to *out. */
// src: SYPHON src/lib/func_002BC960.c my_open
int my_open(const char *name, int a1, int a2, int a3, int *out) {
    int dir_buf[16];
    int n;
    int r;

    if (create_mc2_socket(strncmp(name, "mc1", 3) == 0 ? 3 : 2) < 0) return -1;
    r = sceMc2GetInfo(gNetifMc2Ctx.x20, 0);
    if (r < 0 && (r & 0xFFFF) != 0x9003) {
        delete_mc2_socket();
        return -1;
    }
#ifdef VERSION_PAL
    if (sceMc2GetDir(gNetifMc2Ctx.x20, a1, 0, 1, dir_buf, &n) < 0 || n != 1) {
        delete_mc2_socket();
        return -1;
    }
    *out = dir_buf[4];
#else
    if (sceMc2GetDir(gNetifMc2Ctx.x20, a1, 0, 1, dir_buf, &n) < 0) {
        delete_mc2_socket();
        return -1;
    }
    *out = 0;
    if (n == 1) *out = dir_buf[4];
#endif
    return gNetifMc2Ctx.x24;
}

/* Reads size bytes from the open memory-card file on gNetifMc2Ctx.x20. */
// src: SYPHON src/lib/func_002BCA38.c my_read
int my_read(int unused0, int unused1, int a, int b, int c, int d) {
    return sceMc2ReadFile(gNetifMc2Ctx.x20, a, b, c, d);
}

/* Closes the memory-card callback session by releasing one reference on the socket. */
// src: SYPHON src/lib/func_002BCA68.c my_close
int my_close(void) {
    delete_mc2_socket();
    return 0;
}

/* Registers the memory-card open/read/close callbacks and starts the netcnfif callback thread. */
// src: SYPHON src/lib/func_002BCA88.c sceNetcnfifCreateMc2Thread
int sceNetcnfifCreateMc2Thread(int arg) {
    struct {
        int v;
        int (*a)();
        int (*b)();
        int (*c)();
    } callbacks;

    callbacks.v = 1;
    callbacks.a = my_open;
    callbacks.b = my_read;
    callbacks.c = my_close;
    initialize_mc2_socket();
    return sceNetcnfifCreateCallbackThread(&callbacks, buf, 0x1000, arg);
}
