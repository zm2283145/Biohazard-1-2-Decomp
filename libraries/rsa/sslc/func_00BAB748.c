// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAB748.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_normal_setup: installs SSL-C's own X.509 functions in the certificate provider's slots, the table the SSL
   library calls certificates through.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB748.c. */

#include "http/rcom_certificate.h"

extern void sslcert_set_clear(void);

extern s32 SSLCERT_set_flag(s32 slot, s32 enabled);

extern s32 SSLCERT_set_field(s32 slot, RcomApiFunction function);

extern X509 *X509_new(void);

extern void X509_free(X509 *cert);

extern s32 X509_verify(X509 *cert, EVP_PKEY *key);

extern s32 X509_digest(X509 *cert, EVP_MD *type, u8 *digest, u32 *length);

extern s32 i2d_X509(X509 *cert, u8 **out);

extern X509 *d2i_X509(X509 **cert, u8 **input, long length);

extern s32 X509_reference_inc(X509 *cert);

extern void X509_get_signature_type(void);

extern s32 X509_subject_name_cmp(X509 *a, X509 *b);

extern X509_NAME *X509_get_issuer_name(X509 *cert);

extern X509_NAME *X509_get_subject_name(X509 *cert);

extern EVP_PKEY *X509_get_pubkey(X509 *cert);

extern void sslcert_get_serialNumber_info(void);

extern void sslcert_get_notAfter_info(void);

extern void sslcert_get_notBefore_info(void);

extern X509_NAME *X509_NAME_new(void);

extern void X509_NAME_free(X509_NAME *name);

extern X509_NAME *X509_NAME_dup(X509_NAME *name);

extern unsigned long X509_NAME_hash(X509_NAME *name);

extern s32 X509_NAME_cmp(X509_NAME *a, X509_NAME *b);

extern X509_NAME *d2i_X509_NAME(X509_NAME **name, u8 **input, long length);

extern s32 i2d_X509_NAME(X509_NAME *name, u8 **out);

extern void sslcert_name_get_info(void);

extern s32 X509_NAME_get_entry_count(X509_NAME *name);

extern X509_NAME_ENTRY *X509_NAME_get_entry(X509_NAME *name, s32 index);

extern void sslcert_name_entry_get_info(void);

extern s32 X509_STORE_get_by_subject(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out);

extern s32 sslcert_do_application_verify_cb(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback);

extern s32 sslcert_do_verify_cb(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify,
                                void *argument, s64 *error);

extern s32 X509_check_private_key(X509 *cert, EVP_PKEY *key);

extern X509 *PEM_read_bio_X509(RcomFile *file, X509 **cert, RcomPasswordCallback password);

extern X509 *d2i_X509_bio(BIO *bio, X509 **cert);

extern X509_STORE *X509_STORE_new(void);

extern void X509_STORE_free(X509_STORE *store);

extern s32 X509_STORE_load_locations(X509_STORE *store, char *file, char *directory);

extern s32 X509_STORE_set_default_paths(X509_STORE *store);

extern s32 sslcert_store_set_verify_cb(void *context, s32 value);

extern X509_STORE_CTX *X509_STORE_CTX_new(void);

extern void X509_STORE_CTX_init(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain);

extern void X509_STORE_CTX_free(X509_STORE_CTX *ctx);

extern void X509_STORE_CTX_cleanup(X509_STORE_CTX *ctx);

extern int X509_STORE_CTX_get_ex_new_index(long, char *, int (*)(), int (*)(), void (*)());

extern s32 X509_STORE_CTX_cleanup_ex_data(void);

extern s32 X509_STORE_CTX_set_ex_data(X509_STORE_CTX *ctx, s32 index, char *value);

extern char *X509_STORE_CTX_get_ex_data(X509_STORE_CTX *ctx, s32 index);

extern s32 X509_STORE_CTX_get_error(X509_STORE_CTX *ctx);

extern void X509_STORE_CTX_set_error(X509_STORE_CTX *ctx, s32 error);

extern s32 X509_STORE_CTX_get_error_depth(X509_STORE_CTX *ctx);

extern X509 *X509_STORE_CTX_get_current_cert(X509_STORE_CTX *ctx);

extern EVP_PKEY *d2i_PrivateKey(s32 type, EVP_PKEY **key, u8 **input, long length);

extern void SSL_EVP_PKEY_new(void);

extern void SSL_EVP_PKEY_free(void);

extern EVP_PKEY *sslcert_do_d2i_PublicKey(s32 type, EVP_PKEY **out, u8 **input, long length);

extern void SSL_EVP_PKEY_reference_inc(void);

extern void X509_get_version(void);

/* @bug: slot 0x38 (X509_get_version) is one SSLCERT_set_field does not store, so SSLCERT_get_version never has a
   function. */
