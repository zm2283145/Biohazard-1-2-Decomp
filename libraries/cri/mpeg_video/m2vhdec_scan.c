// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec_scan.c */
/* CRI M2V movie decoder: reading the headers of an MPEG-2 video stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/cri_adxt.h"

const double val_picrate[16] = {
    1.0, 23.976, 24.0, 25.0, 29.97, 30.0, 50.0, 59.94, 60.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
};

const int tbl_block_count[4] = {
    0, 6, 8, 12,
};

const double val_dar[16] = {
    1.0, 1.0, 3.0 / 4.0, 9.0 / 16.0, 1.0 / 2.21, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
};

int D_002200E0[4] = {
    128, 256, 512, 1024,
};

int D_002200F0[4] = {
    8, 4, 2, 1,
};

/* Empty in this build. */
// src: DW4 src/cri/m2vhdec.c resetQuantiserMatrix
void resetQuantiserMatrix(Mpeg2Ext *h) {
}

/* Works out the picture's size in macroblocks, its padded size and the colour planes' size. */
// src: DW4 src/cri/m2vhdec.c calcHvSize
void calcHvSize(Mpeg2Ext *h) {
    int width = (h->horizontal_size_extension << 12) | h->horizontal_size_value;
    int height = (h->vertical_size_extension << 12) | h->vertical_size_value;

    h->mb_width = (unsigned int)(width + 15) >> 4;
    h->horizontal_size = width;
    h->vertical_size = height;
    if (h->progressive_sequence == 1) {
        h->mb_height = (unsigned int)(height + 15) >> 4;
    } else if (h->picture_structure == 3) {
        h->mb_height = ((unsigned int)(height + 31) >> 5) * 2;
    } else {
        h->mb_height = (unsigned int)(height + 31) >> 5;
    }
    h->padded_width = h->mb_width * 16;
    h->padded_height = h->mb_height * 16;
    h->half_width = (h->chroma_format != 3) ? h->padded_width >> 1 : h->padded_width;
    h->half_height = (h->chroma_format == 1) ? h->padded_height >> 1 : h->padded_height;
}

extern int D_002200E0[]; /* the DC predictor's reset value by intra_dc_precision: 0x80 .. 0x400 */
extern int D_002200F0[]; /* the intra DC multiplier by intra_dc_precision: 8 .. 1 */

/* Works out the values that follow from the picture coding extension. */
// src: DW4 src/cri/m2vhdec.c calcPictureCodingExt
void calcPictureCodingExt(Mpeg2Ext *h) {
    if (h->picture_structure == 3) {
        h->field_parity = 0;
        h->second_field = 0;
    } else {
        h->second_field = h->field_parity % 2;
        h->field_parity++;
    }
    h->dc_dct_pred_reset = D_002200E0[h->intra_dc_precision];
    h->intra_dc_mult = D_002200F0[h->intra_dc_precision];
}

