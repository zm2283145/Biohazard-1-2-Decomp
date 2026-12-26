#ifdef UPSTREAM_F2_PORT
/* Declarations for RSA's encryption and certificate library (RCOM): the names, record layouts and function lists
   that the code in libraries/rsa shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/*
 * The BSAFE byte string (ITEM): keys, IVs and other parameters, and the entries the algorithm info
 * types copy them into.
 */
#ifndef AGLOBAL_H
#define AGLOBAL_H

typedef struct {
    /* 0x00 */ unsigned char *data;
    /* 0x04 */ unsigned int len;
} ITEM; /* size = 0x08 */

#endif

#else
/*
 * The BSAFE byte string (ITEM): keys, IVs and other parameters, and the entries the algorithm info
 * types copy them into.
 */
#ifndef AGLOBAL_H
#define AGLOBAL_H

typedef struct {
    /* 0x00 */ unsigned char *data;
    /* 0x04 */ unsigned int len;
} ITEM; /* size = 0x08 */

#endif

#endif
