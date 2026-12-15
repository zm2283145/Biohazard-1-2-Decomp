// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc.c */
/* main: Sony and C runtime library code (libc). */
#define D_00489738 _impure_ptr

#include "libgcc/types_7.h"

extern char D_00489738[];

// src: SYPHON src/lib/libc/libc.c Newlib_EnvUnlock
void __env_lock(void) {

}

// src: SYPHON src/lib/libc/libc.c Newlib_Errno
int __errno(void) {
    int tmp0;

    tmp0 = *(int*)D_00489738;
    return tmp0;
}

int fflush();

extern struct __sbuf { unsigned char *_base; int _size; };
typedef struct __sFILE {
    unsigned char *_p; int _r; int _w; short _flags; short _file;
    struct __sbuf _bf; int _lbfsize; void *_cookie;
    int (*_read)(void *, char *, int); int (*_write)(void *, const char *, int);
    int (*_seek)(void *, int, int); int (*_close)(void *);
    struct __sbuf _ub; unsigned char *_up; int _ur;
    unsigned char _ubuf[3]; unsigned char _nbuf[1];
    struct __sbuf _lb; int _blksize; int _offset; struct _reent *_data;
} FILE;
extern struct _glue { struct _glue *_next; int _niobs; FILE *_iobs; };
extern struct _reent { int _errno; char p0[0x34]; int __sdidinit; char p1[0x1D8 - 0x3C]; struct _glue __sglue; };

int fflush(FILE *fp);

int __srefill(void*);
#define __srefill(a0) (__srefill((void *)(a0)))

#undef __srefill

typedef struct FILE_00123730 { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; void* _read; void* _write; void* _seek; void* _close; char pad[0x24]; void* _data; } FILE_00123730;
void Newlib_Std(FILE_00123730* ptr, int flags, int file, void* data);

extern struct glue_00123790 { struct glue_00123790* _next; int _niobs; void* _iobs; };
struct glue_00123790* Newlib_Sfmoreglue(void* d, int n);

#define Newlib_Sfmoreglue(a0, a1) ((struct _glue *)Newlib_Sfmoreglue((void *)(a0), (a1)))

FILE *Newlib_Sfp(struct _reent *d);
#undef Newlib_Sfmoreglue

#define fflush(a0) (fflush((FILE *)(a0)))

int Newlib_CleanupR(int a0);
#undef fflush

#define Newlib_CleanupR(a0) (Newlib_CleanupR((a0)))

#undef Newlib_CleanupR

#define Newlib_Std(a0, a1, a2, a3) (Newlib_Std((FILE_00123730 *)(a0), (a1), (a2), (a3)))

typedef struct FILE_00123940 { char b[0x58]; } FILE_00123940;
extern struct glue_00123940 { struct glue_00123940* _next; int _niobs; FILE_00123940* _iobs; };
#undef Newlib_Std

typedef __builtin_va_list va_list;

extern struct reent_00123A28 { int _errno; };
int Newlib_Sflags(struct reent_00123A28* ptr, const char* mode, int* optr);

typedef struct SBUF { unsigned char *_base; int _size; } SBUF;
typedef struct FILE_123AE0 {
    unsigned char *_p; int _r; int _w; short _flags; short _file; SBUF _bf; int _lbfsize;
    void *_cookie; int (*_read)(); int (*_write)(); int (*_seek)(); int (*_close)();
    SBUF _ub; unsigned char *_up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1];
    SBUF _lb; int _blksize; int _offset; void *_data;
} FILE_123AE0;
#define Newlib_Sflags(a0, a1, a2) (Newlib_Sflags((struct reent_00123A28 *)(a0), (a1), (a2)))

#define Newlib_Sfp(a0) ((FILE_123AE0 *)Newlib_Sfp((struct _reent *)(a0)))

FILE_123AE0 *Newlib_FopenR(void *ptr, const char *file, const char *mode);
#undef Newlib_Sflags
#undef Newlib_Sfp

#define Newlib_FopenR(a0, a1, a2) ((int)Newlib_FopenR((void *)(a0), (const char *)(a1), (const char *)(a2)))

#undef Newlib_FopenR

#define __srefill(a0) (__srefill((void *)(a0)))

#undef __srefill

#define INTERNAL_SIZE_T unsigned int
extern struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;
