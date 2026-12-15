// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 ONLY | libraries > rsa > sslc > copy in netdnas > func_00B9E310_f1.c */
/* netdnas (File 1): writes an ASN.1 object identifier as text: its long or short name when it is a known object,
   otherwise the dotted numbers. Returns the length of the text. RCOM 1.1.0, the crypto library under the overlay's
   SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E310.c. */
#include "http/ssleay_091b_types.h"

extern int sprintf(char *to, const char *format, ...);
extern size_t strlen(const char *text);
extern char *strncpy(char *to, const char *from, size_t length);
extern char *func_006E8210(int nid);                                         /* likely OBJ_nid2sn */
extern char *func_006E82C8(int nid);                                         /* likely OBJ_nid2ln */
extern int func_006E8388(ASN1_OBJECT *o);                                    /* likely OBJ_obj2nid */
extern char D_007753B8[];                                                    /* "%d.%ld" */
extern char D_007753C0[];                                                    /* ".%ld" */

/* likely: i2t_ASN1_OBJECT (high; SSLeay's a_object.c function: long name, else short name, else the base-128 arcs as
   dotted text) */
// src: PES6 src/overlays/https/func_00B9E310.c func_00B9E310
int func_006CEE80(char *buf, int buf_len, ASN1_OBJECT *a) {
    int i;
    int idx = 0;
    int n = 0;
    int len;
    int nid;
    unsigned long l;
    unsigned char *p;
    char *s;
    char tbuf[40];
    if (buf_len <= 0) {
        return 0;
    }
    if ((a == 0) || (a->data == 0)) {
        buf[0] = '\0';
        return 0;
    }
    nid = func_006E8388(a);
    if (nid == 0) {
        len = a->length;
        p = a->data;
        idx = 0;
        l = 0;
        while (idx < a->length) {
            l |= p[idx] & 0x7f;
            if (!(p[idx] & 0x80)) {
                break;
            }
            l <<= 7L;
            idx++;
        }

        idx++;
        i = (int)(l / 40);
        if (i > 2) {
            i = 2;
        }
        l -= (long)(i * 40);
        sprintf(tbuf, D_007753B8 /* "%d.%ld" */, i, l);
        i = strlen(tbuf);
        strncpy(buf, tbuf, buf_len);
        buf_len -= i;
        buf += i;
        n += i;
        l = 0;
        for (; idx < len; idx++) {
            l |= p[idx] & 0x7f;
            if (!(p[idx] & 0x80)) {
                sprintf(tbuf, D_007753C0 /* ".%ld" */, l);
                i = strlen(tbuf);
                if (buf_len > 0) {
                    strncpy(buf, tbuf, buf_len);
                }
                buf_len -= i;
                buf += i;
                n += i;
                l = 0;
            }
            l <<= 7L;
        }

    } else {
        s = (char *)func_006E82C8(nid);
        if (s == 0) {
            s = (char *)func_006E8210(nid);
        }
        strncpy(buf, s, buf_len);
        n = strlen(s);
    }
    buf[buf_len - 1] = '\0';
    return n;
}
