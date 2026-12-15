// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > bio_scefd.c */
/* NETHTTP.BIN: Sony's file-descriptor BIO for SSL-C: reading a line. */

#include <string.h>

/* The part of a BIO this uses. */
struct ScefdBio {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ int num; /* the file descriptor */
};

int sceLseek(int fd, int offset, int whence);

int sceRead(int fd, void *buf, int n);

extern char D_0071BA30[];

/* "\n" */

/* Reads the next line, newline included, and leaves the file position after it. Returns its length, 0 on
   failure. */
int scefd_gets(struct ScefdBio *bio, char *buf, int size) {
    int ret = 0;
    int pos;

    buf[0] = 0;
    if (size <= 0 || (pos = sceLseek(bio->num, 0, 1)) == -1 || sceRead(bio->num, buf, size - 1) <= 0) {
        return 0;
    }
    size = strcspn(buf, D_0071BA30);
    if (buf[size] == '\n') {
        size++;
    }
    buf[size] = 0;
    if (buf[0] != 0) {
        ret = strlen(buf);
    }
    if (sceLseek(bio->num, pos + size, 0) == -1) {
        ret = 0;
    }
    return ret;
}
