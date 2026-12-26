#ifdef UPSTREAM_F2_PORT
/* Declarations for the C library (newlib): the standard names, record layouts and function lists that C programs
   share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
#ifndef	_MACHTIME_H_
#define	_MACHTIME_H_

#if defined(__rtems__)
#define _CLOCKS_PER_SEC_  sysconf(_SC_CLK_TCK)
#else  /* !__rtems__ */
#if defined(__arm__) || defined(__thumb__)
#define _CLOCKS_PER_SEC_ 100
#endif
#endif /* !__rtems__ */

#endif	/* _MACHTIME_H_ */



#else
#ifndef	_MACHTIME_H_
#define	_MACHTIME_H_

#if defined(__rtems__)
#define _CLOCKS_PER_SEC_  sysconf(_SC_CLK_TCK)
#else  /* !__rtems__ */
#if defined(__arm__) || defined(__thumb__)
#define _CLOCKS_PER_SEC_ 100
#endif
#endif /* !__rtems__ */

#endif	/* _MACHTIME_H_ */



#endif
