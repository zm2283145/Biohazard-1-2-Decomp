// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifCheckSpecialProvider_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027CEB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_0048B370 _f_no_decode
#define D_00504080 D_006B9780
#define D_005040C0 buf
#define sceNetcnfifCheckSpecialProvider func_005C6278
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { int x0; int x4; int x8; int xC; char name[0x100]; char name2[0x100]; char name3[0x100]; } McArg;
extern RpcCd D_00504080;
extern McArg D_005040C0;
extern int D_0048B370;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, McArg *, int);

/* Checks a network settings file for a special provider (RPC 10). */
// src: SYPHON src/lib/func_0027CEB0.c sceNetcnfifCheckSpecialProvider
int sceNetcnfifCheckSpecialProvider(const char *name, int a1, const char *name2) {
    McArg *p;
    sceNetcnfifInit();
    p = &D_005040C0;
    Libc_Strcpy__as_strcpy(p->name, name);
    p->x8 = a1;
    Libc_Strcpy__as_strcpy(p->name2, name2);
    p->x4 = D_0048B370;
    return sce_call_rpc(&D_00504080, p, 0xA);
}
