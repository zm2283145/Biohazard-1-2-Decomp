#ifdef UPSTREAM_F2_PORT
/* Declarations for RSA's encryption and certificate library (RCOM): the names, record layouts and function lists
   that the code in libraries/rsa shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/*
 * The surrender hook of RCOM: lets the caller of a long operation ask it to give up.
 */

#ifndef RCOM_CHECKSURRENDER_H
#define RCOM_CHECKSURRENDER_H

struct SurrenderHook {
	/* 0x00 */ int (*fn)(void *arg);
	/* 0x04 */ void *arg;
};

int CheckSurrender(struct SurrenderHook *h);

#endif

#else
/*
 * The surrender hook of RCOM: lets the caller of a long operation ask it to give up.
 */

#ifndef RCOM_CHECKSURRENDER_H
#define RCOM_CHECKSURRENDER_H

struct SurrenderHook {
	/* 0x00 */ int (*fn)(void *arg);
	/* 0x04 */ void *arg;
};

int CheckSurrender(struct SurrenderHook *h);

#endif

#endif
