/* BOTH GAMES | online > lobby > network settings > saved_settings_block.c */
/* NETWK.BIN: checks the saved network settings block and unpacks it into the game's settings.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c. */
#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "netwk_ver.h"
#include "netwk_ext_decls.h"

extern s32 gOptionsWorkMemory[];
void apply_saved_options(void);
extern u8 gSavedOptions[];
extern u8 gAutosaveOn[];
extern u8 gHasSuspendedGame[];
extern u8 gSystemSave[];
extern u8 gSuspendedGame[];
extern u8 gBootInfo[];
extern u8 gUpdatePatch[];
extern u8 gUpdatePatchInfo[];

#ifndef VERSION_F2
#include "mcjob.h"

/* The network screens' work (net_common_w), as far as load_net_settings_from_card uses it. */
typedef struct {
    u8 unk0[2];
    u8 step2;                       /* 0x2: the load's step */
    u8 unk3;                        /* 0x3 */
    s16 unk4;                       /* 0x4: a countdown */
    s16 unk6;                       /* 0x6: the card's result, then a countdown */
    u8 unk8[0x79 - 8];
    s8 unk79;                       /* 0x79: the card port */
} NetCardWork;

extern NetCardWork net_common_w;
extern s8 err_status_ng_err;               /* bit per port: no card (-0x100) */
extern s8 err_status_no_file;               /* bit per port: an unformatted or unusable card */
extern s8 err_status_no_card;               /* bit per port: no save (-0xFF) */
void Ncm_mssage_disp_req(s32 id);
s32 is_confirm_pressed(void);
s32 NetSettings_Unpack(void);

/* Reads the saved network settings from the memory card: tries a save to see which card is usable (port 0, then
   port 1 when port 0 has no card), then loads the settings block and unpacks it. On a card error shows the error's
   message for a while. Returns 1 when loaded, -1 after an error.
   File 1 only. */
s32 load_net_settings_from_card(void) {
    s32 r = 0;

    switch (net_common_w.step2) {
    case 0:
        net_common_w.unk4 = 0x14;
        net_common_w.step2++;
#ifdef VERSION_F1_US    /* US File 1 clears the work's two bytes first */
        net_common_w.unk3 = 0;
        net_common_w.unk79 = 0;
        err_status_no_card = 0;
        err_status_no_file = 0;
        err_status_ng_err = 0;
#else
        err_status_no_card = 0;
        err_status_no_file = 0;
        err_status_ng_err = 0;
        net_common_w.unk3 = 0;
        net_common_w.unk79 = 0;
#endif
        McActInit(0);
        break;
    case 1:
        Ncm_mssage_disp_req(NET_MSG(0x7B));
        if (--net_common_w.unk4 > 0) {
            net_common_w.step2++;
            McActSave0Set(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000, 1);
        }
        break;
    case 2:
        Ncm_mssage_disp_req(NET_MSG(0x7B));
        McActMain();
        net_common_w.unk6 = McActResult();
        switch (net_common_w.unk6) {
        case -0xFB:
        case 0:
            net_common_w.step2++;
            net_common_w.unk4 = 0x14;
        case -1:
            return 0;
        case -0xFF:
            err_status_no_card |= 1 << net_common_w.unk79;
            break;
        case -0xFE:
        case -0xFD:
        case -0xFC:
            err_status_no_file |= 1 << net_common_w.unk79;
            break;
        case -0x100:
            err_status_ng_err |= 1 << net_common_w.unk79;
            break;
        }
        if (err_status_no_card == 1) {
            net_common_w.step2 = 0xA;
            net_common_w.unk4 = 0x14;
        } else if ((err_status_no_card | err_status_no_file) == 1) {
            net_common_w.step2 = 0x14;
            net_common_w.unk4 = 0x14;
        } else {
            net_common_w.unk79 = !(err_status_ng_err & 1);
            net_common_w.step2 = 0x28;
            net_common_w.unk4 = 0x14;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(NET_MSG(0x7C));
        if (--net_common_w.unk4 > 0) {
            net_common_w.step2++;
            McActLoadSet(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
        }
        break;
    case 4:
        McActMain();
        net_common_w.unk6 = McActResult();
        switch (net_common_w.unk6) {
        case 0:
            if (NetSettings_Unpack() != 0) {
                goto bad;
            }
            net_common_w.step2++;
            net_common_w.unk4 = 0x12C;
        case -1:
            return 0;
        case -0xFF:
            net_common_w.step2 = 0xA;
            net_common_w.unk4 = 0x14;
            break;
        case -0xFE:
        case -0xFD:
        case -0xFC:
            net_common_w.step2 = 0x14;
            net_common_w.unk4 = 0x14;
            break;
        case -0x100:
        bad:
            net_common_w.step2 = 0x1E;
            net_common_w.unk4 = 0x14;
            break;
        }
        break;
    case 5:
        Ncm_mssage_disp_req(NET_MSG(0x7D));
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
        } else if (net_common_w.unk4 < 0xF0 && is_confirm_pressed() != 0) {
            net_common_w.step2++;
        }
        break;
    case 6:
        r = 1;
        break;
    case 0xA:
        Ncm_mssage_disp_req(NET_MSG(0x80));
        if (--net_common_w.unk6 <= 0) {
            net_common_w.step2++;
            net_common_w.unk4 = 0x12C;
        }
        break;
    case 0xB:
        Ncm_mssage_disp_req(NET_MSG(0x80));
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
        } else if (net_common_w.unk4 < 0xF0 && is_confirm_pressed() != 0) {
            net_common_w.step2++;
        }
        break;
    case 0xC:
        r = -1;
        break;
    case 0x14:
        Ncm_mssage_disp_req(NET_MSG(0x7F));
        if (--net_common_w.unk6 <= 0) {
            net_common_w.step2++;
            net_common_w.unk4 = 0x12C;
        }
        break;
    case 0x15:
        Ncm_mssage_disp_req(NET_MSG(0x7F));
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
        } else if (net_common_w.unk4 < 0xF0 && is_confirm_pressed() != 0) {
            net_common_w.step2++;
        }
        break;
    case 0x16:
        r = -1;
        break;
    case 0x1E:
        Ncm_mssage_disp_req(NET_MSG(0x7E));
        if (--net_common_w.unk6 <= 0) {
            net_common_w.step2++;
            net_common_w.unk4 = 0x12C;
        }
        break;
    case 0x1F:
        Ncm_mssage_disp_req(NET_MSG(0x7E));
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
        } else if (net_common_w.unk4 < 0xF0 && is_confirm_pressed() != 0) {
            net_common_w.step2++;
        }
        break;
    case 0x20:
        r = -1;
        break;
    case 0x28:
        Ncm_mssage_disp_req(NET_MSG(0x86));
        if (--net_common_w.unk6 <= 0) {
            net_common_w.step2++;
            net_common_w.unk4 = 0x12C;
        }
        break;
    case 0x29:
        Ncm_mssage_disp_req(NET_MSG(0x7E));
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
        } else if (net_common_w.unk4 < 0xF0 && is_confirm_pressed() != 0) {
            net_common_w.step2++;
        }
        break;
    case 0x2A:
        r = -1;
        break;
    }
    return r;
}
#endif
/* Returns -1 when one of the 16 option bytes from 0xC7D of the saved network settings is not 0, 1 or 2, else 0.
   Both games. */
