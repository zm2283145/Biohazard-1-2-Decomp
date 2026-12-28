// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > sslc > sslc_lib_tables_f2.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, RCOM, and libhttp cipher, vtable, and string tables. */
// src: OPENBN ref/sslc-2.1.0 SSL-C / RCOM / libhttp tables

extern unsigned int D_007044A0[];
extern unsigned int D_007044B0[];
extern unsigned int D_007044C0[];
extern unsigned int D_007044D0[];
extern unsigned int D_007044E0[];
extern unsigned int D_007044F0[];
extern unsigned int D_00704500[];
extern unsigned int D_00704508[];
extern unsigned int D_00704518[];
extern unsigned int D_00706230[];
extern unsigned int D_007089C8[];
extern unsigned int jtbl_00719EF0[];
extern char D_0071B4F8[];
extern char D_0070B928[];
extern char D_0070B938[];
extern char D_0070B958[];
extern char D_0070B978[];
extern char D_0070B988[];
extern char D_0070B998[];
extern char D_0070B9B8[];
extern char D_0070B9C8[];
extern char D_0070BBD8[];
extern char D_0070BE60[];
extern char D_0070BE68[];
extern char D_0070BE70[];
extern char D_0070BE78[];
extern char D_0070C180[];
extern char D_0070C188[];
extern char D_0071DBA0[];
extern char D_0071F7A8[];
extern unsigned int D_00716788[];
extern unsigned int D_007168D8[];
extern unsigned int D_00716908[];
extern unsigned int D_00718528[];
extern unsigned int D_00718548[];
extern unsigned int D_00718680[];
extern unsigned int D_00718688[];
extern unsigned int D_00718690[];
extern unsigned int D_00718698[];
extern unsigned int D_007189A0[];
extern unsigned int D_00718A10[];
extern unsigned int D_007199B8[];
extern unsigned int D_0071B4D0[];
extern unsigned int date_timer[];
extern unsigned int md_rand_sha1[];
extern unsigned int sceHTTPLibIDV[];

extern unsigned char D_0071D830[];
extern unsigned char D_0070C868[];
extern unsigned char D_007186C8[];
int bn_mod_exp_word();
int bn_mont_ctx_free_word();
int bn_mont_ctx_new_word();
int bn_mont_ctx_set_word();
int bn_mont_ctx_useit();
int crypto_sslc_decrypt();
int crypto_sslc_decrypt_init();
int crypto_sslc_dh_key_exch_init();
int crypto_sslc_dh_key_exch_phase_1();
int crypto_sslc_dh_key_exch_phase_2();
int crypto_sslc_digest_final();
int crypto_sslc_digest_init();
int crypto_sslc_digest_update();
int crypto_sslc_ecdh_key_exch_init();
int crypto_sslc_ecdh_key_exch_phase_1();
int crypto_sslc_ecdh_key_exch_phase_2();
int crypto_sslc_encrypt();
int crypto_sslc_encrypt_init();
int crypto_sslc_null_cipher_decrypt();
int crypto_sslc_null_cipher_decrypt_init();
int crypto_sslc_null_cipher_encrypt();
int crypto_sslc_null_cipher_encrypt_init();
int crypto_sslc_null_key_exch_init();
int crypto_sslc_null_key_exch_phase_1();
int crypto_sslc_null_key_exch_phase_2();
int crypto_sslc_random_gen_rand();
int crypto_sslc_random_seed();
int crypto_sslc_rsa_private_decrypt();
int crypto_sslc_rsa_private_decrypt_init();
int crypto_sslc_rsa_private_encrypt();
int crypto_sslc_rsa_private_encrypt_init();
int crypto_sslc_rsa_public_decrypt();
int crypto_sslc_rsa_public_decrypt_init();
int crypto_sslc_rsa_public_encrypt();
int crypto_sslc_rsa_public_encrypt_init();
void des_cbc_ede_cipher();
void des_cbc_ede_init_key();
void free();
void http_test_00();
void http_test_01();
void http_test_02();
void http_test_03();
void http_test_04();
void http_test_05();
void http_test_06();
void http_test_07();
void http_test_08();
void http_test_09();
void http_test_10();
void http_test_11();
void http_test_12();
void http_test_13();
void http_test_14();
void http_test_15();
void http_test_16();
void http_test_17();
void http_test_18();
void http_test_19();
void http_test_20();
void * malloc();
int md_bytes();
int md_ctrl();
int md_seed();
int pk_dh_sslc_cleanup();
int pk_dh_sslc_compute_key();
int pk_dh_sslc_final();
int pk_dh_sslc_generate_key();
int pk_dh_sslc_get();
int pk_dh_sslc_init();
int pk_unimplemented();
void rc4_cipher();
void rc4_init_key();
void * realloc();
int tls1_alert_code();
int tls1_cert_verify_mac();
int tls1_change_cipher_state();
int tls1_enc();
int tls1_final_finish_mac();
int tls1_generate_master_secret();
int tls1_mac();
int tls1_setup_key_block();

