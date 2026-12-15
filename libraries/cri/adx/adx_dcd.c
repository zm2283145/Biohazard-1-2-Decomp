// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_dcd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_dcd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/adx_dcd.h"
#include "cri/cri_xpt_2.h"
#include "capcom/math_3.h"
#include "cri/string_5.h"
#define BSWAP_U16(_val) ((Uint16)((((_val & 0xFF00) >> 8)) | ((_val << 8) & 0xFF00)))
#define BSWAP_S16(_val) ((Sint16)((((_val & 0xFF00) >> 8)) | ((_val << 8) & 0xFF00)))

#define BSWAP_S32(_val)                                                                                                \
    ((Sint32)(((_val & 0xFF000000) >> 24) | ((_val << 24) & 0xFF000000) |                                              \
              (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00))))

Sint32 ADX_DecodeInfoExVer(ADXHeader* hdr, Sint32 arg1, Sint8* version, Sint8* flags);

// src: SF3 src/anniversary/cri/libadxe/adx_dcd.c ADX_DecodeInfoAinf
Sint32 ADX_DecodeInfoAinf(Uint8* hdr, Sint32 arg1, Sint32* arg2, ADX_UNK* arg3, Sint16* arg4, Sint16* arg5)  {
    Uint8 version;
    Sint8 flags;
    Sint32 temp_a2;
    Sint32 temp_t1;
    Sint32 err;
    Uint32 magic;

    *arg2 = 0;
    err = ADX_DecodeInfoExVer(hdr, arg1, &version, &flags);

    if (err != 0) {
        return err;
    }

    temp_a2 = 0x3C;

    if (version == 4) {
        temp_a2 = 0x48;
    }

    if (arg1 < temp_a2) {
        return -1;
    }

    if (BSWAP_U16(((Uint16*)hdr)[0]) != 0x8000) {
        return -2;
    }

    if (BSWAP_S16(((Sint16*)hdr)[1]) < (temp_a2 - 4)) {
        return -1;
    }

    temp_t1 = (version != 4) ? 0x14 : 0x20;
    temp_t1 += 4;

    magic = hdr[temp_t1 + 0] << 24 | hdr[temp_t1 + 1] << 16 | hdr[temp_t1 + 2] << 8 | hdr[temp_t1 + 3];
    temp_t1 += 4;

    // 'AINF' magic
    if (magic != 0x41494E46) {
        return -2;
    }

    *arg2 = BSWAP_S32(((Sint32*)(hdr + temp_t1))[0]);
    temp_t1 += 4;

    memcpy(arg3, hdr + temp_t1, sizeof(ADX_UNK));
    temp_t1 += sizeof(ADX_UNK);

    *arg4 = BSWAP_S16(((Sint16*)(hdr + temp_t1))[0]);
    temp_t1 += 4;

    arg5[0] = BSWAP_S16(((Sint16*)(hdr + temp_t1))[0]);
    temp_t1 += 2;

    arg5[1] = BSWAP_S16(((Sint16*)(hdr + temp_t1))[0]);
    temp_t1 += 2;

    return 0;
}

#if defined(TARGET_PS2)
#else
#endif
