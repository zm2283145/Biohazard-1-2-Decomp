#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DW4_CRI_M2V_H
#define DW4_CRI_M2V_H
/* Outbreak's layout of the MPEG-2 video decoder's types (from dw4/cri/m2v.h, offsets from Outbreak's code:
 * m2vhdec_SetPicAtr, M2V_GetBitRate, M2V_SetUsrSj, m2vlib_InitObjTbl). Its older Sofdec has a 84-byte picture
 * attribute record, no gap before the header state, and a 1696-byte handle. It uses m2v.h's include guard: a
 * file includes it first, and m2v.h then adds nothing. */

struct SfdSj;

/* CRI Sofdec's MPEG-2 video decoder (libmwsfde m2v_*.o): the decoder handle with its sequence, GOP and
 * picture header state (M2vObj), the picture attributes handed to callers (M2vPicAtr), the library
 * work (M2vLibWork) and the per-handle error record. */

typedef struct M2vErrInf {
    int (*func)(void *obj);
    void *obj;
    int code;
    int reserved[2];
} M2vErrInf;



typedef struct Mpeg2Ext {
    int sequence_header_code;  /* +0 */
    int horizontal_size_value;  /* +4 */
    int vertical_size_value;  /* +8 */
    int aspect_ratio_information;  /* +12 */
    int frame_rate_code;  /* +16 */
    int bit_rate_value;  /* +20 */
    int marker_bit;  /* +24 */
    int vbv_buffer_size_value;  /* +28 */
    int constrained_parameters_flag;  /* +32 */
    int load_intra_quantiser_matrix;  /* +36 */
    int load_non_intra_quantiser_matrix;  /* +40 */
    int sec_start_code;  /* +44: sequence_end_code, filled by parseSec */
    int udsc_start_code;  /* +48: user_data_start_code, filled by parseUdsc */
    int start_code;  /* +52 */
    int number_of_frame_centre_offsets;  /* +56 */
    char pad3[4];  /* +60: not touched by this parser */
    int extension_id;  /* +64 */
    int profile_and_level_indication;  /* +68 */
    int progressive_sequence;  /* +72 */
    int chroma_format;  /* +76 */
    int horizontal_size_extension;  /* +80 */
    int vertical_size_extension;  /* +84 */
    int bit_rate_extension;  /* +88 */
    int vbv_buffer_size_extension;  /* +92 */
    int low_delay;  /* +96 */
    int frame_rate_extension_n;  /* +100 */
    int frame_rate_extension_d;  /* +104 */
    int video_format;  /* +108 */
    int colour_description;  /* +112 */
    int colour_primaries;  /* +116 */
    int transfer_characteristics;  /* +120 */
    int matrix_coefficients;  /* +124 */
    int display_horizontal_size;  /* +128 */
    int display_vertical_size;  /* +132 */
    int scalable_mode;  /* +136 */
    int layer_id;  /* +140 */
    int lower_layer_prediction_horizontal_size;  /* +144 */
    int lower_layer_prediction_vertical_size;  /* +148 */
    int horizontal_subsampling_factor_m;  /* +152 */
    int horizontal_subsampling_factor_n;  /* +156 */
    int vertical_subsampling_factor_m;  /* +160 */
    int vertical_subsampling_factor_n;  /* +164 */
    int picture_mux_enable;  /* +168 */
    int mux_to_progressive_sequence;  /* +172 */
    int picture_mux_order;  /* +176 */
    int picture_mux_factor;  /* +180 */
    int group_start_code;  /* +184 */
    int drop_frame_flag;  /* +188 */
    int time_code_hours;  /* +192 */
    int time_code_minutes;  /* +196 */
    int time_code_seconds;  /* +200 */
    int time_code_pictures;  /* +204 */
    int closed_gop;  /* +208 */
    int broken_link;  /* +212 */
    int picture_start_code;  /* +216 */
    int temporal_reference;  /* +220 */
    int picture_coding_type;  /* +224 */
    int vbv_delay;  /* +228 */
    int full_pel_forward_vector;  /* +232 */
    int forward_f_code;  /* +236 */
    int full_pel_backward_vector;  /* +240 */
    int backward_f_code;  /* +244 */
    int extra_bit_picture;  /* +248 */
    int extra_information_picture;  /* +252 */
    char pad4b[4];  /* +256 */
    int f_code00;  /* +260 */
    int f_code01;  /* +264 */
    int f_code10;  /* +268 */
    int f_code11;  /* +272 */
    int intra_dc_precision;  /* +276 */
    int picture_structure;  /* +280 */
    int top_field_first;  /* +284 */
    int frame_pred_frame_dct;  /* +288 */
    int concealment_motion_vectors;  /* +292 */
    int q_scale_type;  /* +296 */
    int intra_vlc_format;  /* +300 */
    int alternate_scan;  /* +304 */
    int repeat_first_field;  /* +308 */
    int chroma_420_type;  /* +312 */
    int progressive_frame;  /* +316 */
    int composite_display_flag;  /* +320 */
    int v_axis;  /* +324 */
    int field_sequence;  /* +328 */
    int sub_carrier;  /* +332 */
    int burst_amplitude;  /* +336 */
    int sub_carrier_phase;  /* +340 */
    int load_chroma_intra_quantiser_matrix;  /* +344 */
    int load_chroma_non_intra_quantiser_matrix;  /* +348 */
    int frame_centre_horizontal_offset[3];  /* +352 */
    int frame_centre_vertical_offset[3];  /* +364 */
    int reference_select_code;  /* +376 */
    int forward_temporal_reference;  /* +380 */
    int backward_temporal_reference;  /* +384 */
    int lower_layer_temporal_reference;  /* +388 */
    int lower_layer_horizontal_offset;  /* +392 */
    int lower_layer_vertical_offset;  /* +396 */
    int spatial_temporal_weight_code_table_index;  /* +400 */
    int lower_layer_progressive_frame;  /* +404 */
    int lower_layer_deinterlaced_field_select;  /* +408 */
    int copyright_flag;  /* +412 */
    int copyright_identifier;  /* +416 */
    int original_or_copy;  /* +420 */
    int copyright_reserved;  /* +424 */
    int copyright_number_1;  /* +428 */
    int copyright_number_2;  /* +432 */
    int copyright_number_3;  /* +436 */
    char pad5[268];  /* +440 */
    int horizontal_size;  /* +708 */
    int vertical_size;  /* +712 */
    int mb_width;  /* +716 */
    int mb_height;  /* +720 */
    char pad724[4];  /* +724: Outbreak's */
    double dar;  /* +728: the display aspect ratio (Outbreak's) */
    double sar;  /* +736: the sample aspect ratio (Outbreak's) */
    double frame_rate_base; /* +744: pictures a second by the header's code (val_picrate[frame_rate_code]) */
    double frame_rate;      /* +752: that rate times (frame_rate_extension_n + 1) / (frame_rate_extension_d + 1) */
    int bit_rate;  /* +760 */
    int vbv_buffer_size;  /* +764 */
    char pad768[40];  /* +768 */
    int ext_state;  /* +808: reset by parseSec (DW4's +776 and 32 more here) */
    int expected_ext_id;  /* +812 */
    int scalable_seen;  /* +816 (DW4: +784) */
    int spatial_scalable_seen;  /* +820 */
    int blocks_per_macroblock;  /* +824 */
    char pad828[48];  /* +828: with these, dc_dct_pred_reset is at +876 (76 more than DW4's +800) */
    int dc_dct_pred_reset;  /* +876 */
    char pad804[12];  /* +804 */
    int intra_dc_mult;  /* +892 */
    char pad820[144];  /* +896: 16 bytes more in Outbreak (second_field is at +1056) */
    int padded_width;  /* +948 */
    int padded_height;  /* +952 */
    int half_width;  /* +956 */
    int half_height;  /* +960 */
    int second_field;  /* +964: 1 while decoding the second field of a field-coded frame */
    int field_parity;  /* +968: fields decoded since the last frame picture */
    char pad8[160];  /* +1064 */
    int rsv0;  /* +1224: cleared by M2VHDEC_InitHn */
    int rsv1[4];  /* +1228: cleared by M2VHDEC_InitHn, read nowhere */
    int header_level;  /* +1244: parseSec sets it */
    int rsv2;  /* +1248: cleared by M2VHDEC_InitHn */
    int shc_count;  /* +1252 */
    int sec_count;  /* +1172 */
    int udsc_count;  /* +1176 */
    int call_count;  /* +1180 */
    int gsc_count;  /* +1184 */
    int psc_count;  /* +1188 */
    int picture_count[4];  /* +1192 */
    char pad10[64];  /* +1208 */
    int error_count;  /* +1272 */
    int warning_count;  /* +1276 */
    char pad1280[12];  /* +1364: the state ends at +1376 in Outbreak (M2VHDEC_InitHn) */
} Mpeg2Ext;
/* The coded-picture fields of M2vPicAtr are enums in CRI's header, not int: their stores get an
 * alias set of their own, which lets m2vhdec_SetPicAtr's scheduler move the next int load from the
 * header state above them (its paired loads and early chroma_pos_h store depend on it). The
 * enumerator names follow ISO/IEC 13818-2. */
