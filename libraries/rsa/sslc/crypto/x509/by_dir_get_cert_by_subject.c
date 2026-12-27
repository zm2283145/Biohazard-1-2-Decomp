// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > x509 > by_dir_get_cert_by_subject.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (by_dir.c).
   get_cert_by_subject: the directory lookup, loading files named after the subject's hash until the certificate
   appears in the store. */

/* crypto/x509/by_dir.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */

/* the donor headers' and sources' names for these */
#define stat stat_glue
#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/lhash/lhash.h"
#include "nethttp/sslc-2.1.0/crypto/x509/x509.h"

typedef struct lookup_dir_st
    {
    BUF_MEM *buffer;
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
    } BY_DIR;

int get_cert_by_subject();

extern char D_0071BC88[];


extern char D_0071BCA0[];

/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0071BCA0

// src: OPENBN ref/sslc-2.1.0/crypto/x509/by_dir.c get_cert_by_subject
#line 188

char D_0071BC90[16] = "%s/%08lx.%s%d";

char D_0071BCA0[48] = "./crypto/x509/../../crypto/x509/by_dir.c";

/* @bug: for a revocation list the search key's data is never filled in, so the store is searched with uninitialised
   memory. */
int get_cert_by_subject(xl,type,name,ret)
X509_LOOKUP *xl;
int type;
X509_NAME *name;
X509_OBJECT *ret;  {
    BY_DIR *ctx;
    union   {
        struct  {
            X509 st_x509;
            X509_CINF st_x509_cinf;
            } x509;
        struct  {
            X509_CRL st_crl;
            X509_CRL_INFO st_crl_info;
            } crl;
        } data;
    int ok=0;
    int i,j,k;
    unsigned long h;
    BUF_MEM *b=NULL;
    struct stat st;
    X509_OBJECT stmp,*tmp;
    char *postfix=D_0071BC88 /* "" */;

    if (name == NULL) return(0);

    stmp.type=type;
    if (type == X509_LU_X509)
        {
        data.x509.st_x509.cert_info= &data.x509.st_x509_cinf;
        data.x509.st_x509_cinf.subject=name;
        stmp.data.x509= &data.x509.st_x509;
        postfix=D_0071BC88 /* "" */;
        }
    else if (type == X509_LU_CRL)
        {
        }
    else
        {
#line 258 /* the line number is part of the binary */
        X509err(216,165);
        goto finish;
        }

    if ((b=BUF_MEM_new()) == NULL)
        {
        X509err(216,ERR_R_BUF_LIB);
        goto finish;
        }

    ctx=(BY_DIR *)xl->method_data;

    h=X509_NAME_hash(name);
    for (i=0; i<ctx->num_dirs; i++)
        {
        j=strlen(ctx->dirs[i])+1+8+6+1+1;
        if (!BUF_MEM_grow(b,j))
            {
            X509err(216,ERR_R_MALLOC_FAILURE);
            goto finish;
            }
        k=0;
        for (;;)
            {
            sprintf(b->data,D_0071BC90 /* "%s/%08lx.%s%d" */,ctx->dirs[i],h,
                postfix,k);
            k++;
            if (stat(b->data,&st) < 0)
                break;
            /* found one. */
            if (type == X509_LU_X509)
                {
                if ((X509_load_cert_file(xl,b->data,
                    ctx->dirs_type[i])) == 0)
                    break;
                }
            else if (type == X509_LU_CRL)
                {
                }
            /* else case will caught higher up */
            }

        /* we have added it to the cache so now pull
         * it out again */
#line 309 /* the line number is part of the binary */
        R_lock_ctrl(CRYPTO_LOCK|CRYPTO_READ,CRYPTO_LOCK_X509_STORE,__FILE__,__LINE__);
        tmp=(X509_OBJECT *)lh_retrieve(xl->store_ctx->certs,
            (char *)&stmp);
        R_lock_ctrl(CRYPTO_UNLOCK|CRYPTO_READ,CRYPTO_LOCK_X509_STORE,__FILE__,__LINE__);

        if (tmp != NULL)
            {
            ok=1;
            ret->type=tmp->type;
            memcpy(&ret->data,&tmp->data,sizeof(ret->data));
            goto finish;
            }
        }
finish:
    if (b != NULL) BUF_MEM_free(b);
    return(ok);
    }
