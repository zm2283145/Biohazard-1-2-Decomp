// cc: ee-gcc2.96 -O2 -G0
/* US AND PAL ONLY | libraries > sony > libmc2 > mc2_async_reg.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission):
   src/lib/func_002B5270.c .. src/lib/func_002B5AF0.c.
   Asynchronous libmc2 request wrappers linked into US File 1 v2.00 (SLUS_207.65 v2.00). */

#define D_0048BD88 D_00211F90
#define D_00506640 D_0025BA00
#define _sceMcCoreCheckSocket test_libmc2_handle_zero_or_one_has_registered_device_record_candidate
#define _sceMc2UnlockSema signal_shared_libmc2_work_dispatch_semaphore_candidate

void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");

typedef struct {
    int a;
    int op;
    int x8;
    int xC;
    int x10;
    int x14;
    char p[0x404];
    char name[0x80];
    char name2[0x80];
} Mc2AsyncReq;

extern int D_0048BD88;
extern Mc2AsyncReq D_00506640;
extern int _sceMcCoreCheckSocket(void);
extern int _sceMc2UnlockSema(void);
extern unsigned int strlen(const char *);

/* Queues an asynchronous file search (op 0xE) on socket a. */
// src: SYPHON src/lib/func_002B5270.c sceMc2SearchFileAsync
int sceMc2SearchFileAsync(int a, char *name, int c) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 0xE;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    D_00506640.xC = c;
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous file read (op 5) on socket a. */
// src: SYPHON src/lib/func_002B53B0.c sceMc2ReadFileAsync
int sceMc2ReadFileAsync(int a, char *name, int c, int d, int e) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 5;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    D_00506640.xC = c;
    D_00506640.x10 = d;
    D_00506640.x14 = e;
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous file write (op 6) on socket a. */
// src: SYPHON src/lib/func_002B5490.c sceMc2WriteFileAsync
int sceMc2WriteFileAsync(int a, char *name, int c, int d, int e) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 6;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    D_00506640.xC = c;
    D_00506640.x10 = d;
    D_00506640.x14 = e;
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous file creation (op 7) on socket a. */
// src: SYPHON src/lib/func_002B5570.c sceMc2CreateFileAsync
int sceMc2CreateFileAsync(int a, char *name) {
    int k = 0x8417;

    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 7;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    D_00506640.xC = k;
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous delete (op 8) on socket a. */
// src: SYPHON src/lib/func_002B5628.c sceMc2DeleteAsync
int sceMc2DeleteAsync(int a, char *name) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 8;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous directory creation (op 0xB) on socket a. */
// src: SYPHON src/lib/func_002B57D0.c sceMc2MkdirAsync
int sceMc2MkdirAsync(int a, char *name) {
    int k = 0x8427;

    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 0xB;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    D_00506640.xC = k;
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous directory change (op 0xC) on socket a. */
// src: SYPHON src/lib/func_002B5888.c sceMc2ChdirAsync
int sceMc2ChdirAsync(int a, char *name, int c) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 0xC;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    D_00506640.xC = c;
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous attribute change (op 0xD) on socket a. */
// src: SYPHON src/lib/func_002B5948.c sceMc2ChmodAsync
int sceMc2ChmodAsync(int a, char *name, unsigned short c) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 0xD;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    D_00506640.xC = c;
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous rename (op 9) on socket a. */
// src: SYPHON src/lib/func_002B5A08.c sceMc2RenameAsync
int sceMc2RenameAsync(int a, char *n1, char *n2) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(n1) >= 0x80) return 0x8101005B;
    if (strlen(n2) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 9;
    Libc_Strcpy__as_strcpy(D_00506640.name, n1);
    Libc_Strcpy__as_strcpy(D_00506640.name2, n2);
    _sceMc2UnlockSema();
    return 0;
}

/* Queues an asynchronous entry-space query (op 0xF) on socket a. */
// src: SYPHON src/lib/func_002B5AF0.c sceMc2GetEntSpaceAsync
int sceMc2GetEntSpaceAsync(int a, char *name) {
    if (D_0048BD88 == 0) return 0x81018001;
    if (!_sceMcCoreCheckSocket()) return 0x81018002;
    if (D_00506640.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_00506640.a = a;
    D_00506640.op = 0xF;
    Libc_Strcpy__as_strcpy(D_00506640.name, name);
    _sceMc2UnlockSema();
    return 0;
}
