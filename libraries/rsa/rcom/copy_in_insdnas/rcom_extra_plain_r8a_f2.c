// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_plain_r8a_f2.c */
/* insdnas: functions of the RSA RCOM library that the library list does not link. The bodies are the library's own;
   the #defines below stand for this overlay's names. */

#define ASN_FlushStreamConstructor func_006BC1F0
#define asn_stream_asn_flush_stream_vtable D_006D9448

#include "rcom/asn.h"
#include "rcom/bsafe.h"

void *T_memset_ret(void *s, int c, unsigned int n) __asm__("T_memset");
/* The method table of the flush stream. */
extern AsnStreamVtbl asn_stream_asn_flush_stream_vtable;
#define T_memset T_memset_ret

// src: OPENBN ref/rcom-1.1.0 ASN_FlushStreamConstructor
void ASN_FlushStreamConstructor(AsnStream *ctx, AsnStreamSource *source)
{
    ctx->source = source;
    T_memset(&ctx->buffer, 0, 8);
    ctx->vtbl = &asn_stream_asn_flush_stream_vtable;
}
