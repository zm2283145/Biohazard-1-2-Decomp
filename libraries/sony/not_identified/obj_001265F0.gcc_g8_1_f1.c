// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > sony > not identified > obj_001265F0.gcc_g8_1_f1.c */
/* Memory card library (libmc2): releasing the semaphore of its requests.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001265F0.gcc_g8.c. */
#define func_001268D8 SignalSema
#define func_001268F8 signal_shared_libmc2_work_dispatch_semaphore_candidate

extern int D_0026DDC4[];       /* the semaphore's ID */

int func_001268D8(int sema);

/* Releases the semaphore that guards the requests. */
// src: DMC3 src/lib/sdk/obj_001265F0.gcc_g8.c func_001268F8
void func_001268F8(void) {
    func_001268D8(D_0026DDC4[0]);
}
