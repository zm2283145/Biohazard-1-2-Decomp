/* BOTH GAMES | include > network_screens_decls.h */
#ifndef NETWORK_SCREENS_DECLS_H
#define NETWORK_SCREENS_DECLS_H

#include "common.h"
#include "netwk_cnfwork.h"
#include "ctrl.h"

int FullFade_IsRunning();
void FullFade_Start(s32, u32, s32);
s32 Render_ApplyState(u8 cmd, u32 arg);
extern u8 gNetReadyFlag[];
void configure_stream_channel_level_ramp(s32, s32, s32);
void stop_three_stream_channels(void);
extern u8 CNFile[]; /* the settings block */
extern u8 gNetCommonStep[]; /* the step */
extern u8 gNetCommonSub[];
void request_bank12_sound_by_event(s32 id);
extern s32 gMenuPadRepeat[];
void load_font_and_start_text_list(u32 mode);
void McActInit(s32 layout);
extern u32 gOptionsWorkMemory[];
s32 flReloadTexture(s32 n, s32 *handles);
extern u8 D_0068C62E[], D_0068C62F[];
typedef struct {
u8 unk0[2];
s8 countA;
s8 countB;
u8 unk4[0xC];
u8 idA[8];
u8 kindA[8];
u8 idB[8];
u8 kindB[8];
} NetMsgQueues;
extern NetMsgQueues gNetMsgQueues;
extern s8 gBrowserKeepAccount;
extern u8 gLobbyRecord[];
extern u8 keep_mmbb_id[], keep_mmbb_password[]; /* copies of the saved login id and password while they are cleared */


/* The network screens' work: File 2 reaches it through gNetCnfWork. */
#ifdef VERSION_F2
#define NET_WORK (*gNetCnfWork)
#else
#define NET_WORK net_common_w
#endif
/* The network screens' sprite sets: each sprite is ten 16-bit values (x, y, w, h, the texture's corners, the
   colour's two halves), as Monster Hunter's net_spr_data tables are. */
#ifdef VERSION_F2
extern s16 f2_D_005E3670[], D_005E3690[], f2_D_005E36E0[], D_005E3720[], D_005E3760[], D_005E37A0[];
extern s16 D_005E3860[], D_005E3880[], D_005E38D0[], f2_D_005E38F0[], D_005E3920[], f2_D_005E3950[];
extern s16 D_005E3990[], f2_D_005E39D0[], D_005E39F0[], f2_D_005E3AB0[], D_005E3AF0[], D_005E3B10[];
extern s16 D_005E3B50[];
extern u16 f2_D_005E36C0[];    /* the cursor: its texture corners are read unsigned */
extern s32 D_005E3B70[][4];   /* a menu row's x and widths by layout */
extern s16 D_005E3BA0[][4];   /* the dialog box's row positions by size */
extern s16 D_005E3BB8[][2];   /* the cursor's x and width by layout */
#else
extern s16 D_005E4B90[], D_005E4BB0[], D_005E4C00[], D_005E4C40[], D_005E4C80[], D_005E4CC0[];
extern s16 D_005E4D80[], D_005E4DA0[], D_005E4DF0[], D_005E4E10[], D_005E4E40[], D_005E4E70[];
extern s16 D_005E4EB0[], D_005E4EF0[], D_005E4F10[], D_005E4FD0[], D_005E5010[], D_005E5030[];
extern s16 D_005E5070[];
extern u16 D_005E4BE0[];    /* the cursor: its texture corners are read unsigned */
extern s32 D_005E5090[][4];   /* a menu row's x and widths by layout */
extern s16 D_005E50C0[][4];   /* the dialog box's row positions by size */
extern s16 D_005E50D8[][2];   /* the cursor's x and width by layout */
#endif
/* match: the callers pass 16-bit tables and an int (Monster Hunter's disp_spr_sub_sub(s16 *d, int n, int y)); the
   definition in network_save_dialog.c matches only with a sprite struct and a long */
void Sprites_DrawShifted(s16 *sprites, s32 count, s32 dy);
s32 use_net_picture(s32 i);
void Net_disp_net_name(u32 kind);
void disp_spr_sub(s32 part);
void draw_help_page(s32 n);
void draw_short_help_page(s32 n);
void draw_menu_page_lines(u32 page);
void func_1B5EE0(s32 layer);

void *memcpy(void *, const void *, unsigned int);
void Ncm_spr_kill2(s32 mask);
void Ncm_spr_set_diarog_s(void);
void queue_net_item_kind2(u8 id);
extern NetCommonWork *D_0023B618; /* the settings work whose name (unk88) NetMenu_ChooseConnection edits */
extern char D_0068C5A0[];          /* the typed name, before its dictionary terms are masked */
extern char D_005F4B80[];          /* "%s" */
extern s8 LoadedDeviceType;
s32 Chat_CanSend(char *);
void set_unused_net_part(void);
void open_first_window(void);
s32 func_0058E1E0(void);
void func_0058E1F0(void);
void func_0058E200(s32 x, s32 y, char *text, s32 size, s32 mode);
s32 NetFile_SaveToCard(void);
int strlen(const char *);
int sprintf(char *, const char *, ...);

/* What ms_net_patch_set (File 1) uses. */
/* The update patch's record (0x18 bytes), in the settings file and at gUpdatePatchInfo. */
typedef struct {
    char id[0xA];
    char unkA[4];
    u8 unkE[6];
    s32 size;                       /* 0x14: the patch's size in bytes */
} UpdatePatchRecord;
s32 func_00743F50();                /* the DNAS program's patch download and save steps, called by address */
s32 func_00743E10();
s32 func_007437E0();
extern s32 D_0023C0D0;
extern s32 D_0023C0E4;
extern s32 D_0023C244;              /* the DNAS connection's last error */
extern u8 D_00639ACC[];
extern s32 D_00639AC8[];
extern u8 D_00639ADC[];
extern u8 gUpdatePatchInfo[], gUpdatePatch[], gUpdatePatchWork[];
s32 ms_net_patch_set(void);
void Ncm_spr_DNAS_ERR_set(void);
void Ncm_spr_DNAS_set(void);

/* What File 2's ms_net_patch_set uses: the main program's patch pointers (kept as numbers), the installer's steps
   (INSDNAS.BIN, called by address) and File 2's own data. */
extern s32 gCurrentUpdatePatch[], gCurrentUpdatePatchWork[], gCurrentUpdatePatchInfo[];
s32 func_006AF1D0();
s32 SaveScreen_RunF2();
extern u8 D_006357CC[], D_006357DC[], D_00672AB0[];
extern s32 D_006357C8[];

#endif
