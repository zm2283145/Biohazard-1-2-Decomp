// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > x509_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: X509 accessors and lookup methods. Names from the game's symbol lists
   (MH1's symbols); the layouts below are only what these functions read. */

typedef struct {
    void *notBefore;            /* 0x0 */
    void *notAfter;             /* 0x4 */
} X509_VAL;

typedef struct {
    void *version;              /* 0x00 */
    void *serialNumber;         /* 0x04 */
    void *signature;            /* 0x08 */
    void *issuer;               /* 0x0C */
    X509_VAL *validity;         /* 0x10 */
    void *subject;              /* 0x14 */
} X509_CINF;

typedef struct {
    void *unk0;
    X509_CINF *cert_info;       /* 0x4 */
} X509;

typedef struct {
    int unk0;
    void *unk4;
    void *data;                 /* 0x8 */
} X509_NAME_DATA;

typedef struct {
    void *object;               /* 0x0 */
    void *unk4;
    X509_NAME_DATA *value;      /* 0x8 */
} X509_NAME_ENTRY;

int i2d_X509();
int d2i_X509();
int X509_new();
int X509_free();

void *D_00719AE0[4] = {
    (void *)i2d_X509, (void *)d2i_X509, (void *)X509_new, (void *)X509_free,
};

/* X509's ASN.1 methods */
void *X509_get_issuer_name(X509 *x) {
    return x->cert_info->issuer;
}

void *X509_get_subject_name(X509 *x) {
    return x->cert_info->subject;
}

void *X509_get_serialNumber(X509 *x) {
    return x->cert_info->serialNumber;
}

void *X509_get_notBefore(X509 *x) {
    return x->cert_info->validity->notBefore;
}

void *X509_get_notAfter(X509 *x) {
    return x->cert_info->validity->notAfter;
}

void *X509_NAME_ENTRY_get_data_ptr(X509_NAME_ENTRY *ne) {
    return ne->value->data;
}

void *X509_asn1_meth(void) {
    return D_00719AE0;
}
