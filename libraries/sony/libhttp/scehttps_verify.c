// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttps_verify.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c): SSL-C's certificate verification callback. Only this
   function needs -fno-strength-reduce: the original indexes certs[i] in its loop that prints the certificates. */

#include <stdio.h>
#include <string.h>
#include "nethttp/http/scehttp.h"

void scePrintf(const char *fmt, ...);

#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/rcom-1.1.0/sslcert.h"
#define HTTPS_SET_INTERNAL_ERR(p) do { *(p) = -2003; } while (0)

extern int ca_num;

/* the CA certificates loaded */
extern X509 **x509_list;

void print_cert_info(X509 *x);

int verify_cert_expiration(X509 **certs, int ncert, int flags, int *err);

int verify_subject_name(const char *host, X509 *cert);

const char D_0071B0B8[] = "No Certificate!!\n";

const char D_0071B0D0[] = "recved cert %d:\n";

const char D_0071B0E8[] = "\n";

const char D_0071B0F0[] = "expiration check failed.\n";

const char D_0071B110[] = "ssl_errnum = %d\n";

const char D_0071B128[] = "Could not match client certificate to Server CA!!\n";

const char D_0071B160[] = "Could not match cert's commonName to it's hostname.\n";

const char D_0071B198[] = "X509 verification failed.\n";

int ssl_verify_cb(void *unused, X509 **certs, int ncert, struct sceHTTPClient *conn, long *out) {
    int err = 0;
    int i;
    int j;
    X509_NAME *issuer;
    EVP_PKEY *pkey;
    int r;

    if (ncert > 0) {
    } else {
        scePrintf(D_0071B0B8 /* "No Certificate!!\n" */);
        HTTPS_SET_INTERNAL_ERR(&err);
        goto out;
    }

    if (conn->ssl_flags & 0x40) {
        i = 0;
        if (ncert > 0) {
            do {
                scePrintf(D_0071B0D0 /* "recved cert %d:\n" */, i);
                print_cert_info(certs[i]);
                scePrintf(D_0071B0E8 /* "\n" */);
            } while (++i < ncert);
        }
    }

    if (conn->ssl_flags & 0x18) {
        r = verify_cert_expiration(certs, ncert, conn->ssl_flags, &err);
        if (r == -1) {
            goto out;
        }
        if (r != 0) {
            scePrintf(D_0071B0F0 /* "expiration check failed.\n" */);
            scePrintf(D_0071B110 /* "ssl_errnum = %d\n" */, err);
            *out = r;
            goto out;
        }
    }

    for (i = 0; i < ncert; i++) {
        issuer = X509_get_issuer_name(certs[i]);
        for (j = 0; j < ca_num; j++) {
            if (X509_NAME_cmp(issuer, X509_get_subject_name(x509_list[j])) == 0) {
                pkey = X509_get_pubkey(x509_list[j]);
                if (conn->ssl_flags & 4) {
                    if (verify_subject_name(conn->uri->host, certs[0]) < 0) {
                        scePrintf(D_0071B160 /* "Could not match cert's commonName to it's hostname.\n" */);
                        err = -2007;
                        goto out;
                    }
                }
                goto verify;
            }
        }
    }
    scePrintf(D_0071B128 /* "Could not match client certificate to Server CA!!\n" */);
    err = -2006;
    goto out;
verify:
    if (X509_verify(certs[i], pkey) != 0) {
        return 1;
    }
    scePrintf(D_0071B198 /* "X509 verification failed.\n" */);
    err = -2001;
out:
    conn->ssl_errnum = err;
    return 0;
}
