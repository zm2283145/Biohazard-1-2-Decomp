#ifdef UPSTREAM_F2_PORT
/* Declarations for RSA's secure-connection library (SSL-C, which grew out of SSLeay): the names, record layouts and
   function lists that the code in libraries/rsa shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* netdnas: declarations shared by the overlay's SSL code. The overlay carries RSA's SSL-C 2.1.0 and its crypto half
   RCOM 1.1.0 (its own version strings, such as "X509 part of SSL-C 2.1.0 06-Mar-2001" and "MD5 part of RCOM 1.1.0
   06-Mar-2001"), both derived from SSLeay. Types shared with SSLeay come from the SSLeay 0.9.1b header; the layouts
   below are the ones this binary's code uses, with members named by offset where no use proves them. The comment beside
   a prototype gives the likely name: SSLeay's for the same call site, or the one in ref/sslc-2.1.0 of open-bn's
   decomp, a reconstruction of a later build (28-Nov-2001) of the same libraries. Not proven.

   Lock numbers passed to CRYPTO_lock and CRYPTO_add follow SSLeay's CRYPTO_LOCK_ list (1 ERR, 3 X509, 9 RSA,
   0xA EVP_PKEY, 0xB X509_STORE, 0xC SSL_CTX, 0xD SSL_CERT, 0xE SSL_SESSION); lock modes 9 and 0xA are lock and
   unlock for writing.

   The layouts shared with SSLeay are adapted from it: Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com),
   as in pes6/https/ssleay_091b_types.h. */
#ifndef NETDNAS_SSLC_H
#define NETDNAS_SSLC_H

#include "http/ssleay_091b_types.h"
#include "http/types_5.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

/* a Diffie-Hellman object; only the members this overlay's C reaches */
typedef struct sslc_dh_st {
    unsigned char unk00[4]; /* 0x00 */
    void *unk04;            /* 0x04: likely eitems */
    void *unk08;            /* 0x08: likely meth */
    void *unk0C;            /* 0x0C: likely pk_ctx */
    int references;         /* 0x10 */
} SslcDh;

/* an RSA key object; only the members this overlay's C reaches */
typedef struct sslc_rsa_st {
    unsigned char unk00[4]; /* 0x00 */
    void *unk04;            /* 0x04: likely eitems */
    unsigned char unk08[4]; /* 0x08 */
    void *unk0C;            /* 0x0C: likely pk_ctx */
    int references;         /* 0x10 */
    unsigned char unk14[4]; /* 0x14 */
    void *unk18;            /* 0x18: likely extra_buf */
} SslcRsa;

/* one coded component of a key (R_EITEM in open-bn's reconstruction, whose member names these are) */
typedef struct sslc_eitem_st {
    int key1;            /* 0x00 */
    int key2;            /* 0x04 */
    int type;            /* 0x08 */
    unsigned char *data; /* 0x0C */
    int length;          /* 0x10 */
    int flags;           /* 0x14: 1 the item is allocated, 2 it owns data */
} SslcEitem;             /* 0x18 */

/* a coding operation's context; only the members this overlay's C reaches */
typedef struct sslc_op_ctx_st {
    unsigned char unk00[8];     /* 0x00 */
    s32 unk08;                  /* 0x08: the stack of BER items parsing fills starts here */
    unsigned char unk0C[4];     /* 0x0C */
    void *unk10;                /* 0x10: the BER items serialising writes */
    unsigned char unk14[0xBC];  /* 0x14 */
    s32 unkD0;                  /* 0xD0: where parsing stood before its last move */
} SslcOpCtx;

typedef struct sslc_pk_ctx_st SslcPkCtx;

/* the one-shot public and private key operations */
typedef s32 SslcPkCrypt(SslcPkCtx *ctx, u8 *to, u32 *outLen, u32 maxOutLen, const u8 *from, u32 length, void *options);

/* the padding RSA callers pass for SSLv23, and the option the key operation takes for it */
enum { SSLC_RSA_SSLV23_PADDING = 2, SSLC_PK_SSLV23_PADDING = 0x800 };

