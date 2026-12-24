/* BOTH GAMES | include > net_setup_patch_f1_decls.h */
#ifndef NET_SETUP_PATCH_F1_DECLS_H
#define NET_SETUP_PATCH_F1_DECLS_H

#include "common.h"

/* What the DNAS check of the network start calls. */
extern s32 D_0023C244;                /* the DNAS connection's last error */
s32 func_007437E0(s8 *step, s16 *time, s16 *progress, s8 install);
s32 Net_LoadOverlay(s32 mode);
void Net_setBGcolor();
void Net_fade_kill(void);
s32 close_net_screens_when_ready(void);
s32 Net_ReadyFlagGet(void);
s32 Net_fade_execute(s16 id, s32 frames, s16 in);
int Net_fade_check(void);
void Ncm_spr_BG_set(void);
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_DNAS_set(void);
void Ncm_spr_PRG_BAR_set(void);
void Ncm_spr_DNAS_ERR_set(void);
void Ncm_spr_kill(u32 flag);
void Ncm_spr_kill_all(void);
s32 is_confirm_pressed(void);

#endif
