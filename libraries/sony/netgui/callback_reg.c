// cc: ee-gcc2.9-991111 -O2 -G0
/* US AND PAL ONLY | libraries > sony > netgui > callback_reg.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D160.c.
   Later SDK netcnfif callback RPC loop (calls sceSifInitRpc(0) before registering the RPC queue). */

#define dic_name D_006BA840

extern char gqd[];
extern char gsd[];
extern char dic_name[];
extern void sceSifInitRpc(int mode);
extern int GetThreadId(void);
extern void sceSifSetRpcQueue(void *qd, int thid);
extern void sceSifRegisterRpc(void *sd, unsigned int svcid, void *func, void *buf, void *cfunc, void *cbuf, void *qd);
extern void sceSifRpcLoop(void *qd);
extern void sce_callback(void);

/* Initialises SIF RPC, registers the netcnfif callback service on the current thread and enters sceSifRpcLoop. */
// src: SYPHON src/lib/func_0027D160.c sce_callback_function
void sce_callback_function(void) {
    sceSifInitRpc(0);
    sceSifSetRpcQueue(gqd, GetThreadId());
    sceSifRegisterRpc(gsd, 0x80001101, sce_callback, dic_name, 0, 0, gqd);
    sceSifRpcLoop(gqd);
}