/* Copies the decoded picture's header fields into the attributes handed to callers. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_SetPicAtr
void m2vhdec_SetPicAtr(M2vObj *hn) {
    Mpeg2Ext *h = &hn->ext;
    M2vPicAtr *a = &hn->picatr;

    a->horizontal_size = h->horizontal_size;
    a->vertical_size = h->vertical_size;
    a->mb_width = h->mb_width;
    a->mb_height = h->mb_height;
    a->frame_rate_code = h->frame_rate_code;
    a->temporal_reference = h->temporal_reference;
    a->picture_coding_type = h->picture_coding_type;
    a->drop_frame_flag = h->drop_frame_flag;
    a->time_code_hours = h->time_code_hours;
    a->time_code_minutes = h->time_code_minutes;
    a->time_code_seconds = h->time_code_seconds;
    a->time_code_pictures = h->time_code_pictures;
    a->gsc_count = h->gsc_count;
    a->shc_count = h->shc_count;
    a->picture_structure = h->picture_structure;
    a->chroma_format = (M2vChromaFormat)h->chroma_format;
    a->progressive_frame = h->progressive_frame;
    a->top_field_first = h->top_field_first;
    a->repeat_first_field = h->repeat_first_field;
}

char *parseShc(M2vObj *hn, char *p);
char *parseSec(M2vObj *hn, char *p);
char *parseUdsc(M2vObj *hn, char *p);
char *parseEsc(M2vObj *hn, char *p);
char *parseGsc(M2vObj *hn, char *p);
char *parsePsc(M2vObj *hn, char *p);
int MPV_GoNextDelimSj(SfdSj *sj);

/* Parses the headers at the front of the video input, one start code at a time, until the data runs out. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_ParseSj
void m2vhdec_ParseSj(M2vObj *ctx, SfdSj *sj) {
    SfdSjChunk ck;
    SfdSjChunk rest;
    unsigned int code;
    char *end;

    while ((code = MPV_GoNextDelimSj(sj)) != 0) {
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        end = 0;
        switch (code) {
        case 64:
            end = parseShc(ctx, ck.data);
            break;
        case 128:
            end = parseSec(ctx, ck.data);
            break;
        case 32:
            end = parseUdsc(ctx, ck.data);
            break;
        case 16:
            end = parseEsc(ctx, ck.data);
            break;
        case 8:
            end = parseGsc(ctx, ck.data);
            break;
        case 4:
            end = parsePsc(ctx, ck.data);
            break;
        }
        if (end == 0) {
            sj->vtbl->ungetChunk(sj, 1, &ck);
            break;
        }
        SJ_SplitChunk(&ck, end - ck.data, &ck, &rest);
        sj->vtbl->putChunk(sj, 0, &ck);
        sj->vtbl->ungetChunk(sj, 1, &rest);
    }
}

/* The bit reader the header parsers share: p is the next byte to fetch, acc a 32-bit window with the next unread
   bit at bit 31, nxt the next 32 bits already fetched and cnt the bits of the window consumed. Plain brace blocks:
   a do { } while (0) wrapper changes the instruction scheduling. */
#define READ_WORD(w) \
    { \
        (w) = *p++; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
    }

/* Read n (1..31) bits into dst. */
#define GET_BITS(dst, n) \
    { \
        if (cnt >= 32 - (n)) { \
            cnt -= 32 - (n); \
            if (cnt != 0) { \
                acc |= nxt >> ((n) - cnt); \
                (dst) = acc >> (32 - (n)); \
                acc = nxt << cnt; \
            } else { \
                (dst) = acc >> (32 - (n)); \
                acc = nxt; \
            } \
            READ_WORD(nxt); \
        } else { \
            (dst) = acc >> (32 - (n)); \
            acc <<= (n); \
            cnt += (n); \
        } \
    }

/* Skip one 64 x 8 bit quantiser matrix. */
#define SKIP_MATRIX() \
    { \
        int i; \
        for (i = 0; i < 64; i++) { \
            cnt += 8; \
            if (cnt >= 32) { \
                cnt -= 32; \
                acc = nxt << cnt; \
                READ_WORD(nxt); \
            } else { \
                acc <<= 8; \
            } \
        } \
    }

/* The extension parser skips its matrices counting down. */
#define SKIP_MATRIX_DOWN() \
    { \
        int i; \
        for (i = 63; i >= 0; i--) { \
            cnt += 8; \
            if (cnt >= 32) { \
                cnt -= 32; \
                acc = nxt << cnt; \
                READ_WORD(nxt); \
            } else { \
                acc <<= 8; \
            } \
        } \
    }

void derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate(Mpeg2Ext *h);
extern const int tbl_block_count[4];
extern const double val_picrate[];
extern const double val_dar[];

