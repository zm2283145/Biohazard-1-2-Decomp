// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDD148.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_ENTRY_get_oid_buf: prints the identifier of a name entry into a buffer; null when it cannot. */

#include "http/types_5.h"

typedef struct {
    u8 reserved00[4];
    void *object;
} NameEntry;

extern s32 i2t_ASN1_OBJECT_ex(char *dest, s32 size, void *object);

// src: PES6 src/overlays/https/func_00BDD148.c func_00BDD148
char *X509_NAME_ENTRY_get_oid_buf(NameEntry *entry, char *dest, s32 size) {
    dest[0] = 0;
    return i2t_ASN1_OBJECT_ex(dest, size, entry->object) > 0 ? dest : 0;
}
