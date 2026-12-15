// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA920.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   new_dir: the directory lookup's constructor.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA920.c. */

#include "http/ssleay_091b_types.h"

typedef struct {
    BUF_MEM *buffer;
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;

typedef struct {
    int init, skip;
    void *method;
    char *method_data;
} X509_LOOKUP;

extern char *R_malloc(int size);

extern BUF_MEM *BUF_MEM_new(void);

extern void R_free(void *ptr);

// src: PES6 src/overlays/https/func_00BAA920.c func_00BAA920
int new_dir(X509_LOOKUP *lookup) {
    BY_DIR *dir = (BY_DIR *)R_malloc(sizeof(BY_DIR));
    if (!dir) {
        return 0;
    }
    if (!(dir->buffer = BUF_MEM_new())) {
        R_free(dir);
        return 0;
    }
    dir->num_dirs = 0;
    dir->dirs = 0;
    dir->dirs_type = 0;
    dir->num_dirs_alloced = 0;
    lookup->method_data = (char *)dir;
    return 1;
}
