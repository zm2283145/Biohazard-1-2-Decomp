// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxdcd.c */
/* CRI ADX: reading headers and decoding 4-bit blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdcd.c. */
#include "cri/adxdcd.h"
#include "cri/string_2.h"

/* match: the test of both limits first; with a plain if and else if the block decoders come out shorter. */
#define ADX_CLAMP16(v) \
    if ((v) > 32767 || (v) < -32768) { \
        if ((v) < -32768) { \
            (v) = -32768; \
        } else if ((v) > 32767) { \
            (v) = 32767; \
        } \
    }

#define SWAP16(x) (((x) >> 8) | (((x) << 8) & 0xFF00))
#define RD16(b, o) (((*(short *)((b) + (o)) >> 8) & 0xFF) | ((*(short *)((b) + (o)) << 8) & 0xFF00))
#define SWAP32(x) (((unsigned int)(x) >> 24) | ((x) << 24) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00)))
#define RD32(b, o) SWAP32(*(int *)((b) + (o)))

extern const int adx_nibble_tbl[16];      /* a 4-bit value with its sign */
extern int adx_decode_output_mono_flag[];

char D_0021B860[80] = {
    40, 99, 41, 67, 82, 73, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 5, 0, 0, 0, 6, 0, 0, 0,
    7, 0, 0, 0, -8, -1, -1, -1, -7, -1, -1, -1, -6, -1, -1, -1, -5, -1, -1, -1, -4, -1, -1, -1, -3, -1, -1, -1, -2,
    -1, -1, -1, -1, -1, -1, -1, 32, 0, 0, 0, 0, 0, 0, 0,
};

/* Finds the next ADX mark (0x8000, big-endian) on an even place; sets *pos to it and returns 0, or -1 when there is
   none. */
// src: DW4 src/cri/adxdcd.c ADX_ScanInfoCode
int ADX_ScanInfoCode(unsigned char *buf, int size, short *pos) {
    int i;
    int found;
    int code;

    found = 0x7FFFFFFF;
    /* match: the mark is compared through a local; with the constant in the loop registers differ */
    code = 0x80;
    for (i = 0; i < size - 1; i += 2) {
        if (*(short *)(buf + i) == code) {
            if (i < found) {
                found = i;
            }
            break;
        }
    }
    if (found != 0x7FFFFFFF) {
        *pos = found;
        return 0;
    }
    *pos = 0;
    return -1;
}

/* 1 when the buffer holds an ADX header that ends with the (c)CRI mark; the data offset then goes to *ofst. Needs
   0x8000 bytes of data. */
// src: DW4 src/cri/adxdcd.c ADX_IsAdxFmt
int ADX_IsAdxFmt(unsigned char *hdr, int size, short *ofst) {
    int hdrlen;
    int copyright;

    if (size < 16) {
        return 0;
    }
    if ((hdr[1] | (hdr[0] << 8)) != 0x8000) {
        return 0;
    }
    hdrlen = ((hdr[2] << 8) | hdr[3]) + 4;
    /* the six copyright bytes end the header, just before the data */
    copyright = hdrlen - 6;
    if (size < 0x8000) {
        return 0;
    }
    if (memcmp(hdr + copyright, D_0021B860 /* "(c)CRI" */, 6) != 0) {
        return 0;
    }
    if (ofst != 0) {
        *ofst = hdrlen;
    }
    return 1;
}

