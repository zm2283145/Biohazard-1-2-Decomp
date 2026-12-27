// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > scehttps_open.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c): opening the TLS connection. */

/* the donor headers' and sources' names for these */
#define g_https_cacert user_cert_X509
#define g_https_certfile cert_file_path
#define g_https_keyfile key_file_path
#define g_https_method meth
#define g_https_mode cert_style
#define g_https_privkey user_pkey
#include <stdio.h>
#include <string.h>
#include "nethttp/http/scehttp.h"

void scePrintf(const char *fmt, ...);

#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

extern SSL_METHOD *g_https_method;

extern int g_https_mode;

/* 2: certificate and key from files, 1: loaded from memory */
extern char g_https_certfile[256];

extern char g_https_keyfile[256];

extern X509 *g_https_cacert;

extern EVP_PKEY *g_https_privkey;

int ssl_verify_cb(void *unused, X509 **certs, int ncert, struct sceHTTPClient *conn, long *out);

void ssl_info_cb(SSL *ssl, int where, int ret);

void ssl_alert_cb(SSL *ssl, int where, int ret);

int bio_dump_cb(void *unused1, int type, const char *src, int len, int unused5, int ret);

char D_0071AAD8[24] = "SSL_CTX_new() failed\n";

#ifdef VERSION_F2
char D_0071AAF0[] = "cert file = %s\n";
#else
char D_0071AAF0[16] = "cert file = %s\n";
#endif

char D_0071AB00[32] = "cert file import failed\n";

char D_0071AB20[32] = "user cert importing failed\n";

char D_0071AB40[16] = "key file = %s\n";

#ifdef VERSION_F2
char D_0071AB50[] = "key file import failed\n";
#else
char D_0071AB50[24] = "key file import failed\n";
#endif

char D_0071AB68[40] = "user private key importing failed\n";

#ifdef VERSION_F2
char D_0071AB90[] = "SSL_new() failed\n";
#else
char D_0071AB90[24] = "SSL_new() failed\n";
#endif

char D_0071ABA8[32] = "BIO_new_socket() failed.\n";

char D_0071ABC8[24] = "SSL Handshake Start!!\n";

#ifdef VERSION_F2
char D_0071ABE0[] = "SSL Handshake failure. err = 0x%x\n";
#else
char D_0071ABE0[40] = "SSL Handshake failure. err = 0x%x\n";
#endif

char D_0071AC08[24] = "System call error\n";

char D_0071AC20[16] = "socket closed\n";

char D_0071AC30[32] = "SSL Handshake Completed!!\n";

// src: OPENBN src/http/scehttps.c sceHTTPSOpen
int sceHTTPSOpen(struct sceHTTPClient *c) {
    int ret;
    int done;
    BIO *bio;

    done = 0;
    c->ssl_ctx = SSL_CTX_new(g_https_method);
    if (c->ssl_ctx == 0) {
        scePrintf(D_0071AAD8 /* "SSL_CTX_new() failed\n" */);
        ret = -2003;
        goto closeFail;
    }
    SSL_CTX_ctrl(c->ssl_ctx, SSL_CTRL_OPTIONS, 0xffff, NULL);

    if (g_https_mode == 2 && g_https_certfile[0] != 0) {
        scePrintf(D_0071AAF0 /* "cert file = %s\n" */, g_https_certfile);
        if (SSL_CTX_use_certificate_file(c->ssl_ctx, g_https_certfile, 1) == 0) {
            scePrintf(D_0071AB00 /* "cert file import failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    } else if (g_https_mode == 1 && g_https_cacert != 0) {
        if (SSL_CTX_use_certificate(c->ssl_ctx, g_https_cacert) == 0) {
            scePrintf(D_0071AB20 /* "user cert importing failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    }

    if (g_https_mode == 2 && g_https_keyfile[0] != 0) {
        scePrintf(D_0071AB40 /* "key file = %s\n" */, g_https_keyfile);
        if (SSL_CTX_use_PrivateKey_file(c->ssl_ctx, g_https_keyfile, 1) == 0) {
            scePrintf(D_0071AB50 /* "key file import failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    } else if (g_https_mode == 1 && g_https_privkey != 0) {
        if (SSL_CTX_use_PrivateKey(c->ssl_ctx, g_https_privkey) == 0) {
            scePrintf(D_0071AB68 /* "user private key importing failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    }

    if (c->ssl_flags & 1) {
        SSL_CTX_set_verify(c->ssl_ctx, 5, 0);
        SSL_CTX_set_app_verify_cb(c->ssl_ctx, ssl_verify_cb, (char *)c);
    } else {
        SSL_CTX_set_verify(c->ssl_ctx, 0, 0);
    }
    SSL_CTX_ctrl(c->ssl_ctx, SSL_CTRL_OPTIONS, 0x40000, NULL);

    c->ssl = SSL_new(c->ssl_ctx);
    if (c->ssl == 0) {
        scePrintf(D_0071AB90 /* "SSL_new() failed\n" */);
        ret = -2003;
        goto closeFail;
    }
    SSL_set_info_cb(c->ssl, ssl_info_cb);
    SSL_set_alert_info_cb(c->ssl, ssl_alert_cb, 0);
    SSL_set_connect_state(c->ssl);

    bio = BIO_new_socket(c->sock, 0);
    if (bio == 0) {
        scePrintf(D_0071ABA8 /* "BIO_new_socket() failed.\n" */);
        ret = -2003;
        goto closeFail;
    }
    BIO_set_cb(bio, (long (*)())bio_dump_cb);
    SSL_set_bio(c->ssl, bio, bio);

    if (c->ssl_flags & 0x40) {
        scePrintf(D_0071ABC8 /* "SSL Handshake Start!!\n" */);
    }
    c->ssl_errnum = -2001;

    do {
        switch (SSL_get_error(c->ssl, SSL_do_handshake(c->ssl))) {
        case 0:
            done = 1;
            break;
        case 1:
            scePrintf(D_0071ABE0 /* "SSL Handshake failure. err = 0x%x\n" */, ERR_get_error());
            if (c->ssl_flags & 1) {
                ret = c->ssl_errnum;
            } else {
                ret = -2001;
            }
            goto closeFail;
        case 5:
            scePrintf(D_0071AC08 /* "System call error\n" */);
            ret = -2003;
            goto closeFail;
        case 6:
            scePrintf(D_0071AC20 /* "socket closed\n" */);
            break;
        case 2:
        case 3:
        case 4:
        case 7:
        default:
            ret = -2003;
            goto closeFail;
        }
    } while (done == 0);

    c->ssl_errnum = 0;
    if (c->ssl_flags & 0x40) {
        scePrintf(D_0071AC30 /* "SSL Handshake Completed!!\n" */);
    }
    return 0;

closeFail:
    sceHTTPSClose(c);
    c->ssl_errnum = ret;
    return -1;
}
