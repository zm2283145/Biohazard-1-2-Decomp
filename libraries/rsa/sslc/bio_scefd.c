// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > bio_scefd.c */
/* NETHTTP.BIN: Sony's file-descriptor BIO for SSL-C: its control call and reading a line. The control call is
   SSL-C's file_ctrl (bss_file.c) moved onto sceOpen and sceLseek; it keeps the open mode as text next to the
   sceOpen flags, as file_ctrl keeps the fopen mode. */

#include <stdio.h>
#include <string.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/err/err_2.h"
#include "cri/sifdev_2.h"

/* The part of a BIO this uses. */
struct ScefdBio {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ int num; /* the file descriptor */
};

/* The file name, the open mode as text and the sceOpen flags (BIO_C_RCOM_SET_FILENAME_MODE passes the first two). */
struct scefd_open {
    char *name;
    char *mode;
    int flags;
};

int sceOpen(const char *name, int flags, ...);

int sceLseek(int fd, int offset, int whence);

int sceRead(int fd, void *buf, int n);

int scefd_free(BIO *b);

char D_0071BA30[16] = "\n";

/* "\n" */

/* The BIO's control call: seek, tell, set or get the descriptor, open a file by BIO_FP_* flags or by name and mode,
   and the close flag. An unknown command returns 0.
   File name and mode: the descriptor is first set from the name's first word, then replaced by sceOpen's result;
   BIO_C_RCOM_SET_FILENAME_MODE opens with flags it never sets. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c file_ctrl, moved onto sceOpen (the game's strings name the flags)
long scefd_ctrl(BIO *b, int cmd, long num, char *ptr) {
    long ret = 1;
    int *ip;
    char p[64];
    int flags;
    int fd;
    struct scefd_open *fop;
    struct scefd_open fo;

    switch (cmd) {
    case BIO_CTRL_RESET:
        num = 0;
    case BIO_C_FILE_SEEK:
        if (sceLseek(b->num, num, 0) != num) {
            ret = -1;
        }
        break;
    case BIO_CTRL_EOF:
        break;
    case BIO_C_FILE_TELL:
    case BIO_CTRL_INFO:
        ret = sceLseek(b->num, 0, 1);
        break;
    case BIO_C_SET_FILENAME:
        if (num & BIO_FP_APPEND) {
            if (num & BIO_FP_READ) {
                strcpy(p, "SCE_CREAT | SCE_RDWR");
                flags = SCE_CREAT | SCE_RDWR;
            } else {
                strcpy(p, "SCE_CREAT | SCE_WRONLY");
                flags = SCE_CREAT | SCE_WRONLY;
            }
        } else if ((num & BIO_FP_READ) && (num & BIO_FP_WRITE)) {
            strcpy(p, "SCE_RDWR");
            flags = SCE_RDWR;
        } else if (num & BIO_FP_WRITE) {
            strcpy(p, "SCE_WRONLY"); /* match: the original copies both strings, the first one overwritten */
            strcpy(p, "SCE_CREAT | SCE_TRUNC | SCE_WRONLY");
            flags = SCE_CREAT | SCE_TRUNC | SCE_WRONLY;
        } else if (num & BIO_FP_READ) {
            strcpy(p, "SCE_RDONLY");
            flags = SCE_RDONLY;
        } else {
            BIOerr(BIO_F_FILE_CTRL, BIO_R_BAD_FOPEN_MODE);
            ret = 0;
            break;
        }
        fo.name = ptr;
        fo.mode = p;
        fo.flags = flags;
        goto do_open;
    case BIO_C_SET_FD:
        scefd_free(b);
        b->num = *((int *)ptr);
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        b->init = 1;
        break;
    case BIO_C_GET_FD:
        if (b->init) {
            ip = (int *)ptr;
            if (ip != NULL) {
                *ip = b->num;
            }
            ret = b->num;
        } else {
            ret = -1;
        }
        break;
    case BIO_C_SET_FILE_PTR:
        break;
    case BIO_C_RCOM_SET_FILENAME_MODE:
        fop = (struct scefd_open *)ptr;
        fo.name = fop->name;
        fo.mode = fop->mode;
        //! @bug fo.flags is never set on this path, so sceOpen gets whatever the stack holds
    do_open:
        scefd_free(b);
        b->num = *((int *)ptr); //! @bug the first bytes of the name, as for BIO_C_SET_FD; a failed open leaves them
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        fd = sceOpen(fo.name, fo.flags);
        if (fd < 0) {
            ret = 0;
            break;
        }
        b->num = fd;
        b->init = 1;
        break;
    case BIO_CTRL_GET_CLOSE:
        ret = b->shutdown;
        break;
    case BIO_CTRL_SET_CLOSE:
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        break;
    case BIO_CTRL_FLUSH:
    case BIO_CTRL_DUP:
        ret = 1;
        break;
    default:
        ret = 0;
        break;
    }
    return (ret);
}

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
