// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttps_https_ssl_setup.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c).
   HTTPS set-up and diagnostics: installing the allocator hooks and client method, converting certificate times and
   printing a certificate and its names. */

/* the donor headers' and sources' names for these */
#define g_https_acc1_len Read_dump_buf_len
#define g_https_acc2_len Write_dump_buf_len
#define g_https_alloc malloc_func
#define g_https_free free_func
#define g_https_method meth
#define g_https_realloc realloc_func
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "nethttp/http/scehttp.h"

void scePrintf(const char *fmt, ...);

#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

extern int g_https_acc1_len;

extern int g_https_acc2_len;

extern SSL_METHOD *g_https_method;

extern void *(*g_https_alloc)(unsigned int size);

extern void *(*g_https_realloc)(void *p, unsigned int size);

extern void (*g_https_free)(void *p);

void signal_output(void);

/* Installs the memory hooks (the user's, or xmalloc and friends) for the
   SSL and RSA libraries, initializes SSL and picks the client method from
   mode (0 = SSLv23, 1 = SSLv2, 2 = SSLv3, 3 = TLSv1). Returns 0, or < 0. */
extern char D_0071A9A0[];

extern char D_0071A9C8[];

// src: OPENBN src/http/scehttps.c https_ssl_setup
#line 68

int https_init_common(int mode) {
    int ret;

    g_https_alloc = sceHTTPLibMallocFunction ? sceHTTPLibMallocFunction : xmalloc;
    g_https_realloc = sceHTTPLibReallocFunction ? sceHTTPLibReallocFunction : xrealloc;
    g_https_free = sceHTTPLibFreeFunction ? sceHTTPLibFreeFunction : xfree;
    R_set_mem_functions((R_MallocFunc)g_https_alloc, (R_ReallocFunc)g_https_realloc, g_https_free);
    SSL_load_error_strings();
    ret = SSL_library_init();
    if (ret < 0) {
        scePrintf(D_0071A9A0 /* "SSL_library_init() failed. err = 0x%x\n" */, ERR_get_error());
        return ret;
    }
    switch (mode) {
    case 0:
        g_https_method = SSLv23_client_method();
        break;
    case 1:
        g_https_method = SSLv2_client_method();
        break;
    case 2:
        g_https_method = SSLv3_client_method();
        break;
    case 3:
        g_https_method = TLSv1_client_method();
        break;
    default:
        scePrintf(D_0071A9C8 /* "invalid SSL version\n" */);
        ret = -1;
        goto done;
    }
    ret = 0;
done:
    return ret;
}

void print_cert_info(X509 *x);

/* Converts an ASN1 time to "YYYYMMDDHHMMSS": UTCTime (13 bytes) gets the
   century from its first digit (< '5' -> 20), GeneralizedTime (15 bytes)
   is copied. Returns 0, or -1. */
extern char D_0071B008[];

extern char D_0071B028[];

// src: OPENBN src/http/scehttps.c https_asn1_time_to_str
int create_cert_time(char *out, int type, const char *data, long len) {
    if (type == 23) {
        if (len != 13) {
            scePrintf(D_0071B008 /* "invalid UTC time len. len = %d\n" */, (int)len);
            return -1;
        }
        if ((unsigned char)data[0] >= '5') {
            out[0] = '1';
            out[1] = '9';
        } else {
            out[0] = '2';
            out[1] = '0';
        }
        strncpy(out + 2, data, 12);
    } else {
        if (len != 15) {
            scePrintf(D_0071B028 /* "invalid GEN time len. len = %d\n" */, (int)len);
            return -1;
        }
        strncpy(out, data, 14);
    }
    out[14] = 0;
    return 0;
}

// src: OPENBN src/http/scehttps.c https_busy_wait
void signal_output(void) {
    int i;

    int n;

    n = g_https_acc2_len;
    if (n > 0) {
        for (i = 0; i < n; i++)
            ;
    }
    if (g_https_acc1_len > 0) {
        for (i = 0; i < g_https_acc1_len; i++)
            ;
    }
}

void print_name_info(X509_NAME *name);

/* Debug dump of a certificate on stderr. */
extern char D_0071B1B8[];

extern char D_0071B1D8[];

extern char D_0071B1F0[];

extern char D_0071B1F8[];

extern char D_0071B210[];

extern char D_0071B230[];

extern char D_0071B250[];

extern char D_0071B270[];

extern char D_0071B290[];

// src: OPENBN src/http/scehttps.c https_dump_cert
void print_cert_info(X509 *x) {
    char buf[64];
    X509_NAME *name;

    scePrintf(D_0071B1B8 /* "      Certificate version: %d\n" */, (int)X509_get_version(x) + 1);
    scePrintf(D_0071B1D8 /* "      Valid from:%s - " */, X509_get_notBefore_str(x));
    if (X509_get_notBefore_buf(x, buf, 64)) {
        scePrintf(D_0071B1F0 /* "%s\n" */, buf);
    }
    scePrintf(D_0071B1F8 /* "      Valid to  :%s - " */, X509_get_notAfter_str(x));
    if (X509_get_notAfter_buf(x, buf, 64)) {
        scePrintf(D_0071B1F0 /* "%s\n" */, buf);
    }
    scePrintf(D_0071B210 /* "      Public key is %d bits\n" */, X509_get_pubkey_bits(x));
    X509_get_serialNumber_buf(x, buf, 64);
    scePrintf(D_0071B230 /* "      The Serial Number is:%s\n" */, buf);
    name = X509_get_issuer_name(x);
    scePrintf(D_0071B250 /* "      The issuer name is\n" */);
    print_name_info(name);
    name = X509_get_subject_name(x);
    scePrintf(D_0071B270 /* "      The subject name is\n" */);
    print_name_info(name);
    scePrintf(D_0071B290 /* "      Extension Count: %d\n" */, X509_get_ext_count(x));
}

/* Debug dump of an X509_NAME on stderr. */
extern char D_0071B2B0[];

extern char D_0071B2C0[];

extern char D_0071B2C8[];

extern char D_0071B2D0[];

// src: OPENBN src/http/scehttps.c https_dump_name
void print_name_info(X509_NAME *name) {
    char buf[512];
    char oid[128];
    int n;
    int i;
    X509_NAME_ENTRY *e;
    const char *v;

    X509_NAME_oneline(name, buf, 512);
    scePrintf(D_0071B2B0 /* "      %s\n" */, buf);
    n = X509_NAME_get_entry_count(name);
    for (i = 0; i < n; i++) {
        e = X509_NAME_get_entry(name, i);
        scePrintf(D_0071B2C0 /* "\t" */);
        oid[0] = 0;
        X509_NAME_ENTRY_get_oid_buf(e, oid, 128);
        v = X509_NAME_ENTRY_get_data_ptr(e);
        scePrintf(D_0071B2C8 /* "%s:%s\n" */, oid, v ? v : D_0071B2D0 /* "" */);
    }
}
