/* BOTH GAMES | include > cnf_work_f2_externs.h */
#ifndef CNF_WORK_F2_EXTERNS_H
#define CNF_WORK_F2_EXTERNS_H

#include "common.h"
#include "capcom/sprite.h"

extern u8 f2_D_005E5730[];
extern char D_005FCFC0[];
void set_blend_mode(s32, s32);
void Prim_ScrollSprite(Sprite *s, f32 u);
s32 CnfWork_RunCardSteps(void);
void start_net_screens(void);
s32 NetFront_RunModes(void);
extern s16 D_0031F866[];
extern char f2_D_005FCFE0[];
s32 flReloadTexture(s32 n, s32 *handles);
void Net_setBGcolor();
void AreaFade_Start(s32);
void register_unique_render_callback_up(void (*fn)(void));
void configure_stream_channel_level_ramp(s32, s32, s32);
extern u8 CNFile[]; /* the settings file in memory */
s32 Lobby_RunFrame(void);
extern u32 gMenuPadHeld[];
extern s32 gOptionsWorkMemory[];
extern char gBrowserStartUrl[];
void Browser_SetWorkArea();
extern f32 D_00249198, D_002491EC; /* match: float literals in small data, kept as data */
extern u8 gBrowserKeepAccount, gBrowserTopMode;

#endif
