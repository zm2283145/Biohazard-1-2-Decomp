// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > glue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_intr.h"
#include "sdk/libkernl.h"
#include "libc/newlib_reent.h"

extern struct stat {
    short st_dev;
    short st_ino;
    int st_mode;
    short st_nlink;
    short st_uid;
    short st_gid;
    short st_rdev;
    long st_size;
    long st_atime;
    long st_spare1;
    long st_mtime;
    long st_spare2;
    long st_ctime;
    long st_spare3;
    long st_blksize;
    long st_blocks;
    long st_spare4[2];
};

#define S_IFCHR 0x2000
#define EIO 5
#define STDIN 0
#define STDOUT 1

int ttyinit = 0;

// src: DW4 src/sony/libkernl/glue.c sceResetttyinit
void sceResetttyinit(void)  {
    ttyinit = 0;
}

// src: DW4 src/sony/libkernl/glue.c write
int write(int fd, void *buf, int size)  {
    if ((unsigned int)(fd - STDOUT) < 2) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) goto err;
            ttyinit = 1;
        }
        return sceTtyWrite(buf, size);
    }
err:
    return -1;
}

// src: DW4 src/sony/libkernl/glue.c read
int read(int fd, void *buf, int size)  {
    if (fd == STDIN) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) goto err;
            ttyinit = 1;
        }
        return sceTtyRead(buf, size);
    }
err:
    return -1;
}

// src: DW4 src/sony/libkernl/glue.c open
int open(void)  {
    *__errno() = EIO;
    return -1;
}

// src: DW4 src/sony/libkernl/glue.c close
int close(int fd)  {
    return -1;
}

// src: DW4 src/sony/libkernl/glue.c ioctl
int ioctl(void)  {
    return -1;
}

// src: DW4 src/sony/libkernl/glue.c lseek
int lseek(int fd, int offset, int whence)  {
    return -1;
}

// src: DW4 src/sony/libkernl/glue.c isatty
int isatty(int fd)  {
    return 1;
}

// src: DW4 src/sony/libkernl/glue.c fstat
int fstat(int fd, struct stat *st)  {
    st->st_blksize = 0;
    st->st_mode = S_IFCHR;
    return 0;
}

// src: DW4 src/sony/libkernl/glue.c getpid
int getpid(void)  {
    return 1;
}

/* signalling the process itself exits */
// src: DW4 src/sony/libkernl/glue.c kill
int kill(int pid, int sig)  {
    if (pid == 1) {
        Exit(sig);
    }
    return 0;
}

// src: DW4 src/sony/libkernl/glue.c stat_glue
int stat_glue(void)  {
    *__errno() = EIO;
    return -1;
}

// src: DW4 src/sony/libkernl/glue.c unlink
int unlink(void)  {
    *__errno() = EIO;
    return -1;
}
