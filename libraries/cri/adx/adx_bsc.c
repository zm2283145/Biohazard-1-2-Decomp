// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_bsc.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c. */
#include "cri/types_3.h"

typedef void (*AdxGetWriteInfo)(void *, s32 *, s32 *, s32 *);
typedef void (*AdxAddWriteInfo)(void *, s32, s32);

typedef struct AdxDecodeParams {
    const u16 *input;
    s32 input_blocks;
    s32 channel_count;
    s32 block_size;
    s32 samples_per_block;
    s16 *pcm_buffer;
    s32 pcm_size;
    s32 pcm_distance;
    s32 write_position;
    s32 room;
    s32 loop_samples;
} AdxDecodeParams;

typedef struct AdxBasicDecoder {
    s16 used;
    s16 header_decoded;
    s32 status;
    void *expander;
    s8 encoding;
    s8 bits_per_sample;
    s8 channel_count;
    s8 block_length;
    s32 samples_per_block;
    s32 sample_rate;
    s32 total_samples;
    s16 coefficient;
    s16 pad_1E;
    s32 loop_insert_samples;
    s16 loop_count;
    s16 loop_type;
    s32 loop_start_sample;
    s32 loop_start_offset;
    s32 loop_end_sample;
    s32 loop_end_offset;
    s32 max_channels;
    s16 *pcm_buffer;
    s32 pcm_size;
    s32 pcm_distance;
    AdxDecodeParams decode;
    s32 field_74;
    AdxGetWriteInfo get_write_info;
    void *get_write_object;
    AdxAddWriteInfo add_write_info;
    void *add_write_object;
    s32 total_decoded_samples;
    s32 current_write_position;
    s32 decoded_samples;
    s32 decoded_data_length;
    s16 format_type;
    s16 raw_format_type;
} AdxBasicDecoder;

// src: FZERO src/dol/adx/adx_bsc.c fn_80045588
s32 ADXB_GetNumChan(AdxBasicDecoder *arg0) {
    return arg0->channel_count;
}
