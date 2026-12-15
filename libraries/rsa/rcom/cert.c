// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > cert.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert.c). The SSLCERT layer of SSL-C: a table of
   methods over the X509 functions and the private keys, filled by SSLCERT_normal_setup through SSLCERT_set_field, and
   the trampolines that call them. A trampoline with an empty slot reports ERR_put_error(26, function, 14) and returns 0
   unless noted. */

/* the donor headers' and sources' names for these */
#define sslcert_methods D_00720430
#include <stdio.h>
#include <string.h>
#include "ssl/crypto/err/err_2.h"
#include "rcom/sslcert_2.h"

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

/* Clears the table (SSLCERT_normal_setup). */
// src: OPENBN ref/rcom-1.1.0/cert.c sslcert_set_clear
void sslcert_set_clear() {
    memset(&sslcert_methods, 0, sizeof(sslcert_methods));
    return;
}

// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_set_flag
int SSLCERT_set_flag(which, value)
int which;
int value;
{
    int ret = 1;
    switch (which) {
    case 0:
        sslcert_methods.flag_a = value;
        break;
    case 1:
        sslcert_methods.flag_b = value;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_get_flag
int SSLCERT_get_flag(which)
int which;
{
    int ret = -1;
    switch (which) {
    case 0:
        ret = sslcert_methods.flag_a;
        break;
    case 1:
        ret = sslcert_methods.flag_b;
        break;
    default:
        break;
    }
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_NAME_ENTRY_get_oid_info
int SSLCERT_NAME_ENTRY_get_oid_info(entry, oid_type, oid_data, oid_len)
X509_NAME_ENTRY *entry;
int *oid_type;
unsigned char **oid_data;
int *oid_len;
{
    return SSLCERT_NAME_ENTRY_get_info(entry, oid_type, oid_data, oid_len, 0, 0, 0);
}

// src: OPENBN ref/rcom-1.1.0/cert.c SSLCERT_NAME_ENTRY_get_data_info
int SSLCERT_NAME_ENTRY_get_data_info(entry, val_type, val_data, val_len)
X509_NAME_ENTRY *entry;
int *val_type;
char **val_data;
int *val_len;
{
    return SSLCERT_NAME_ENTRY_get_info(entry, 0, 0, 0, val_type, val_data, val_len);
}
