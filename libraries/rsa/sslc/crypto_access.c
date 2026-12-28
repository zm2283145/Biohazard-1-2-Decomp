// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small crypto functions (EVP, HMAC, R_ time/thread hooks, method
   tables). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these functions
   read. */

typedef struct {
    int type;                   /* 0x0 */
    int block_size;             /* 0x4 */
    int size;                   /* 0x8 */
} EVP_METH;

typedef struct {
    EVP_METH *meth;             /* 0x00 */
    unsigned char unk4[0x2C - 0x4];
    unsigned char iv[0x74 - 0x2C];  /* 0x2C */
    int unk74;                  /* 0x74 */
    int unk78;                  /* 0x78 */
    unsigned char unk7C[0x80 - 0x7C];
    int key_len;                /* 0x80 */
    unsigned char unk84[0x88 - 0x84];
    long ex_long;               /* 0x88 */
} EVP_CTX;

typedef struct {
    unsigned char unk0[0xC8];
    int (*function)();          /* 0xC8 */
} OP_CTX;

typedef struct {
    void *head[144];
    unsigned long des_sptrans[8][64];
    unsigned int tail[6];
} CommonGlobalData;

extern CommonGlobalData D_00715528;

/* the common globals */

/* DH's PK method */
extern void *time_func;

int crypto_sslc_decrypt();
int crypto_sslc_decrypt_init();
int crypto_sslc_dh_key_exch_init();
int crypto_sslc_dh_key_exch_phase_1();
int crypto_sslc_dh_key_exch_phase_2();
int crypto_sslc_digest_final();
int crypto_sslc_digest_init();
int crypto_sslc_digest_update();
int crypto_sslc_ecdh_key_exch_init(void);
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

#ifdef VERSION_F2
char D_00718528[32] = {
    -40, -71, 109, 0, 112, -71, 109, 0, -40, -68, 109, 0, -40, -67, 109, 0, -72, -65, 109, 0, 56, -62, 109, 0, -96,
    -64, 109, 0, 0, 0, 0, 0,
};

int D_007044A0[4] = {
    (int)crypto_sslc_encrypt_init, (int)crypto_sslc_encrypt, (int)crypto_sslc_decrypt_init, (int)crypto_sslc_decrypt,
};

int D_007044B0[4] = {
    (int)crypto_sslc_digest_init, (int)crypto_sslc_digest_update, (int)crypto_sslc_digest_final, 0,
};

int D_007044C0[4] = {
    (int)crypto_sslc_dh_key_exch_init, (int)crypto_sslc_dh_key_exch_phase_1, (int)crypto_sslc_dh_key_exch_phase_2, 0,
};

int D_007044D0[4] = {
    (int)crypto_sslc_ecdh_key_exch_init, (int)crypto_sslc_ecdh_key_exch_phase_1,
    (int)crypto_sslc_ecdh_key_exch_phase_2, 0,
};

int D_007044E0[4] = {
    (int)crypto_sslc_null_cipher_encrypt_init, (int)crypto_sslc_null_cipher_encrypt,
    (int)crypto_sslc_null_cipher_decrypt_init, (int)crypto_sslc_null_cipher_decrypt,
};

int D_007044F0[4] = {
    (int)crypto_sslc_null_key_exch_init, (int)crypto_sslc_null_key_exch_phase_1,
    (int)crypto_sslc_null_key_exch_phase_2, 0,
};

int D_00704500[2] = {
    (int)crypto_sslc_random_seed, (int)crypto_sslc_random_gen_rand,
};

int D_00704508[4] = {
    (int)crypto_sslc_rsa_public_encrypt_init, (int)crypto_sslc_rsa_public_encrypt,
    (int)crypto_sslc_rsa_public_decrypt_init, (int)crypto_sslc_rsa_public_decrypt,
};

int D_00704518[4] = {
    (int)crypto_sslc_rsa_private_encrypt_init, (int)crypto_sslc_rsa_private_encrypt,
    (int)crypto_sslc_rsa_private_decrypt_init, (int)crypto_sslc_rsa_private_decrypt,
};
#else
int D_007154A0[4] = {
    (int)crypto_sslc_encrypt_init, (int)crypto_sslc_encrypt, (int)crypto_sslc_decrypt_init, (int)crypto_sslc_decrypt,
};

int D_007154B0[4] = {
    (int)crypto_sslc_digest_init, (int)crypto_sslc_digest_update, (int)crypto_sslc_digest_final, 0,
};

