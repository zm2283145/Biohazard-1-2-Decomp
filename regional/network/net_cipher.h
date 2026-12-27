/* The US and PAL network library: Blowfish encryption and SHA-1 hashing. */
#ifndef REGIONAL_NETWORK_NET_CIPHER_H
#define REGIONAL_NETWORK_NET_CIPHER_H

#include "regional/network/net_buffer.h"

#define BLOWFISH_ROUNDS 16

typedef struct Blowfish {
    u32 p[BLOWFISH_ROUNDS + 2];
    u32 s[4][256];
} Blowfish;

typedef struct Sha1 {
    u32 state[5];
    u32 bitsHigh;
    u32 bitsLow;
    u32 size;
    u32 padded;
    union {
        u32 words[80];
        u8 bytes[320];
    } block;
} Sha1;

#define SHA1_DIGEST_SIZE 20

void Blowfish_Encrypt(Blowfish *cipher, u32 *left, u32 *right);
void Blowfish_Decrypt(Blowfish *cipher, u32 *left, u32 *right);
void Blowfish_SetKey(Blowfish *cipher, u8 *key, s32 size);
void *Net_DecryptInPlace(void *data, void *key, s32 size, s32 keySize, s32 unused);
s32 Net_Encrypt(void *to, void *from, s32 size, void *key, s32 keySize);
void Sha1_Start(Sha1 *sha);
s32 Sha1_Block(Sha1 *sha, u8 **data, u32 *size, s32 last);
void Sha1_Add(Sha1 *sha, void *data, u32 size);
void Sha1_Finish(void *digest, Sha1 *sha);
void Net_DecryptWithHash(void *data, u32 size, void *first, u32 firstSize, void *second, u32 secondSize);

#endif