// src: PES6 src/overlays/https/func_00BAB748.c func_00BAB748
s32 SSLCERT_normal_setup(void) {
    sslcert_set_clear();
    SSLCERT_set_flag(0, 1);
    SSLCERT_set_flag(1, 1);
    SSLCERT_set_field(1, (RcomApiFunction)X509_new);
    SSLCERT_set_field(2, (RcomApiFunction)X509_free);
    SSLCERT_set_field(3, (RcomApiFunction)X509_verify);
    SSLCERT_set_field(4, (RcomApiFunction)X509_digest);
    SSLCERT_set_field(5, (RcomApiFunction)i2d_X509);
    SSLCERT_set_field(6, (RcomApiFunction)d2i_X509);
    SSLCERT_set_field(7, (RcomApiFunction)X509_reference_inc);
    SSLCERT_set_field(8, X509_get_signature_type);
    SSLCERT_set_field(9, (RcomApiFunction)X509_subject_name_cmp);
    SSLCERT_set_field(10, (RcomApiFunction)X509_get_issuer_name);
    SSLCERT_set_field(0xb, (RcomApiFunction)X509_get_subject_name);
    SSLCERT_set_field(0xc, (RcomApiFunction)X509_get_pubkey);
    SSLCERT_set_field(0xd, sslcert_get_serialNumber_info);
    SSLCERT_set_field(0xe, sslcert_get_notAfter_info);
    SSLCERT_set_field(0xf, sslcert_get_notBefore_info);
    SSLCERT_set_field(0x10, (RcomApiFunction)X509_NAME_new);
    SSLCERT_set_field(0x11, (RcomApiFunction)X509_NAME_free);
    SSLCERT_set_field(0x12, (RcomApiFunction)X509_NAME_dup);
    SSLCERT_set_field(0x13, (RcomApiFunction)X509_NAME_hash);
    SSLCERT_set_field(0x15, (RcomApiFunction)X509_NAME_cmp);
    SSLCERT_set_field(0x16, (RcomApiFunction)d2i_X509_NAME);
    SSLCERT_set_field(0x1f, (RcomApiFunction)i2d_X509_NAME);
    SSLCERT_set_field(0x17, sslcert_name_get_info);
    SSLCERT_set_field(0x18, (RcomApiFunction)X509_NAME_get_entry_count);
    SSLCERT_set_field(0x19, (RcomApiFunction)X509_NAME_get_entry);
    SSLCERT_set_field(0x1a, sslcert_name_entry_get_info);
    SSLCERT_set_field(0x1b, (RcomApiFunction)X509_STORE_get_by_subject);
    SSLCERT_set_field(0x1d, (RcomApiFunction)sslcert_do_application_verify_cb);
    SSLCERT_set_field(0x1e, (RcomApiFunction)sslcert_do_verify_cb);
    SSLCERT_set_field(0x20, (RcomApiFunction)X509_check_private_key);
    SSLCERT_set_field(0x21, (RcomApiFunction)PEM_read_bio_X509);
    SSLCERT_set_field(0x22, (RcomApiFunction)d2i_X509_bio);
    SSLCERT_set_field(0x23, (RcomApiFunction)X509_STORE_new);
    SSLCERT_set_field(0x24, (RcomApiFunction)X509_STORE_free);
    SSLCERT_set_field(0x25, (RcomApiFunction)X509_STORE_load_locations);
    SSLCERT_set_field(0x26, (RcomApiFunction)X509_STORE_set_default_paths);
    SSLCERT_set_field(0x27, (RcomApiFunction)sslcert_store_set_verify_cb);
    SSLCERT_set_field(0x28, (RcomApiFunction)X509_STORE_CTX_new);
    SSLCERT_set_field(0x29, (RcomApiFunction)X509_STORE_CTX_init);
    SSLCERT_set_field(0x2a, (RcomApiFunction)X509_STORE_CTX_free);
    SSLCERT_set_field(0x2b, (RcomApiFunction)X509_STORE_CTX_cleanup);
    SSLCERT_set_field(0x2c, (RcomApiFunction)X509_STORE_CTX_get_ex_new_index);
    SSLCERT_set_field(0x2d, (RcomApiFunction)X509_STORE_CTX_cleanup_ex_data);
    SSLCERT_set_field(0x2e, (RcomApiFunction)X509_STORE_CTX_set_ex_data);
    SSLCERT_set_field(0x2f, (RcomApiFunction)X509_STORE_CTX_get_ex_data);
    SSLCERT_set_field(0x30, (RcomApiFunction)X509_STORE_CTX_get_error);
    SSLCERT_set_field(0x31, (RcomApiFunction)X509_STORE_CTX_set_error);
    SSLCERT_set_field(0x32, (RcomApiFunction)X509_STORE_CTX_get_error_depth);
    SSLCERT_set_field(0x3b, (RcomApiFunction)X509_STORE_CTX_get_current_cert);
    SSLCERT_set_field(0x33, (RcomApiFunction)d2i_PrivateKey);
    SSLCERT_set_field(0x34, SSL_EVP_PKEY_new);
    SSLCERT_set_field(0x35, SSL_EVP_PKEY_free);
    SSLCERT_set_field(0x36, (RcomApiFunction)sslcert_do_d2i_PublicKey);
    SSLCERT_set_field(0x37, SSL_EVP_PKEY_reference_inc);
    SSLCERT_set_field(0x38, X509_get_version);
    return 1;
}
