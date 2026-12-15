// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > cert_sslcert_get_serialnumber_info.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert.c).
   The certificate provider's trampolines for a certificate's serial number and validity times and for a name's DER
   bytes. */

/* the donor headers' and sources' names for these */
#define sslcert_methods D_00720430
#include <stdio.h>
#include <string.h>
#include "ssl/crypto/err/err_2.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

typedef struct SSLCERT_METHOD_TABLE {
    int flag_a;                            /* 0 */
    int flag_b;                            /* 4 */
    void *new_fn;                          /* 8   case1  X509_new */
    void *free_fn;                         /* 12  case2  X509_free */
    void *verify_fn;                       /* 16  case3  X509_verify */
    void *digest_fn;                       /* 20  case4  X509_digest */
    void *to_binary_fn;                    /* 24  case5  i2d_X509 */
    void *from_binary_fn;                  /* 28  case6  d2i_X509 */
    void *reference_inc_fn;                /* 32  case7  X509_reference_inc */
    void *get_signature_type_fn;           /* 36  case8  X509_get_signature_type */
    void *subject_name_cmp_fn;              /* 40  case9  X509_subject_name_cmp */
    void *get_issuer_name_fn;              /* 44  case10 X509_get_issuer_name */
    void *get_subject_name_fn;             /* 48  case11 X509_get_subject_name */
    void *get_pubkey_fn;                   /* 52  case12 X509_get_pubkey */
    void *get_serialNumber_info_fn;        /* 56  case13 static (X509_get_serialNumber) */
    void *get_notAfter_fn;                 /* 60  case14 static (X509_get_notAfter) */
    void *get_notBefore_fn;                /* 64  case15 static (X509_get_notBefore) */
    void *name_new_fn;                     /* 68  case16 X509_NAME_new */
    void *name_free_fn;                    /* 72  case17 X509_NAME_free */
    void *name_dup_fn;                     /* 76  case18 X509_NAME_dup */
    void *name_hash_fn;                    /* 80  case19 X509_NAME_hash */
    void *name_cmp_fn;                     /* 84  case21 X509_NAME_cmp */
    void *name_from_binary_fn;             /* 88  case22 d2i_X509_NAME */
    void *name_to_binary_fn;               /* 92  case31 i2d_X509_NAME */
    void *name_get_info_fn;                /* 96  case23 static (i2d_X509_NAME len-only) */
    void *name_get_entry_count_fn;         /* 100 case24 X509_NAME_get_entry_count */
    void *name_get_entry_fn;               /* 104 case25 X509_NAME_get_entry */
    void *name_entry_get_info_fn;          /* 108 case26 static */
    void *store_get_by_subject_fn;         /* 112 case27 X509_STORE_get_by_subject */
    void *store_new_fn;                    /* 116 case35 X509_STORE_new */
    void *store_free_fn;                   /* 120 case36 X509_STORE_free */
    void *store_load_locations_fn;         /* 124 case37 X509_STORE_load_locations */
    void *store_set_default_paths_fn;      /* 128 case38 X509_STORE_set_default_paths */
    void *store_set_verify_cb_fn;          /* 132 case39 static */
    void *store_ctx_new_fn;                /* 136 case40 X509_STORE_CTX_new */
    void *store_ctx_init_fn;               /* 140 case41 X509_STORE_CTX_init */
    void *store_ctx_free_fn;               /* 144 case42 X509_STORE_CTX_free */
    void *store_ctx_cleanup_fn;            /* 148 case43 X509_STORE_CTX_cleanup */
    void *store_ctx_get_ex_new_index_fn;   /* 152 case44 X509_STORE_CTX_get_ex_new_index */
    void *store_ctx_cleanup_ex_data_fn;    /* 156 case45 X509_STORE_CTX_cleanup_ex_data */
    void *store_ctx_set_ex_data_fn;        /* 160 case46 X509_STORE_CTX_set_ex_data */
    void *store_ctx_get_ex_data_fn;        /* 164 case47 X509_STORE_CTX_get_ex_data */
    void *store_ctx_get_error_fn;          /* 168 case48 X509_STORE_CTX_get_error */
    void *store_ctx_set_error_fn;          /* 172 case49 X509_STORE_CTX_set_error */
    void *store_ctx_get_error_depth_fn;    /* 176 case50 X509_STORE_CTX_get_error_depth */
    void *store_ctx_get_current_cert_fn;   /* 180 case59 X509_STORE_CTX_get_current_cert */
    void *reserved_28_fn;                  /* 184 case 28 (the switch has no case 28) */
    void *do_application_cb_fn;            /* 188 case29 static */
    void *do_verify_cb_fn;                 /* 192 case30 static */
    void *check_private_key_fn;            /* 196 case32 X509_check_private_key */
    void *pem_read_bio_fn;                 /* 200 case33 PEM_read_bio_X509 */
    void *from_binary_bio_fn;              /* 204 case34 d2i_X509_bio */
    void *pkey_new_fn;                     /* 208 case52 SSL_EVP_PKEY_new */
    void *pkey_free_fn;                    /* 212 case53 SSL_EVP_PKEY_free */
    void *pkey_from_binary_fn;             /* 216 case51 d2i_PrivateKey */
    void *pkey_from_pubkey_binary_fn;      /* 220 case54 static */
    void *pkey_reference_inc_fn;           /* 224 case55 SSL_EVP_PKEY_reference_inc */
    void *get_version_fn; /* 228 never set (@bug: normal_setup asks for case 56, which does not exist) */
} SSLCERT_METHOD_TABLE;

