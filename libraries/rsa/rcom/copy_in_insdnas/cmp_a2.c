// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_a2.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_a2.c). */

// src: OPENBN ref/rcom-1.1.0/cmp_a2.c
/*
 * The CMP_* big numbers of BSAFE: conversion from and to octet strings, word and power-of-two
 * setters, and the bit and parity tests. A CMPInt is {allocated, length, value}, the words least
 * significant first; the functions return a status and their result through out parameters.
 */

#include "rcom/cmp.h"
#include "rcom/bsafe.h"

/* Big-endian octet string to CMPInt: reads the buffer from its last byte, one word per 8 bytes,
 * then the partial top word, and trims the zero top words. 0x102: empty input. */
int CMP_OctetStringToCMPInt(const unsigned char *buf, unsigned int len, CMPInt *x)
{
    int words;
    int fullWords;
    const unsigned char *p;
    unsigned long *v;
    int i, j;
    int rem;

    if (len == 0)
        return 0x102;

    i = (len + 7) / 8;
    words = i;
    if (words == 0)
        words = 1;
    fullWords = len / 8;
    if (x->allocated < words) {
        int rc2 = CMP_reallocNoCopy(words + 1, x);
        if (rc2 != 0)
            return rc2;
    }
    p = buf + len - 1;
    x->length = words;
    v = x->value;
    for (i = 0; i < fullWords; i++) {
        *v = p[0];
        for (j = 1; j < 8; j++)
            *v |= (unsigned long)p[-j] << (j * 8);
        p -= 8;
        v++;
    }
    i = fullWords * 8;
    if (i < (int)len) {
        rem = (int)len - i;
        *v = p[0];
        for (j = 1; j < rem; j++)
            *v |= (unsigned long)p[-j] << (j * 8);
    }
    while (x->value[x->length - 1] == 0 && x->length >= 2)
        x->length--;
    return 0;
}

/* As CMP_CMPIntToOctetString with a fixed length: a shorter integer is padded with leading zeros.
 * 0x10C when the buffer or fixedLen is too small. */
int CMP_CMPIntToFixedLenOctetStr(CMPInt *x, unsigned int fixedLen,
                                 unsigned int cap, int *outLen,
                                 unsigned char *buf)
{
    int nbytes;
    int i;

    if (cap < fixedLen)
        return 0x10c;

    nbytes = (CMP_BitLengthOfCMPInt(x) + 7) / 8;
    if (fixedLen < nbytes)
        return 0x10c;

    i = 0;
    if (nbytes < fixedLen) {
        for (i = 0; i < (int)(fixedLen - nbytes); i++)
            buf[i] = 0;
        *outLen = fixedLen;
        return CMP_CMPIntToOctetString(x, cap, &nbytes, buf + i);
    }
    return CMP_CMPIntToOctetString(x, cap, outLen, buf);
}

/* Big-endian serialization of the whole integer without the leading zero bytes of the top word.
 * 0x105: buffer too small; 0x104: zero top word with length > 1 (not normalized).
 * NON_EQUIVALENT: this version takes words of 4 bytes, but a CMPInt's words have 8. It is not linked; the overlay's
 * own function (0x006BDC30) reads 8-byte words. */
int CMP_CMPIntToOctetString(CMPInt *x, unsigned int cap, int *outLen,
                            unsigned char *buf)
{
    int len = x->length;
    int nbytes = len * 4;
    unsigned long *p;
    unsigned long w;
    unsigned char byte;
    int i;
    int j;

    *outLen = nbytes;
    i = 3;
    p = (unsigned long *)((unsigned char *)x->value + (nbytes - 4));
    w = *p;
    p--;
    byte = (unsigned char)(w >> 24);
    if (byte == 0) {
        do {
            i--;
            byte = (unsigned char)(w >> (i * 8));
            (*outLen)--;
        } while (i > 0 && byte == 0);
        if (byte == 0) {
            if (*outLen == 1) {
                if (cap == 0)
                    return 0x105;
                *buf = 0;
                return 0;
            }
            return 0x104;
        }
    }
    if (cap < *outLen)
        return 0x105;
    *buf++ = byte;
    for (j = i - 1; j >= 0; j--)
        *buf++ = (unsigned char)(w >> (j * 8));
    for (i = 1; i < len; i++) {
        w = *p--;
        *buf++ = (unsigned char)(w >> 24);
        *buf++ = (unsigned char)(w >> 16);
        *buf++ = (unsigned char)(w >> 8);
        *buf++ = (unsigned char)w;
    }
    return 0;
}

/* Sets x to one word (length 1, growing to at least 2 words when empty). */
int CMP_CMPWordToCMPInt(unsigned long word, CMPInt *x)
{
    if (x->allocated <= 0) {
        int rc = CMP_reallocNoCopy(2, x);
        if (rc != 0)
            return rc;
    }
    x->value[0] = word;
    x->length = 1;
    return 0;
}

/* Sets x = 2^bits, growing and clearing as needed. 0x104 for bits < 0. */
int CMP_PowerOfTwo(int bits, CMPInt *out)
{
    int wordIndex, bitOffset;

    if (bits < 0)
        return 0x104;

    wordIndex = bits / 64;
    bitOffset = bits % 64;

    if (out->allocated < wordIndex + 1) {
        int rc = CMP_reallocNoCopy(wordIndex + 2, out);
        if (rc != 0)
            return rc;
    }

    out->length = wordIndex + 1;
    T_memset(out->value, 0, wordIndex * sizeof(unsigned long));
    out->value[wordIndex] = 1UL << bitOffset;
    return 0;
}
