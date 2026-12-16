// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttps_scehttpsinit.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c).
   sceHTTPSInit and sceHTTPSInitCertFromMemory: load the CA certificates and the client certificate and key, from PEM
   files or from memory. */

/* the donor headers' and sources' names for these */
#define g_https_alloc malloc_func
#define g_https_cacert user_cert_X509
#define g_https_cert x509_list
#define g_https_certfile cert_file_path
#define g_https_keyfile key_file_path
#define g_https_mode cert_style
#define g_https_ncert ca_num
#define g_https_privkey user_pkey
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "nethttp/http/scehttp.h"

void scePrintf(const char *fmt, ...);

#define https_ssl_setup https_init_common
#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

extern X509 **g_https_cert;

extern int g_https_ncert;

extern int g_https_mode;

extern void *(*g_https_alloc)(unsigned int size);

extern X509 *g_https_cacert;

extern EVP_PKEY *g_https_privkey;

extern char g_https_certfile[256];

extern char g_https_keyfile[256];

int https_ssl_setup(int mode);

/* Initializes the HTTPS layer: the SSL method, the CA certificates from the
   NULL-terminated list of PEM files, and the paths of the client
   certificate and key. Returns 0, or -1 (and terminates the layer). */
const char D_0071A9E0[] = "malloc failed.\n";

const char D_0071A9F0[] = "BIO_read_filename() failed!!\n";

const char D_0071AA10[] = "CERTIFICATE";

const char D_0071AA20[] = "PEM_read_bio_X509() failed. err = 0x%x\n";

const char D_0071AA48[] = "file path too long.\n";

// src: OPENBN src/http/scehttps.c sceHTTPSInit
#line 116

int sceHTTPSInit(int mode, char **certfiles, char *cafile, char *capath) {
    int ret;
    int i;
    BIO *bio;
    X509 *x;

    g_https_mode = 2;
    ret = https_ssl_setup(mode);
    if (ret < 0) {
        return ret;
    }

    bio = BIO_new(BIO_s_file());

    if (certfiles != 0) {
        for (i = 0; certfiles[i] != 0; i++)
            ;
        g_https_ncert = i;
        g_https_cert = (X509 **)(*g_https_alloc)(i * 4);
        if (g_https_cert == 0) {
            scePrintf(D_0071A9E0 /* "malloc failed.\n" */);
            ret = -1;
            goto done;
        }
        memset(g_https_cert, 0, g_https_ncert * 4);
        for (i = 0; i < g_https_ncert; i++) {
            if (BIO_read_filename(bio, certfiles[i]) <= 0) {
                scePrintf(D_0071A9F0 /* "BIO_read_filename() failed!!\n" */);
                ret = -1;
                goto done;
            }
            x = (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509, D_0071AA10 /* "CERTIFICATE" */, bio, 0, 0);
            if (x == 0) {
                scePrintf(D_0071AA20 /* "PEM_read_bio_X509() failed. err = 0x%x\n" */, ERR_get_error());
                ret = -1;
                goto done;
            }
            g_https_cert[i] = x;
        }
    }

    if (cafile != 0) {
        if ((int)strlen(cafile) >= 256) {
            scePrintf(D_0071AA48 /* "file path too long.\n" */);
            ret = -1;
            goto done;
        }
        strncpy(g_https_certfile, cafile, 256);
    } else {
        g_https_certfile[0] = 0;
    }

    if (capath != 0) {
        if ((int)strlen(capath) >= 256) {
            scePrintf(D_0071AA48 /* "file path too long.\n" */);
            ret = -1;
            goto done;
        }
        strncpy(g_https_keyfile, capath, 256);
    } else {
        g_https_keyfile[0] = 0;
    }
    ret = 0;
done:
    BIO_free(bio);
    if (ret < 0) {
        sceHTTPSTerminate();
    }
    return ret;
}

/* Like sceHTTPSInit, with the certificate chain, the CA certificate and the
   private key given as PEM data in memory. */




const char D_0071AA60[] = "BIO_new_mem() failed.\n";

const char D_0071AA78[] = "%c";

const char D_0071AA80[] = "PEM_read_bio_X509() failed\n";

const char D_0071AAA0[] = "PRIVATE KEY";

const char D_0071AAB0[] = "PEM_read_bio_PrivateKey() failed\n";

// src: OPENBN src/http/scehttps.c sceHTTPSInitCertFromMemory
int sceHTTPSInitCertFromMemory(int mode, int ncert, HttpsMemCert *certs, HttpsMemCert *ca, HttpsMemCert *key) {
    int ret;
    BIO *bio;
    int i;
    unsigned int j;
    X509 *x;

    g_https_mode = 1;
    ret = https_ssl_setup(mode);
    if (ret < 0) {
        return ret;
    }

    bio = BIO_new_mem();
    if (bio == 0) {
        scePrintf(D_0071AA60 /* "BIO_new_mem() failed.\n" */);
        return -1;
    }

    g_https_ncert = 0;
    g_https_cert = 0;
    g_https_cacert = 0;
    g_https_privkey = 0;

    if (certs != 0 && ncert > 0) {
        g_https_ncert = ncert;
        g_https_cert = (X509 **)g_https_alloc(ncert * 4);
        if (g_https_cert == 0) {
            scePrintf(D_0071A9E0 /* "malloc failed.\n" */);
            ret = -1;
            goto out;
        }
        memset(g_https_cert, 0, g_https_ncert * 4);
        for (i = 0; i < g_https_ncert; i++) {
            for (j = 0; j < certs[i].len; j++) {
                BIO_printf(bio, D_0071AA78 /* "%c" */, certs[i].data[j]);
            }
            x = (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509, D_0071AA10 /* "CERTIFICATE" */, bio, 0, 0);
            if (x == 0) {
                scePrintf(D_0071AA80 /* "PEM_read_bio_X509() failed\n" */);
                ret = -1;
                goto out;
            }
            g_https_cert[i] = x;
        }
    }
    BIO_reset(bio);

    if (ca != 0) {
        for (j = 0; j < ca->len; j++) {
            BIO_printf(bio, D_0071AA78 /* "%c" */, ca->data[j]);
        }
        g_https_cacert = (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509, D_0071AA10 /* "CERTIFICATE" */, bio, 0, 0);
        if (g_https_cacert == 0) {
            scePrintf(D_0071AA80 /* "PEM_read_bio_X509() failed\n" */);
            ret = -1;
            goto out;
        }
    }
    BIO_reset(bio);

    if (key != 0) {
        for (j = 0; j < key->len; j++) {
            BIO_printf(bio, D_0071AA78 /* "%c" */, key->data[j]);
        }
        g_https_privkey =
            (EVP_PKEY *)PEM_ASN1_read_bio((char *(*)())d2i_PrivateKey, D_0071AAA0 /* "PRIVATE KEY" */, bio, 0, 0);
        if (g_https_privkey == 0) {
            scePrintf(D_0071AAB0 /* "PEM_read_bio_PrivateKey() failed\n" */);
            ret = -1;
            goto out;
        }
    }
    ret = 0;
out:
    BIO_free(bio);
    if (ret < 0) {
        sceHTTPSTerminate();
    }
    return ret;
}
