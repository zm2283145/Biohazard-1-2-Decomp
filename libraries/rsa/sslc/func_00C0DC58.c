// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00C0DC58.c */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps) over SSL-C.
   verify_subject_name: checks the certificate's commonName against the expected host name. */

/* the shared headers below still use these donor placeholders */
#define func_00BAC5E8 SSLCERT_NAME_get_entry_count
#define func_00BAC630 SSLCERT_NAME_get_entry
#define func_00BAC678 SSLCERT_NAME_ENTRY_get_info
#define func_00BACFD0 SSLCERT_OID_to_string
#define func_00BDCB90 X509_get_subject_name
#include "http/certificate_entry.h"

extern s32 strcmp(const char *left, const char *right);

const char D_0071AFE8[] = "<UNKNOWN>";

const char D_0071AFF8[] = "commonName";

/* @bug: the name is compared with strcmp, ignoring its stored length, so a name with an embedded zero byte matches
   its prefix. */
// src: PES6 src/overlays/https/func_00C0DC58.c func_00C0DC58
s32 verify_subject_name(const char *expected, X509 *certificate) {
    const u8 *oid;
    s64 oidLength;
    s32 valueType;
    const u8 *value;
    s64 valueLength;
    s32 i, count, status = 0;
    X509_NAME *name = X509_get_subject_name(certificate);
    count = SSLCERT_NAME_get_entry_count(name);
    for (i = 0; i < count; ++i) {
        X509_NAME_ENTRY *entry = SSLCERT_NAME_get_entry(name, i);
        if (SSLCERT_NAME_ENTRY_get_info(entry, 0, &oid, &oidLength, &valueType, &value, &valueLength)) {
            const char *attribute = SSLCERT_OID_to_string(oid, oidLength, 0);
            if (!attribute) {
                attribute = D_0071AFE8 /* "<UNKNOWN>" */;
            }
            if (!strcmp(attribute, D_0071AFF8 /* "commonName" */)) {
                break;
            }
        }
    }
    if (i == count) {
        status = -1;
    } else if (strcmp((const char *)value, expected)) {
        status = -1;
    }
    return status;
}