/* Reads the sequence end code: counts it and clears the extension state. Returns the address after the code. */
// src: DW4 src/cri/m2vhdec.c parseSec
char *parseSec(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = 1;
    h->sec_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->sec_start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->sec_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    h->ext_state = 0;
    h->expected_ext_id = 0;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Hands n bytes of user data to the stream the current header level selects, in up to two chunks, and runs
   its callback; at level 3 they are also copied (as many as fit) into the picture user buffer. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_PutUsrDat
void m2vhdec_AnalyUd(M2vObj *ctx, char *src, int n) {
    int idx = ctx->ext.header_level;
    SfdSj *sj = ctx->usrsj[idx].sj;
    SfdSjChunk ck;
    SfdSjChunk ck2;
    int len;

    if (sj != 0) {
        sj->vtbl->getChunk(sj, 0, n, &ck);
        memcpy(ck.data, src, ck.len);
        sj->vtbl->putChunk(sj, 1, &ck);
        if (ck.len < n) {
            sj->vtbl->getChunk(sj, 0, n - ck.len, &ck2);
            memcpy(ck2.data, src + ck.len, ck2.len);
            sj->vtbl->putChunk(sj, 1, &ck2);
        }
        if (ctx->usrsj[idx].fn != 0) {
            ctx->usrsj[idx].fn(ctx->usrsj[idx].obj, idx);
        }
    }
    if (idx == 3 && ctx->picusr.buf != 0) {
        len = ctx->picusr.size;
        if (n < len) {
            len = n;
        }
        ctx->picusr.len = len;
        memcpy(ctx->picusr.buf, src, len);
    }
}

/* Reads user data up to the next start code and hands it on; returns the address after it. */
// src: DW4 src/cri/m2vhdec.c parseUdsc
char *parseUdsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt, v;
    int n;
    int k = 32; /* match: the word width kept in a register */

    h->udsc_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->udsc_start_code = acc | (nxt >> (k - cnt));
        acc = nxt << cnt;
    } else {
        h->udsc_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    for (n = 0; n <= 0xFFFFF; n++) {
        v = acc >> 8;
        acc <<= 8;
        if (cnt > 8) {
            v |= nxt >> (40 - cnt);
        }
        if (v == 1) {
            break;
        }
        cnt += 8;
        if (cnt >= k) {
            cnt -= k;
            acc = nxt << cnt;
            READ_WORD(nxt);
        }
    }
    m2vhdec_AnalyUd(ctx, buf, n + 4);
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Decodes the picture header at the front of the stream joint into the handle's picture attributes. */
// src: DW4 src/cri/m2vlib.c M2V_DecodePicAtr
void m2v_DecodePicAtr(M2vObj *hn, SfdSj *sj) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020C);
        return;
    }
    m2vhdec_ParseSj(hn, sj);
    m2vhdec_SetPicAtr(hn);
}

/* Reads a sequence header: size, rate and quantiser matrices (skipped), then the values that follow from the size.
   This and the next two readers neither check the extension state nor count bad values, which DW4's do. */
// src: DW4 src/cri/m2vhdec.c parseShc
char *parseShc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = 1;
    h->shc_count++;
    resetQuantiserMatrix(h);
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->sequence_header_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->sequence_header_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    GET_BITS(h->horizontal_size_value, 12);
    GET_BITS(h->vertical_size_value, 12);
    GET_BITS(h->aspect_ratio_information, 4);
    GET_BITS(h->frame_rate_code, 4);
    GET_BITS(h->bit_rate_value, 18);
    GET_BITS(h->marker_bit, 1);
    GET_BITS(h->vbv_buffer_size_value, 10);
    GET_BITS(h->constrained_parameters_flag, 1);
    GET_BITS(h->load_intra_quantiser_matrix, 1);
    if (h->load_intra_quantiser_matrix) {
        SKIP_MATRIX();
    }
    GET_BITS(h->load_non_intra_quantiser_matrix, 1);
    if (h->load_non_intra_quantiser_matrix) {
        SKIP_MATRIX();
    }
    calcHvSize(h);
    derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate(h);
    calcDarSar(h);
    h->ext_state = 16;
    h->expected_ext_id = 1;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Reads a group of pictures header. */
// src: DW4 src/cri/m2vhdec.c parseGsc
char *parseGsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = 2;
    h->gsc_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->group_start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->group_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    GET_BITS(h->drop_frame_flag, 1);
    GET_BITS(h->time_code_hours, 5);
    GET_BITS(h->time_code_minutes, 6);
    GET_BITS(h->marker_bit, 1);
    GET_BITS(h->time_code_seconds, 6);
    GET_BITS(h->time_code_pictures, 6);
    GET_BITS(h->closed_gop, 1);
    GET_BITS(h->broken_link, 1);
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Reads a picture header: its coding type and the motion vector codes of the types that have them. */
// src: DW4 src/cri/m2vhdec.c parsePsc
char *parsePsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = 3;
    h->psc_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->picture_start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->picture_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    GET_BITS(h->temporal_reference, 10);
    GET_BITS(h->picture_coding_type, 3);
    GET_BITS(h->vbv_delay, 16);
    if (h->picture_coding_type == 2 || h->picture_coding_type == 3) {
        GET_BITS(h->full_pel_forward_vector, 1);
        GET_BITS(h->forward_f_code, 3);
    }
    if (h->picture_coding_type == 3) {
        GET_BITS(h->full_pel_backward_vector, 1);
        GET_BITS(h->backward_f_code, 3);
    }
    for (;;) {
        GET_BITS(h->extra_bit_picture, 1);
        if (h->extra_bit_picture == 0) {
            break;
        }
        GET_BITS(h->extra_information_picture, 8);
    }
    h->picture_count[h->picture_coding_type]++;
    h->ext_state = 16;
    h->expected_ext_id = 8;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Reads one extension: the identifier, then the fields of the sequence (1), display (2), quantiser matrix (3),
   copyright (4), scalable (5), picture display (7), picture coding (8), spatial scalable (9) or temporal scalable
   (10) extension. */