unsigned int sceHTTPLibIDV[6] = {
    0x00001000U, 0x0000003FU, 0x00002000U, 0x0000003FU, 0x00001000U, 0x0000003FU,
};

unsigned int date_timer[2] = {
    0xFFFFFFFFU, 0x00000001U,
};

unsigned int D_007044A0[4] = {
    (unsigned int)crypto_sslc_encrypt_init, (unsigned int)crypto_sslc_encrypt,
    (unsigned int)crypto_sslc_decrypt_init, (unsigned int)crypto_sslc_decrypt,
};

unsigned int D_007044B0[4] = {
    (unsigned int)crypto_sslc_digest_init, (unsigned int)crypto_sslc_digest_update,
    (unsigned int)crypto_sslc_digest_final, 0x00000000U,
};

unsigned int D_007044C0[4] = {
    (unsigned int)crypto_sslc_dh_key_exch_init, (unsigned int)crypto_sslc_dh_key_exch_phase_1,
    (unsigned int)crypto_sslc_dh_key_exch_phase_2, 0x00000000U,
};

unsigned int D_007044D0[4] = {
    (unsigned int)crypto_sslc_ecdh_key_exch_init, (unsigned int)crypto_sslc_ecdh_key_exch_phase_1,
    (unsigned int)crypto_sslc_ecdh_key_exch_phase_2, 0x00000000U,
};

unsigned int D_007044E0[4] = {
    (unsigned int)crypto_sslc_null_cipher_encrypt_init, (unsigned int)crypto_sslc_null_cipher_encrypt,
    (unsigned int)crypto_sslc_null_cipher_decrypt_init, (unsigned int)crypto_sslc_null_cipher_decrypt,
};

unsigned int D_007044F0[4] = {
    (unsigned int)crypto_sslc_null_key_exch_init, (unsigned int)crypto_sslc_null_key_exch_phase_1,
    (unsigned int)crypto_sslc_null_key_exch_phase_2, 0x00000000U,
};

unsigned int D_00704500[2] = {
    (unsigned int)crypto_sslc_random_seed, (unsigned int)crypto_sslc_random_gen_rand,
};

unsigned int D_00704508[4] = {
    (unsigned int)crypto_sslc_rsa_public_encrypt_init, (unsigned int)crypto_sslc_rsa_public_encrypt,
    (unsigned int)crypto_sslc_rsa_public_decrypt_init, (unsigned int)crypto_sslc_rsa_public_decrypt,
};

unsigned int D_00704518[4] = {
    (unsigned int)crypto_sslc_rsa_private_encrypt_init, (unsigned int)crypto_sslc_rsa_private_encrypt,
    (unsigned int)crypto_sslc_rsa_private_decrypt_init, (unsigned int)crypto_sslc_rsa_private_decrypt,
};