typedef enum M2vFrameRate {
    M2V_FRAME_RATE_FORBIDDEN = 0
} M2vFrameRate;
typedef enum M2vPicType {
    M2V_PICTYPE_I = 1,
    M2V_PICTYPE_P = 2,
    M2V_PICTYPE_B = 3,
    M2V_PICTYPE_D = 4
} M2vPicType;
typedef enum M2vPicStruct {
    M2V_PICSTRUCT_TOP_FIELD = 1,
    M2V_PICSTRUCT_BOTTOM_FIELD = 2,
    M2V_PICSTRUCT_FRAME = 3
} M2vPicStruct;
typedef enum M2vChromaFormat {
    M2V_CHROMA_420 = 1,
    M2V_CHROMA_422 = 2,
    M2V_CHROMA_444 = 3
} M2vChromaFormat;
/* The siting of the chroma samples (SfdChromaPos): M2V reports 0 horizontally and 1 vertically. */
typedef enum M2vChromaPos {
    M2V_CHROMAPOS_COSITED = 0,
    M2V_CHROMAPOS_CENTRE = 1
} M2vChromaPos;
typedef struct M2vPicAtr {
    int horizontal_size;  /* +0 */
    int vertical_size;  /* +4 */
    int mb_width;  /* +8 */
    int mb_height;  /* +12 */
    M2vFrameRate frame_rate_code;  /* +16 */
    int temporal_reference;  /* +20 */
    M2vPicType picture_coding_type;  /* +24 */
    int drop_frame_flag;  /* +28 */
    int time_code_hours;  /* +32 */
    int time_code_minutes;  /* +36 */
    int time_code_seconds;  /* +40 */
    int time_code_pictures;  /* +44 */
    int gsc_count;  /* +48 */
    int shc_count;  /* +52 */
    M2vPicStruct picture_structure;  /* +56 */
    M2vChromaFormat chroma_format;  /* +60 */
    int progressive_frame;  /* +64 */
    int top_field_first;  /* +68 */
    int repeat_first_field;  /* +72 */
    M2vChromaPos rsv[2];  /* +76: the chroma sample positions; not written by m2vhdec_SetPicAtr */
} M2vPicAtr;
/* called with the header level (MPV_UDLVL_*) after user data was put to its stream joint */
typedef void (*M2vUsrDatFn)(void *obj, int level);
/* where the user data of one header level goes: the stream joint it is put to, and the callback told
 * when it was */
