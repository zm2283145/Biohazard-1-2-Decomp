// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDFD38.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_ENTRY_set_object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFD38.c. */

#include "http/m2c.h"

/* a name entry, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 object;
} NameEntry;

extern void ERR_put_error(s32, s32, s32, s32, s32);

M2C_UNK ASN1_OBJECT_free(s32);

s32 OBJ_dup(s32);

// src: PES6 src/overlays/https/func_00BDFD38.c func_00BDFD38
s32 X509_NAME_ENTRY_set_object(void *entry, s32 object) {
    s32 copy;

    if ((entry == NULL) || (object == 0)) {
        ERR_put_error(0xB, 0xE5, 0x23, 0, 0);
        return 0;
    }
    ASN1_OBJECT_free(((NameEntry *)entry)->object);
    copy = OBJ_dup(object);
    ((NameEntry *)entry)->object = copy;
    return copy != 0;
}
