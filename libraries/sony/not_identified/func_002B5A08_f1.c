// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B5A08_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5A08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002B5A08 sceMc2RenameAsync
#define func_002BC7E8 signal_shared_libmc2_work_dispatch_semaphore_candidate
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
typedef struct { int a; int op; int x8; int xC; int x10; int x14; char p[0x404]; char name[0x80]; char name2[0x80]; } RQ;
extern int D_00211F90;
extern RQ D_0025BA00;
extern int test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(int);
extern void func_002BC7E8(void);
extern unsigned int strlen(const char *);

/* Queues the renaming of a file (command 9). */
// src: SYPHON src/lib/func_002B5A08.c func_002B5A08
int func_002B5A08(int a, char *n1, char *n2) {
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(a)) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    if (strlen(n1) >= 0x80) return 0x8101005B;
    if (strlen(n2) >= 0x80) return 0x8101005B;
    D_0025BA00.a = a;
    D_0025BA00.op = 9;
    Libc_Strcpy__as_strcpy(D_0025BA00.name, n1);
    Libc_Strcpy__as_strcpy(D_0025BA00.name2, n2);
    func_002BC7E8();
    return 0;
}