typedef struct M2vUsrSj {
    struct SfdSj *sj;
    M2vUsrDatFn fn;
    void *obj;
} M2vUsrSj;
/* the buffer the user data in front of a picture is copied to, and the length copied */
typedef struct M2vPicUsr {
    char *buf;
    int size;
    int len;
} M2vPicUsr;
typedef void (*M2vCondFn)();

/* A decoder handle: its state, error record and conditions, the attributes of the last picture, the user
 * data streams and the header state. */
typedef struct M2vObj {
    int stat;  /* +0: 1 free, 2 in use */
    M2vErrInf err;  /* +4 */
    M2vCondFn cond[16];  /* +24 */
    M2vPicAtr picatr;  /* +88 */
    char pad172[64];  /* +172 */
    M2vUsrSj usrsj[4];  /* +236 */
    M2vPicUsr picusr;  /* +284 */
    Mpeg2Ext ext;  /* +296 */
    char pad1672[24];  /* +1672: 1696 bytes in Outbreak */
} M2vObj;

extern void calcHvSize(Mpeg2Ext *);
extern void calcNumberOfFrameCentreOffsets(Mpeg2Ext *);
extern void calcPictureCodingExt(Mpeg2Ext *);
extern void derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate(Mpeg2Ext *);
extern void resetQuantiserMatrix(Mpeg2Ext *);