/* Reads the fixed part of an ADX header: where the data starts, the type, the bits per sample, the block length, the
   channels, the sample rate and the samples in all and in a block. -1 for too little data, -2 for no ADX mark. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfo
int ADX_DecodeInfo(unsigned char *hdr, int len, short *ofst, signed char *type, signed char *bps,
                   signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl) {
    if (len < 16) {
        return -1;
    }
    if ((hdr[1] | (hdr[0] << 8)) != 0x8000) {
        return -2;
    }
    *ofst = ((hdr[2] << 8) | hdr[3]) + 4;
    *type = hdr[4];
    *blklen = hdr[5];
    *bps = hdr[6];
    *nch = hdr[7];
    *sfreq = (hdr[8] << 24) | (hdr[9] << 16) | (hdr[10] << 8) | hdr[11];
    *nsmpl = (hdr[12] << 24) | (hdr[13] << 16) | (hdr[14] << 8) | hdr[15];
    if (*bps == 0) {
        *blksmpl = 0;
    } else {
        *blksmpl = (*blklen * 8 - 16) / *bps;
    }
    return 0;
}

/* Reads the cutoff frequency of the prediction. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExADPCM2
int ADX_DecodeInfoExADPCM2(unsigned char *hdr, int size, short *cof) {
    const unsigned short *words = (const unsigned short *)hdr;
    if (size < 18) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8000) {
        return -2;
    }
    if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < 14) {
        return -1;
    }
    *cof = SWAP16(words[8]);
    return 0;
}

/* Reads the header version and the flags, which tell whether the sound has a key. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExVer
int ADX_DecodeInfoExVer(unsigned char *hdr, int size, unsigned char *ver, unsigned char *flag) {
    const unsigned short *words = (const unsigned short *)hdr;
    if (size < 20) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8000) {
        return -2;
    }
    if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < 16) {
        return -1;
    }
    *ver = hdr[18];
    *flag = hdr[19];
    return 0;
}

/* Reads the two samples before the start of each channel, in headers of version 4 and up; 0 in older ones. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExIdly
int ADX_DecodeInfoExIdly(unsigned char *hdr, int size, unsigned short *dly1, unsigned short *dly2) {
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;

    if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) != 0) {
        return -1;
    }
    if (ver >= 4) {
        if (size < 32) {
            return -1;
        }
        if ((unsigned short)SWAP16(words[0]) != 0x8000) {
            return -2;
        }
        if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < 28) {
            return -1;
        }
        dly1[0] = SWAP16(words[12]);
        dly2[0] = SWAP16(words[13]);
        dly1[1] = SWAP16(words[14]);
        dly2[1] = SWAP16(words[15]);
    } else {
        dly2[1] = 0;
        dly1[1] = 0;
        dly2[0] = 0;
        dly1[0] = 0;
    }
    return 0;
}

/* Reads the loop part of a version 3 (at 0x14) or version 4 (at 0x20) header: the samples inserted before the loop, the
   loop count (only a single loop is accepted, else -2), the loop type and the loop's start and end in samples and in
   bytes. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExLoop
int ADX_DecodeInfoExLoop(unsigned char *hdr, int size, int *ins_nsmpl, short *nloop, short *type, int *spos, int *sofst,
                         int *epos, int *eofst) {
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;
    int ret;
    int need;
    int pos;

    *nloop = 0;
    ret = ADX_DecodeInfoExVer(hdr, size, &ver, &flag);
    if (ret != 0) {
        return ret;
    }
    need = 48;
    if (ver == 4) {
        need = 60;
    }
    if (size < need) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8000) {
        return -2;
    }
    if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < need - 4) {
        return -1;
    }
    pos = 20;
    if (ver == 4) {
        pos = 32;
    }
    *ins_nsmpl = (short)RD16(hdr, pos);
    pos += 2;
    *nloop = RD16(hdr, pos);
    pos += 2;
    if (*nloop != 1) {
        return -2;
    }
    pos += 2;
    *type = RD16(hdr, pos);
    pos += 2;
    *spos = RD32(hdr, pos);
    pos += 4;
    *sofst = RD32(hdr, pos);
    pos += 4;
    *epos = RD32(hdr, pos);
    pos += 4;
    *eofst = RD32(hdr, pos);
    return 0;
}

/* Reads the length of the end block (mark 0x8001). */
// src: DW4 src/cri/adxdcd.c ADX_DecodeFooter
int ADX_DecodeFooter(unsigned char *hdr, int size, short *ofst) {
    const unsigned short *words = (const unsigned short *)hdr;
    if (size < 16) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8001) {
        return -2;
    }
    *ofst = ((words[1] << 8) & 0xFF00 | hdr[3]) + 4;
    return 0;
}

/* The length of a header, padded so that header and ofst together fill whole units of blk; type 0 is the one without a
   loop part. */
// src: DW4 src/cri/adxdcd.c ADX_CalcHdrInfoLen
int ADX_CalcHdrInfoLen(int type, int len, int ofst, unsigned int blk) {
    if (type == 0) {
        return ((len + (ofst + blk) + 33) / blk) * blk - ofst;
    }
    return ((len + (ofst + blk) + 57) / blk) * blk - ofst;
}

