// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhdr_scan3.c */
/* CRI MPV movie decoder: reading a picture's headers and the user data between them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c. */
#define mpv_DecPicHdr mpvhdec_DecPscSj
#define mpv_DecSeqHdr mpvhdec_DecShcSj
#define mpv_ReportError MPVERR_SetCode
#define mpv_StartLower MPVM2V_DecodePicAtr
#define mpvhook_SetUsrSj M2V_SetUsrSj
#define mpvhook_SetPicUsrBuf M2V_SetPicUsrBuf
#define mpvhook_DecodePicAtr M2V_DecodePicAtr
#define mpvhook_GetPicUsr M2V_GetPicUsr
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/stdlib_2.h"
#include "cri/mpvbits.h"

/* Opens the reader on src like BITS_INIT, then brings the bit position under 32. */
#define BITS_INIT_HDR(src, cur, nxt, pos, rp) \
    { \

void mpv_GetLowerInf(MpvHn *hn) {
    M2vPicAtr inf;
    int bitRate;
    int vbvSize, vbvDelay, reserved;
    int closedGop, brokenLink;

    M2V_GetPicAtr(hn->lower, &inf);
    M2V_GetBitRate(hn->lower, &bitRate);
    M2V_GetVbvBufSiz(hn->lower, &vbvSize, &vbvDelay, &reserved);
    M2V_GetLinkFlg(hn->lower, &closedGop, &brokenLink);
    /* member by member, as the game's code does: a struct assignment copies doublewords */
    hn->picInf.horizontal_size = inf.horizontal_size;
    hn->picInf.vertical_size = inf.vertical_size;
    hn->picInf.mb_width = inf.mb_width;
    hn->picInf.mb_height = inf.mb_height;
    hn->picInf.frame_rate_code = inf.frame_rate_code;
    hn->picInf.temporal_reference = inf.temporal_reference;
    hn->picInf.picture_coding_type = inf.picture_coding_type;
    hn->picInf.drop_frame_flag = inf.drop_frame_flag;
    hn->picInf.time_code_hours = inf.time_code_hours;
    hn->picInf.time_code_minutes = inf.time_code_minutes;
    hn->picInf.time_code_seconds = inf.time_code_seconds;
    hn->picInf.time_code_pictures = inf.time_code_pictures;
    hn->picInf.gsc_count = inf.gsc_count;
    hn->picInf.shc_count = inf.shc_count;
    hn->picInf.picture_structure = inf.picture_structure;
    hn->picInf.chroma_format = inf.chroma_format;
    hn->picInf.progressive_frame = inf.progressive_frame;
    hn->picInf.top_field_first = inf.top_field_first;
    hn->picInf.repeat_first_field = inf.repeat_first_field;
    hn->picInf.rsv[0] = inf.rsv[0];
    hn->picInf.rsv[1] = inf.rsv[1];
    hn->bitRate = bitRate;
    hn->vbvBufferSize = vbvSize / 2048;
    hn->vbvDelay = vbvDelay;
    hn->closedGop = closedGop;
    hn->brokenLink = brokenLink;
}