int D_007154C0[4] = {
    (int)crypto_sslc_dh_key_exch_init, (int)crypto_sslc_dh_key_exch_phase_1, (int)crypto_sslc_dh_key_exch_phase_2, 0,
};

int D_007154D0[4] = {
    (int)crypto_sslc_ecdh_key_exch_init, (int)crypto_sslc_ecdh_key_exch_phase_1,
    (int)crypto_sslc_ecdh_key_exch_phase_2, 0,
};

int D_007154E0[4] = {
    (int)crypto_sslc_null_cipher_encrypt_init, (int)crypto_sslc_null_cipher_encrypt,
    (int)crypto_sslc_null_cipher_decrypt_init, (int)crypto_sslc_null_cipher_decrypt,
};

int D_007154F0[4] = {
    (int)crypto_sslc_null_key_exch_init, (int)crypto_sslc_null_key_exch_phase_1,
    (int)crypto_sslc_null_key_exch_phase_2, 0,
};

int D_00715500[2] = {
    (int)crypto_sslc_random_seed, (int)crypto_sslc_random_gen_rand,
};

int D_00715508[4] = {
    (int)crypto_sslc_rsa_public_encrypt_init, (int)crypto_sslc_rsa_public_encrypt,
    (int)crypto_sslc_rsa_public_decrypt_init, (int)crypto_sslc_rsa_public_decrypt,
};

int D_00715518[4] = {
    (int)crypto_sslc_rsa_private_encrypt_init, (int)crypto_sslc_rsa_private_encrypt,
    (int)crypto_sslc_rsa_private_decrypt_init, (int)crypto_sslc_rsa_private_decrypt,
};

char D_00718528[32] = {
    -40, -55, 110, 0, 112, -55, 110, 0, -40, -52, 110, 0, -40, -51, 110, 0, -72, -49, 110, 0, 56, -46, 110, 0, -96,
    -48, 110, 0, 0, 0, 0, 0,
};
#endif

void *get_common_global(void) {
    return &D_00715528;
}

int crypto_sslc_ecdh_key_exch_init(void) {
    return 0;
}

int crypto_sslc_dh_set_info(void *ctx, int id) {
    return id == 1 ? 0 : 0x2722;
}

int crypto_sslc_null_key_exch_set_info(void *ctx, int id) {
    return id == 1 ? 0 : 0x2722;
}

int passwd_read_pw(void) {
    return 0;
}

void EVP_CIPHER_CTX_set_key_length(EVP_CTX *ctx, int len) {
    ctx->key_len = len;
}

long EVP_CIPHER_CTX_ex_long(EVP_CTX *ctx) {
    return ctx->ex_long;
}

void EVP_CIPHER_CTX_set_ex_long(EVP_CTX *ctx, long v) {
    ctx->ex_long = v;
}

int OP_CTX_set_function(OP_CTX *ctx, int (*f)()) {
    ctx->function = f;
    return 0;
}

int op_undef(void) {
    return 2;
}

void *PK_METH_dh(void) {
    return D_00718528;
}

void *R_time_get_func(void) {
    return time_func;
}

#ifdef VERSION_F2
#define D_007154A0 D_007044A0
#define D_007154B0 D_007044B0
#define D_007154C0 D_007044C0
#define D_007154D0 D_007044D0
#define D_007154E0 D_007044E0
#define D_007154F0 D_007044F0
#define D_00715500 D_00704500
#define D_00715508 D_00704508
#define D_00715518 D_00704518
#endif
extern int D_007154A0[];
extern int D_007154B0[];
extern int D_007154C0[];
extern int D_007154D0[];
extern int D_007154E0[];
extern int D_007154F0[];
extern int D_00715500[];
extern int D_00715508[];
extern int D_00715518[];
extern int BN_ME_METH_word[];
int EVP_des_cbc();
int EVP_des_ede3_cbc();
int EVP_md5_digest();
int EVP_sha1_digest();
int crypto_sslc_3des_ctx_init();
int crypto_sslc_cipher_ctx_final();
int crypto_sslc_cipher_get_info();
int crypto_sslc_cipher_set_info();
int crypto_sslc_des_ctx_init();
int crypto_sslc_dh_ctx_final();
int crypto_sslc_dh_ctx_init();
int crypto_sslc_dh_get_info();
int crypto_sslc_digest_ctx_final();
int crypto_sslc_digest_ctx_init();
int crypto_sslc_digest_get_info();
int crypto_sslc_digest_set_info();
int crypto_sslc_ecdh_ctx_final();
int crypto_sslc_ecdh_ctx_init();
int crypto_sslc_ecdh_get_info();
int crypto_sslc_ecdh_set_info();
int crypto_sslc_null_cipher_ctx_final();
int crypto_sslc_null_cipher_ctx_init();
int crypto_sslc_null_cipher_get_info();
int crypto_sslc_null_cipher_set_info();
int crypto_sslc_null_key_exch_ctx_final();
int crypto_sslc_null_key_exch_ctx_init();
int crypto_sslc_null_key_exch_get_info();
int crypto_sslc_random_ctx_final();
int crypto_sslc_random_ctx_init();
int crypto_sslc_random_get_info();
int crypto_sslc_random_set_info();
int crypto_sslc_rsa_ctx_final();
int crypto_sslc_rsa_ctx_init();
int crypto_sslc_rsa_get_info();
int crypto_sslc_rsa_set_info();

