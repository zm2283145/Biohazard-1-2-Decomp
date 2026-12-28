// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | engine > files and disc > log_file.c */
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/nq38_a.c.
   It compiles to the same bytes as Outbreak's. */
#include "common.h"

s32 vsprintf(char *buf, const char *fmt, char *ap);
s32 strlen(const char *s);
s32 flFileWrite(s8 *filename, void *buf, s32 len);
s32 flFileAppend(char *filename, void *buf, s32 len);

extern s32 D_00239F04;                  /* 1 until the log's header is written */
extern char D_00223AC0[], D_00223AD0[]; /* the log file's path and its header */

char D_00223AC0[16] = "acrout.txt";

char D_00223AD0[32] = "Debug Message Output for PS2\r\n";

u32 gCurrentMotionHandle[2] = {
    0xFFFFFFFFU, 0x00000001U,
};

/* flLogOut: Capcom's low-level library, log out.
   Writes a printf-style line to the log file, ending it with a new line; the first call writes the log's header.
   Both games. */
// src: MVC2 src/nq38_a.c func_003ED0D0
s32 flLogOut(char *fmt, ...) {
    char buf[2048];
    char *ap;
    char *p;
    ap = ((char *)__builtin_next_arg(fmt) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    vsprintf(buf, fmt, ap);
    p = buf + strlen(buf);
#ifdef VERSION_F2_PAL
    *p++ = 13;
    *p++ = 10;
    *p = 0;
#else
    p[0] = 13;
    p[1] = 10;
    p[2] = 0;
#endif
    if (D_00239F04 != 0) {
        flFileWrite((s8 *)D_00223AC0, D_00223AD0, strlen(D_00223AD0));
        D_00239F04 = 0;
    }
    flFileAppend(D_00223AC0, buf, strlen(buf));
    return 1;
}
