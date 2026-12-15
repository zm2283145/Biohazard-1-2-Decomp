// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > dnas > dnasnet.c */
/* netdnas: the DNAS library's socket layer: a timer that aborts a stalled request, and send and receive loops over the
   EE network glue or over the SSL channel. */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's lists name its copies of the library's SSL_read and SSL_write after File 2's addresses. */
#define func_006FDCB8 func_006ED3F0
#define func_006FDCF8 func_006ED430
#endif

typedef struct DnasSemaParam {
    s32 count;       /* 0x00 */
    s32 maxCount;    /* 0x04 */
    s32 initCount;   /* 0x08 */
    s32 waitThreads; /* 0x0C */
    u32 attr;        /* 0x10 */
    u32 option;      /* 0x14 */
} DnasSemaParam;     /* size 0x18 */

extern s32 D_00754808; /* semaphore the timer signals */
extern s32 D_007548F4; /* socket, -1 when none */
extern s32 D_00754904; /* timer alarm id, -1 when none */
extern s32 D_00754908; /* nonzero while the connection runs over SSL */
extern s32 D_00754910; /* the SSL channel */
extern s32 D_007548F0; /* set to 1 by func_006CB978 */
extern char D_007EA3D0[];
extern u16 D_007EA5D0;

s32 iSignalSema(s32 id);
s32 CreateSema(DnasSemaParam *param);
s32 SetTimerAlarm(u64 time, void *handler, void *arg);
s32 ReleaseTimerAlarm(s32 id);
char *strcpy(char *dst, const char *src);
s32 *__sceNetGlueErrnoLoc(void);
long sceNetGlueSend(s32 fd, void *buf, s32 len, s32 flags);
long sceNetGlueRecv(s32 fd, void *buf, s32 len, s32 flags);
s32 func_006CB868(s32 err);
s32 func_006FDCB8(s32 fd, void *buf, s32 len);
s32 func_006FDCF8(s32 fd, void *buf, s32 len, s32 flags);

/* Timer alarm handler: wakes the thread waiting on the semaphore and forgets the alarm. */
s32 func_006CA308(void) {
    iSignalSema(D_00754808);
    D_00754904 = -1;
    return 0;
}

/* Starts the stall timer unless there is none or the library is shutting down; returns the alarm id, or -1. */
s32 func_006CA340(void) {
    DnasWork *w = &_sce_dnas2_symbol110;

    if (w->unk410 != 0) {
        if (D_00754904 < 0 && w->unk106F8 == 0) {
            return D_00754904 = SetTimerAlarm(w->unk410, func_006CA308, 0);
        }
    }
    return -1;
}

/* Stops the stall timer when it runs. */
void func_006CA3B8(void) {
    s32 *timer = &D_00754904;
    s32 id = *timer;

    if (id >= 0) {
        ReleaseTimerAlarm(id);
        *timer = -1;
    }
}

/* Creates a semaphore with the given first and highest count. */
s32 func_006CA3F8(s32 initCount, s32 maxCount) {
    DnasSemaParam param;
    u8 *p = (u8 *)&param;
    u32 i;

    for (i = 0; i < 0x18; i++) {
        p[i] = 0;
    }
    param.initCount = initCount;
    param.maxCount = maxCount;
    return CreateSema(&param);
}

/* Receives len bytes over the SSL channel; returns the bytes received, fewer when the channel ends, or a DNAS error. */
s32 func_006CB408(s32 fd, u8 *buf, s32 len) {
    s32 rem = len;
    s32 n;

    while (rem > 0) {
        n = func_006FDCB8(fd, buf, rem);
        if (n < 0) {
            if (*__sceNetGlueErrnoLoc() == 0x71) {
                return func_006CB868(*__sceNetGlueErrnoLoc());
            }
            return -0x262;
        }
        if (n == 0) {
            break;
        }
        rem -= n;
        buf += n;
    }
    return len - rem;
}

/* The same over the plain socket. */
s32 func_006CB4C0(s32 fd, u8 *buf, s32 len) {
    s32 rem = len;
    s32 n;

    while (rem > 0) {
        n = sceNetGlueRecv(fd, buf, rem, 0);
        if (n < 0) {
            return func_006CB868(*__sceNetGlueErrnoLoc());
        }
        if (n == 0) {
            break;
        }
        rem -= n;
        buf += n;
    }
    return len - rem;
}

/* Sends buf over the SSL channel or the plain socket, with the stall timer running. */
s32 func_006CB320(u8 *buf, s32 len) {
    s32 timer = func_006CA340();
    s32 result;

    if (D_00754908 != 0) {
        result = func_006FDCF8(D_00754910, buf, len, 0);
        if (result < 0) {
            if (*__sceNetGlueErrnoLoc() == 0x71) {
                result = func_006CB868(*__sceNetGlueErrnoLoc());
            } else {
                result = -0x262;
            }
        }
    } else {
        result = sceNetGlueSend(D_007548F4, buf, len, 0);
        if (result < 0) {
            result = func_006CB868(*__sceNetGlueErrnoLoc());
        }
    }
    if (timer >= 0) {
        func_006CA3B8();
    }
    return result;
}

/* Receives len bytes over the SSL channel or the plain socket, with the stall timer running. */
s32 func_006CB560(u8 *buf, s32 len) {
    s32 timer = func_006CA340();
    s32 result;

    if (D_00754908 != 0) {
        result = func_006CB408(D_00754910, buf, len);
    } else {
        result = func_006CB4C0(D_007548F4, buf, len);
    }
    if (timer >= 0) {
        func_006CA3B8();
    }
    return result;
}

/* Keeps a host name and port in D_007EA3D0 and D_007EA5D0. */
s32 func_006CB978(const char *host, u16 port) {
    D_007548F0 = 1;
    strcpy(D_007EA3D0, host);
    D_007EA5D0 = port;
    return 0;
}
