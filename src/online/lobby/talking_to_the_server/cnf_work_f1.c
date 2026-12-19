// cc: mwcps2-3.0b38-030307 -O3
/* FILE 1 ONLY | online > lobby > talking to the server > cnf_work_f1.c */
/* NETWK.BIN, File 1: small functions of the work at net_common_w (File 2 keeps the same work behind a pointer, in its
 * cnf_work_f1.c).
 * Each function stands alone; read them in any order. */
#include "capcom/types_4.h"
#include "common.h"
#include "system.h"
#include "ps2mem.h"

typedef struct {
    u8 pad0;
    u8 unk1;                        /* 0x1: the step of one page */
    u8 unk2;                        /* 0x2: the step of another */
    u8 pad3;
    s16 unk4;                       /* 0x4 */
    s16 unk6;                       /* 0x6 */
} F1CnfWork;

extern F1CnfWork net_common_w[];
extern s8 D_0031F86F[];
void AreaFade_Start(s32);
void Ncm_spr_BG_set(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_set_diarog_m(void);
void Net_McWorkInit(void);
void Ncm_spr_SVAE_GAME_set(void);
void Ncm_mssage_disp_req(u8);
void Ncm_menu_disp_req(u8 id);
s32 is_confirm_pressed(void);
s32 is_cancel_pressed(void);
void Ncm_spr_kill(u32 flag);
void Ncm_spr_kill_all_ex_BG(void);
void Ncm_spr_set_diarog_b(void);
void Ncm_err_mssage_disp_req(u8);
/* One frame of a notice dialogue over the title picture: after 10 frames it waits for the player to accept it
   (is_confirm_pressed) or to cancel it. Returns 0 while it runs, 1 once accepted and -1 once cancelled.
   File 1 only. */
s32 func_00597570(void) {
    s32 r = 0;

    switch (net_common_w[0].unk1) {
    case 0:
        AreaFade_Start(0xA);
        net_common_w[0].unk1++;
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        net_common_w[0].unk6 = 0xA;
        Net_McWorkInit();
        break;
    case 1:
        if (net_common_w[0].unk6 > 0) {
            net_common_w[0].unk6--;
            if (net_common_w[0].unk6 == 0) {
                Ncm_spr_SVAE_GAME_set();
            }
        } else {
            Ncm_mssage_disp_req(0x35);
            Ncm_mssage_disp_req(1);
            Ncm_menu_disp_req(3);
            if (is_confirm_pressed() != 0) {
                net_common_w[0].unk1 = 3;
                Ncm_spr_kill(0x10000);
                Net_McWorkInit();
                net_common_w[0].unk4 = 0xF;
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x10000);
                net_common_w[0].unk4 = 1;
                net_common_w[0].unk1 = 0xA;
            }
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x35);
        if (net_common_w[0].unk4 > 0) {
            net_common_w[0].unk4--;
        }
        net_common_w[0].unk1++;
    case 4:
        r = 1;
        break;
    case 10:
        net_common_w[0].unk1++;
    case 11:
        r = -1;
        break;
    }
    return r;
}
/* One frame of the connection error message: after 20 frames it puts up the dialogue box and shows the message for the
   error code in D_0031F86F (-2, -3, -5 and -81 to -86 each have their own). It closes after 600 frames, or when the
   player accepts it once 120 frames have passed; returns 1 when it has closed.
   File 1 only. */
s32 func_00598B80(void) {
    s32 r = 0;

    switch (net_common_w[0].unk2) {
    case 0:
        (net_common_w[0].unk2)++;
        net_common_w[0].unk4 = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--net_common_w[0].unk4 <= 0) {
            net_common_w[0].unk2++;
            net_common_w[0].unk4 = 0x258;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 2:
        switch (D_0031F86F[0]) {
        case -2:
            Ncm_err_mssage_disp_req(3);
            break;
        case -3:
            Ncm_err_mssage_disp_req(4);
            break;
        case -5:
            Ncm_err_mssage_disp_req(5);
            break;
        case -81:
            Ncm_err_mssage_disp_req(1);
            break;
        case -82:
            Ncm_err_mssage_disp_req(2);
            break;
        case -83:
            Ncm_err_mssage_disp_req(6);
            break;
        case -84:
            Ncm_err_mssage_disp_req(7);
            break;
        case -85:
            Ncm_err_mssage_disp_req(8);
            break;
        case -86:
            Ncm_err_mssage_disp_req(0xC);
            break;
        }
        if (--net_common_w[0].unk4 <= 0) {
            net_common_w[0].unk2++;
        } else if (net_common_w[0].unk4 <= 0x1E0 && is_confirm_pressed() != 0) {
            net_common_w[0].unk2++;
        }
        break;
    case 3:
        (net_common_w[0].unk2)++;
    case 4:
        r = 1;
        break;
    }
    return r;
}

typedef struct {
    s16 x, y, w, h;
    s16 u0, v0, u1, v1;
    s16 colHi;
    u16 colLo;
} F1SprDef;                         /* 0x14 */

typedef struct {
    s16 x, y, w, h;
    s32 color;
    s16 u0, v0, u1, v1;
} F1SprDesc;

s32 Sprite2D_DrawTexRectScreen();

/* File 1 only. */
static inline s32 Value(s32 v) {
    return v;
}

/* Draws count sprite definitions, shifting each down by dy and trimming one pixel off the right texture edge.
   File 1 only. */
void func_00591AE0(F1SprDef *def, s32 count, long dy);
void func_00591AE0(F1SprDef *def, s32 count, long dy) {
    F1SprDesc d;
    s32 i;

    for (i = 0; i < count; i++) {
        d.x = def->x;
        d.y = def->y;
        d.y += (s16)dy;
        d.w = def->w;
        d.h = def->h;
        d.u0 = def->u0;
        d.v0 = def->v0;
        d.u1 = def->u1;
        d.u1 -= 1;
        d.v1 = def->v1;
        d.color = (def->colHi << 16) | Value(def->colLo); /* match: the helper keeps the two halves in the original's registers */
        def++;
        Sprite2D_DrawTexRectScreen(&d);
    }
}
