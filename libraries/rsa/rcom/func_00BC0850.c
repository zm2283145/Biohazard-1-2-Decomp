// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0850.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_thread_id: the calling thread's identifier, from the application's callback or getpid.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0850.c. */

typedef int pid_t;

extern pid_t getpid(void);

extern unsigned long (*D_00718608)(void);

// src: PES6 src/overlays/https/func_00BC0850.c func_00BC0850
unsigned long R_thread_id(void) {
    unsigned long ret = 0;
    if (D_00718608 == 0) {
        ret = (unsigned long)getpid();
    } else {
        ret = D_00718608();
    }
    return ret;
}