typedef struct M2vLibWork {
    M2vCondFn cond[16];  /* +0: conditions for new handles */
    int nobj;  /* +64 */
    M2vObj *obj;  /* +68 */
} M2vLibWork;

#define M2V_OBJ_WORK_SIZE 0x700

void M2V_Init(int nobj, char *work, unsigned int size);
void M2V_Finish(void);
char *M2V_GetVersionStr(void);
int M2V_IsDecodable(char *buf, int size);
M2vObj *M2V_Create(void);
void M2V_Destroy(M2vObj *hn);
void M2V_MbCbFn(void);
void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn);
int M2VLIB_CheckHn(M2vObj *hn);
void M2V_SetUsrSj(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj);
void M2V_SetPicUsrBuf(M2vObj *hn, char *buf, int size);
void M2V_GetPicUsr(M2vObj *hn, char **buf, int *size);

void M2VERR_Init(void);
void M2V_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj);
void M2V_GetErrInf(M2vObj *hn, M2vErrInf *inf);
int M2VERR_SetCode(M2vObj *hn, int code);

void M2V_SkipFrm(M2vObj *hn, struct SfdSj *sj);
void M2V_DecodeFrm(void);

void M2V_GetPicAtr(M2vObj *hn, M2vPicAtr *picatr);
void M2V_GetBitRate(M2vObj *hn, int *bit_rate);
void M2V_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved);
void M2V_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link);

void M2VHDEC_Init(void);
void M2VHDEC_InitHn(M2vObj *hn);
int M2V_DecodePicAtr(M2vObj *hn, struct SfdSj *sj);

#endif

#else
#ifndef DW4_CRI_M2V_H
#define DW4_CRI_M2V_H
/* Outbreak's layout of the MPEG-2 video decoder's types (from dw4/cri/m2v.h, offsets from Outbreak's code:
 * m2vhdec_SetPicAtr, M2V_GetBitRate, M2V_SetUsrSj, m2vlib_InitObjTbl). Its older Sofdec has a 84-byte picture
 * attribute record, no gap before the header state, and a 1696-byte handle. It uses m2v.h's include guard: a
 * file includes it first, and m2v.h then adds nothing. */

struct SfdSj;

/* CRI Sofdec's MPEG-2 video decoder (libmwsfde m2v_*.o): the decoder handle with its sequence, GOP and
 * picture header state (M2vObj), the picture attributes handed to callers (M2vPicAtr), the library
 * work (M2vLibWork) and the per-handle error record. */

typedef struct M2vErrInf {
    int (*func)(void *obj);
    void *obj;
    int code;
    int reserved[2];
} M2vErrInf;