CommonGlobalData D_00715528 = {
    {
        0, 0, 0, (void *)BN_ME_METH_word,
        0, 0, (void *)"0123456789ABCDEF", 0,
        0, 0, 0, 0,
        0, 0, 0, (void *)"DES_CBC",
        (void *)0x0000000C, (void *)crypto_sslc_des_ctx_init,
        (void *)crypto_sslc_cipher_ctx_final, (void *)crypto_sslc_cipher_get_info,
        (void *)crypto_sslc_cipher_set_info, (void *)D_007154A0, 0, (void *)EVP_des_cbc,
        (void *)"3DES_CBC_EDE", (void *)0x0000000D,
        (void *)crypto_sslc_3des_ctx_init, (void *)crypto_sslc_cipher_ctx_final,
        (void *)crypto_sslc_cipher_get_info, (void *)crypto_sslc_cipher_set_info, (void *)D_007154A0, 0,
        (void *)EVP_des_ede3_cbc, (void *)"MD5", (void *)0x00000016, (void *)crypto_sslc_digest_ctx_init,
        (void *)crypto_sslc_digest_ctx_final, (void *)crypto_sslc_digest_get_info,
        (void *)crypto_sslc_digest_set_info, (void *)D_007154B0,
        0, (void *)EVP_md5_digest, (void *)"SHA1", (void *)0x00000015,
        (void *)crypto_sslc_digest_ctx_init, (void *)crypto_sslc_digest_ctx_final,
        (void *)crypto_sslc_digest_get_info, (void *)crypto_sslc_digest_set_info,
        (void *)D_007154B0, 0, (void *)EVP_sha1_digest, (void *)"DH",
        (void *)0x00000001, (void *)crypto_sslc_dh_ctx_init,
        (void *)crypto_sslc_dh_ctx_final, (void *)crypto_sslc_dh_get_info,
        (void *)crypto_sslc_dh_set_info, (void *)D_007154C0, (void *)0x00000002, 0,
        (void *)"ECDH", (void *)0x00000002, (void *)crypto_sslc_ecdh_ctx_init, (void *)crypto_sslc_ecdh_ctx_final,
        (void *)crypto_sslc_ecdh_get_info, (void *)crypto_sslc_ecdh_set_info, (void *)D_007154D0, (void *)0x00000002,
        0, (void *)"RSA (PUBLIC)", (void *)0x00000003, (void *)crypto_sslc_rsa_ctx_init,
        (void *)crypto_sslc_rsa_ctx_final, (void *)crypto_sslc_rsa_get_info,
        (void *)crypto_sslc_rsa_set_info, (void *)D_00715508,
        (void *)0x00000001, 0, (void *)"RSA (PRIVATE)", (void *)0x00000004,
        (void *)crypto_sslc_rsa_ctx_init, (void *)crypto_sslc_rsa_ctx_final,
        (void *)crypto_sslc_rsa_get_info, (void *)crypto_sslc_rsa_set_info,
        (void *)D_00715518, (void *)0x00000001, 0, (void *)"NULL Cipher",
        (void *)0x0000000A, (void *)crypto_sslc_null_cipher_ctx_init,
        (void *)crypto_sslc_null_cipher_ctx_final, (void *)crypto_sslc_null_cipher_get_info,
        (void *)crypto_sslc_null_cipher_set_info, (void *)D_007154E0, 0, 0,
        (void *)"NULL Key Exchange", 0,
        (void *)crypto_sslc_null_key_exch_ctx_init, (void *)crypto_sslc_null_key_exch_ctx_final,
        (void *)crypto_sslc_null_key_exch_get_info, (void *)crypto_sslc_null_key_exch_set_info, (void *)D_007154F0, 0,
        0, (void *)"RANDOM MD", (void *)0x0000001F, (void *)crypto_sslc_random_ctx_init,
        (void *)crypto_sslc_random_ctx_final, (void *)crypto_sslc_random_get_info,
        (void *)crypto_sslc_random_set_info, (void *)D_00715500,
        0, 0, 0, (void *)0x0000001F,
        (void *)0x0000003B, (void *)0x0000005A, (void *)0x00000078, (void *)0x00000097,
        (void *)0x000000B5, (void *)0x000000D4, (void *)0x000000F3, (void *)0x00000111,
        (void *)0x00000130, (void *)0x0000014E, (void *)0x0000016D, 0,
        (void *)0x0000001F, (void *)0x0000003C, (void *)0x0000005B, (void *)0x00000079,
        (void *)0x00000098, (void *)0x000000B6, (void *)0x000000D5, (void *)0x000000F4,
        (void *)0x00000112, (void *)0x00000131, (void *)0x0000014F, (void *)0x0000016E,
        0, 0, 0, 0,
    },
    {
        {
            0x02080800UL, 0x00080000UL, 0x02000002UL, 0x02080802UL,
            0x02000000UL, 0x00080802UL, 0x00080002UL, 0x02000002UL,
            0x00080802UL, 0x02080800UL, 0x02080000UL, 0x00000802UL,
            0x02000802UL, 0x02000000UL, 0x00000000UL, 0x00080002UL,
            0x00080000UL, 0x00000002UL, 0x02000800UL, 0x00080800UL,
            0x02080802UL, 0x02080000UL, 0x00000802UL, 0x02000800UL,
            0x00000002UL, 0x00000800UL, 0x00080800UL, 0x02080002UL,
            0x00000800UL, 0x02000802UL, 0x02080002UL, 0x00000000UL,
            0x00000000UL, 0x02080802UL, 0x02000800UL, 0x00080002UL,
            0x02080800UL, 0x00080000UL, 0x00000802UL, 0x02000800UL,
            0x02080002UL, 0x00000800UL, 0x00080800UL, 0x02000002UL,
            0x00080802UL, 0x00000002UL, 0x02000002UL, 0x02080000UL,
            0x02080802UL, 0x00080800UL, 0x02080000UL, 0x02000802UL,
            0x02000000UL, 0x00000802UL, 0x00080002UL, 0x00000000UL,
            0x00080000UL, 0x02000000UL, 0x02000802UL, 0x02080800UL,
            0x00000002UL, 0x02080002UL, 0x00000800UL, 0x00080802UL,
        },
        {
            0x40108010UL, 0x00000000UL, 0x00108000UL, 0x40100000UL,
            0x40000010UL, 0x00008010UL, 0x40008000UL, 0x00108000UL,
            0x00008000UL, 0x40100010UL, 0x00000010UL, 0x40008000UL,
            0x00100010UL, 0x40108000UL, 0x40100000UL, 0x00000010UL,
            0x00100000UL, 0x40008010UL, 0x40100010UL, 0x00008000UL,
            0x00108010UL, 0x40000000UL, 0x00000000UL, 0x00100010UL,
            0x40008010UL, 0x00108010UL, 0x40108000UL, 0x40000010UL,
            0x40000000UL, 0x00100000UL, 0x00008010UL, 0x40108010UL,
            0x00100010UL, 0x40108000UL, 0x40008000UL, 0x00108010UL,
            0x40108010UL, 0x00100010UL, 0x40000010UL, 0x00000000UL,
            0x40000000UL, 0x00008010UL, 0x00100000UL, 0x40100010UL,
            0x00008000UL, 0x40000000UL, 0x00108010UL, 0x40008010UL,
            0x40108000UL, 0x00008000UL, 0x00000000UL, 0x40000010UL,
            0x00000010UL, 0x40108010UL, 0x00108000UL, 0x40100000UL,
            0x40100010UL, 0x00100000UL, 0x00008010UL, 0x40008000UL,
            0x40008010UL, 0x00000010UL, 0x40100000UL, 0x00108000UL,
        },
        {
            0x04000001UL, 0x04040100UL, 0x00000100UL, 0x04000101UL,
            0x00040001UL, 0x04000000UL, 0x04000101UL, 0x00040100UL,
            0x04000100UL, 0x00040000UL, 0x04040000UL, 0x00000001UL,
            0x04040101UL, 0x00000101UL, 0x00000001UL, 0x04040001UL,
            0x00000000UL, 0x00040001UL, 0x04040100UL, 0x00000100UL,
            0x00000101UL, 0x04040101UL, 0x00040000UL, 0x04000001UL,
            0x04040001UL, 0x04000100UL, 0x00040101UL, 0x04040000UL,
            0x00040100UL, 0x00000000UL, 0x04000000UL, 0x00040101UL,
            0x04040100UL, 0x00000100UL, 0x00000001UL, 0x00040000UL,
            0x00000101UL, 0x00040001UL, 0x04040000UL, 0x04000101UL,
            0x00000000UL, 0x04040100UL, 0x00040100UL, 0x04040001UL,
            0x00040001UL, 0x04000000UL, 0x04040101UL, 0x00000001UL,
            0x00040101UL, 0x04000001UL, 0x04000000UL, 0x04040101UL,
            0x00040000UL, 0x04000100UL, 0x04000101UL, 0x00040100UL,
            0x04000100UL, 0x00000000UL, 0x04040001UL, 0x00000101UL,
            0x04000001UL, 0x00040101UL, 0x00000100UL, 0x04040000UL,
        },
        {
            0x00401008UL, 0x10001000UL, 0x00000008UL, 0x10401008UL,
            0x00000000UL, 0x10400000UL, 0x10001008UL, 0x00400008UL,
            0x10401000UL, 0x10000008UL, 0x10000000UL, 0x00001008UL,
            0x10000008UL, 0x00401008UL, 0x00400000UL, 0x10000000UL,
            0x10400008UL, 0x00401000UL, 0x00001000UL, 0x00000008UL,
            0x00401000UL, 0x10001008UL, 0x10400000UL, 0x00001000UL,
            0x00001008UL, 0x00000000UL, 0x00400008UL, 0x10401000UL,
            0x10001000UL, 0x10400008UL, 0x10401008UL, 0x00400000UL,
            0x10400008UL, 0x00001008UL, 0x00400000UL, 0x10000008UL,
            0x00401000UL, 0x10001000UL, 0x00000008UL, 0x10400000UL,
            0x10001008UL, 0x00000000UL, 0x00001000UL, 0x00400008UL,
            0x00000000UL, 0x10400008UL, 0x10401000UL, 0x00001000UL,
            0x10000000UL, 0x10401008UL, 0x00401008UL, 0x00400000UL,
            0x10401008UL, 0x00000008UL, 0x10001000UL, 0x00401008UL,
            0x00400008UL, 0x00401000UL, 0x10400000UL, 0x10001008UL,
            0x00001008UL, 0x10000000UL, 0x10000008UL, 0x10401000UL,
        },
        {
            0x08000000UL, 0x00010000UL, 0x00000400UL, 0x08010420UL,
            0x08010020UL, 0x08000400UL, 0x00010420UL, 0x08010000UL,
            0x00010000UL, 0x00000020UL, 0x08000020UL, 0x00010400UL,
            0x08000420UL, 0x08010020UL, 0x08010400UL, 0x00000000UL,
            0x00010400UL, 0x08000000UL, 0x00010020UL, 0x00000420UL,
            0x08000400UL, 0x00010420UL, 0x00000000UL, 0x08000020UL,
            0x00000020UL, 0x08000420UL, 0x08010420UL, 0x00010020UL,
            0x08010000UL, 0x00000400UL, 0x00000420UL, 0x08010400UL,
            0x08010400UL, 0x08000420UL, 0x00010020UL, 0x08010000UL,
            0x00010000UL, 0x00000020UL, 0x08000020UL, 0x08000400UL,
            0x08000000UL, 0x00010400UL, 0x08010420UL, 0x00000000UL,
            0x00010420UL, 0x08000000UL, 0x00000400UL, 0x00010020UL,
            0x08000420UL, 0x00000400UL, 0x00000000UL, 0x08010420UL,
            0x08010020UL, 0x08010400UL, 0x00000420UL, 0x00010000UL,
            0x00010400UL, 0x08010020UL, 0x08000400UL, 0x00000420UL,
            0x00000020UL, 0x00010420UL, 0x08010000UL, 0x08000020UL,
        },
        {
            0x80000040UL, 0x00200040UL, 0x00000000UL, 0x80202000UL,
            0x00200040UL, 0x00002000UL, 0x80002040UL, 0x00200000UL,
            0x00002040UL, 0x80202040UL, 0x00202000UL, 0x80000000UL,
            0x80002000UL, 0x80000040UL, 0x80200000UL, 0x00202040UL,
            0x00200000UL, 0x80002040UL, 0x80200040UL, 0x00000000UL,
            0x00002000UL, 0x00000040UL, 0x80202000UL, 0x80200040UL,
            0x80202040UL, 0x80200000UL, 0x80000000UL, 0x00002040UL,
            0x00000040UL, 0x00202000UL, 0x00202040UL, 0x80002000UL,
            0x00002040UL, 0x80000000UL, 0x80002000UL, 0x00202040UL,
            0x80202000UL, 0x00200040UL, 0x00000000UL, 0x80002000UL,
            0x80000000UL, 0x00002000UL, 0x80200040UL, 0x00200000UL,
            0x00200040UL, 0x80202040UL, 0x00202000UL, 0x00000040UL,
            0x80202040UL, 0x00202000UL, 0x00200000UL, 0x80002040UL,
            0x80000040UL, 0x80200000UL, 0x00202040UL, 0x00000000UL,
            0x00002000UL, 0x80000040UL, 0x80002040UL, 0x80202000UL,
            0x80200000UL, 0x00002040UL, 0x00000040UL, 0x80200040UL,
        },
        {
            0x00004000UL, 0x00000200UL, 0x01000200UL, 0x01000004UL,
            0x01004204UL, 0x00004004UL, 0x00004200UL, 0x00000000UL,
            0x01000000UL, 0x01000204UL, 0x00000204UL, 0x01004000UL,
            0x00000004UL, 0x01004200UL, 0x01004000UL, 0x00000204UL,
            0x01000204UL, 0x00004000UL, 0x00004004UL, 0x01004204UL,
            0x00000000UL, 0x01000200UL, 0x01000004UL, 0x00004200UL,
            0x01004004UL, 0x00004204UL, 0x01004200UL, 0x00000004UL,
            0x00004204UL, 0x01004004UL, 0x00000200UL, 0x01000000UL,
            0x00004204UL, 0x01004000UL, 0x01004004UL, 0x00000204UL,
            0x00004000UL, 0x00000200UL, 0x01000000UL, 0x01004004UL,
            0x01000204UL, 0x00004204UL, 0x00004200UL, 0x00000000UL,
            0x00000200UL, 0x01000004UL, 0x00000004UL, 0x01000200UL,
            0x00000000UL, 0x01000204UL, 0x01000200UL, 0x00004200UL,
            0x00000204UL, 0x00004000UL, 0x01004204UL, 0x01000000UL,
            0x01004200UL, 0x00000004UL, 0x00004004UL, 0x01004204UL,
            0x01000004UL, 0x01004200UL, 0x01004000UL, 0x00004004UL,
        },
        {
            0x20800080UL, 0x20820000UL, 0x00020080UL, 0x00000000UL,
            0x20020000UL, 0x00800080UL, 0x20800000UL, 0x20820080UL,
            0x00000080UL, 0x20000000UL, 0x00820000UL, 0x00020080UL,
            0x00820080UL, 0x20020080UL, 0x20000080UL, 0x20800000UL,
            0x00020000UL, 0x00820080UL, 0x00800080UL, 0x20020000UL,
            0x20820080UL, 0x20000080UL, 0x00000000UL, 0x00820000UL,
            0x20000000UL, 0x00800000UL, 0x20020080UL, 0x20800080UL,
            0x00800000UL, 0x00020000UL, 0x20820000UL, 0x00000080UL,
            0x00800000UL, 0x00020000UL, 0x20000080UL, 0x20820080UL,
            0x00020080UL, 0x20000000UL, 0x00000000UL, 0x00820000UL,
            0x20800080UL, 0x20020080UL, 0x20020000UL, 0x00800080UL,
            0x20820000UL, 0x00000080UL, 0x00800080UL, 0x20020000UL,
            0x20820080UL, 0x00800000UL, 0x20800000UL, 0x20000080UL,
            0x00820000UL, 0x00020080UL, 0x20020080UL, 0x20800000UL,
            0x00000080UL, 0x20820000UL, 0x00820080UL, 0x00000000UL,
            0x20000000UL, 0x20800080UL, 0x00020000UL, 0x00820080UL,
        },
    },
    { 0xC, 0x20, 0x34, 0x48, 0x5C, 0x0 },
};
