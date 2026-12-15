// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B5330_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/queue_libmc2_opcode_64_barrier_without_device_operation.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BC7E8 signal_shared_libmc2_work_dispatch_semaphore_candidate
typedef struct { int a; int op; int x8; int xC; } R2B5330;
extern int D_00211F90;
extern R2B5330 D_0025BA00;
extern int test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(int);
extern void func_002BC7E8(void);

/* Queues command 0x64 for the worker thread; an error when the library is not started, the card has no socket or a
   command is pending. */
// src: SYPHON src/lib/queue_libmc2_opcode_64_barrier_without_device_operation.c queue_libmc2_opcode_64_barrier_without_device_operation
int queue_libmc2_opcode_64_barrier_without_device_operation(int a) {
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(a)) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    D_0025BA00.a = a;
    D_0025BA00.op = 0x64;
    func_002BC7E8();
    return 0;
}
