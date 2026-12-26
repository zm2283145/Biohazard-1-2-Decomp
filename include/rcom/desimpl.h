#ifdef UPSTREAM_F2_PORT
/* Declarations for RSA's encryption and certificate library (RCOM): the names, record layouts and function lists
   that the code in libraries/rsa shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/*
 * Triple DES of one block on top of the DES core.
 */

#ifndef RCOM_DESIMPL_H
#define RCOM_DESIMPL_H

void DES_EDE(void *ctx, void *in, void *out);

#endif

#else
/*
 * Triple DES of one block on top of the DES core.
 */

#ifndef RCOM_DESIMPL_H
#define RCOM_DESIMPL_H

void DES_EDE(void *ctx, void *in, void *out);

#endif

#endif