typedef struct Mpeg2Ext {
    int sequence_header_code;  /* +0 */
    int horizontal_size_value;  /* +4 */
    int vertical_size_value;  /* +8 */
    int aspect_ratio_information;  /* +12 */
    int frame_rate_code;  /* +16 */
    int bit_rate_value;  /* +20 */
    int marker_bit;  /* +24 */
    int vbv_buffer_size_value;  /* +28 */
    int constrained_parameters_flag;  /* +32 */
    int load_intra_quantiser_matrix;  /* +36 */
    int load_non_intra_quantiser_matrix;  /* +40 */
    int sec_start_code;  /* +44: sequence_end_code, filled by parseSec */
    int udsc_start_code;  /* +48: user_data_start_code, filled by parseUdsc */
    int start_code;  /* +52 */
    int number_of_frame_centre_offsets;  /* +56 */
    char pad3[4];  /* +60: not touched by this parser */
    int extension_id;  /* +64 */
    int profile_and_level_indication;  /* +68 */
    int progressive_sequence;  /* +72 */
    int chroma_format;  /* +76 */
    int horizontal_size_extension;  /* +80 */
    int vertical_size_extension;  /* +84 */
    int bit_rate_extension;  /* +88 */
    int vbv_buffer_size_extension;  /* +92 */
    int low_delay;  /* +96 */
    int frame_rate_extension_n;  /* +100 */
    int frame_rate_extension_d;  /* +104 */
    int video_format;  /* +108 */
    int colour_description;  /* +112 */
    int colour_primaries;  /* +116 */
    int transfer_characteristics;  /* +120 */
    int matrix_coefficients;  /* +124 */
    int display_horizontal_size;  /* +128 */
    int display_vertical_size;  /* +132 */
    int scalable_mode;  /* +136 */
    int layer_id;  /* +140 */
    int lower_layer_prediction_horizontal_size;  /* +144 */
    int lower_layer_prediction_vertical_size;  /* +148 */
    int horizontal_subsampling_factor_m;  /* +152 */
    int horizontal_subsampling_factor_n;  /* +156 */
    int vertical_subsampling_factor_m;  /* +160 */
    int vertical_subsampling_factor_n;  /* +164 */
    int picture_mux_enable;  /* +168 */
    int mux_to_progressive_sequence;  /* +172 */
    int picture_mux_order;  /* +176 */
    int picture_mux_factor;  /* +180 */
    int group_start_code;  /* +184 */
    int drop_frame_flag;  /* +188 */
    int time_code_hours;  /* +192 */
    int time_code_minutes;  /* +196 */
    int time_code_seconds;  /* +200 */
    int time_code_pictures;  /* +204 */
    int closed_gop;  /* +208 */
    int broken_link;  /* +212 */
    int picture_start_code;  /* +216 */
    int temporal_reference;  /* +220 */
    int picture_coding_type;  /* +224 */
    int vbv_delay;  /* +228 */
    int full_pel_forward_vector;  /* +232 */
    int forward_f_code;  /* +236 */
    int full_pel_backward_vector;  /* +240 */
    int backward_f_code;  /* +244 */
    int extra_bit_picture;  /* +248 */
    int extra_information_picture;  /* +252 */
    char pad4b[4];  /* +256 */
    int f_code00;  /* +260 */
    int f_code01;  /* +264 */
    int f_code10;  /* +268 */
    int f_code11;  /* +272 */
    int intra_dc_precision;  /* +276 */
    int picture_structure;  /* +280 */
    int top_field_first;  /* +284 */
    int frame_pred_frame_dct;  /* +288 */
    int concealment_motion_vectors;  /* +292 */
    int q_scale_type;  /* +296 */
    int intra_vlc_format;  /* +300 */
    int alternate_scan;  /* +304 */
    int repeat_first_field;  /* +308 */
    int chroma_420_type;  /* +312 */
    int progressive_frame;  /* +316 */
    int composite_display_flag;  /* +320 */
    int v_axis;  /* +324 */
    int field_sequence;  /* +328 */
    int sub_carrier;  /* +332 */
    int burst_amplitude;  /* +336 */
    int sub_carrier_phase;  /* +340 */
    int load_chroma_intra_quantiser_matrix;  /* +344 */
    int load_chroma_non_intra_quantiser_matrix;  /* +348 */
    int frame_centre_horizontal_offset[3];  /* +352 */
    int frame_centre_vertical_offset[3];  /* +364 */
    int reference_select_code;  /* +376 */
    int forward_temporal_reference;  /* +380 */
    int backward_temporal_reference;  /* +384 */
    int lower_layer_temporal_reference;  /* +388 */
    int lower_layer_horizontal_offset;  /* +392 */
    int lower_layer_vertical_offset;  /* +396 */
    int spatial_temporal_weight_code_table_index;  /* +400 */
    int lower_layer_progressive_frame;  /* +404 */
    int lower_layer_deinterlaced_field_select;  /* +408 */
    int copyright_flag;  /* +412 */
    int copyright_identifier;  /* +416 */
    int original_or_copy;  /* +420 */
    int copyright_reserved;  /* +424 */
    int copyright_number_1;  /* +428 */
    int copyright_number_2;  /* +432 */
    int copyright_number_3;  /* +436 */
    char pad5[268];  /* +440 */
    int horizontal_size;  /* +708 */
    int vertical_size;  /* +712 */
    int mb_width;  /* +716 */
    int mb_height;  /* +720 */
    char pad724[4];  /* +724: Outbreak's */
    double dar;  /* +728: the display aspect ratio (Outbreak's) */
    double sar;  /* +736: the sample aspect ratio (Outbreak's) */
    double unk744;  /* +744: val_picrate[frame_rate_code], set by the sequence extension */
    double unk752;  /* +752: that rate times (frame_rate_extension_n + 1) / (frame_rate_extension_d + 1) */
    int bit_rate;  /* +760 */
    int vbv_buffer_size;  /* +764 */
    char pad768[40];  /* +768 */
    int ext_state;  /* +808: reset by parseSec (DW4's +776 and 32 more here) */
    int expected_ext_id;  /* +812 */
    int scalable_seen;  /* +816 (DW4: +784) */
    int spatial_scalable_seen;  /* +820 */
    int blocks_per_macroblock;  /* +824 */
    char pad828[48];  /* +828: with these, dc_dct_pred_reset is at +876 (76 more than DW4's +800) */
    int dc_dct_pred_reset;  /* +876 */
    char pad804[12];  /* +804 */
    int intra_dc_mult;  /* +892 */
    char pad820[144];  /* +896: 16 bytes more in Outbreak (second_field is at +1056) */
    int padded_width;  /* +948 */
    int padded_height;  /* +952 */
    int half_width;  /* +956 */
    int half_height;  /* +960 */
    int second_field;  /* +964: 1 while decoding the second field of a field-coded frame */
    int field_parity;  /* +968: fields decoded since the last frame picture */
    char pad8[160];  /* +1064 */
    int rsv0;  /* +1224: cleared by M2VHDEC_InitHn */
    int rsv1[4];  /* +1228: cleared by M2VHDEC_InitHn, read nowhere */
    int header_level;  /* +1244: parseSec sets it */
    int rsv2;  /* +1248: cleared by M2VHDEC_InitHn */
    int shc_count;  /* +1252 */
    int sec_count;  /* +1172 */
    int udsc_count;  /* +1176 */
    int call_count;  /* +1180 */
    int gsc_count;  /* +1184 */
    int psc_count;  /* +1188 */
    int picture_count[4];  /* +1192 */
    char pad10[64];  /* +1208 */
    int error_count;  /* +1272 */
    int warning_count;  /* +1276 */
    char pad1280[12];  /* +1364: the state ends at +1376 in Outbreak (M2VHDEC_InitHn) */
} Mpeg2Ext;
/* The coded-picture fields of M2vPicAtr are enums in CRI's header, not int: their stores get an
 * alias set of their own, which lets m2vhdec_SetPicAtr's scheduler move the next int load from the
 * header state above them (its paired loads and early chroma_pos_h store depend on it). The
 * enumerator names follow ISO/IEC 13818-2. */
