// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BBAC38_scan.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   pem_pwd_def_cb: SSLeay's default passphrase prompt, repeated until at least four characters are typed.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAC38.c. */

#include "nethttp/sslc/err.h"

extern char D_0071D2A8[];


typedef unsigned int size_t;

extern struct _reent {
    unsigned char reserved_00[12];
    struct __sFILE *_stderr;
    unsigned char reserved_10[736];
};

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern struct _reent *_impure_ptr;

typedef struct __sFILE FILE;

extern int Libc_Fiprintf(FILE *, const char *, ...);

extern void *memset(void *, int, size_t);

extern size_t strlen_call(const char *);

extern int EVP_read_pw_string(char *buf, int length, char *prompt, int verify);

extern char *EVP_get_pw_prompt(void);

char D_0071D2C0[128] =
    "pass phrase is too short, must be at least %d chars\n\0\0\0\0"
    "RSA PRIVATE KEY\0"
    "PRIVATE KEY\0\0\0\0\0"
    "DSA PRIVATE KEY\0"
    "X509 CERTIFICATE";

#ifndef VERSION_F2
char D_0071D2A8[] = "Enter PEM pass phrase:";
#endif

#ifdef VERSION_F2
typedef unsigned int u32;
#endif

#ifdef VERSION_F2
char D_0070C2A8[24] = "Enter PEM pass phrase:";
#endif

// src: PES6 src/overlays/https/func_00BBAC38.c pem_pwd_def_cb
int pem_pwd_def_cb(char *buf, int num, int w) {
    int i;
    int j;
    char *prompt;
    prompt = EVP_get_pw_prompt();
    if (prompt == 0) {
        prompt = D_0071D2A8;
    }
    for (;;) {
        i = EVP_read_pw_string(buf, num, prompt, w);
        if (i != 0) {
            ERR_put_error(9, 119, 109, 0, 0);
            memset(buf, 0, (unsigned int)num);
            return -1;
        }
        j = strlen_call(buf);
        if (j < 4) {
            Libc_Fiprintf(_impure_ptr->_stderr, D_0071D2C0, 4);
        } else {
            break;
        }
    }

    return j;
}
