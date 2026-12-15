// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifCheckAdditionalAT_2_f1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027CE58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00504080 D_006B9780
#define D_005040C0 buf
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { int x0; int x4; int x8; int xC; char name[0x400]; } McArg;
extern RpcCd D_00504080;
extern McArg D_005040C0;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, McArg *, int);

/* sceNetcnfifCheckCapacity in Outbreak: checks the space for a network settings file (RPC 8). */
// src: SYPHON src/lib/func_0027CE58.c sceNetcnfifCheckAdditionalAT (with another RPC number)
int sceNetcnfifCheckAdditionalAT(const char *name) __asm__("sceNetcnfifCheckCapacity");
int sceNetcnfifCheckAdditionalAT(const char *name) {
    McArg *p;
    sceNetcnfifInit();
    p = &D_005040C0;
    Libc_Strcpy__as_strcpy(p->name, name);
    return sce_call_rpc(&D_00504080, p, 8);  /* the donor's CheckAdditionalAT sends 9; this call is RPC 8 */
}