typedef enum M2vFrameRate {
    M2V_FRAME_RATE_FORBIDDEN = 0
} M2vFrameRate;
typedef enum M2vPicType {
    M2V_PICTYPE_I = 1,
    M2V_PICTYPE_P = 2,
    M2V_PICTYPE_B = 3,
    M2V_PICTYPE_D = 4
} M2vPicType;
typedef enum M2vPicStruct {
    M2V_PICSTRUCT_TOP_FIELD = 1,
    M2V_PICSTRUCT_BOTTOM_FIELD = 2,
    M2V_PICSTRUCT_FRAME = 3
} M2vPicStruct;
typedef enum M2vChromaFormat {
    M2V_CHROMA_420 = 1,
    M2V_CHROMA_422 = 2,
    M2V_CHROMA_444 = 3
} M2vChromaFormat;
/* The siting of the chroma samples (SfdChromaPos): M2V reports 0 horizontally and 1 vertically. */
typedef enum M2vChromaPos {
    M2V_CHROMAPOS_COSITED = 0,
    M2V_CHROMAPOS_CENTRE = 1
} M2vChromaPos;
typedef struct M2vPicAtr {
    int horizontal_size;  /* +0 */
    int vertical_size;  /* +4 */
    int mb_width;  /* +8 */
    int mb_height;  /* +12 */
    M2vFrameRate frame_rate_code;  /* +16 */
    int temporal_reference;  /* +20 */
    M2vPicType picture_coding_type;  /* +24 */
    int drop_frame_flag;  /* +28 */
    int time_code_hours;  /* +32 */
    int time_code_minutes;  /* +36 */
    int time_code_seconds;  /* +40 */
    int time_code_pictures;  /* +44 */
    int gsc_count;  /* +48 */
    int shc_count;  /* +52 */
    M2vPicStruct picture_structure;  /* +56 */
    M2vChromaFormat chroma_format;  /* +60 */
    int progressive_frame;  /* +64 */
    int top_field_first;  /* +68 */
    int repeat_first_field;  /* +72 */
    M2vChromaPos rsv[2];  /* +76: not written by m2vhdec_SetPicAtr */
} M2vPicAtr;
/* called with the header level (MPV_UDLVL_*) after user data was put to its stream joint */
typedef void (*M2vUsrDatFn)(void *obj, int level);
/* where the user data of one header level goes: the stream joint it is put to, and the callback told
 * when it was */