s32 check_option_flags(s8 *p) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (p[i + 0xC7D] < 0 || p[i + 0xC7D] > 2) {
            return -1;
        }
    }
    return 0;
}

/* Undoes the scrambling of a saved data block in place; returns -1 for a wrong mark and -2 for a wrong sum.
   File 1 only. */
s32 NetSettings_Unscramble(u16 *block) {
    u16 key;
    s32 i;
    u16 expected;
    u16 sum;

    if (block[0] != F1_US(0x6756, 0x5963)) {    /* the block's mark */
        return -1;
    }
    key = block[1];
    sum = 0;
    expected = block[2];
    block += 4;
    for (i = 0; i < 0x1FE5C; i++) {
        *block ^= key;
        sum += *block;
        block++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
    if (expected != sum) {
        return -2;
    }
    return 0;
}

/* Unscrambles the save data loaded into the work memory and copies its parts into the game's settings and caches; -1
   when the block is bad.
   File 1 only. */
s32 NetSettings_Unpack(void) {
    u8 *block = (u8 *)(gOptionsWorkMemory[0] + 0x31F000);
    u8 *header = block + 8;
    u8 *data = block + 0x108;

    if (NetSettings_Unscramble((u16 *)block) < 0) {
        return -1;
    }
    memcpy(gSavedOptions, header + 8, 0x10);
    apply_saved_options();
    gAutosaveOn[0] = ((s8 *)header)[0x18];
    gHasSuspendedGame[0] = ((s8 *)header)[0x19];
#ifdef VERSION_F1_US_200 /* US File 1 v2.00 unpacks the suspended scenario byte and has no boot info */
    gSuspendedGameUnk1B[0] = ((s8 *)header)[0x1B];
#elif defined(VERSION_F1_US) /* US File 1 v1.01 unpacks the HDD file-source option */
    gFilesFromHddOption[0] = ((s8 *)header)[0x1A];
#endif
    memcpy(gSystemSave, data, 0x4234);
    if (gHasSuspendedGame[0] != 0) {
        memcpy(gSuspendedGame, data + 0x10000, 0x7000);
#ifndef VERSION_F1_US_200
        memcpy(gBootInfo, data + 0x17000, 0x30);
#endif
    } else {
        memset(gSuspendedGame, 0, 0x7000);
#ifndef VERSION_F1_US_200
        memset(gBootInfo, 0, 0x30);
#endif
    }
    memcpy(gUpdatePatch, data + 0x2FBC0, 0x8000);
    memcpy(gUpdatePatchInfo, data + 0x37BC0, 0x40);
    return 0;
}
