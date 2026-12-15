// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > r_lock_f2.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_lock.c). The locks and thread ids of RCOM (R_lock_*,
   R_thread_*, R_locked_add, R_lockid_new, R_lockids_free): the names of the 27 static locks and of the ones the
   application adds, and the callbacks an application installs. */

/* the donor headers' and sources' names for these */
#define lock_name_raw r_lock_get_name_unsafe
#include <string.h>
#include "ssl/crypto/buffer/buffer.h"
#define R_LOCK_FILE "./os/lock/../../os/lock/r_lock.c"
#include "rcom/r_com.h"
#include "ssl/crypto/stack/stack_2.h"

extern STACK *app_locks;

char *lock_name_raw(int type);

/* Returns the id of the lock with this name, adding the name to the application's locks when it is new; 0 when
   memory runs out. */
// src: OPENBN ref/rcom-1.1.0/r_lock.c R_lockid_new
#line 53

int R_lockid_new(char *name) {
    char *cur;
    int i;
    int num = 0;

    num = R_lock_num();
    R_lock_ctrl(9, 24, R_LOCK_FILE, 116);

    if (name != 0) {
        for (i = 0; i < num; i++) {
            cur = lock_name_raw(i);
            if (cur != 0) {
                if (strcmp(cur, name) == 0) {
                    goto done;
                }
            }
        }
    }

    if (app_locks == 0) {
        app_locks = sk_new(0);
        if (app_locks == 0) {
            i = 0;
            goto done;
        }
    }

    cur = BUF_strdup(name);
    if (cur == 0) {
        i = 0;
        goto done;
    }

    i = sk_push(app_locks, cur);
    if (i == 0) {
        R_free(cur);
    } else {
        i += 26;
    }

done:
    R_lock_ctrl(10, 24, R_LOCK_FILE, 165);
    return i;
}
