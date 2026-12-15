// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BAB640.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: sslcert_name_entry_get_info.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB640.c. */

#include "http/m2c.h"

/* a name entry and what its object and value hold, and the two descriptions this fills */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 length;
    /* 0x08 */ s32 data;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} EntryPart;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ EntryPart *object;
    /* 0x08 */ EntryPart *value;
} Entry;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s64 length;
    /* 0x10 */ s32 data;
} EntryInfo;

// src: PES6 src/overlays/https/func_00BAB640.c func_00BAB640
s32 sslcert_name_entry_get_info(void *entry, void *objectInfo, void *valueInfo) {
    s32 found;

    found = 0;
    if (objectInfo != NULL) {
        found = 1;
        ((EntryInfo *)objectInfo)->type = 6;
        ((EntryInfo *)objectInfo)->data = (s32)((Entry *)entry)->object->unk_10;
        ((EntryInfo *)objectInfo)->length = (s64)((Entry *)entry)->object->unk_0C;
    }
    if (valueInfo != NULL) {
        found = 1;
        ((EntryInfo *)valueInfo)->type = (s32)((Entry *)entry)->value->length;
        ((EntryInfo *)valueInfo)->data = (s32)((Entry *)entry)->value->data;
        ((EntryInfo *)valueInfo)->length = (s64)(u32)((Entry *)entry)->value->unk_00;
    }
    return found;
}