typedef struct M2vUsrSj {
    struct SfdSj *sj;
    M2vUsrDatFn fn;
    void *obj;
} M2vUsrSj;
/* the buffer the user data in front of a picture is copied to, and the length copied */
typedef struct M2vPicUsr {
    char *buf;
    int size;
    int len;
} M2vPicUsr;
typedef void (*M2vCondFn)();

/* A decoder handle: its state, error record and conditions, the attributes of the last picture, the user
 * data streams and the header state. */
typedef struct M2vObj {
    int stat;  /* +0: 1 free, 2 in use */
    M2vErrInf err;  /* +4 */
    M2vCondFn cond[16];  /* +24 */
    M2vPicAtr picatr;  /* +88 */
    char pad172[64];  /* +172 */
    M2vUsrSj usrsj[4];  /* +236 */
    M2vPicUsr picusr;  /* +284 */
    Mpeg2Ext ext;  /* +296 */
    char pad1672[24];  /* +1672: 1696 bytes in Outbreak */
} M2vObj;

extern void calcHvSize(Mpeg2Ext *);
extern void calcNumberOfFrameCentreOffsets(Mpeg2Ext *);
extern void calcPictureCodingExt(Mpeg2Ext *);
extern void calcDarSar(Mpeg2Ext *);
extern void resetQuantiserMatrix(Mpeg2Ext *);


typedef struct M2vLibWork {
    M2vCondFn cond[16];  /* +0: conditions for new handles */
    int nobj;  /* +64 */
    M2vObj *obj;  /* +68 */
} M2vLibWork;

#define M2V_OBJ_WORK_SIZE 0x700

void M2V_Init(int nobj, char *work, unsigned int size);
void M2V_Finish(void);
char *M2V_GetVersionStr(void);
int M2V_IsDecodable(char *buf, int size);
M2vObj *M2V_Create(void);
void M2V_Destroy(M2vObj *hn);
void M2V_MbCbFn(void);
void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn);
int M2VLIB_CheckHn(M2vObj *hn);
void M2V_SetUsrSj(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj);
void M2V_SetPicUsrBuf(M2vObj *hn, char *buf, int size);
void M2V_GetPicUsr(M2vObj *hn, char **buf, int *size);

void M2VERR_Init(void);
void M2V_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj);
void M2V_GetErrInf(M2vObj *hn, M2vErrInf *inf);
int M2VERR_SetCode(M2vObj *hn, int code);

void M2V_SkipFrm(M2vObj *hn, struct SfdSj *sj);
void M2V_DecodeFrm(void);

void M2V_GetPicAtr(M2vObj *hn, M2vPicAtr *picatr);
void M2V_GetBitRate(M2vObj *hn, int *bit_rate);
void M2V_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved);
void M2V_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link);

void M2VHDEC_Init(void);
void M2VHDEC_InitHn(M2vObj *hn);
int M2V_DecodePicAtr(M2vObj *hn, struct SfdSj *sj);

#endif

#endif
