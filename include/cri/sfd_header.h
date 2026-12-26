#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SOFDEC_SFD_HEADER_H
#define SOFDEC_SFD_HEADER_H

#include "cri/types_3.h"

/* The Sofdec header of a movie, as sfd_hds.c reads it through the SFH analyzer. */
typedef struct SfdHeaderAudioInfo {
    s32 codec;
    s32 layer;
    s32 channel_count;
    s32 sample_rate;
} SfdHeaderAudioInfo;

typedef struct SfdHeaderVideoInfo {
    s32 codec;
    s32 bit_rate;
    s32 width;
    s32 height;
    s32 picture_rate;
    s32 has_effective_features;
    s32 color_type;
    s32 picture_type;
    s32 fixed_flag;
    s32 sequence_header_fixed_flag;
    s32 expand;
    s32 gop_n;
    s32 gop_m;
} SfdHeaderVideoInfo;

typedef struct SfdHeaderState {
    s32 processed;
    s32 mux_version_major;
    s32 mux_version_minor;
    s32 byte_rate;
    s32 header_size;
    s32 pack_type;
    s32 packet_size_length;
    s32 pack_size;
    s32 element_count;
    s32 audio_element_count;
    s32 video_element_count;
    s32 private_element_count;
    s32 maximum_audio_length;
    s32 maximum_video_length;
    s32 maximum_frame_count;
    s32 private_stream_1;
    s32 private_stream_2;
    s32 audio_stream;
    s32 video_stream;
    SfdHeaderAudioInfo audio;
    SfdHeaderVideoInfo video;
    s32 raw_header_size;
    u8 raw_header[0x800];
} SfdHeaderState;

#endif

#else
#ifndef SOFDEC_SFD_HEADER_H
#define SOFDEC_SFD_HEADER_H

#include "cri/types_3.h"

/* The Sofdec header of a movie, as sfd_hds.c reads it through the SFH analyzer. */
typedef struct SfdHeaderAudioInfo {
    s32 codec;
    s32 layer;
    s32 channel_count;
    s32 sample_rate;
} SfdHeaderAudioInfo;

typedef struct SfdHeaderVideoInfo {
    s32 codec;
    s32 bit_rate;
    s32 width;
    s32 height;
    s32 picture_rate;
    s32 has_effective_features;
    s32 color_type;
    s32 picture_type;
    s32 fixed_flag;
    s32 sequence_header_fixed_flag;
    s32 expand;
    s32 gop_n;
    s32 gop_m;
} SfdHeaderVideoInfo;

typedef struct SfdHeaderState {
    s32 processed;
    s32 mux_version_major;
    s32 mux_version_minor;
    s32 byte_rate;
    s32 header_size;
    s32 pack_type;
    s32 packet_size_length;
    s32 pack_size;
    s32 element_count;
    s32 audio_element_count;
    s32 video_element_count;
    s32 private_element_count;
    s32 maximum_audio_length;
    s32 maximum_video_length;
    s32 maximum_frame_count;
    s32 private_stream_1;
    s32 private_stream_2;
    s32 audio_stream;
    s32 video_stream;
    SfdHeaderAudioInfo audio;
    SfdHeaderVideoInfo video;
    s32 raw_header_size;
    u8 raw_header[0x800];
} SfdHeaderState;

#endif

#endif
