// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BAAA48.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   add_cert_dir: splits a ':'-separated list into the lookup's search directories.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAAA48.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int strncmp_call(const char *, const char *, size_t) __asm__("strncmp");

extern void *memcpy(void *, const void *, size_t);

extern int strncmp_call(const char *, const char *, size_t);

extern char *strncpy(char *, const char *, size_t);

typedef struct lookup_dir_st {
    unsigned char reserved_00[4];
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;

unsigned int strlen_call(const char *) __asm__("strlen");

extern unsigned int strlen_call(const char *);

/* @bug: an empty entry (leading, doubled or trailing ':') hits `continue` without advancing, and the next pass
   computes a length of -1, which strncpy gets as a huge count. The duplicate test's `continue` only advances its own
   loop, so duplicates are added too. Both are in SSLeay. */
// src: PES6 src/overlays/https/func_00BAAA48.c func_00BAAA48
int add_cert_dir(BY_DIR *ctx, char *dir, int type) {
    int j;
    int len;
    int *ip;
    char *s;
    char *ss;
    char *p;
    char **pp;
    if ((!dir) || (!strlen_call(dir))) {
        return 0;
    }
    s = dir;
    p = s;
    for (;;) {
        if (((*p) == ':') || ((*p) == '\0')) {
            ss = s;
            s = p + 1;
            len = (int)(p - ss);
            if (len == 0) {
                continue;
            }
            for (j = 0; j < ctx->num_dirs; j++) {
                if (strncmp_call(ctx->dirs[j], ss, (unsigned int)len) == 0) {
                    continue;
                }
            }

            if (ctx->num_dirs_alloced < (ctx->num_dirs + 1)) {
                ctx->num_dirs_alloced += 10;
                pp = (char **)R_malloc(ctx->num_dirs_alloced * (sizeof(char *)));
                ip = (int *)R_malloc(ctx->num_dirs_alloced * (sizeof(int)));
                if ((pp == ((void *)0)) || (ip == ((void *)0))) {
                    ERR_put_error(11, 213, 1 | 32, (void *)0, 0);
                    return 0;
                }
                memcpy(pp, ctx->dirs, (ctx->num_dirs_alloced - 10) * (sizeof(char *)));
                memcpy(ip, ctx->dirs_type, (ctx->num_dirs_alloced - 10) * (sizeof(int)));
                if (ctx->dirs != ((void *)0)) {
                    R_free((char *)((char *)ctx->dirs));
                }
                if (ctx->dirs_type != ((void *)0)) {
                    R_free((char *)((char *)ctx->dirs_type));
                }
                ctx->dirs = pp;
                ctx->dirs_type = ip;
            }
            ctx->dirs_type[ctx->num_dirs] = type;
            ctx->dirs[ctx->num_dirs] = (char *)R_malloc(((unsigned int)len) + 1);
            if (ctx->dirs[ctx->num_dirs] == ((void *)0)) {
                return 0;
            }
            strncpy(ctx->dirs[ctx->num_dirs], ss, (unsigned int)len);
            ctx->dirs[ctx->num_dirs][len] = '\0';
            ctx->num_dirs++;
        }
        if ((*p) == '\0') {
            break;
        }
        p++;
    }

    return 1;
}
