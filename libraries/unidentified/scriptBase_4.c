// cc: mwcps2-3.0.3-020716 -O4,p -sdatathreshold 0 -char signed
/* BOTH GAMES | libraries > unidentified > scriptBase_4.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/Libs/SFOLib/Source/scriptBase_4.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#pragma push /* merge_units */
#include "libgcc/types_7.h"

extern char D_00554F28[];

int cScriptBase_getClass(int a0);
static inline void merge_flush_func_003D7590(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */

#include "other/scriptBase_types.h"

extern PtrVec* D_00554F30;

int cScriptBase_getEnum(int id);
static inline void merge_flush_func_003D75C0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
#include "other/alloc_guard.h"
extern "C" {
extern char D_004BD3B0[];
void* cMemMan_Allocate(int pool, int size, char* file, int line);
int strlen(const char* s);
void* memcpy(void* d, const void* s, int n);
}
void* SD_Alloc(int n);
extern "C" char* cScriptBase_myStrdup(char* s);
static inline void merge_flush_func_003D75E0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
#pragma inline_depth(10)
extern "C" {
void std_vector_pod_int_resize(void* v, int n, int* val);
}
typedef struct { int pad0; int count; int* data; } V76D0;
typedef struct { int pad0; int x4; V76D0 vec; char pad14[0x38 - 0x14]; int x38; } O76D0;
extern "C" {
O76D0* FuncDef_ctor_charP_intPintPint_bool(void* p, char* name, int a, signed char f);
#if 0  
void std_vector_FuncDefPtr_push_back(int list, O76D0** o);
#endif  
int std_vector_FuncDefPtr_push_back(PtrVec* v, int value);  
#define std_vector_FuncDefPtr_push_back(a0, a1) ((void)std_vector_FuncDefPtr_push_back((PtrVec *)(a0), (int)(a1)))  

extern int D_00554F20;
}
int* At(V76D0* v, unsigned int i);
static inline void* SD_Alloc_003D76D0(int n, int line) {
    AllocGuard g;
    return cMemMan_Allocate(0, n, D_004BD3B0, line);
}
extern "C" void cScriptBase_addGameFunc(char* name, int a, int x4, int n, int* src, signed char f);
#undef std_vector_FuncDefPtr_push_back /* merge_units */
static inline void merge_flush_func_003D76D0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */

extern int std_vector_pod_int_insert(PtrVec* v, int* pos, int n, int value);

int std_vector_FuncDefPtr_push_back(PtrVec* v, int value);

static inline void merge_flush_func_003D7910(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */


/* Variadic no-op (debug print stub). */
// src: SYPHON src/Libs/SFOLib/Source/scriptBase_4.c cScriptBase_sm_printf
void cScriptBase_sm_printf(int fmt, ...) {
}

static inline void merge_flush_func_003D7930(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
#pragma inline_depth(10)

typedef struct { int pad0; int count; void** data; } Pool_3D7960;
typedef struct { void* buf; char m4[0x10]; void* p14; } A_3D7960;
typedef struct { void* buf; char pad4[0x10]; void* p14; } C_3D7960;
extern struct G_3D7960;
extern "C" {
extern Pool_3D7960* volatile D_00554F18;
#if 0 /* merge_units */
extern Pool_3D7960* volatile D_00554F20;
#endif /* merge_units */
#define D_00554F20 (*(Pool_3D7960 * volatile*)&D_00554F20) /* merge_units */

#if 0 /* merge_units */
extern Pool_3D7960* volatile D_00554F28;
#endif /* merge_units */
#define D_00554F28 (*(Pool_3D7960 * volatile*)&D_00554F28) /* merge_units */

#if 0 /* merge_units */
extern Pool_3D7960* volatile D_00554F30;
#endif /* merge_units */
#define D_00554F30 (*(Pool_3D7960 * volatile*)&D_00554F30) /* merge_units */

extern int D_00554F38;
extern int D_00554F40;
extern int D_00554F48;
extern int D_00554F50;
void cMemMan_Deallocate(int pool, void* p, char* file, int line);
void cTimerDisable_dtor(G_3D7960* g, int f);
void cTimerDisable_ctor(G_3D7960* g);
void FuncDef_dtor(void* p, int f);
void ClassDef_dtor(void* p, int f);
void std_vector_deleter_EnumField_dtor(void* p, int f);
}
struct G_3D7960 { char c; G_3D7960() { cTimerDisable_ctor(this); } __declspec(weak) __declspec(ALLOC_GUARD_DTOR) ~G_3D7960() { cTimerDisable_dtor(this, -1); } };
static inline void M3_3D7960(void* p) { if (p) std_vector_deleter_EnumField_dtor(p, 0); }
static inline void M2_3D7960(void* p) { if (p) M3_3D7960(p); }
static inline void M1_3D7960(void* p) { if (p) M2_3D7960(p); }
static inline void FreeP_3D7960(void* p, int line) { AllocGuard g; cMemMan_Deallocate(0, p, D_004BD3B0, line); }
static inline void DtorA_3D7960(A_3D7960* a) { FreeP_3D7960(a->buf, 0x1D8); M1_3D7960(a->m4); }
static inline void DtorC_3D7960(C_3D7960* c) { FreeP_3D7960(c->buf, 0x1F9); if (c->p14) FreeP_3D7960(c->p14, 0x1FC); }

static inline void DelA_3D7960(A_3D7960* a) { AllocGuard g; if (a) DtorA_3D7960(a); cMemMan_Deallocate(0, a, D_004BD3B0, 0xF2); }
static inline void DelC_3D7960(C_3D7960* c) { AllocGuard g; if (c) DtorC_3D7960(c); cMemMan_Deallocate(0, c, D_004BD3B0, 0xFE); }
static inline void DelB0_3D7960(void* b) { G_3D7960 g; FuncDef_dtor(b, -1); cMemMan_Deallocate(0, b, D_004BD3B0, 0xF8); }
static inline void DelD0_3D7960(void* d) { G_3D7960 g; ClassDef_dtor(d, -1); cMemMan_Deallocate(0, d, D_004BD3B0, 0x104); }

static inline void DelB1_3D7960(void* b) { DelB0_3D7960(b); }
static inline void DelB2_3D7960(void* b) { DelB1_3D7960(b); }
static inline void DelB_3D7960(void* b) { DelB2_3D7960(b); }
static inline void DelD1_3D7960(void* d) { DelD0_3D7960(d); }
static inline void DelD2_3D7960(void* d) { DelD1_3D7960(d); }
static inline void DelD_3D7960(void* d) { DelD2_3D7960(d); }
extern "C" void cScriptBase_FreeScriptSyms(void);
#undef D_00554F20 /* merge_units */
#undef D_00554F28 /* merge_units */
#undef D_00554F30 /* merge_units */
static inline void merge_flush_func_003D7960(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
typedef struct Node4 {
    int unk0;
    int next;
} Node4;

#if 0 /* merge_units */
extern Node4* D_00554F18;
#endif /* merge_units */
#define D_00554F18 (*(Node4 **)&D_00554F18) /* merge_units */

#if 0 /* merge_units */
extern Node4* D_00554F20;
#endif /* merge_units */
#define D_00554F20 (*(Node4 **)&D_00554F20) /* merge_units */

#if 0 /* merge_units */
extern Node4* D_00554F28;
#endif /* merge_units */
#define D_00554F28 (*(Node4 **)&D_00554F28) /* merge_units */

#if 0 /* merge_units */
extern Node4* D_00554F30;
#endif /* merge_units */
#define D_00554F30 (*(Node4 **)&D_00554F30) /* merge_units */

void cScriptBase_SetGameSymsAdded(void);
#undef D_00554F18 /* merge_units */
#undef D_00554F20 /* merge_units */
#undef D_00554F28 /* merge_units */
#undef D_00554F30 /* merge_units */
static inline void merge_flush_func_003D7E30(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma push
#pragma cplusplus on
#pragma pop
#pragma push
#pragma cplusplus on
#include "other/buf_holder_dtor.h"
#pragma pop

#pragma cplusplus on
#define F_(b, o, T) (*(T*)((char*)(b) + (o)))
#define NULL 0
#pragma mpwc_relax on

extern "C" {
#if 0  
char * cMemMan_Allocate(int, int, char *, int);
#endif  
#define cMemMan_Allocate(a0, a1, a2, a3) ((char *)cMemMan_Allocate((a0), (a1), (a2), (a3)))  
                      
int cArrayCapacity_Int(int *);                           
#if 0  
int std_vector_VarDefPtr_reserve(char * , int);
#endif  
int std_vector_VarDefPtr_reserve(int a0, int a1);  
#define std_vector_VarDefPtr_reserve(a0, a1) (std_vector_VarDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_VarDefPtr_ctor(char * );
#endif  
Rel* std_vector_VarDefPtr_ctor(Rel* r);  
#define std_vector_VarDefPtr_ctor(a0) ((int)std_vector_VarDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
int std_vector_FuncDefPtr_reserve(char * , int);
#endif  
int std_vector_FuncDefPtr_reserve(int a0, int a1);  
#define std_vector_FuncDefPtr_reserve(a0, a1) (std_vector_FuncDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_FuncDefPtr_ctor(char * );
#endif  
Rel* std_vector_FuncDefPtr_ctor(Rel* r);  
#define std_vector_FuncDefPtr_ctor(a0) ((int)std_vector_FuncDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
int std_vector_EnumDefPtr_reserve(char * , int);
#endif  
int std_vector_EnumDefPtr_reserve(int a0, int a1);  
#define std_vector_EnumDefPtr_reserve(a0, a1) (std_vector_EnumDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_EnumDefPtr_ctor(char * );
#endif  
Rel* std_vector_EnumDefPtr_ctor(Rel* r);  
#define std_vector_EnumDefPtr_ctor(a0) ((int)std_vector_EnumDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
int std_vector_ClassDefPtr_reserve(char * , int);
#endif  
int std_vector_ClassDefPtr_reserve(int a0, int a1);  
#define std_vector_ClassDefPtr_reserve(a0, a1) (std_vector_ClassDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_ClassDefPtr_ctor(char * );
#endif  
Rel* std_vector_ClassDefPtr_ctor(Rel* r);  
#define std_vector_ClassDefPtr_ctor(a0) ((int)std_vector_ClassDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
extern char D_004BD3B0;
#endif  
#define D_004BD3B0 (*(char*)&D_004BD3B0)  


extern unsigned char g_ProfileLockEnabled;
extern unsigned char D_00554F10;
#if 0  
extern char * D_00554F18;
#endif  
#define D_00554F18 (*(char **)&D_00554F18)  


#if 0  
extern char * D_00554F20;
#endif  
#define D_00554F20 (*(char **)&D_00554F20)  


#if 0  
extern char * D_00554F28;
#endif  
#define D_00554F28 (*(char **)&D_00554F28)  


#if 0  
extern char * D_00554F30;
#endif  
#define D_00554F30 (*(char **)&D_00554F30)  


}
extern "C" void cScriptBase_checkInitTypes(void);

static inline void merge_flush_func_003D7E90(void) {}
#undef cMemMan_Allocate /* merge_units */
#undef std_vector_VarDefPtr_reserve /* merge_units */
#undef std_vector_VarDefPtr_ctor /* merge_units */
#undef std_vector_FuncDefPtr_reserve /* merge_units */
#undef std_vector_FuncDefPtr_ctor /* merge_units */
#undef std_vector_EnumDefPtr_reserve /* merge_units */
#undef std_vector_EnumDefPtr_ctor /* merge_units */
#undef std_vector_ClassDefPtr_reserve /* merge_units */
#undef std_vector_ClassDefPtr_ctor /* merge_units */
#undef D_004BD3B0 /* merge_units */
#undef D_00554F18 /* merge_units */
#undef D_00554F20 /* merge_units */
#undef D_00554F28 /* merge_units */
#undef D_00554F30 /* merge_units */
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on

static inline void merge_flush_func_003D8160(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on

static inline void merge_flush_func_003D8250(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
extern int std_vector_pod_int_reserve(int, int);

int std_vector_VarDefPtr_reserve(int a0, int a1);

Rel* std_vector_VarDefPtr_ctor(Rel* r);

int std_vector_FuncDefPtr_reserve(int a0, int a1);

Rel* std_vector_FuncDefPtr_ctor(Rel* r);
static inline void merge_flush_func_003D8340(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on

static inline void merge_flush_func_003D83A0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
int std_vector_EnumDefPtr_reserve(int a0, int a1);

Rel* std_vector_EnumDefPtr_ctor(Rel* r);

int std_vector_ClassDefPtr_reserve(int a0, int a1);

Rel* std_vector_ClassDefPtr_ctor(Rel* r);
static inline void merge_flush_func_003D8490(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
typedef char* va_list;
#define va_start(__AP, __LASTARG) (__AP = ((char*) __builtin_next_arg (__LASTARG) - (__builtin_args_info (2) >= 8 ? 0 : (8 - __builtin_args_info (2)) * 8)))
#define va_arg(__AP, __type) (*(__type *) (void *) ((__AP += 8) - 8))

extern int g_ProfileLockDepth;
typedef struct { char pad[8]; char** tab; } ScrMgr;
#if 0 /* merge_units */
extern ScrMgr* D_00554F28;
#endif /* merge_units */
#define D_00554F28 (*(ScrMgr **)&D_00554F28) /* merge_units */

void Alloc_Lock(int id);
void EnableIntc(int id);
#if 0 /* merge_units */
void* cMemMan_Allocate(int a, int size, char* file, int line);
#endif /* merge_units */
#define cMemMan_Allocate(a0, a1, a2, a3) (cMemMan_Allocate((a0), (a1), (a2), (a3))) /* merge_units */

void* MemberFunc_ctor(void* p, int a3, int a1, int a2, int count, int* args);
#if 0 /* merge_units */
void std_vector_MemberFuncPtr_push_back(char* list, void** item);
#endif /* merge_units */
int std_vector_MemberFuncPtr_push_back();

#if 0 /* merge_units */
void cScriptBase_addGameFunc(int a3, int a1, int a2, int count, int* args, int flag);
#endif /* merge_units */
#define cScriptBase_addGameFunc(a0, a1, a2, a3, a4, a5) (cScriptBase_addGameFunc((char *)(a0), (a1), (a2), (a3), (a4), (signed char)(a5))) /* merge_units */

int cScriptBase_registerFunc_int_intPintPint_intP_charP_etc(int id, int a1, int a2, int a3, int count, ...);
#undef D_00554F28 /* merge_units */
#undef cMemMan_Allocate /* merge_units */
#undef cScriptBase_addGameFunc /* merge_units */
static inline void merge_flush_func_003D84F0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */

int std_vector_MemberFuncPtr_push_back(PtrVec* v, int value);
static inline void merge_flush_func_003D8720(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma push
#pragma cplusplus on
#pragma pop

int sprintf(void *, const void *, ...);
extern void cScriptBase_checkInitTypes(void);
extern char* strrchr(const char*, int);
extern int buildNameWithPrefix(const char*);
#if 0 /* merge_units */
extern void cScriptBase_addGameFunc(char*, int, int, int, int*, int);
#endif /* merge_units */
#define cScriptBase_addGameFunc(a0, a1, a2, a3, a4, a5) (cScriptBase_addGameFunc((a0), (a1), (a2), (a3), (a4), (signed char)(a5))) /* merge_units */

extern char D_004BD3C8[];

int cScriptBase_registerFunc_intPintPint_intP_charP_int_etc(int a0, int a1, const char* name, int count, ...);

static inline void merge_flush_func_003D8740(void) {}
#undef cScriptBase_addGameFunc /* merge_units */
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
extern struct Pt2_NEnt { char* name; int a; int b; };
extern struct Pt2_NType { int pad; char list[1]; };
extern struct Pt2_NReg { char pad[8]; Pt2_NType** types; };
extern "C" {
#if 0  
extern Pt2_NReg* D_00554F28;
#endif  
#define D_00554F28 (*(Pt2_NReg **)&D_00554F28)  


extern signed char D_00499C71[];
#if 0  
void* cMemMan_Allocate(int, int, char*, int);
#endif  
#define cMemMan_Allocate(a0, a1, a2, a3) (cMemMan_Allocate((a0), (a1), (a2), (a3)))  


void std_vector_FieldDefPtr_push_back(void*, Pt2_NEnt**);
}
extern "C" void cScriptBase_registerField(int type, char* name, int a, int b);

static inline void merge_flush_func_003D88E0(void) {}
#undef D_00554F28 /* merge_units */
#undef cMemMan_Allocate /* merge_units */
#pragma pop /* merge_units */