extern SSLCERT_METHOD_TABLE sslcert_methods;

/* serialNumber_info, notAfter and notBefore call a two-argument helper (cert, &info) and copy the
 * three fields of the sslcert_info to the out parameters: type, data, length. */
// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_get_serialNumber_info
#line 320

int SSLCERT_get_serialNumber_info(cert, type, data, len)
X509 *cert;
int *type;
void **data;
long *len;
{
    sslcert_info info;
    int ret;

    if (sslcert_methods.get_serialNumber_info_fn == 0) {
        ERR_PUT_error(26, 118, 14, __FILE__, __LINE__);
        return 0;
    }
    ret = (*(int (*)())sslcert_methods.get_serialNumber_info_fn)(cert, &info);
    if (ret) {
        *data = info.data;
        *len = info.len;
        *type = info.type;
    }
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_get_notAfter
#line 342

int SSLCERT_get_notAfter(cert, type, data, len)
X509 *cert;
int *type;
char **data;
long *len;
{
    int ret;
    sslcert_info info;

    if (sslcert_methods.get_notAfter_fn == 0) {
        ERR_PUT_error(26, 115, 14, __FILE__, __LINE__);
        return 0;
    }
    ret = (*(int (*)())sslcert_methods.get_notAfter_fn)(cert, &info);
    if (ret == 1) {
        *type = info.type;
        *data = info.data;
        *len = info.len;
    }
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_get_notBefore
#line 364

int SSLCERT_get_notBefore(cert, type, data, len)
X509 *cert;
int *type;
char **data;
long *len;
{
    int ret;
    sslcert_info info;

    if (sslcert_methods.get_notBefore_fn == 0) {
        ERR_PUT_error(26, 116, 14, __FILE__, __LINE__);
        return 0;
    }
    ret = (*(int (*)())sslcert_methods.get_notBefore_fn)(cert, &info);
    if (ret == 1) {
        *type = info.type;
        *data = info.data;
        *len = info.len;
    }
    return ret;
}

/* Calls name_get_info (case 23): *b gets the DER bytes and *c their length. */
// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_NAME_get_info
#line 460

int SSLCERT_NAME_get_info(name, data, len)
X509_NAME *name;
void **data;
long *len;
{
    int r;
    sslcert_info info;

    if (sslcert_methods.name_get_info_fn == 0) {
        ERR_PUT_error(26, 128, 14, __FILE__, __LINE__);
        return 0;
    }
    r = (*(int (*)())sslcert_methods.name_get_info_fn)(name, &info);
    if (r == 1) {
        *data = info.data;
        *len = info.len;
    }
    return r;
}