/* the state SSLeay's ASN.1 decoding macros keep */
typedef struct asn1_ctx_st {
    unsigned char *p;   /* 0x00 */
    int eos;            /* 0x04 */
    int error;          /* 0x08 */
    int inf;            /* 0x0C */
    int tag;            /* 0x10 */
    int xclass;         /* 0x14 */
    long slen;          /* 0x18 */
    unsigned char *max; /* 0x20 */
    unsigned char *q;   /* 0x24 */
    unsigned char **pp; /* 0x28 */
    int line;           /* 0x2C */
} ASN1_CTX;             /* 0x30 */

typedef struct X509_name_entry_st {
    unsigned char unk00[0xC]; /* 0x00 */
    int set;                  /* 0x0C */
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char unk00[4]; /* 0x00 */
    STACK *entries;         /* 0x04 */
    int modified;           /* 0x08 */
    BUF_MEM *bytes;         /* 0x0C */
    unsigned char unk10[8]; /* 0x10 */
} X509_NAME;                /* 0x18 */

typedef struct x509_st {
    unsigned char unk00[4]; /* 0x00 */
    void *unk04;            /* 0x04: likely cert_info (freed by func_0070FA88) */
    void *unk08;            /* 0x08: likely sig_alg (freed by func_0070F138) */
    ASN1_STRING *unk0C;     /* 0x0C: likely signature (freed as an ASN.1 string) */
    unsigned char unk10[4]; /* 0x10 */
    int references;         /* 0x14 */
    void *unk18;            /* 0x18: likely name (freed with the object when set) */
} X509;                     /* 0x1C */

typedef struct X509_crl_st X509_CRL;

typedef struct x509_object_st {
    int type; /* 0x00 */
    union {
        char *ptr;
        X509 *x509;
        X509_CRL *crl;
        EVP_PKEY *pkey;
    } data; /* 0x04 */
} X509_OBJECT; /* 0x08 */

/* only the members this overlay's C reaches; the size is not known */
typedef struct x509_store_st {
    unsigned char unk00[4]; /* 0x00 */
    LHASH *certs;           /* 0x04 */
    unsigned char unk08[4]; /* 0x08 */
    int (*verify)();        /* 0x0C */
    int (*verify_cb)();     /* 0x10 */
} X509_STORE;

typedef struct X509_crl_info_st {
    ASN1_STRING *version;    /* 0x00 */
    X509_ALGOR *sig_alg;     /* 0x04 */
    X509_NAME *issuer;       /* 0x08 */
    ASN1_STRING *lastUpdate; /* 0x0C */
    ASN1_STRING *nextUpdate; /* 0x10 */
    STACK *revoked;          /* 0x14 */
    STACK *extensions;       /* 0x18 */
} X509_CRL_INFO;             /* 0x1C */

/* the callback the one-shot context functions (func_006EA090, func_006EA180) install */
typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);

struct ssl_ctx_st;
struct ssl_session_st;
struct Cert; /* the SSL certificate holder (func_006FD3A0) */

/* memory, locks, errors */
extern void func_006F0700(int mode, int type, char *file, int line);                /* R_lock_ctrl (CRYPTO_lock) */
extern int func_006F0730(int *pointer, int amount, int type, char *file, int line); /* R_locked_add (CRYPTO_add) */
extern void *func_006F09F0(size_t size);                                            /* R_malloc (Malloc) */
extern void func_006F0A40(void *memory);                                            /* R_free (Free) */
extern void func_006E3848(int lib, int func, int reason, char *file, int line);     /* ERR_put_error */

/* hash tables and stacks */
extern void func_006E6138(LHASH *lh);                    /* lh_free */
extern char *func_006E61C0(LHASH *lh, char *data);       /* lh_insert */
extern char *func_006E62B0(LHASH *lh, char *data);       /* lh_delete */
extern STACK *func_00709688(int (*compare)());           /* sk_new */
extern char *func_00709B20(STACK *st);                   /* sk_pop */
extern void func_00709C28(STACK *st, void (*release)()); /* sk_pop_free */
extern void func_00709C50(STACK *st);                    /* sk_free */