unsigned int D_00716788[12] = {
    0x0000002BU, 0x00000008U, 0x00000010U, 0x00000008U, (unsigned int)des_cbc_ede_init_key,
    (unsigned int)des_cbc_ede_cipher, 0x00000000U, 0x00000480U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

unsigned int D_007168D8[12] = {
    0x00000005U, 0x00000001U, 0x00000010U, 0x00000000U, (unsigned int)rc4_init_key,
    (unsigned int)rc4_cipher, 0x00000000U, 0x00000418U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00716908[12] = {
    0x00000061U, 0x00000001U, 0x00000005U, 0x00000000U, (unsigned int)rc4_init_key,
    (unsigned int)rc4_cipher, 0x00000000U, 0x00000418U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706230[10] = {
    0x85010129U, 0x0101291AU, 0x1D551A85U, 0x01062B25U, 0x37820104U, 0x6003030AU, 0x86014886U, 0x010442F8U,
    0x00000000U, 0x00000000U,
};

unsigned int D_00718528[8] = {
    (unsigned int)pk_dh_sslc_init, (unsigned int)pk_dh_sslc_cleanup, (unsigned int)pk_dh_sslc_generate_key,
    (unsigned int)pk_dh_sslc_compute_key, (unsigned int)pk_dh_sslc_final, (unsigned int)pk_unimplemented,
    (unsigned int)pk_dh_sslc_get, 0x00000000U,
};

unsigned int D_00718548[8] = {
    (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented,
    (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented,
    (unsigned int)pk_unimplemented, 0x00000000U,
};

unsigned int D_00718680[2] = {
    0x00000000U, (unsigned int)malloc,
};

unsigned int D_00718688[2] = {
    (unsigned int)free, (unsigned int)malloc,
};

unsigned int D_00718690[2] = {
    (unsigned int)realloc, (unsigned int)free,
};

unsigned int D_00718698[6] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000001U,
};

unsigned int md_rand_sha1[6] = {
    (unsigned int)md_bytes, (unsigned int)md_seed, (unsigned int)md_ctrl, (unsigned int)D_007186C8,
    0x00000000U, 0x00000000U,
};

unsigned int D_007189A0[4] = {
    0x00000001U, 0x00000000U, (unsigned int)D_0071D830, 0x00000000U,
};

unsigned int D_00718A10[4] = {
    0x00000001U, 0x00000000U, (unsigned int)D_0070C868, 0x00000000U,
};

unsigned int D_007199B8[4] = {
    0x00000001U, 0x00000000U, (unsigned int)D_0071F7A8, 0x00000000U,
};

unsigned int D_007089C8[22] = {
    (unsigned int)tls1_enc, (unsigned int)tls1_mac, (unsigned int)tls1_setup_key_block,
    (unsigned int)tls1_generate_master_secret, (unsigned int)tls1_change_cipher_state,
    (unsigned int)tls1_final_finish_mac, 0x0000000CU, (unsigned int)tls1_cert_verify_mac, 0x65696C63U,
    0x6620746EU, 0x73696E69U, 0x00646568U, 0x00000000U, 0x0000000FU, 0x76726573U, 0x66207265U, 0x73696E69U,
    0x00646568U, 0x00000000U, 0x0000000FU, (unsigned int)tls1_alert_code, 0x00000000U,
};

unsigned int jtbl_00719EF0[36] = {
    (unsigned int)http_test_00, (unsigned int)http_test_01, (unsigned int)http_test_02,
    (unsigned int)http_test_03, (unsigned int)http_test_04, (unsigned int)http_test_05,
    (unsigned int)http_test_06, (unsigned int)http_test_07, (unsigned int)http_test_08,
    (unsigned int)http_test_09, (unsigned int)http_test_10, (unsigned int)http_test_11,
    (unsigned int)http_test_12, (unsigned int)http_test_13, (unsigned int)http_test_14,
    (unsigned int)http_test_15, (unsigned int)http_test_16, (unsigned int)http_test_17,
    (unsigned int)http_test_18, (unsigned int)http_test_19, (unsigned int)http_test_20, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_0071B4D0[10] = {
    0x00000000U, (unsigned int)D_0071B4F8, (unsigned int)bn_mont_ctx_useit, (unsigned int)bn_mod_exp_word,
    (unsigned int)bn_mont_ctx_new_word, (unsigned int)bn_mont_ctx_free_word,
    (unsigned int)bn_mont_ctx_set_word, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0070B928[16] = "keyUsage";

char D_0070B938[32] = "X509v3 Subject Key Identifier";

char D_0070B958[24] = "subjectKeyIdentifier";

char D_0070B978[16] = "desx-cbc";

char D_0070B988[16] = "DESX-CBC";

char D_0070B998[32] = "Netscape Certificate Sequence";

char D_0070B9B8[16] = "nsCertSequence";

char D_0070B9C8[24] = "Netscape Comment";

char D_0070BBD8[8] = "SHA1";

char D_0070BE60[8] = "RC2-OFB";

char D_0070BE68[8] = "rc2-cfb";

char D_0070BE70[8] = "RC2-CFB";

char D_0070BE78[8] = "rc2-ecb";

char D_0070C180[8] = "pkcs";

char D_0070C188[8] = "rsadsi";

/* The first text of s3_lib.c. The file has jump tables (ssl3_ctrl), which start on 16 bytes, so its read-only data
   does too. */
char D_0071DBA0[40] __attribute__((aligned(16))) = "SSLv3 part of SSL-C 2.1.0 06-Mar-2001";

unsigned int D_00707C30[2] = {
    (unsigned int)D_0071DBA0, 0x00000000U,
};

unsigned int D_00718724 = 0;

unsigned int extensions[2] = {
    0x00000000U, 0x00000000U,
};
