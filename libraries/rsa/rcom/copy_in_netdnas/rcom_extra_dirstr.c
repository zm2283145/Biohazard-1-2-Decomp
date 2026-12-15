// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > rcom_extra_dirstr.c */
/* netdnas: the BER and DER handlers of the ASN.1 DirectoryString choice, from the RSA RCOM library (the bodies are the
   library's own). The four type names the handlers copy into the error field are the strings of the overlay's data, so
   they are named by address here rather than written as literals. */

#define BERDecodeDirectoryString func_007181B8
#define DEREncodeDirectoryString func_007182D0
#define ASN_AddElement func_00716500

#ifdef VERSION_F2
/* File 2's lists name this routine after File 2's address. */
#define T_malloc func_00714330
#define T_strlen func_007143E8
#endif

#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"

extern char D_00779A30[]; /* "universalString" */
extern char D_00779A40[]; /* "bmpString" */
extern char D_00779A50[]; /* "printableString" */
extern char D_00779A60[]; /* "t61String" */

/* {tag, count, data}: count is in code units, not bytes */
typedef struct DerStringIn {
    unsigned int tag;
    unsigned int count;
    void *data;
} DerStringIn;

/* The decoding half: from the tag, contents and byte length of the element to {tag, count, data}. 2184 for a tag that
   is not allowed or a length that is not a multiple of the unit; the second also sends the type's name to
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
            def = D_00779A30;
            status = 2184;
        } else {
            out->count = item->len / 4;
            out->data = item->data;
        }
        break;
    case 30:
        if (item->len & 1) {
            def = D_00779A40;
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
            def = D_00779A50;
            break;
        case 20:
            def = D_00779A60;
            break;
        case 28:
            def = D_00779A30;
            break;
        case 30:
            def = D_00779A40;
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
