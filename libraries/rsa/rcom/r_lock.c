// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > r_lock.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_lock.c). The locks and thread ids of RCOM (R_lock_*,
   R_thread_*, R_locked_add, R_lockid_new, R_lockids_free): the names of the 27 static locks and of the ones the
   application adds, and the callbacks an application installs. */

/* the donor headers' and sources' names for these */
#define g_lock_cb D_00718600
#define g_thread_id_cb D_00718608
/* The three callbacks, the names of the 27 static locks (the CRYPTO_LOCK_* of SSLeay and four of
 * RCOM) and the application locks. */
#include <string.h>
#include <unistd.h>
#include "ssl/crypto/buffer/buffer.h"
#define R_LOCK_FILE "./os/lock/../../os/lock/r_lock.c"
#include "rcom/r_com.h"

extern R_LockCb g_lock_cb;

extern R_ThreadIdCb g_thread_id_cb;


#include "ssl/crypto/stack/stack_2.h"


/* The two error cases return the empty string. */

extern unsigned char D_0071D478[];
extern unsigned char D_0071D488[];
extern unsigned char D_0071D4A8[];
extern unsigned char D_0071D4B8[];
extern unsigned char D_0071D4C8[];
extern unsigned char D_0071D4D8[];
extern unsigned char D_0071D4E8[];
extern unsigned char D_0071D518[];
extern unsigned char D_0071D568[];
extern unsigned char D_0071D578[];

char D_0071D410[16] = "GET_MODULE";

char D_0071D420[16] = "R_CACHE_LOCK";

char D_0071D430[16] = "app_lock";

char D_0071D440[16] = "DH_method";

char D_0071D450[16] = "RSA_method";

char D_0071D460[64] =
    "debug_malloc_mode\0\0\0\0\0\0\0"
    "<<RESERVED>>\0\0\0\0"
    "bio_gethostbyname";

char D_0071D4A0[32] =
    "BIO\0\0\0\0\0"
    "debug_malloc\0\0\0\0"
    "rand";

char D_0071D4C0[48] =
    "ssl\0\0\0\0\0"
    "ssl_session\0\0\0\0\0"
    "ssl_cert\0\0\0\0\0\0\0\0"
    "ssl_ctx";

char D_0071D4F0[16] = "x509_store";

char D_0071D500[16] = "evp_pkey";

char D_0071D510[16] =
    "rsa\0\0\0\0\0"
    "dsa";

char D_0071D520[16] = "x509_req";

char D_0071D530[16] = "x509_crl";

char D_0071D540[16] = "x509_pkey";

char D_0071D550[16] = "x509_info";

char D_0071D560[32] =
    "x509\0\0\0\0"
    "err_hash\0\0\0\0\0\0\0\0"
    "err";

char D_0071D580[16] = "<<ERROR>>";

char *lock_names[27] = {
    (char *)D_0071D580, (char *)D_0071D578, (char *)D_0071D568, (char *)D_0071D560, (char *)D_0071D550,
    (char *)D_0071D540, (char *)D_0071D530, (char *)D_0071D520, (char *)D_0071D518, (char *)D_0071D510,
    (char *)D_0071D500, (char *)D_0071D4F0, (char *)D_0071D4E8, (char *)D_0071D4D8, (char *)D_0071D4C8,
    (char *)D_0071D4C0, (char *)D_0071D4B8, (char *)D_0071D4A8, (char *)D_0071D4A0, (char *)D_0071D488,
    (char *)D_0071D478, (char *)D_0071D460, (char *)D_0071D450, (char *)D_0071D440, (char *)D_0071D430,
    (char *)D_0071D420, (char *)D_0071D410,
};

char D_0071D590[8] = "";

char D_0071D5C0[16] = "ERROR";

R_LockCb D_00718600 = 0;

/* called by CRYPTO_add_lock (func_00BC0778) */
int (*D_00718604)(int *pointer, int amount, int type, char *file, int line) = 0;

R_ThreadIdCb D_00718608 = 0;

STACK *app_locks = 0;

// src: OPENBN ref/rcom-1.1.0/r_lock.c lock_name_raw
char *r_lock_get_name_unsafe(int type) {
    char *ret;

    ret = 0;
    if (type < 0) {
        ret = D_0071D590 /* "" */;
    } else if (type < 27) {
        ret = lock_names[type];
    } else if (app_locks == 0 || (type - 27) >= app_locks->num) {
        ret = D_0071D590 /* "" */;
    } else {
        ret = app_locks->data[type - 27];
    }
    return ret;
}

extern char D_0071D5C0[];

// src: OPENBN ref/rcom-1.1.0/r_lock.c R_lock_get_name
char *R_lock_get_name(int type) {
    char *ret = 0;

    if (type < 0) {
        ret = D_0071D5C0 /* "ERROR" */;
        goto end;
    }

    if (type < 27) {
        ret = lock_names[type];
        goto end;
    }

    R_lock_ctrl(9, 24, R_LOCK_FILE, 218);

    if (app_locks != 0) {
        if ((type - 27) < app_locks->num) {
            goto valid;
        }
    }
    ret = D_0071D5C0 /* "ERROR" */;
    goto unlock;

valid:
    ret = app_locks->data[type - 27];

unlock:
    R_lock_ctrl(10, 24, R_LOCK_FILE, 224);

end:
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/r_lock.c R_lock_ctrl
int R_lock_ctrl(int mode, int type, char *file, int line) {
    int ret = 1;

    if (g_lock_cb != 0) {
        ret = (*g_lock_cb)(mode, type, file, line);
    }
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/r_lock.c R_thread_get_id_cb
R_ThreadIdCb R_thread_get_id_cb(void) {
    return g_thread_id_cb;
}
