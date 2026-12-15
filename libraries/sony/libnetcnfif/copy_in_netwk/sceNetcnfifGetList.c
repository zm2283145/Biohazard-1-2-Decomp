// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetList.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027C690.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00504080 D_006B9780
#define D_005040C0 buf
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { int x0; int x4; int x8; int xC; char name[0x100]; char name2[0x100]; } McArg;
extern RpcCd D_00504080;
extern McArg D_005040C0;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, McArg *, int);
extern void Libc_Strcpy__as_strcpy(char *, const char *);

// src: SYPHON src/lib/func_0027C690.c sceNetcnfifGetList
int sceNetcnfifGetList(const char *name, int a1, int a2, int a3) {
    McArg *p = &D_005040C0;
    sceNetcnfifInit();
    Libc_Strcpy__as_strcpy(p->name, name);
    p->x0 = a3;
    p->x8 = a1;
    p->xC = a2;
    return sce_call_rpc(&D_00504080, p, 1);
}
