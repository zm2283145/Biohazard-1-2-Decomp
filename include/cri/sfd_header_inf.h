#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SOFDEC_SFD_HEADER_INF_H
#define SOFDEC_SFD_HEADER_INF_H

#include "cri/types_3.h"

struct SfdTransportInterface;

/* SFD_GetHdrInf: what the start of a file says. The transports are the ones that can play the streams. */
typedef struct SfdHeaderInf {
    s8 is_sofdec;
    s8 is_valid;
    u8 unknown_02[2];
    const struct SfdTransportInterface *system;
    const struct SfdTransportInterface *video;
    const struct SfdTransportInterface *audio;
    int pack_size;
    int width;
    int height;
    int byte_rate;
    int frame_rate;
    int vbv_size;
    s8 channel_count;
    u8 unknown_29[3];
    int sample_rate;
    u8 unknown_30[0x10];
} SfdHeaderInf;

#endif

#else
#ifndef SOFDEC_SFD_HEADER_INF_H
#define SOFDEC_SFD_HEADER_INF_H

#include "cri/types_3.h"

struct SfdTransportInterface;

/* SFD_GetHdrInf: what the start of a file says. The transports are the ones that can play the streams. */
typedef struct SfdHeaderInf {
    s8 is_sofdec;
    s8 is_valid;
    u8 unknown_02[2];
    const struct SfdTransportInterface *system;
    const struct SfdTransportInterface *video;
    const struct SfdTransportInterface *audio;
    int pack_size;
    int width;
    int height;
    int byte_rate;
    int frame_rate;
    int vbv_size;
    s8 channel_count;
    u8 unknown_29[3];
    int sample_rate;
    u8 unknown_30[0x10];
} SfdHeaderInf;

#endif

#endif