/* ASN.1 */
extern int func_006CF948(unsigned char **pp, long *length, int *tag, int *tagClass,
                         long available); /* ASN1_get_object */
extern ASN1_STRING *func_006CFFA0(void);     /* ASN1_STRING_new */
extern ASN1_STRING *func_006CFFC0(int type); /* ASN1_STRING_type_new */
extern void func_006D0028(ASN1_STRING *a);   /* ASN1_STRING_free */
extern X509_NAME *func_006D08D8(void); /* X509_NAME_new */
extern int func_006CE6F8(ASN1_STRING *a, unsigned char **pp); /* i2d_ASN1_INTEGER */
extern void func_006CFB38(unsigned char **pp, int constructed, int length, int tag, int xclass); /* ASN1_put_object */
extern int func_006CFCE0(int constructed, int length, int tag); /* ASN1_object_size */
extern int func_006D03D8(X509_NAME *a, unsigned char **pp); /* i2d_X509_NAME */
extern int func_006D0AD8(STACK *a, unsigned char **pp, int (*i2d)(), int tag, int xclass); /* i2d_ASN1_SET */
extern int func_0070EE08(X509_ALGOR *a, unsigned char **pp); /* i2d_X509_ALGOR */
extern int D_00710BD0(X509_EXTENSION *a, unsigned char **pp); /* i2d_X509_EXTENSION */

/* defined in one of the overlay's C files and called from another */
extern void func_006E1EF0(SslcDh *dh); /* DH_free */
extern int func_006E3558(unsigned char *to, unsigned char *from, int length); /* EVP_DecodeBlock */
extern void func_006F66E8(SslcRsa *rsa); /* RSA_free */
extern void func_006FD3A0(struct Cert *certificates); /* ssl_cert_free */
extern void func_00712138(X509 *x); /* X509_free */

/* still assembly */
extern void D_006DC358(X509 *x); /* X509_free through the installed X.509 routine; "not implemented" without one */
extern int func_00708B00(struct ssl_ctx_st *ctx, struct ssl_session_st *session); /* ssl_session_remove_locked */
extern void func_0070CD50(X509_OBJECT *object); /* X509_OBJECT_free_contents */

#endif

#else
/* netdnas: declarations shared by the overlay's SSL code. The overlay carries RSA's SSL-C 2.1.0 and its crypto half
   RCOM 1.1.0 (its own version strings, such as "X509 part of SSL-C 2.1.0 06-Mar-2001" and "MD5 part of RCOM 1.1.0
   06-Mar-2001"), both derived from SSLeay. Types shared with SSLeay come from the SSLeay 0.9.1b header; the layouts
   below are the ones this binary's code uses, with members named by offset where no use proves them. The comment beside
   a prototype gives the likely name: SSLeay's for the same call site, or the one in ref/sslc-2.1.0 of open-bn's
   decomp, a reconstruction of a later build (28-Nov-2001) of the same libraries. Not proven.

   Lock numbers passed to CRYPTO_lock and CRYPTO_add follow SSLeay's CRYPTO_LOCK_ list (1 ERR, 3 X509, 9 RSA,
   0xA EVP_PKEY, 0xB X509_STORE, 0xC SSL_CTX, 0xD SSL_CERT, 0xE SSL_SESSION); lock modes 9 and 0xA are lock and
   unlock for writing.

   The layouts shared with SSLeay are adapted from it: Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com),
   as in pes6/https/ssleay_091b_types.h. */
#ifndef NETDNAS_SSLC_H
#define NETDNAS_SSLC_H

#include "http/ssleay_091b_types.h"
#include "http/types_5.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

/* a Diffie-Hellman object; only the members this overlay's C reaches */
typedef struct sslc_dh_st {
    unsigned char unk00[4]; /* 0x00 */
    void *unk04;            /* 0x04: likely eitems */
    void *unk08;            /* 0x08: likely meth */
    void *unk0C;            /* 0x0C: likely pk_ctx */
    int references;         /* 0x10 */
} SslcDh;