// src: DW4 src/cri/m2vhdec.c parseEsc
char *parseEsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p = (char *)((unsigned int)buf & ~3);
    int cnt = (buf - p) << 3;
    unsigned int acc, nxt;
    int i;

    h->call_count++;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    GET_BITS(h->extension_id, 4);

    /* match: the retail code keeps these tests with their error counts removed; the empty branches still compile to
       the same compares. */
    if (h->header_level != 1 && (h->extension_id == 1 || h->extension_id == 2 || h->extension_id == 5)) {
        ;
    } else if (h->header_level != 3 && (h->extension_id == 3 || h->extension_id == 4 || h->extension_id == 7 ||
                                        h->extension_id == 8 || h->extension_id == 9 || h->extension_id == 10)) {
        ;
    }

    switch (h->extension_id) {
    case 1:
        GET_BITS(h->profile_and_level_indication, 8);
        GET_BITS(h->progressive_sequence, 1);
        GET_BITS(h->chroma_format, 2);
        GET_BITS(h->horizontal_size_extension, 2);
        GET_BITS(h->vertical_size_extension, 2);
        GET_BITS(h->bit_rate_extension, 12);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->vbv_buffer_size_extension, 8);
        GET_BITS(h->low_delay, 1);
        GET_BITS(h->frame_rate_extension_n, 2);
        GET_BITS(h->frame_rate_extension_d, 5);
        h->blocks_per_macroblock = tbl_block_count[h->chroma_format];
        calcHvSize(h);
        derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate(h);
        h->bit_rate = (h->bit_rate_extension << 18) | h->bit_rate_value;
        h->vbv_buffer_size = (h->vbv_buffer_size_extension << 10) | h->vbv_buffer_size_value;
        h->unk744 = val_picrate[h->frame_rate_code];
        h->unk752 = h->unk744 * (double)(unsigned int)(h->frame_rate_extension_n + 1) /
                    (double)(unsigned int)(h->frame_rate_extension_d + 1);
        break;
    case 2:
        GET_BITS(h->video_format, 3);
        GET_BITS(h->colour_description, 1);
        if (h->colour_description) {
            GET_BITS(h->colour_primaries, 8);
            GET_BITS(h->transfer_characteristics, 8);
            GET_BITS(h->matrix_coefficients, 8);
        }
        GET_BITS(h->display_horizontal_size, 14);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->display_vertical_size, 14);
        derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate(h);
        break;
    case 3:
        GET_BITS(h->load_intra_quantiser_matrix, 1);
        if (h->load_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        GET_BITS(h->load_non_intra_quantiser_matrix, 1);
        if (h->load_non_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        GET_BITS(h->load_chroma_intra_quantiser_matrix, 1);
        if (h->load_chroma_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        GET_BITS(h->load_chroma_non_intra_quantiser_matrix, 1);
        if (h->load_chroma_non_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        calcDarSar(h);
        break;
    case 4:
        GET_BITS(h->copyright_flag, 1);
        GET_BITS(h->copyright_identifier, 8);
        GET_BITS(h->original_or_copy, 1);
        GET_BITS(h->copyright_reserved, 7);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_1, 20);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_2, 22);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_3, 22);
        break;
    case 5:
        h->scalable_seen = 1;
        GET_BITS(h->scalable_mode, 2);
        GET_BITS(h->layer_id, 4);
        if (h->scalable_mode == 1) {
            GET_BITS(h->lower_layer_prediction_horizontal_size, 14);
            GET_BITS(h->marker_bit, 1);
            GET_BITS(h->lower_layer_prediction_vertical_size, 14);
            GET_BITS(h->horizontal_subsampling_factor_m, 5);
            GET_BITS(h->horizontal_subsampling_factor_n, 5);
            GET_BITS(h->vertical_subsampling_factor_m, 5);
            GET_BITS(h->vertical_subsampling_factor_n, 5);
        } else if (h->scalable_mode == 3) {
            GET_BITS(h->picture_mux_enable, 1);
            if (h->picture_mux_enable) {
                GET_BITS(h->mux_to_progressive_sequence, 1);
            }
            GET_BITS(h->picture_mux_order, 3);
            GET_BITS(h->picture_mux_factor, 3);
        }
        break;
    case 7:
        calcNumberOfFrameCentreOffsets(h);
        for (i = 0; i < h->number_of_frame_centre_offsets; i++) {
            GET_BITS(h->frame_centre_horizontal_offset[i], 16);
            GET_BITS(h->marker_bit, 1);
            GET_BITS(h->frame_centre_vertical_offset[i], 16);
            GET_BITS(h->marker_bit, 1);
        }
        break;
    case 8:
        GET_BITS(h->f_code00, 4);
        GET_BITS(h->f_code01, 4);
        GET_BITS(h->f_code10, 4);
        GET_BITS(h->f_code11, 4);
        GET_BITS(h->intra_dc_precision, 2);
        GET_BITS(h->picture_structure, 2);
        GET_BITS(h->top_field_first, 1);
        GET_BITS(h->frame_pred_frame_dct, 1);
        GET_BITS(h->concealment_motion_vectors, 1);
        GET_BITS(h->q_scale_type, 1);
        GET_BITS(h->intra_vlc_format, 1);
        GET_BITS(h->alternate_scan, 1);
        GET_BITS(h->repeat_first_field, 1);
        GET_BITS(h->chroma_420_type, 1);
        GET_BITS(h->progressive_frame, 1);
        GET_BITS(h->composite_display_flag, 1);
        if (h->composite_display_flag) {
            GET_BITS(h->v_axis, 1);
            GET_BITS(h->field_sequence, 3);
            GET_BITS(h->sub_carrier, 1);
            GET_BITS(h->burst_amplitude, 7);
            GET_BITS(h->sub_carrier_phase, 8);
        }
        calcHvSize(h);
        calcPictureCodingExt(h);
        break;
    case 9:
        h->spatial_scalable_seen = 1;
        GET_BITS(h->lower_layer_temporal_reference, 10);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->lower_layer_horizontal_offset, 15);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->lower_layer_vertical_offset, 15);
        GET_BITS(h->spatial_temporal_weight_code_table_index, 2);
        GET_BITS(h->lower_layer_progressive_frame, 1);
        GET_BITS(h->lower_layer_deinterlaced_field_select, 1);
        break;
    case 10:
        GET_BITS(h->reference_select_code, 2);
        GET_BITS(h->forward_temporal_reference, 10);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->backward_temporal_reference, 10);
        break;
    default:
        break;
    }
    h->ext_state = 0;
    h->expected_ext_id = 0;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Works out the display aspect ratio (from val_dar by aspect_ratio_information, or the picture's own shape when
   that is 1, square samples) and the sample aspect ratio (1 for square samples; else the display ratio times the
   display size's width over its height, or the picture size's when no display size was sent). DW4's build has
   no such step: its calcDarSar is empty.
   Both games. */
void derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate(Mpeg2Ext *h) {
    double dar;

    if (h->aspect_ratio_information == 1) {
        h->dar = (double)(unsigned int)h->horizontal_size / (double)(unsigned int)h->vertical_size;
        h->sar = 1.0;
    } else {
        dar = val_dar[h->aspect_ratio_information];
        h->dar = dar;
        if (h->display_horizontal_size != 0 && h->display_vertical_size != 0) {
            h->sar = dar * (double)(unsigned int)h->display_horizontal_size /
                     (double)(unsigned int)h->display_vertical_size;
        } else {
            h->sar = h->dar * (double)(unsigned int)h->horizontal_size / (double)(unsigned int)h->vertical_size;
        }
    }
}
