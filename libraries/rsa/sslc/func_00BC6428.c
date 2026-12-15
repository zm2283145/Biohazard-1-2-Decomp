// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BC6428.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   md_ctrl: the digest random generator's control call: clone, release, reseed count and reseed from the system
   clock. */

/* the shared headers below still use these donor placeholders */
#define D_00C3F240 md_rand_sha1
#define func_00BB4858 EVP_MD_CTX_new
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC6278 md_seed
#include "http/byte_generator.h"
#include "http/hmac_state.h"

extern void *R_malloc(u32 size);

extern void R_free(void *block);

extern s64 sceGetTime(void);

extern enum {
    BYTE_SOURCE_CLONE = 1,
    BYTE_SOURCE_RELEASE = 2,
    BYTE_SOURCE_GET_RESEED_COUNT = 3,
    BYTE_SOURCE_RESEED = 16
};

// src: PES6 src/overlays/https/func_00BC6428.c func_00BC6428
s32 md_ctrl(HttpsByteSource *source, s32 operation, void *argument) {
    PalRandomState *state;
    switch (operation) {
    case BYTE_SOURCE_CLONE: {
        PalRandomState *copy, *original;
        if (!source) {
            source = &md_rand_sha1;
        }
        copy = R_malloc(sizeof(*copy));
        if (!copy) {
            return 1;
        }
        original = source->state;
        copy->secondarySeed = original->secondarySeed;
        __builtin_memcpy(copy->seed, original->seed, sizeof(copy->seed));
        copy->reseeds = original->reseeds;
        copy->counter = 0;
        copy->method = original->method;
        copy->digest = EVP_MD_CTX_new();
        copy->flags = 1;
        ((HttpsByteSource *)argument)->state = copy;
        return 0;
    }
    case BYTE_SOURCE_RELEASE:
        if (!source) {
            source = &md_rand_sha1;
        }
        state = source->state;
        if (state) {
            if (state->digest) {
                EVP_MD_CTX_free(state->digest);
                state->digest = 0;
            }
            if (state->flags & 1) {
                R_free(source->state);
            }
        }
        return 0;
    case BYTE_SOURCE_GET_RESEED_COUNT:
        state = source->state;
        if (argument) {
            *(s64 *)argument = state->reseeds;
            return 0;
        }
        break;
    case BYTE_SOURCE_RESEED: {
        s64 value;
        state = source->state;
        value = sceGetTime();
        md_seed(source, &value, sizeof(value));
        state->reseeds++;
        return 0;
    }
    }
    return 0;
}