/* an RSA key object; only the members this overlay's C reaches */
typedef struct sslc_rsa_st {
    unsigned char unk00[4]; /* 0x00 */
    void *unk04;            /* 0x04: likely eitems */
    unsigned char unk08[4]; /* 0x08 */
    void *unk0C;            /* 0x0C: likely pk_ctx */
    int references;         /* 0x10 */
    unsigned char unk14[4]; /* 0x14 */
    void *unk18;            /* 0x18: likely extra_buf */
} SslcRsa;

/* one coded component of a key (R_EITEM in open-bn's reconstruction, whose member names these are) */
typedef struct sslc_eitem_st {
    int key1;            /* 0x00 */
    int key2;            /* 0x04 */
    int type;            /* 0x08 */
    unsigned char *data; /* 0x0C */
    int length;          /* 0x10 */
    int flags;           /* 0x14: 1 the item is allocated, 2 it owns data */
} SslcEitem;             /* 0x18 */

/* a coding operation's context; only the members this overlay's C reaches */
typedef struct sslc_op_ctx_st {
    unsigned char unk00[8];     /* 0x00 */
    s32 unk08;                  /* 0x08: the stack of BER items parsing fills starts here */
    unsigned char unk0C[4];     /* 0x0C */
    void *unk10;                /* 0x10: the BER items serialising writes */
    unsigned char unk14[0xBC];  /* 0x14 */
    s32 unkD0;                  /* 0xD0: where parsing stood before its last move */
} SslcOpCtx;

typedef struct sslc_pk_ctx_st SslcPkCtx;

/* the one-shot public and private key operations */
typedef s32 SslcPkCrypt(SslcPkCtx *ctx, u8 *to, u32 *outLen, u32 maxOutLen, const u8 *from, u32 length, void *options);

/* the padding RSA callers pass for SSLv23, and the option the key operation takes for it */
enum { SSLC_RSA_SSLV23_PADDING = 2, SSLC_PK_SSLV23_PADDING = 0x800 };

/* the state SSLeay's ASN.1 decoding macros keep */
typedef struct asn1_ctx_st {
    unsigned char *p;   /* 0x00 */
    int eos;            /* 0x04 */
    int error;          /* 0x08 */
    int inf;            /* 0x0C */
    int tag;            /* 0x10 */
    int xclass;         /* 0x14 */
    long slen;          /* 0x18 */
    unsigned char *max; /* 0x20 */
    unsigned char *q;   /* 0x24 */
    unsigned char **pp; /* 0x28 */
    int line;           /* 0x2C */
} ASN1_CTX;             /* 0x30 */

typedef struct X509_name_entry_st {
    unsigned char unk00[0xC]; /* 0x00 */
    int set;                  /* 0x0C */
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char unk00[4]; /* 0x00 */
    STACK *entries;         /* 0x04 */
    int modified;           /* 0x08 */
    BUF_MEM *bytes;         /* 0x0C */
    unsigned char unk10[8]; /* 0x10 */
} X509_NAME;                /* 0x18 */

typedef struct x509_st {
    unsigned char unk00[4]; /* 0x00 */
    void *unk04;            /* 0x04: likely cert_info (freed by func_0070FA88) */
    void *unk08;            /* 0x08: likely sig_alg (freed by func_0070F138) */
    ASN1_STRING *unk0C;     /* 0x0C: likely signature (freed as an ASN.1 string) */
    unsigned char unk10[4]; /* 0x10 */
    int references;         /* 0x14 */
    void *unk18;            /* 0x18: likely name (freed with the object when set) */
} X509;                     /* 0x1C */

typedef struct X509_crl_st X509_CRL;

typedef struct x509_object_st {
    int type; /* 0x00 */
    union {
        char *ptr;
        X509 *x509;
        X509_CRL *crl;
        EVP_PKEY *pkey;
    } data; /* 0x04 */
} X509_OBJECT; /* 0x08 */

/* only the members this overlay's C reaches; the size is not known */
typedef struct x509_store_st {
    unsigned char unk00[4]; /* 0x00 */
    LHASH *certs;           /* 0x04 */
    unsigned char unk08[4]; /* 0x08 */
    int (*verify)();        /* 0x0C */
    int (*verify_cb)();     /* 0x10 */
} X509_STORE;

