#ifdef UPSTREAM_F2_PORT
/* Declarations for the C library: the standard names, record layouts and function lists that C programs share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DW4_LIBC_CTYPE_H
#define DW4_LIBC_CTYPE_H
#ifdef __cplusplus
extern "C" {
#endif
#define _U 01
#define _L 02
#define _N 04
#define _S 010
#define _P 020
#define _C 040
#define _X 0100
extern const char _ctype_[];
#define isalpha(c) ((_ctype_ + 1)[c] & (_U | _L))
#define isupper(c) ((_ctype_ + 1)[c] & _U)
#define islower(c) ((_ctype_ + 1)[c] & _L)
#define isdigit(c) ((_ctype_ + 1)[c] & _N)
#define isxdigit(c) ((_ctype_ + 1)[c] & (_X | _N))
#define isspace(c) ((_ctype_ + 1)[c] & _S)
#define ispunct(c) ((_ctype_ + 1)[c] & _P)
#define isalnum(c) ((_ctype_ + 1)[c] & (_U | _L | _N))
#define iscntrl(c) ((_ctype_ + 1)[c] & _C)
int tolower(int);
int toupper(int);
int _tolower(int);
int _toupper(int);
#ifdef __cplusplus
}
#endif
#endif

#else
#ifndef DW4_LIBC_CTYPE_H
#define DW4_LIBC_CTYPE_H
#ifdef __cplusplus
extern "C" {
#endif
#define _U 01
#define _L 02
#define _N 04
#define _S 010
#define _P 020
#define _C 040
#define _X 0100
extern const char _ctype_[];
#define isalpha(c) ((_ctype_ + 1)[c] & (_U | _L))
#define isupper(c) ((_ctype_ + 1)[c] & _U)
#define islower(c) ((_ctype_ + 1)[c] & _L)
#define isdigit(c) ((_ctype_ + 1)[c] & _N)
#define isxdigit(c) ((_ctype_ + 1)[c] & (_X | _N))
#define isspace(c) ((_ctype_ + 1)[c] & _S)
#define ispunct(c) ((_ctype_ + 1)[c] & _P)
#define isalnum(c) ((_ctype_ + 1)[c] & (_U | _L | _N))
#define iscntrl(c) ((_ctype_ + 1)[c] & _C)
int tolower(int);
int toupper(int);
int _tolower(int);
int _toupper(int);
#ifdef __cplusplus
}
#endif
#endif

#endif
