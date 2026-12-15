// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > dnas > dnas_glue.c */
/* netdnas: small pieces around the DNAS library's socket and IOP code. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_00754870 f2_D_00740670
#define D_007548F8 f2_D_007406F8
#define D_007548FC f2_D_007406FC
#define D_00754900 f2_D_00740700
#define D_0078BB18 f2_D_00761918
#define func_006C9628 f2_func_006B8D60
#define func_006FDD58 func_006ED490
#define func_007338B0 f2_func_0071F7F0
#endif

#include "http/types_5.h"

extern s32 D_007548F4;     /* socket, -1 when none */
extern s32 D_007548F8;
extern s32 D_007548FC;     /* the resolver's id */
extern s32 D_00754900;     /* semaphore: taken means abort the resolver */
extern s32 D_00754908;     /* nonzero while the connection runs over SSL */
extern s32 D_00754910;     /* the SSL channel */
extern s32 D_00754870;     /* users of the semaphore D_0078BB18 */
extern s32 D_0078BB18;
extern s32 DeleteSema(s32 id);
extern s32 PollSema(s32 id);
extern s32 sceNetGlueAbort(s32 fd);
extern s32 sceNetGlueAbortResolver(s32 id);
extern s32 sceNetGlueShutdown(s32 fd, s32 how);
extern s32 sceSifRebootIop(const char *img);
extern s32 func_006C9628(s32 a);
extern s32 func_006CA340(void);
extern void func_006CA3B8(void);
extern void func_006FD900(s32 a);
extern void func_006FDD58(s32 a);
extern s32 func_007338B0(s32 a);

/* Empty. */
void func_006CD690(void) {
}

/* Gives up one use of the semaphore D_0078BB18 and deletes it after the last. */
void func_006C9900(void) {
    D_00754870--;
    if (D_00754870 == 0) {
        DeleteSema(D_0078BB18);
    }
}

/* Aborts what the connection is doing: the socket's call, or the resolver's when D_00754900 can be taken. */
s32 func_006CB818(void) {
    s32 r;

    if (PollSema(D_00754900) < 0) {
        r = sceNetGlueAbort(D_007548F4);
    } else {
        r = sceNetGlueAbortResolver(D_007548FC);
    }
    return r;
}

/* Closes the connection, its SSL channel first, with the stall timer running. */
s32 func_006CB5F8(void) {
    s32 timer = func_006CA340();

    if (D_00754908 != 0) {
        if (D_00754910 != 0) {
            func_006FDD58(D_00754910);
            func_006FD900(D_00754910);
            D_00754910 = 0;
        }
    }
    if (D_007548F4 >= 0) {
        sceNetGlueShutdown(D_007548F4, 0);
        D_007548F4 = -1;
    }
    D_007548F8 = 0;
    if (timer >= 0) {
        func_006CA3B8();
    }
    return 0;
}

/* Reboots the IOP with the image img when func_007338B0 answers 1 for it; returns the reboot's result, else 0. */
s32 func_00732FA8(const char *img) {
    s32 r = 0;

    if (func_006C9628((s32)img) >= 0) {
        if (func_007338B0((s32)img) == 1) {
            r = sceSifRebootIop(img);
        }
        func_006C9900();
    }
    return r;
}

/* Sets the word at 0x28 of a to 1. */
void func_00713388(s32 *a) {
    a[10] = 1;
}
