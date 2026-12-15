// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC678.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_NAME_ENTRY_get_info: reads one name entry through provider slot 26 and hands back the type, bytes and
   length of its object and value; each output may be null. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/certificate_entry.h"

extern RcomApiFunction D_0072049C[];

// src: PES6 src/overlays/https/func_00BAC678.c func_00BAC678
s32 SSLCERT_NAME_ENTRY_get_info(X509_NAME_ENTRY *entry, s32 *objectType, const u8 **objectData, s64 *objectLength,
                                s32 *valueType, const u8 **valueData, s64 *valueLength) {
    typedef s32 (*ReadEntry)(X509_NAME_ENTRY *, RcomEntryField *, RcomEntryField *);
    ReadEntry readEntry = (ReadEntry)D_0072049C[0];
    RcomEntryField object, value;
    s32 status;

    if (!readEntry) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7b);
        return 0;
    }
    status = readEntry(entry, &object, &value);
    if (status == 1) {
        if (objectType) {
            *objectType = object.type;
        }
        if (objectData) {
            *objectData = object.data;
        }
        if (objectLength) {
            *objectLength = object.length;
        }
        if (valueType) {
            *valueType = value.type;
        }
        if (valueData) {
            *valueData = value.data;
        }
        if (valueLength) {
            *valueLength = value.length;
        }
    }
    return status;
}
