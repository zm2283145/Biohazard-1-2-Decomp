// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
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

extern char *lock_names[27];

#include "ssl/crypto/stack/stack_2.h"

extern STACK *app_locks;

/* The two error cases return the empty string. */
extern char D_0071D590[];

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
