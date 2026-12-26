#ifdef UPSTREAM_F2_PORT
/* Declarations for the C library: the standard names, record layouts and function lists that C programs share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* ee-gcc 2.96's own <stdarg.h> isn't in the toolchain package; these are
 * its builtins (va_list points at the saved a-register area). sdk segment. */
#ifndef KH1_SDK_STDARG_H
#define KH1_SDK_STDARG_H
typedef __builtin_va_list va_list;
#define va_start(v, l) __builtin_stdarg_start(v, l)
#define va_end(v) __builtin_va_end(v)
#define va_arg(v, t) __builtin_va_arg(v, t)
#endif

#else
/* ee-gcc 2.96's own <stdarg.h> isn't in the toolchain package; these are
 * its builtins (va_list points at the saved a-register area). sdk segment. */
#ifndef KH1_SDK_STDARG_H
#define KH1_SDK_STDARG_H
typedef __builtin_va_list va_list;
#define va_start(v, l) __builtin_stdarg_start(v, l)
#define va_end(v) __builtin_va_end(v)
#define va_arg(v, t) __builtin_va_arg(v, t)
#endif

#endif
