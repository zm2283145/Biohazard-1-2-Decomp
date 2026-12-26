#ifdef UPSTREAM_F2_PORT
/* Declarations for RSA's encryption and certificate library (RCOM): the names, record layouts and function lists
   that the code in libraries/rsa shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/*
 * The DES core of RCOM: key schedules and the single-block cipher.
 */

#ifndef RCOM_DESCORE_H
#define RCOM_DESCORE_H

typedef unsigned int DES_LONG;

void DESDecryptInit(DES_LONG *schedule, DES_LONG *key);
void DESEncryptInit(DES_LONG *schedule, DES_LONG *key);
void DES(DES_LONG *schedule, DES_LONG *out, DES_LONG *in);

#endif

#else
/*
 * The DES core of RCOM: key schedules and the single-block cipher.
 */

#ifndef RCOM_DESCORE_H
#define RCOM_DESCORE_H

typedef unsigned int DES_LONG;

void DESDecryptInit(DES_LONG *schedule, DES_LONG *key);
void DESEncryptInit(DES_LONG *schedule, DES_LONG *key);
void DES(DES_LONG *schedule, DES_LONG *out, DES_LONG *in);

#endif

#endif
