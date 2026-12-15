// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > cert_setup_sslcert_get_serialnumber_helper.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert_setup.c).
   The provider's readers of a certificate's serial number, validity times and DER name. */

#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/asn1/asn1.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/crypto/x509/x509.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_get_serialNumber_helper
int sslcert_get_serialNumber_info(cert, out)
X509 *cert;
sslcert_info *out;
{
    int ret;
    ASN1_STRING *value;

    ret = 0;
    value = (ASN1_STRING *)X509_get_serialNumber(cert);
    if (value != 0 && out != 0) {
        out->len = (unsigned int)value->length;
        out->data = value->data;
        out->type = value->type;
        ret = 1;
    }
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_get_notAfter_helper
int sslcert_get_notAfter_info(cert, out)
X509 *cert;
sslcert_info *out;
{
    int ret;
    ASN1_STRING *value;

    ret = 0;
    value = (ASN1_STRING *)X509_get_notAfter(cert);
    if (value != 0 && out != 0) {
        out->len = (unsigned int)value->length;
        out->data = value->data;
        out->type = value->type;
        ret = 1;
    }
    return ret;
}

// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_get_notBefore_helper
int sslcert_get_notBefore_info(cert, out)
X509 *cert;
sslcert_info *out;
{
    int ret;
    ASN1_STRING *value;

    ret = 0;
    value = (ASN1_STRING *)X509_get_notBefore(cert);
    if (value != 0 && out != 0) {
        out->len = (unsigned int)value->length;
        out->data = value->data;
        out->type = value->type;
        ret = 1;
    }
    return ret;
}

/* Case 23: the length (i2d_X509_NAME) and the DER bytes of an X509_NAME, type 45. */
// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_name_get_info_helper
int sslcert_name_get_info(name, out) void *name;
sslcert_info *out;
{
    int ret;
    X509_NAME *nm;

    ret = 0;
    nm = (X509_NAME *)name;
    if (i2d_X509_NAME(nm, 0) > 0 && out != 0 && nm->bytes != 0) {
        out->len = nm->bytes->length;
        out->data = nm->bytes->data;
        out->type = 45;
        ret = 1;
    }
    return ret;
}
