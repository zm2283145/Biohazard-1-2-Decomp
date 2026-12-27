/* BOTH GAMES | online > lobby > network settings > settings_memory_card.c */
/* NETWK.BIN: the network settings screens' memory card calls: which slot is used,
   formatting, and checking and saving the game's and the settings' files. */
#define MemcardWork D_00308D74

#include "capcom/common_9.h"
#include "capcom/yn.h"
#include "capcom/types_4.h"
#include "settings_memory_card_decls.h"

typedef struct YN_MC {
    u8 _pad0[1];
    s8 state;       /* 0x1 */
    u8 _pad2[3];
    s8 slot;        /* 0x5 */
} YN_MC;

typedef struct MC_W {
    u8 _pad0[0xA4];
    s32 busy;       /* 0xA4 */
    u8 _padA8[0xB4 - 0xA8];
} MC_W;

extern MC_W MemcardWork;
s32 yn_mc_error_conv(s32);
void McActListSet(int, char *, u8 *);

char lit_230_00541190[16] = "BISLPM-65286NET";

/* Formats the card in the chosen slot: -2 while it runs or the card is busy, then the result's code.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0053AF00
s32 Yn_McFormat(YN_MC *w) {
    s32 result;

    switch (w->state) {
    case 0:
        if (w->slot >= 2) {
            return -15;
        }
        if (MemcardWork.busy != 0) {
            break;
        }
        w->state++;
        McActInit(0);
        McActFormatSet(w->slot);
    case 1:
        McActMain();
        result = McActResult();
        if (result != -1) {
            w->state = 0;
            return yn_mc_error_conv(result);
        }
        break;
    }
    return -2;
}

/* Chooses the memory card slot.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0053AFC0
void yn_mc_set_current(YN_MC *w, s8 slot) {
    w->slot = slot;
}

/* The card slot that yn_mc_set_current chose.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AC99F0
// src: MH1 0x0053AFD0
s32 yn_mc_get_current(YnCardCheck *check) {
    return check->slot;
}

/* Looks for the network settings (BWNETCNF) on the card in the chosen slot: -2 while it runs, -1 when it is done,
   otherwise an error code.
   File 1 JP/US + File 2 only.
   Both games. */
s32 yn_mc_ynfile_check(YN_MC *w) {
    s32 result;

    switch (w->state) {
    case 0:
        if (w->slot >= 2) {
            return -15;
        }
        w->state++;
        McActInit(0);
        McActListSet(w->slot, D_005FE6A8, table);
    case 1:
        McActMain();
        result = McActResult();
        if (result == -1) {
            break;
        }
        w->state = 0;
        if (result < 0) {
            return yn_mc_error_conv(result);
        }
        return -1;
    }
    return -2;
}

/* An empty function in the original.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0053B0C0
void yn_mc_gmfile_current_set(void) {
}

/* Looks for the game's network settings file on the card in the chosen slot: -2 while it runs or the card is busy,
   -1 once done, otherwise an error code.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0053B0D0
s32 Yn_McGmfileCheck(YN_MC *w) {
    s32 result;

    switch (w->state) {
    case 0:
        if (w->slot >= 2) {
            return -15;
        }
        if (MemcardWork.busy != 0) {
            break;
        }
        w->state++;
        McActInit(0);
        McActListSet(w->slot, lit_230_00541190, table);
    case 1:
        McActMain();
        result = McActResult();
        if (result != -1) {
            w->state = 0;
            if (result < 0) {
                return yn_mc_error_conv(result);
            }
            return -1;
        }
        break;
    }
    return -2;
}

/* Saves nothing and answers that it is done.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0053B1B0
s32 yn_mc_gmfile_save(void) {
    return -1;
}

/* Maps the card task's error codes to the settings screens' own.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AC9AE0
// src: MH1 0x0053B1C0
s32 yn_mc_error_conv(s32 err) {
    switch (err) {
    case 0:
        return -1;
    case -1:
        return -2;
    case -256:
        return -3;
    case -255:
        return -4;
    case -254:
        return -5;
    case -253:
        return -7;
    case -252:
        return -6;
    default:
        return -3;
    }
}
