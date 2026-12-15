// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_dirstr_f2.c */
/* insdnas: the BER and DER handlers of the ASN.1 DirectoryString choice and the DER encoders of the BIT STRING, from
   the RSA RCOM library (the bodies are the library's own; netdnas builds the same code). The four type names the
   DirectoryString handlers copy into the error field are strings of the overlay's data, named by address. */

#define BERDecodeDirectoryString func_006B8B90
#define DEREncodeDirectoryString func_006B8CA8
#define DEREncodeNamedBitString func_006B82B8
#define DEREncodeBitString func_006B8488
#define ASN_AddElement func_006B6ED8
#define T_strlen func_006C8E80
#define T_free func_006C8E58

#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"

extern char D_006E0340[]; /* "universalString" */
extern char D_006E0350[]; /* "bmpString" */
extern char D_006E0360[]; /* "printableString" */
extern char D_006E0370[]; /* "t61String" */

/* {tag, count, data}: count is in code units, not bytes */
typedef struct DerStringIn {
    unsigned int tag;
    unsigned int count;
    void *data;
} DerStringIn;

/* The decoding half: from the tag, contents and byte length of the element to {tag, count, data}. 2184 for a tag
   that is not allowed or a length that is not a multiple of the unit; the name of the type then also goes to
   decodeFieldName. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeDirectoryString
int BERDecodeDirectoryString(BER_ELEMENT *item, DerStringIn *out)
{
    char *def;
    int status;
    int tag;

    def = 0;
    status = 0;
    tag = item->tag;
    out->tag = tag;

    switch (tag) {
    case 19:
        out->count = item->len;
        out->data = item->data;
        break;
    case 20:
        out->count = item->len;
        out->data = item->data;
        break;
    case 28:
        if (item->len & 3) {
            def = D_006E0340;
            status = 2184;
        } else {
            out->count = item->len / 4;
            out->data = item->data;
        }
        break;
    case 30:
        if (item->len & 1) {
            def = D_006E0350;
            status = 2184;
        } else {
            out->count = item->len / 2;
            out->data = item->data;
        }
        break;
    default:
        status = 2184;
        break;
    }

    if (def != 0) {
        unsigned int len = T_strlen(def);
        char *buf = T_malloc(len + 1);
        item->decodeFieldName = buf;
        if (buf != 0)
            T_memcpy(buf, def, len + 1);
    }

    return status;
}

/* The encoding half: nothing is emitted when `in` is 0, its tag differs or its data is 0. The length is count * 4 for
   UniversalString (28), count * 2 for BMPString (30), count for the others. When ASN_AddElement fails, the name of the
   type goes to encodeFieldName; the status is ASN_AddElement's. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeDirectoryString
int DEREncodeDirectoryString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerStringIn *in)
{
    unsigned int len;
    int status;

    status = 0;
    if (in != 0 && tag == in->tag && in->data != 0) {
        switch (tag) {
        case 28:
            len = in->count * 4;
            break;
        case 30:
            len = in->count * 2;
            break;
        default:
            len = in->count;
            break;
        }
        status = ASN_AddElement(ctx, tag, tagBytes, in->data, len);
    }

    if (status != 0) {
        char *def;

        switch (tag) {
        case 19:
            def = D_006E0360;
            break;
        case 20:
            def = D_006E0370;
            break;
        case 28:
            def = D_006E0340;
            break;
        case 30:
            def = D_006E0350;
            break;
        default:
            def = 0;
            break;
        }
        if (def != 0) {
            char *buf;

            len = T_strlen(def) + 1;
            buf = T_malloc(len);
            ((AsnEncodeCtx *)ctx)->encodeFieldName = buf;
            if (buf != 0)
                T_memcpy(buf, def, len);
        }
    }

    return status;
}

/* As DEREncodeBitString, but first trims the trailing zero bits (a named bit string drops the bits after the last 1),
   updating the length and the unused count. An all-zero string becomes one content byte 0, without the unused-count
   byte. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeNamedBitString
int DEREncodeNamedBitString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerBitStringIn *in)
{
    unsigned char unused;
    unsigned char last;
    unsigned int len;
    int status;

    unused = in->unused;
    if (in->unused != 0) {
        if (unused >= 8 || in->len == 0)
            return BER_ERR_DATA;
    }
    len = in->len;
    for (;;) {
        if (len == 0)
            goto short_zero;
        if ((in->data[len - 1] >> unused) & 1)
            break;
        unused = unused + 1;
        if (unused == 8) {
            unused = 0;
            len = len - 1;
        }
    }
    if (len != 0)
        goto emit;
short_zero:
    unused = 0;
    len = 1;
    return ASN_AddElement(ctx, tag, tagBytes, &unused, len);
emit:
    status = ASN_AddElement(ctx, tag | 0x800, tagBytes, &unused, 1);
    if (status != 0)
        return status;
    if (unused == 0)
        goto plain_full;
    if (len >= 2) {
        status = ASN_AddElement(ctx, tag | 0x800, tagBytes, in->data, len - 1);
        if (status != 0)
            return status;
    }
    last = in->data[len - 1] & -(1 << unused);
    return ASN_AddElement(ctx, tag, tagBytes, &last, 1);
plain_full:
    return ASN_AddElement(ctx, tag, tagBytes, in->data, len);
}

/* Encodes a BIT STRING: the unused-bit count first, then the bytes, the last one with its unused bits cleared. 2052
   when the count is 8 or more, or is not 0 for an empty string. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeBitString
int DEREncodeBitString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerBitStringIn *in)
{
    unsigned char unused;
    unsigned char last;
    int status;

    unused = in->unused;
    if (in->unused != 0) {
        if (unused >= 8 || in->len == 0)
            return BER_ERR_DATA;
    }
    status = ASN_AddElement(ctx, tag | 0x800, tagBytes, &unused, 1);
    if (status != 0)
        return status;
    if (unused == 0)
        goto simple;
    if (in->len >= 2) {
        status = ASN_AddElement(ctx, tag | 0x800, tagBytes, in->data, in->len - 1);
        if (status != 0)
            return status;
    }
    last = in->data[in->len - 1] & -(1 << unused);
    return ASN_AddElement(ctx, tag, tagBytes, &last, 1);
simple:
    return ASN_AddElement(ctx, tag, tagBytes, in->data, in->len);
}
