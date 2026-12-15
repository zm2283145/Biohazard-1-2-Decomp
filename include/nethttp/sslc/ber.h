/* NETHTTP.BIN: one item of RCOM's BER trees, as far as the small functions here reach it. */
#ifndef NETHTTP_SSLC_BER_H
#define NETHTTP_SSLC_BER_H

#include "http/types_5.h"

typedef struct sslc_ber_item_st {
    /* 0x00 */ s64 unk_00;      /* BER_ITEM_set_prefix_byte adds one for the byte */
    /* 0x08 */ char unk_08[0xE];
    /* 0x16 */ u8 flags;        /* 4 has a prefix byte, 8 has a following item */
    /* 0x17 */ s8 prefix;
    /* 0x18 */ struct sslc_ber_item_st *parent;
    /* 0x1C */ struct sslc_ber_item_st *next;
} SslcBerItem;

#endif
