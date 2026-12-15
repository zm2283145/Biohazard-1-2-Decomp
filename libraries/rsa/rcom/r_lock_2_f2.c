// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > r_lock_2_f2.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_lock.c). The locks and thread ids of RCOM (R_lock_*,
   R_thread_*, R_locked_add, R_lockid_new, R_lockids_free): the names of the 27 static locks and of the ones the
   application adds, and the callbacks an application installs. */

#define R_LOCK_FILE "./os/lock/../../os/lock/r_lock.c"
#include "rcom/r_com.h"
#include "ssl/crypto/stack/stack_2.h"

extern STACK *app_locks;

/* Frees the names of the locks that the application added. */
// src: OPENBN ref/rcom-1.1.0/r_lock.c R_lockids_free
#line 99

void R_lockids_free(void) {
    char *p;

    R_lock_ctrl(9, 24, R_LOCK_FILE, 174);

    if (app_locks != 0) {
        while (*(int *)app_locks != 0) {
            p = sk_pop(app_locks);
            R_free(p);
        }
        sk_free(app_locks);
        app_locks = 0;
    }

    R_lock_ctrl(10, 24, R_LOCK_FILE, 188);
}
