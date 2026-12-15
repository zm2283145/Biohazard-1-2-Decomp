// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_meth_rsa.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_meth_rsa.c). PK_encode_pkcs1_digest and
   PK_METH_rsa_pkcs1_SSLv23, the method table of RSA with the SSLv23 padding. */

#include "rcom/pk_int.h"
#include <string.h>

/* Builds the DER of a PKCS #1 DigestInfo by hand: SEQUENCE { SEQUENCE { OID, NULL }, OCTET STRING
 * digest }. */
/* @bug: outLen is written before it is tested for null. */
// src: OPENBN ref/rcom-1.1.0/pk_meth_rsa.c PK_encode_pkcs1_digest
int PK_encode_pkcs1_digest(void *outBuf, int *outLen, int maxOutLen, void *algOid, void *digestData, int digestLen) {
    int oidLen;
    int totalLen;
    unsigned char *buf;

    buf = (unsigned char *)outBuf;
    oidLen = strlen(algOid);
    totalLen = (oidLen + 8) + digestLen;
    *outLen = totalLen + 2;
    if (outLen == 0) {
        return 0;
    }
    if (maxOutLen < totalLen + 2) {
        return 1;
    }
    buf[0] = 0x30;
    buf[1] = (unsigned char)totalLen;
    totalLen = totalLen - (digestLen + 4);
    buf[2] = 0x30;
    buf[3] = (unsigned char)totalLen;
    buf[4] = 0x06;
    buf[5] = (unsigned char)oidLen;
    memcpy(buf + 6, algOid, oidLen);
    buf = buf + 6 + oidLen;
    buf[0] = 0x05;
    buf[1] = 0x00;
    buf[2] = 0x04;
    buf[3] = (unsigned char)digestLen;
    memcpy(buf + 4, digestData, digestLen);
    return 0;
}