typedef struct X509_crl_info_st {
    ASN1_STRING *version;    /* 0x00 */
    X509_ALGOR *sig_alg;     /* 0x04 */
    X509_NAME *issuer;       /* 0x08 */
    ASN1_STRING *lastUpdate; /* 0x0C */
    ASN1_STRING *nextUpdate; /* 0x10 */
    STACK *revoked;          /* 0x14 */
    STACK *extensions;       /* 0x18 */
} X509_CRL_INFO;             /* 0x1C */

/* the callback the one-shot context functions (func_006EA090, func_006EA180) install */
typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);

struct ssl_ctx_st;
struct ssl_session_st;
struct Cert; /* the SSL certificate holder (func_006FD3A0) */

/* memory, locks, errors */
extern void func_006F0700(int mode, int type, char *file, int line);                /* R_lock_ctrl (CRYPTO_lock) */
extern int func_006F0730(int *pointer, int amount, int type, char *file, int line); /* R_locked_add (CRYPTO_add) */
extern void *func_006F09F0(size_t size);                                            /* R_malloc (Malloc) */
extern void func_006F0A40(void *memory);                                            /* R_free (Free) */
extern void func_006E3848(int lib, int func, int reason, char *file, int line);     /* ERR_put_error */

/* hash tables and stacks */
extern void func_006E6138(LHASH *lh);                    /* lh_free */
extern char *func_006E61C0(LHASH *lh, char *data);       /* lh_insert */
extern char *func_006E62B0(LHASH *lh, char *data);       /* lh_delete */
extern STACK *func_00709688(int (*compare)());           /* sk_new */
extern char *func_00709B20(STACK *st);                   /* sk_pop */
extern void func_00709C28(STACK *st, void (*release)()); /* sk_pop_free */
extern void func_00709C50(STACK *st);                    /* sk_free */

/* ASN.1 */
extern int func_006CF948(unsigned char **pp, long *length, int *tag, int *tagClass,
                         long available); /* ASN1_get_object */
extern ASN1_STRING *func_006CFFA0(void);     /* ASN1_STRING_new */
extern ASN1_STRING *func_006CFFC0(int type); /* ASN1_STRING_type_new */
extern void func_006D0028(ASN1_STRING *a);   /* ASN1_STRING_free */
extern X509_NAME *func_006D08D8(void); /* X509_NAME_new */
extern int func_006CE6F8(ASN1_STRING *a, unsigned char **pp); /* i2d_ASN1_INTEGER */
extern void func_006CFB38(unsigned char **pp, int constructed, int length, int tag, int xclass); /* ASN1_put_object */
extern int func_006CFCE0(int constructed, int length, int tag); /* ASN1_object_size */
extern int func_006D03D8(X509_NAME *a, unsigned char **pp); /* i2d_X509_NAME */
extern int func_006D0AD8(STACK *a, unsigned char **pp, int (*i2d)(), int tag, int xclass); /* i2d_ASN1_SET */
extern int func_0070EE08(X509_ALGOR *a, unsigned char **pp); /* i2d_X509_ALGOR */
extern int D_00710BD0(X509_EXTENSION *a, unsigned char **pp); /* i2d_X509_EXTENSION */

/* defined in one of the overlay's C files and called from another */
extern void func_006E1EF0(SslcDh *dh); /* DH_free */
extern int func_006E3558(unsigned char *to, unsigned char *from, int length); /* EVP_DecodeBlock */
extern void func_006F66E8(SslcRsa *rsa); /* RSA_free */
extern void func_006FD3A0(struct Cert *certificates); /* ssl_cert_free */
extern void func_00712138(X509 *x); /* X509_free */

/* still assembly */
extern void D_006DC358(X509 *x); /* X509_free through the installed X.509 routine; "not implemented" without one */
extern int func_00708B00(struct ssl_ctx_st *ctx, struct ssl_session_st *session); /* ssl_session_remove_locked */
extern void func_0070CD50(X509_OBJECT *object); /* X509_OBJECT_free_contents */

#endif

#endif
