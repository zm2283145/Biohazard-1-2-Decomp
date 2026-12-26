#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef _STDIO_H
#define _STDIO_H

#include "cri/reent_4.h"

typedef struct __sFILE FILE;

#ifndef NULL
#define	NULL	0L
#endif

#define	EOF	(-1)

#define	stdin	(_impure_ptr->_stdin)
#define	stdout	(_impure_ptr->_stdout)
#define	stderr	(_impure_ptr->_stderr)

#define _stdin_r(x)	((x)->_stdin)
#define _stdout_r(x)	((x)->_stdout)
#define _stderr_r(x)	((x)->_stderr)

extern int printf(const char* format, ...);
extern int vsprintf(char* buf, const char* fmt, ...);

#endif

#else
#ifndef _STDIO_H
#define _STDIO_H

#include "cri/reent_4.h"

typedef struct __sFILE FILE;

#ifndef NULL
#define	NULL	0L
#endif

#define	EOF	(-1)

#define	stdin	(_impure_ptr->_stdin)
#define	stdout	(_impure_ptr->_stdout)
#define	stderr	(_impure_ptr->_stderr)

#define _stdin_r(x)	((x)->_stdin)
#define _stdout_r(x)	((x)->_stdout)
#define _stderr_r(x)	((x)->_stderr)

extern int printf(const char* format, ...);
extern int vsprintf(char* buf, const char* fmt, ...);

#endif

#endif
