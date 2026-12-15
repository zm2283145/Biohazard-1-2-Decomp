// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB8648.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_create_objects: registers objects from lines of "oid shortname long name" read from a BIO, returning how many.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8648.c. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include "http/ssleay_091b_types.h"
#ifdef VERSION_F2

/* File 2 names only _ctype_ + 1, the address the code reaches (D_002193E9, File 1's name for it) */
extern const char D_002193E9[];

#define _ctype_ (D_002193E9 - 1)
#else

extern const char _ctype_[];

#endif

extern int BIO_gets(BIO *bp, char *buf, int size);

extern int OBJ_create(char *oid, char *sn, char *ln);

// src: PES6 src/overlays/https/func_00BB8648.c func_00BB8648
int OBJ_create_objects(BIO *in) {
    char buf[512];
    int i;
    int num = 0;
    char *o;
    char *s;
    char *l = (void *)0;
    for (;;) {
        s = (o = (void *)0);
        i = BIO_gets(in, buf, 512);
        if (i <= 0) {
            return num;
        }
        buf[i - 1] = '\0';
        if (!((_ctype_ + 1)[(unsigned)buf[0]] & ((01 | 02) | 04))) {
            return num;
        }
        o = (s = buf);
        while (((_ctype_ + 1)[(unsigned)(*s)] & 04) || ((*s) == '.')) {
            s++;
        }

        if ((*s) != '\0') {
            *(s++) = '\0';
            while ((_ctype_ + 1)[(unsigned)(*s)] & 010) {
                s++;
            }

            if ((*s) == '\0') {
                s = (void *)0;
            } else {
                l = s;
                while (((*l) != '\0') && (!((_ctype_ + 1)[(unsigned)(*l)] & 010))) {
                    l++;
                }

                if ((*l) != '\0') {
                    *(l++) = '\0';
                    while ((_ctype_ + 1)[(unsigned)(*l)] & 010) {
                        l++;
                    }

                    if ((*l) == '\0') {
                        l = (void *)0;
                    }
                } else {
                    l = (void *)0;
                }
            }
        } else {
            s = (void *)0;
        }
        if ((o == 0) || ((*o) == '\0')) {
            return num;
        }
        if (!OBJ_create(o, s, l)) {
            return num;
        }
        num++;
    }
}
