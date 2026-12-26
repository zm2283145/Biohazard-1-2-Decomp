#ifdef UPSTREAM_F2_PORT
/* Declarations for the C library: the standard names, record layouts and function lists that C programs share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* newlib's malloc statistics, as its malloc.h declares them. */
#ifndef NEWLIB_MALLINFO_H
#define NEWLIB_MALLINFO_H

#ifdef __cplusplus
extern "C" {
#endif

struct mallinfo { int arena; int ordblks; int smblks; int hblks; int hblkhd; int usmblks; int fsmblks; int uordblks; int fordblks; int keepcost; };

/* The allocator's current totals: `arena` bytes taken from the system, `uordblks` of them in use. */
struct mallinfo mallinfo(void);

#ifdef __cplusplus
}
#endif

#endif

#else
/* newlib's malloc statistics, as its malloc.h declares them. */
#ifndef NEWLIB_MALLINFO_H
#define NEWLIB_MALLINFO_H

#ifdef __cplusplus
extern "C" {
#endif

struct mallinfo { int arena; int ordblks; int smblks; int hblks; int hblkhd; int usmblks; int fsmblks; int uordblks; int fordblks; int keepcost; };

/* The allocator's current totals: `arena` bytes taken from the system, `uordblks` of them in use. */
struct mallinfo mallinfo(void);

#ifdef __cplusplus
}
#endif

#endif

#endif
