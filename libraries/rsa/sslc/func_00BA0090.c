// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA0090.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_ENTRY_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0090.c. */

#include "http/m2c.h"

/* a name entry, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 object;
    /* 0x08 */ s32 value;
} NameEntry;

M2C_UNK ASN1_OBJECT_free(s32);

M2C_UNK ASN1_STRING_free(s32);

M2C_UNK R_free(void *);

// src: PES6 src/overlays/https/func_00BA0090.c func_00BA0090
void X509_NAME_ENTRY_free(void *entry) {
    if (entry != NULL) {
        ASN1_OBJECT_free(((NameEntry *)entry)->object);
        ASN1_STRING_free(((NameEntry *)entry)->value);
        R_free(entry);
    }
}