/* Decodes nblk 18-byte blocks of 4-bit ADX into obuf; dly holds the two previous samples, and the scale is scrambled
   with the key stream in *seed (mul, add). Stops early at the first end block (scale top bit set) and returns the
   blocks done. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeMono4
int ADX_DecodeMono4(unsigned char *ibuf, int nblk, short *obuf, short *dly, short k0, short k1,
                    unsigned short *seed, short mul, short add) {
    unsigned char *p;
    int i;
    int j;
    int hdr;
    int scale;
    int key;
    int b;
    int nib;
    int v;
    int d1;
    int d2;

    p = ibuf;
    d1 = dly[0];
    d2 = dly[1];
    for (i = 0; i < nblk; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i;
        }
        scale = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = *seed * mul + add;
        *seed = key & 0x7FFF;
        p += 2;
        for (j = 0; j < 32; j += 2) {
            b = (signed char)*p;
            nib = b >> 4;
            p++;
            v = ((k0 * d1 + k1 * d2) >> 12) + nib * scale;
            ADX_CLAMP16(v);
            d2 = d1;
            d1 = v;
            *obuf++ = d1;
            b = adx_nibble_tbl[b & 0xF];
            v = ((k0 * d1 + k1 * d2) >> 12) + b * scale;
            ADX_CLAMP16(v);
            d2 = d1;
            d1 = v;
            *obuf++ = d1;
        }
    }
    dly[0] = d1;
    dly[1] = d2;
    return nblk;
}

/* Stereo 4-bit ADX mixed down to mono: decodes both channels like ADX_DecodeSte4AsSte does and writes (l + r) * 0.7 to
   both outputs. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeSte4AsMono
int ADX_DecodeSte4AsMono(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add) {
    unsigned char *p;
    int i;
    int j;
    int n;
    int hdr;
    int scale_l;
    int scale_r;
    int key;
    int bl;
    int br;
    int nibl;
    int nibr;
    int v;
    int l1;
    int l2;
    int r1;
    int r2;

    p = ibuf;
    l1 = dlyl[0];
    l2 = dlyl[1];
    r1 = dlyr[0];
    r2 = dlyr[1];
    n = nblk / 2;
    for (i = 0; i < n; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_l = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = (*seed * mul + add) & 0x7FFF;
        *seed = key;
        hdr = (short)(((*(short *)(p + 18) & 0xFF00) >> 8) | ((*(short *)(p + 18) << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_r = ((hdr ^ key) & 0x1FFF) + 1;
        *seed = (mul * key + add) & 0x7FFF;
        p += 2;
        for (j = 0; j < 32; j += 2) {
            bl = (signed char)p[0];
            nibl = bl >> 4;
            br = (signed char)p[18];
            nibr = br >> 4;
            p++;
            v = ((k0 * l1 + k1 * l2) >> 12) + nibl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + nibr * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            v = (l1 + r1) * 7 / 10;
            ADX_CLAMP16(v);
            *obufl++ = *obufr++ = v;
            bl = adx_nibble_tbl[bl & 0xF];
            br = adx_nibble_tbl[br & 0xF];
            v = ((k0 * l1 + k1 * l2) >> 12) + bl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + br * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            v = (l1 + r1) * 7 / 10;
            ADX_CLAMP16(v);
            *obufl++ = *obufr++ = v;
        }
        p += 18;
    }
    dlyl[0] = l1;
    dlyl[1] = l2;
    dlyr[0] = r1;
    dlyr[1] = r2;
    return nblk;
}

/* Stereo 4-bit ADX: each block pair is a left block followed by a right block, both scales scrambled with the key
   stream in *seed. Writes the two channels to obufl and obufr; returns early (with the blocks done) at an end
   block. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeSte4AsSte
int ADX_DecodeSte4AsSte(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add) {
    unsigned char *p;
    int i;
    int j;
    int n;
    int hdr;
    int scale_l;
    int scale_r;
    int key;
    int bl;
    int br;
    int nibl;
    int nibr;
    int v;
    int l1;
    int l2;
    int r1;
    int r2;

    p = ibuf;
    l1 = dlyl[0];
    l2 = dlyl[1];
    r1 = dlyr[0];
    r2 = dlyr[1];
    n = nblk / 2;
    for (i = 0; i < n; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_l = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = (*seed * mul + add) & 0x7FFF;
        *seed = key;
        hdr = (short)(((*(short *)(p + 18) & 0xFF00) >> 8) | ((*(short *)(p + 18) << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_r = ((hdr ^ key) & 0x1FFF) + 1;
        *seed = (mul * key + add) & 0x7FFF;
        p += 2;
        for (j = 0; j < 32; j += 2) {
            bl = (signed char)p[0];
            nibl = bl >> 4;
            br = (signed char)p[18];
            nibr = br >> 4;
            p++;
            v = ((k0 * l1 + k1 * l2) >> 12) + nibl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + nibr * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            *obufl++ = l1;
            *obufr++ = r1;
            bl = adx_nibble_tbl[bl & 0xF];
            br = adx_nibble_tbl[br & 0xF];
            v = ((k0 * l1 + k1 * l2) >> 12) + bl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + br * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            *obufl++ = l1;
            *obufr++ = r1;
        }
        p += 18;
    }
    dlyl[0] = l1;
    dlyl[1] = l2;
    dlyr[0] = r1;
    dlyr[1] = r2;
    return nblk;
}

/* Decodes stereo blocks, as stereo or mixed down to mono by the switch below. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeSte4
int ADX_DecodeSte4(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add) {
    if (adx_decode_output_mono_flag[0] == 0) {
        return ADX_DecodeSte4AsSte(ibuf, nblk, obufl, dlyl, obufr, dlyr, k0, k1, seed, mul, add);
    }
    return ADX_DecodeSte4AsMono(ibuf, nblk, obufl, dlyl, obufr, dlyr, k0, k1, seed, mul, add);
}

/* Switches the mix of stereo sounds down to mono. */
void ADX_SetDecodeSteAsMonoSw(int sw) {
    adx_decode_output_mono_flag[0] = sw;
}

int adx_decode_output_mono_flag[2] = {
    0, 0,
};
