// cc: ee-gcc2.96 -O2 -G8
/* BOTH GAMES | libraries > sony > not identified > obj_00126B20.gcc_g8.c */
/* C library (newlib): the reentrant fstat.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00126B20.gcc_g8.c. */
#define D_01DFC7EC errno
#define func_0010E498 fstat
#define func_00126F88 Newlib_FstatR

struct stat;

extern int D_01DFC7EC[];

int func_0010E498(int fd, struct stat *st);

/* Reads a file's status; an error also goes into the caller's reent structure, which starts with its errno. */
// src: DMC3 src/lib/sdk/obj_00126B20.gcc_g8.c func_00126F88
int func_00126F88(int *reent, int fd, struct stat *st) {
    int ret;

    D_01DFC7EC[0] = 0;
    ret = func_0010E498(fd, st);
    if (ret == -1 && D_01DFC7EC[0] != 0) {
        *reent = D_01DFC7EC[0];
    }
    return ret;
}
