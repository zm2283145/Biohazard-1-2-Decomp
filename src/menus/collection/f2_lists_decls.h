/* FILE 2 ONLY | src/menus/collection/f2_lists_decls.h */
#ifndef F2_LISTS_DECLS_H
#define F2_LISTS_DECLS_H

#include "ctrl.h"
extern Ctrl gMenuPad;

/* --- include/engine_controllers_and_keyboard_decls.h --- */
/* BOTH GAMES | include > engine_controllers_and_keyboard_decls.h */
#ifndef ENGINE_CONTROLLERS_AND_KEYBOARD_DECLS_H
#define ENGINE_CONTROLLERS_AND_KEYBOARD_DECLS_H

#include "common.h"
#include "ctrl.h"
#include "pad.h"
#include "task.h"

/* A pad's analog configuration: a, b and c are its three dead-zone values (flPADConfigSet). */
typedef struct {
    s16 a, b, c, d;
} PadCfg;

extern PadCfg gDefaultPadConfig[]; /* default analog setting */
extern PadCfg gPadConfigs[1];
s32 tarPADInit(void);
s32 flPADInitialize(void);
void flPADWorkClear(void);
void flPADConfigSet(PadCfg *cfg, s32 i);
void flPADConfigSetACRtoXX(s32 i, s16 a, s16 b, s16 c);
void flpad_ram_clear(void *dst, s32 size);
extern u8 D_0023BADC;
s32 PADDeviceInit(void);
void PADPortOpen(s32 port, s32 slot, PadPort *pp);
s32 UsbKb_RunSetupStep(void);
void build_menu_input_snapshot(void);
extern u8 gFixedAnalogSwitch;
u8 is_known_pad_in_port0(void);
s32 is_pad_connected(s32 n);
u8 lever_analog_to_digital(PadStick *s);
s32 poll_pad_identify(void);
void poll_port0_pad(void);
void ps2PADWorkClear(void);
u8 * read_usb_keyboard(void);
void repeat_menu_directions(Ctrl *c);
void run_vibration_task(Task *t);
void start_vibration_pattern_ungated(s32 port, s32 n);
void tarPADFixedAnalogSelectSwitch(u8 v);
void update_player_ctrls(void);
extern u8 D_00292B80[]; /* socket buffer */
extern s32 gPadOpenMode; /* which controllers to open: -1 port 1 only, 0 every port of a multitap... */
extern PadVec D_00239F10;
extern s32 gPadSlotsPerPort; /* slots per port */
extern Input flpad_root[1];
extern u8 D_0023BAAC; /* a controller of a known type is in */
extern u32 gPadButtonBits[]; /* the game's button bits, in libpad2 order */
extern f32 D_00239CAC; /* stick scale */
extern f32 D_002491B4; /* 2 pi */
extern u8 gStickDirectionBits[]; /* direction bits for 16 angles */
extern u8 gDpadCancelTable[]; /* d-pad: opposite directions cancel */
s32 scePad2GetButtonProfile(s32 socket, u8 *profile);
s32 sceVibGetProfile(s32 socket, u8 *info); /* libdbc: actuator info */
extern PadMap gDigitalPadMap[16]; /* map for a digital pad */
extern PadMap gAnalogPadMap[16]; /* map for an analog pad */
void tarPADDestroy(void);
s32 sceUsbKbSync(s32 a, s32 *st);
s32 sceUsbKbInit(s32 *max);

#endif

/* --- include/engine_files_and_disc_decls.h --- */
/* BOTH GAMES | include > engine_files_and_disc_decls.h */
#ifndef ENGINE_FILES_AND_DISC_DECLS_H
#define ENGINE_FILES_AND_DISC_DECLS_H

#include "common.h"
#include "model.h"
#include "task.h"

void apply_overlay_patch(s32 id);
void begin_resource_root_switch(s32 hdd);
void build_disc_path(char *dst, const char *name);
void build_hdd_file_path(char *dst, const char *name);
void build_model_from_nbd_header(Slot1468 *m, void *buf, u8 mode, s16 *tex);
void build_partition_name(char *dst, const char *name, s32 key);
void check_game_file_sizes(void);
s32 delete_game_partition(void);
s32 delete_hdd_partition(void);
void empty_adjacent_archive_startup_hook(void);
void empty_room_archive_hook(void);
void end_power_off_thread(void);
s32 find_data_archive_member(const char *path);
s32 get_file_length(const char *name);
s32 get_install_check_result(void);
s32 is_overlay_loaded(s32 id, s32 slot);
void load_nbd_bundle_by_name(const char *name, Slot1468 *m, s32 id, u32 flags);
void load_nbd_model_sections(const char *name, Slot1468 *m, s16 *tex, s32 id, s32 mode, u32 flags, s32 motion);
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base);
void load_nested_archive_partition(const char *name, void *ptinfo, s32 ptid, s32 afs);
void load_netbio_partitions(void);
void load_netdnas_overlay(void);
void load_overlay(u32 ovl);
void load_overlay_5_and_record(void);
void load_room_nbd_bundle(u8 room, u8 a, u8 b);
s32 mount_hdd_partition_pfs0(s32 mode);
void ps2HddPowerOffSet(void);
s32 read_default_archive_member(const char *name, void *buf);
s32 read_room_file_by_number(s32 n, void *buf);
void reset_host_file_system(const char *host, const char *prefix);
s32 run_hdd_check_screen(Task *t);
s32 run_hdd_install_step(f32 *out);
void select_room_archive(u32 room);
s32 service_resource_root_switch(void);
void set_up_files_and_sound(void);
void set_up_hdd_driver_stack(void);
void switch_file_source_hdd_or_disc(s32 hdd);
s32 unmount_pfs0(void);

#endif

/* --- include/engine_memory_cards_decls.h --- */
/* BOTH GAMES | include > engine_memory_cards_decls.h */
#ifndef ENGINE_MEMORY_CARDS_DECLS_H
#define ENGINE_MEMORY_CARDS_DECLS_H

#include "common.h"

void close_card_sockets(void);
void Card_SetUpScreen(s32 mode, s32 kind);
s32 SaveScreen_Run(void);
void func_001C2A50(s32 mode, s32 kind);
void scramble_save_image(u16 *s);
s32 unscramble_save_image(u16 *s);

#endif

/* --- include/engine_sound_types.h --- */
/* BOTH GAMES | include > engine_sound_types.h */
#ifndef ENGINE_SOUND_TYPES_H
#define ENGINE_SOUND_TYPES_H

#include "common.h"

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} SdrSlot;

/* The queue's request fields, each reached from its own address. */
typedef struct {
    s8 v;
    u8 pad[11];
} SdrQueueByte;

typedef struct {
    s16 v;
    u8 pad[10];
} SdrQueueHalf;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 bB;
} SeInfo;               /* 0x0C */

typedef struct {
    s32 count; /* pieces */
    u8 *seqs[4]; /* each piece's sequences */
    s32 seqSize; /* sequence bytes so far */
    s32 waveSize; /* wave bytes so far */
    u8 *seqBase; /* where the sequences go */
    u8 *waveBase; /* where the waves go */
} SeMerge;

/* Sony .hd sound bank headers as Capcom's HdMerge reads them (Monster Hunter's decomp, mh1-xbox
   src/main/sound/hdmerge_nm.c, MIT licence: LICENSES/borrowed-mh1.txt; layout from the Sony SDK's .hd format, field
   names are guesses). */
typedef struct HDVERS {
    s32 creator;
    s32 type;
    u32 size;
    u16 reserved;
    u8 major;
    u8 minor;
} HDVERS;

typedef struct HDHEAD {
    s32 creator;
    s32 type;
    u32 size;
    u32 header_size;            /* 0x0C */
    u32 body_size;              /* 0x10 */
    s32 prog;                   /* 0x14 */
    s32 sset;                   /* 0x18 */
    s32 smpl;                   /* 0x1C */
    s32 vagi;                   /* 0x20 */
    s32 setb;                   /* 0x24 */
} HDHEAD;

typedef struct HDCHUNK {
    s32 creator;
    s32 type;
    u32 size;
    u32 max;
} HDCHUNK;

typedef struct HDLIST {
    s32 creator;
    s32 type;
    u32 size;
    u32 max;                    /* 0x0C highest index */
    s32 offset[1];              /* 0x10 [max + 1], -1 = unused */
} HDLIST;

typedef struct HDVAGI {
    u32 offset;
    u16 rate;
    u8 loop;
    u8 reserved;
} HDVAGI;

typedef struct HDSMPL {
    u16 vag;
    u8 vel_low;
    u8 vel_fade;
    u8 vel_high;
    s8 vel_pitch;
    u8 vel_pitch_center;
    u8 vel_pitch_curve;
    s8 vel_amp;
    u8 vel_amp_center;
    u8 vel_amp_curve;
    u8 base_note;
    s8 detune;
    s8 panpot;
    u8 group;
    u8 priority;
    u8 volume;
    u8 reserved;
    u16 adsr1;
    u16 adsr2;
    s8 key_ar;
    u8 key_ar_center;
    s8 key_dr;
    u8 key_dr_center;
    s8 key_sr;
    u8 key_sr_center;
    s8 key_rr;
    u8 key_rr_center;
    s8 key_sl;
    u8 key_sl_center;
    u16 pitch_lfo_delay;
    u16 pitch_lfo_fade;
    u16 amp_lfo_delay;
    u16 amp_lfo_fade;
    u8 pitch_lfo_depth;
    u8 amp_lfo_depth;
} HDSMPL;

typedef struct HDSSET {
    u8 vel_curve;
    u8 vel_low;
    u8 vel_high;
    u8 n;
    u16 smpl[1];
} HDSSET;

typedef struct HDPROG {
    u32 split;
    u8 n;
    u8 split_size;
    u8 volume;
    s8 panpot;
    s8 transpose;
    s8 detune;
    s8 key_pan;
    u8 key_pan_center;
    u8 attr;
    u8 reserved;
    u8 lfo_wave;
    u8 lfo_wave2;
    u8 lfo_phase;
    u8 lfo_phase2;
    u8 lfo_random;
    u8 lfo_random2;
    u16 lfo_freq;
    u16 lfo_freq2;
    s16 lfo_pitch;
    s16 lfo_pitch2;
    s16 lfo_amp;
    s16 lfo_amp2;
    s8 x20;
    s8 x21;
    s8 x22;
    s8 x23;
} HDPROG;

typedef struct HDSPLIT {
    u16 sset;
    u8 range_low;
    u8 fade;
    u8 range_high;
    u8 number;
    u16 bend_low;
    u16 bend_high;
    s8 key_pitch;
    u8 key_pitch_center;
    s8 key_amp;
    u8 key_amp_center;
    s8 key_pan;
    u8 key_pan_center;
    u8 volume;
    s8 panpot;
    s8 transpose;
    s8 detune;
} HDSPLIT;

typedef struct HDINFO {
    u8 *top;                    /* 0x00 */
    HDVERS *vers;               /* 0x04 */
    HDHEAD *head;               /* 0x08 */
    s32 setb;                   /* 0x0C */
    HDLIST *prog;               /* 0x10 */
    HDLIST *sset;               /* 0x14 */
    HDLIST *smpl;               /* 0x18 */
    HDLIST *vagi;               /* 0x1C */
} HDINFO;

#endif

/* --- include/engine_sound_decls.h --- */
/* BOTH GAMES | include > engine_sound_decls.h */
#ifndef ENGINE_SOUND_DECLS_H
#define ENGINE_SOUND_DECLS_H

#include "common.h"
#include "object.h"

s32 SdrAllMute(s32 mute);
s32 SdrAllStop(void);
s32 SdrChkSendReq(s32 nowait);
s32 SdrDmaLoadReq(u32 bank, u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2);
s32 SdrGetState(u32 cmd, s32 arg);
s32 SdrMasterVol(u8 ch, u16 vol);
s32 SdrPortClr(s32 port);
s32 SdrSeCancel(u32 key);
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch);
s32 SdrSeMasterVol(u16 vol);
s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag);
s32 SdrSendReq(s32 nowait);
s32 SdrSetOutputMode(s32 stereo);
s32 SdrSetRev(u32 core, u32 mode, s16 depth, u8 delay, u8 feedback);
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
void clear_enemy_sound_state(void);
s32 enqueue_sound_bank_load(char *name, s32 slot);
s32 find_archive_name_in_table(char **table, s32 n, const char *name);
s32 flSndControll(s32 nowait);
void flSndJointInit(u8 *seqs, u8 *waves);
s32 flSndSetRev(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback);
void FrontEnd_LoadSoundBank2(void);
void init_engine_audio_and_banks(void);
s32 install_merged_sound_bank_and_wait(u8 *data, u8 *work, u32 slot);
void load_common_sound_bank(void);
void load_download_sound_bank(void);
s32 load_enemy_sounds_step(u8 *types);
void load_s01_npc00_sound_bank_slot13(s32 unused);
void load_shop_sound_bank(void);
void load_start_sound_bank(void);
s32 lookup_sound_archive_name(const char *name);
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
void play_bank_sound_default(s32 id, s32 bank);
s32 play_collection_picture_sound(s32 i);
s32 query_sound_bank_request_state(s32 i);
void request_bank2_sound_unremapped(f32 *pos, s32 id, s32 flag);
void request_bank_twelve_sound_by_event(s32 id);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_three(void);
void request_bank_zero_sound_event_two(void);
void request_bank_zero_sound_event_zero(void);
void SoundBank_ServiceQueue(void);
void stage_enemy_sound_bank_data(u8 *src, s32 size, s32 size2);
void wake_thread_on_alarm(s32 id, u16 time, void *thread);

void cScriptBase_sm_printf(const char *fmt, ...);
void *func_631920(u8 type, u8 num);     /* GAME.BIN */
f32 func_634380(DrawObjFull *p, f32 *pos);
void service_room_sound_spatial();
extern u8 D_002170A0[];
extern s32 D_00239F1C;                /* semaphore: state channel */
extern s8 D_00239F91;
extern s32 D_00292FC0[4];             /* state request buffer */
extern s32 D_00295B48[];
extern HDINFO D_003089D0;           /* the merged bank's header and chunks (Capcom's name, Monster Hunter's symbols) */
extern s16 D_006FC730[]; /* (GAME.BIN) per scenario: the sound for each of bank 2's */
extern s16 D_006FC8D0[];
extern s16 D_006FCA70[];
extern s16 D_006FCC10[];
extern s16 D_006FCDB0[];
extern s8 D_006FCF50[][2]; /* (GAME.BIN) per NPC model: [1] its footstep sound's offset */
extern s8 D_006FD080[][3]; /* (GAME.BIN) per character and costume */
extern s32 gAdxmLockCount;      /* disc hold count */
extern char gCommonBankName[];   /* "common" */
extern char gDirAndNameFmt[];   /* "%s%s" */
extern char *gDogSoundFiles[];  /* type 2 */
extern char gDownloadBankName[];   /* "download" */
extern char *gEnemySoundFilesHigh[];  /* by type (from 0x3A) */
extern s8 gEnemySoundLoadStep[5];    /* [0]: the step: 0 the common files, 1 to 4 the room's enemy types, then done */
extern char gEnemyTqFileFmt[];   /* "%senemy.tq" */
extern char gEnemyTsbFileFmt[];   /* "%senemy.tsb" */
extern char *gEnemyType3SoundFiles[];  /* type 3: one of two */
extern s16 gLastRemappedSound; /* the last such sound */
extern char gNpcBankName[]; /* "s01_npc00" */
extern char *gRatSoundFiles[];  /* type 4 */
extern char gResultBankName[];   /* "result" */
extern char gSdrAllMuteOverflowMsg[];   /* "SDR: SdrAllMute: Warning: sndque overflow!\n" */
extern char gSdrAllStopOverflowMsg[]; /* "SDR: SdrAllStop: Warning: sndque overflow!\n" */
extern s32 gSdrCommandSema;                /* semaphore: command channel */
extern s32 gSdrConnected;                /* connected */
extern char gSdrConnectedMsg[];   /* "Connected to TamsoftSoundDriver: Version %d.%d (C)Tamsoft\n" */
extern char gSdrDelayThreadAlarmMsg[];   /* "SDR: SdrDelayThread: Error: SetAlarm faild.\n" */
extern char gSdrDmaLoadAlignMsg[]; /* "SDR: SdrDmaLoadReq: Error: Dma address invalid. (use 16byte alignment)\n" */
extern char gSdrDmaLoadBankMsg[]; /* "SDR: SdrDmaLoadReq: Error: tbl_idx over.\n" */
extern char gSdrDmaLoadOverflowMsg[]; /* "SDR: SdrDmaLoadReq: Warning: sndque overflow!\n" */
extern char gSdrDmaLoadSizeMsg[]; /* "SDR: SdrDmaLoadReq: Error: Dma size over.\n" */
extern char gSdrGetStateSendRpcMsg[];   /* "SDR: SdrGetStateSend: Error: Rpc faild.\n" */
extern char gSdrInitGetBindMsg[];   /* "SDR: SdrInit: Error: TSNDGET_DEV: sceSifBindRpc faild.\n" */
extern char gSdrInitGetSemaMsg[];   /* "SDR: SdrInit: Error: SmId_get faild.\n" */
extern char gSdrInitSendBindMsg[];   /* "SDR: SdrInit: Error: TSNDDRV_DEV: sceSifBindRpc faild.\n" */
extern char gSdrInitSendSemaMsg[];   /* "SDR: SdrInit: Error: SmId_send faild.\n" */
extern char gSdrMakebuff8LengthMsg[]; /* "SDR: snddrv.c: makebuff8: Error: Length over\n" */
extern char gSdrMakebuffExtLengthMsg[]; /* "SDR: snddrv.c: makebuff_ext: Error: Length invalid\n" */
extern char gSdrMakebuffLengthMsg[]; /* "SDR: snddrv.c: makebuff: Error: Length over\n" */
extern char gSdrMasterVolOverflowMsg[];   /* "SDR: SdrMasterVol: Warning: sndque overflow!\n" */
extern char gSdrPortClrOverflowMsg[]; /* "SDR: SdrPortClr: Warning: sndque overflow!\n" */
extern char gSdrSeCancelOverflowMsg[];   /* "SDR: SdrSeCancel: Warning: sndque overflow!\n" */
extern char gSdrSeChgOverflowMsg[];   /* "SDR: SdrSeChg: Warning: sndque overflow!\n" */
extern char gSdrSeMasterVolOverflowMsg[];   /* "SDR: SdrSeMasterVol: Warning: sndque overflow!\n" */
extern char gSdrSeReqOverflowMsg[];   /* "SDR: SdrSeReq: Warning: sndque overflow!\n" */
extern char gSdrSendReqBuffOverflowMsg[]; /* "SDR: SdrSendReq: Caution: sbuff overflow. ..." */
extern char gSdrSendReqRpcMsg[]; /* "SDR: SdrSendReq: Error: Rpc faild.\n" */
extern char gSdrSetOutputModeOverflowMsg[]; /* "SDR: SdrSetOutputMode: Warning: sndque overflow!\n" */
extern char gSdrSetRevCoreMsg[]; /* "SDR: SdrSetRev: Error: core invalid.\n" */
extern char gSdrSetRevModeMsg[]; /* "SDR: SdrSetRev: Error: mode invalid.\n" */
extern char gSdrSetRevOverflowMsg[]; /* "SDR: SdrSetRev: Warning: sndque overflow!\n" */
extern char gSdrUnknownCommandMsg[]; /* "SDR: snddrv.c: sending_req: Error: unknown command\n" */
extern char gShopBankName[];   /* "shop" */
extern char gSndDataOverMsg[]; /* "SND DATA OVER!" */
extern char gSndExtension[];   /* ".snd" */
extern char gSndFileNameFmt[];   /* "%s.snd" */
#ifdef VERSION_F2
extern char D_0023DB30[];        /* "../data/rom/sound/ps2/snd/%s.snd" */
#endif
extern u8 *gSndStageBodyBase;
extern u32 gSndStageBodyUsed;
extern u8 *gSndStageHeadBase;
extern u32 gSndStageHeadUsed;
extern u8 *gSndStageHeads[4];
extern s32 gSoundBankFileHandle[];
extern u8 gSoundBankSlotUsed[];     /* the queue's slotUsed bytes: 1 once a bank's load has been queued */
extern char gSoundDirectory[];   /* "data\\rom\\sound\\ps2\\snd\\" */
extern char *gSoundPartitionNames[];  /* partition 3's names */
extern char gStartBankName[];   /* "start" */
extern s32 sbuff_idx[];
extern s32 sque_r_idx[];
extern volatile s32 sque_w_idx[];   /* queue write index; all nine of sdr.c's writers read it again on every use */
#ifdef VERSION_F2
extern char *gRoomPartNames[];
#endif

extern SdrQueueByte D_00292DC4[], D_00292DC5[], D_00292DC8[];
extern SdrQueueHalf D_00292DC6[];
extern HDINFO D_003089F0[16];       /* the banks being merged (Capcom's name, Monster Hunter's symbols) */
extern SeInfo gBankSoundTable[14][128];
extern SdrSlot sndque_tbl[32];

#ifdef VERSION_F2
extern char *D_00219E10[];  /* File 2's name table for this lookup (0x73D names) */
#endif
void adxm_lock_counted(void);
void play_footstep_sound(DrawObjFull *o, s8 kind);
extern u8 D_48C001[];
extern u8 D_003137F5[]; /* GS memory for movies: 2 a movie's */
void clear_one_room_sound_work_record(void *s);

#ifdef VERSION_F2
extern char D_002479E0[], D_002479F8[];     /* the bank's directory and extension */
extern u8 D_00724131[][0x14];
/* (GAME.BIN) per scenario: the sound for each of bank 2's */
extern s16 D_73D0D0[], D_73D290[], D_73D450[], D_73D610[], D_73D990[], D_73D7D0[], D_73DB50[], D_73DD10[];
#endif

#endif

/* --- include/menus_collection_types.h --- */
/* BOTH GAMES | include > menus_collection_types.h */
#ifndef MENUS_COLLECTION_TYPES_H
#define MENUS_COLLECTION_TYPES_H

#include "common.h"
#include "demoui.h"

typedef struct {
    s32 base;               /* 0x00 */
    s32 n;                  /* 0x04 */
    s32 unk8;
    s32 unkC;
    u8 *rec;                /* 0x10 */
} PackTable;

typedef struct {
    u16 unk0;
    u16 n;                  /* 0x2 */
    u16 unk4;
    s16 id;                 /* 0x6 */
} UnlockItem;

typedef struct {
    u16 id;
    u16 unk2;
} RecordLine;

typedef struct {
    s16 x;
    s16 y;
} MenuPos;

typedef struct {
    s16 x;
    s16 y;
} PagePos;

/* A record's pictures (D_0055CA30 by its id): its pages and each page's picture. */
typedef struct {
    s16 pages;              /* 0x0 */
    s16 moves;              /* 0x2: 0 the first page is shown by itself */
    s16 pic[1];             /* 0x4 */
} RecordPics;

typedef struct {
    s16 page;
    s16 unk2;
} RecordPage;

typedef struct {
    u16 x, y, w, h;
} MenuRect;

/* A record's pages (14 bytes). */
typedef struct {
    s16 id;             /* the picture (D_0055DF90) */
    s16 n;              /* its sprites */
} PagePic;

typedef struct {
    u16 count;          /* 0x0: pages */
    PagePic page[3];    /* 0x2 */
} RecordPages;          /* 0xE */

/* The records' list window's lists (0x7A bytes each). */
typedef struct {
    s16 n;
    s16 id[0x3C];
} RecordList;

/* The groups shown (0x7A bytes each; D_005A40C2 views them from count). */
typedef struct {
    s16 id;                 /* 0x0: -1 free */
    s16 count;              /* 0x2 */
    s16 line[0x3B];         /* 0x4 */
} RecordGroup;

/* A box of the menu's background: what to draw, its place and its size. */
typedef struct {
    s16 v[3];
    s16 x;                  /* 0x6 */
    s16 y;                  /* 0x8 */
    s16 w;                  /* 0xA */
    s16 h;                  /* 0xC */
} MenuBox;

/* The subtitle files added to others. */
typedef struct {
    s32 b;
    s32 c;
    s32 d;                  /* -1: the movie's own */
} SubtitleAdd;

/* The US and PAL discs save one more option (gOptions.unkEC), and what follows the edited options in the screens'
   work is 8 bytes further on. The offsets below are Japan's. */
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define F2_WEST_SCREEN
#define SCREEN_MORE 8
#else
#define SCREEN_MORE 0
#endif

typedef struct {
    u8 unk0[0x14];
    u8 sound;               /* 0x14 */
    u8 bgmVol;              /* 0x15 */
    u8 seVol;               /* 0x16 */
    u8 unk2C;               /* 0x17 */
    u8 vibration;           /* 0x18 */
    u8 brightness;          /* 0x19 */
    s8 adjustX;             /* 0x1A */
    s8 adjustY;             /* 0x1B */
#ifdef F2_WEST_SCREEN
    u8 unkEC;               /* 0x1C on the US and PAL discs */
#endif
    s8 unk3D;               /* 0x1C */
} SavedOptions;

typedef struct {
    u8 unk0[8];
    s8 state;               /* 0x8 */
    u8 unk9;
    s8 back;                /* 0xA: nonzero steps to the previous row or entry */
    s8 wrapped;             /* 0xB: set when an entry moves around the end */
    u8 unkC[0x14 - 0xC];
    s32 unk14;              /* 0x14 */
    u8 unk18[0x2D98 - 0x18];
    UiElem elems[0x1A];     /* 0x2D98 */
    u8 unk34E8[0x759C - 0x34E8];
    s32 unk759C;            /* 0x759C */
    u8 unk75A0[0x77CC - 0x75A0];
    s32 place[10];          /* 0x77CC: each entry's place on the wheel */
    f32 from[10];           /* 0x77F4: where its move starts */
    f32 to[10];             /* 0x781C: and ends */
    s32 phase[10];          /* 0x7844: each move's easing angle */
    f32 angle[10];          /* 0x786C */
    s32 phaseStep[10];      /* 0x7894 */
    f32 step[10];           /* 0x78BC: per frame */
    s32 near[10];           /* 0x78E4: the move is shorter than 100 */
    s32 n;                  /* 0x790C: entries */
    s32 unk7910;            /* 0x7910 */
    u8 unk7914[0x8B40 - 0x7914];
    s32 count[8];           /* 0x8B40: as PickWork's */
    s32 shown;              /* 0x8B60: the row's count on show */
    u8 unk8B64[0xACF4 - 0x8B64];
    s32 unkACF4;            /* 0xACF4: as RowsWork's */
} WheelListWork;

/* The task as the wheel functions read it: the entry at the cursor and the costume picked. */
typedef struct {
    u8 unk0[0xC];
    u8 first;               /* 0xC */
    u8 unkD;                /* 0xD */
} WheelState;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x20 + SCREEN_MORE - 6];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[4];
    s32 unk34;
    u8 unk38[0x60 - 0x38];
    s32 unk60;
    u8 unk64[4];
    s32 unk68;
    u8 unk6C[0x15C - 0x6C];
    s32 wait;           /* 0x15C */
    u8 unk160[0x624 + SCREEN_MORE * 2 - 0x160];
} PageMenu;

typedef struct {
    s16 v[6];
} Item12;

/* A text's place and width. */
typedef struct {
    s16 x, y, w;
} TextSpan;

/* A player's record counts in the system save (0x964 apart). */
typedef struct {
    u16 count[6];
    u8 unkC[0x964 - 0xC];
} PlayCounts;

typedef struct {
    u16 x, y, w, h;
} UiBox;

/* An item shown from the shop (D_00567F00, five bytes each): its group, then MovieSubtitles_Start's four. */
typedef struct {
    s8 group;
    u8 a, b, c, d;
} ShopShow;

/* The choice screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 chosen;              /* 0x1: sel's box is lit */
    u8 unk2[2];
    u16 sel;                /* 0x4 */
    u8 unk6[0x170 + SCREEN_MORE - 6];
    s32 nChoices;           /* 0x170 */
    s32 other;              /* 0x174: the second layout */
} ChoiceWork;

typedef struct {
    s32 tex;            /* 0x0: its texture (rescache id - 0x2600) */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;             /* 0xC */

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */

typedef struct {
    u8 unk0[4];
    u16 pick;           /* 0x04: the records menu's line */
    u8 unk6[0x18 - 6];
    s32 tex[0x10];      /* 0x18 */
    s32 unk58;          /* 0x58 */
    u8 unk5C[4];
    s32 unk60;          /* 0x60 */
    u8 unk64[0x154 + SCREEN_MORE - 0x64];
    s32 wait;           /* 0x154: frames left */
    u8 unk158[4];
    s32 unk15C;         /* 0x15C */
} MenuWork;

/* An entry of the records lists (0x14 bytes). */
typedef struct {
    s8 who;             /* 0x00: -1: all three */
    u8 unk1;
    u16 bit;            /* 0x02: its flag */
    s32 cost;           /* 0x04: the points to buy it */
    u8 unk8[0x10 - 8];
    u16 id;             /* 0x10 */
    u8 unk12[2];
} RecordEntry;

/* The sound screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[3];
    u16 line;               /* 0x6 */
    u8 unk8[0x14 - 8];
    u8 sound;               /* 0x14 */
    u8 bgmVol;              /* 0x15 */
    u8 seVol;               /* 0x16 */
    u8 unk17[0x168 + SCREEN_MORE - 0x17];
    s32 timer;              /* 0x168 */
} SoundWork;

/* The files that unlock things (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */

/* A list's scroll bar for page kind (0-4): its line count (0x158), the bar's share of 200 (13 lines show) and
   its step per line. */
typedef struct {
    u8 unk0[0x158 + SCREEN_MORE];
    s32 lines;          /* 0x158 */
    u8 unk15C[0x170 - 0x15C];
    f32 bar;            /* 0x170 */
    f32 step;           /* 0x174 */
} MenuList;

/* The records screens' view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 kind;               /* 0x4: single play, network play or the third */
    u16 page;               /* 0x6: its category, 0 to 4 */
    u16 scroll;             /* 0x8: the first line shown */
    u8 unkA[0x158 + SCREEN_MORE - 0xA];
    s32 lines;              /* 0x158 */
} RecordsScreenWork;

/* The settings screens' view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 unk3;
    u8 unk4[2];
    u16 line;               /* 0x6: the picked line */
    u16 unk8;
    u16 unkA;
    u8 sound;               /* 0xC: mono or stereo */
    u8 bgmVol;              /* 0xD */
    u8 seVol;               /* 0xE */
    u8 padType;             /* 0xF: controller layout A to F */
    u8 vibration;           /* 0x10 */
    u8 brightness;          /* 0x11: being set */
    s8 adjustX;             /* 0x12: the screen position being set */
    s8 adjustY;             /* 0x13 */
    u8 savedBrightness;     /* 0x14: as it was on entry */
    u8 unk15;
    u8 unk16[0x15C + SCREEN_MORE - 0x16];
    s32 unk15C;             /* 0x15C */
    s32 timer;              /* 0x160: frames left in the step */
} SettingsScreenWork;

/* The options screen's work (D_0023BE40, at the task's 0x224). */
typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x18 - 6];
    s32 unk18;          /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x154 + SCREEN_MORE - 0x24];
    s32 timer;          /* 0x154: frames left in the step */
    u8 unk158[4];
    s32 unk15C;
    u8 unk160[0x168 - 0x160];
    s32 itemCount;      /* 0x168: lines to pick from */
    s32 extended;       /* 0x16C: set when the longer list is shown */
    u8 unk170[0x17C - 0x170];
    s32 unk17C;         /* 0x17C: frames counted while unk15C is set (and flag 0x52 clear) */
    s32 unk180;
    u8 unk184[4];
} OptionWork;           /* 0x188 */

/* The records screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 pick;               /* 0x4 */
    u16 unk6;
    u16 unk8;
    u8 unkA[0x15C + SCREEN_MORE - 0xA];
    s32 timer;              /* 0x15C */
    s32 count;              /* 0x160 */
    u8 unk164[0x178 - 0x164];
    f32 knob;               /* 0x178 */
    f32 per;                /* 0x17C */
    u8 unk180[0x198 - 0x180];
    s32 unk198[2];          /* 0x198: per player */
    s32 unk1A0[2];          /* 0x1A0: per player */
    s32 unk1A8;
    s32 unk1AC;
    s32 list[0xB];          /* 0x1B0: the player's opened entries */
    s32 nList;              /* 0x1DC */
    s32 unk1E0;
    s32 unk1E4;
    u8 unk1E8[4];
    s32 nRows;              /* 0x1EC */
    s32 unk1F0;
    s32 unk1F4;
    u8 unk1F8[4];
    s32 rows[0x104];        /* 0x1FC: the items listed */
    u8 unk60C[4];
    s32 unk610;
    s32 unk614;
} RecordWork;

/* The sound settings screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[3];
    u16 line;               /* 0x6: the picked line */
    u8 unk8[0x17 - 8];
    u8 unk17;               /* 0x17: below 6 */
    u8 vibration;           /* 0x18 */
    u8 unk19[0x168 + SCREEN_MORE - 0x19];
    s32 timer;              /* 0x168 */
} SettingWork;

/* The save-data screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3: which answer func_001C2A50's question starts on */
    u8 unk4[2];
    u16 line;               /* 0x6: 0 and 1 ask, 2 the setting */
    u8 unk8[0x164 + SCREEN_MORE - 8];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
    u8 unk16C[0x190 - 0x16C];
    s32 unk190;             /* 0x190 */
} DataWork;

/* A yes/no step in the screen's work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3 */
    u8 unk4[2];
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC[0x164 + SCREEN_MORE - 0xC];
    s32 unk164;
    s32 timer;              /* 0x168 */
} ConfirmWork;

/* The brightness screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[0x19 - 3];
    u8 brightness;          /* 0x19: the value being set */
#ifdef F2_WEST_SCREEN
    u8 unk1A[0x24 - 0x1A];
    u8 previous;            /* 0x24 */
    u8 unk1E;
    u8 unk1F[0x16C - 0x26];
#else
    u8 unk1A[0x1D - 0x1A];
    u8 previous;            /* 0x1D: the value on entry */
    u8 unk1E;
    u8 unk1F[0x164 - 0x1F];
#endif
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
} BrightnessWork;

/* The screen position screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[0x1A - 3];
    s8 adjustX;             /* 0x1A */
    s8 adjustY;             /* 0x1B */
    u8 unk1C[0x164 + SCREEN_MORE - 0x1C];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
} AdjustWork;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x20 + SCREEN_MORE - 6];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x15C - 0x38];
    s32 timer;          /* 0x15C: frames left in the step */
    u8 unk160[0x170 - 0x160];
    s32 itemCount;      /* 0x170: lines to pick from */
    s32 extended;       /* 0x174: set when the longer list is shown */
    u8 unk178[0x184 - 0x178];
    s32 unk184;
    s32 unk188;
    u8 unk18C[4];
    s32 unk190;
    s32 unk194;
} OptionMenu;

/* The brightness screen's view of D_0023BE40. */
typedef struct {
    u8 unk0[0x19];
    u8 brightness;          /* 0x19: being set */
} BrightMenu;

/* The demo overlay's screen work (D_0023BE40; File 1 0x0023BE40, File 2 0x0024B08C): each menu screen lays out its own
   work there, so it is one of these at a time. */
typedef union DemoScreenWork {
    MenuWork menu;
    MenuList list;
    RecordsScreenWork records;
    SettingsScreenWork settings;
    OptionWork option;
    SoundWork sound;
    ChoiceWork choice;
    SavedOptions saved;
    RecordWork record;
    SettingWork setting;
    DataWork data;
    ConfirmWork confirm;
    BrightnessWork brightness;
    AdjustWork adjust;
    PageMenu page;
    OptionMenu optionMenu;
    BrightMenu brightMenu;
} DemoScreenWork;

extern DemoScreenWork *D_0023BE40;

#endif

/* --- include/menus_title_screen_types.h --- */
/* BOTH GAMES | include > menus_title_screen_types.h */
#ifndef MENUS_TITLE_SCREEN_TYPES_H
#define MENUS_TITLE_SCREEN_TYPES_H

#include "common.h"
#include "demoui.h"
#include "sprite2d.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 unk4;
} PageWork;

typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
    s8 unk3;            /* 0x03 */
    s8 unk4;            /* 0x04 */
    u8 unk5;
    s8 unk6;            /* 0x06 */
    u8 unk7;
    s16 timer;           /* 0x08: timer */
    s16 unkA;           /* 0x0A */
    u8 cursor;            /* 0x0C */
    u8 subSel;          /* 0x0D: the costume (or extra character) picked for the character at the cursor */
    u8 rowSel;          /* 0x0E: the row picked on the difficulty and partner screens (difficulty: gBootInfo[2]) */
    u8 rows;            /* 0x0F: how many rows that screen shows (2, more when unlocked) */
    s32 tex[16];        /* 0x10: texture handles (six from demo_com.tex) */
    u16 held;           /* 0x50 */
    u16 pressed;        /* 0x52 */
    u16 repeat;         /* 0x54: pressed or repeating */
    u16 heldStick;      /* 0x56: with the left stick as the d-pad */
    u16 pressedStick;   /* 0x58 */
    u16 any;            /* 0x5A */
    s32 skip;           /* 0x5C: start was pressed */
    s32 pulsePhase;          /* 0x60 */
    s32 chosenEntry;          /* 0x64 */
    s32 savedChoice;          /* 0x68 */
    s32 unk6C;          /* 0x6C */
    s32 launch;         /* 0x70: set to start the chosen game at the end of the frame (start_chosen_game) */
#ifdef VERSION_F2
    u8 visible[16];     /* 0x74: menu pictures shown */
    s32 itemTex[16];    /* 0x84: their textures */
#else
    u8 visible[13];     /* 0x74: menu pictures shown */
    u8 unk81[3];
    s32 itemTex[13];    /* 0x84: their textures */
    u8 unkB8[0xC];
#endif
    Sprite2D items[10]; /* 0xC4: 0 background, 1 frame, 2 flash, 3 logo, 4.. the menu entries */
    u8 unk18C[0x204 - 0x18C];
    s16 sel;            /* 0x204: entry being highlighted */
    s16 blink;          /* 0x206 */
    u8 unk208[4];
    s32 unk20C;         /* 0x20C */
    s32 demo;           /* 0x210: attract movie to play next */
    u8 unk214[0x224 - 0x214];
#ifdef VERSION_F2
    s8 f2_unk224[4];    /* File 2's is 0x228 bytes (0x225: func_00550AD0's step) */
#endif
} TitleWork;

typedef struct {
    u8 unk0[4];
#ifdef VERSION_F2
    TitleWork *title;   /* 0x04: File 2 only; its fields sit 4 higher from here, 0x24 from elems, 0x138 from anim
                           and 0x140 from items */
#endif
    s8 state;           /* 0x04 */
    s8 sel;             /* 0x05: yes/no */
    s8 sub;             /* 0x06 */
    s8 unk7;            /* 0x07 */
    u16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    u16 nav;            /* 0x0C: pressed or repeating */
    u8 unkE[2];
    s32 timer;          /* 0x10 */
    u8 unk14[0xC];
    s32 timer2;         /* 0x20 */
    s32 unk24;
    s32 shown[35];      /* 0x28 */
    s32 unkB4;
    s32 file[35];       /* 0xB8: the save files listed (-1: none) */
    s32 score[35];      /* 0x144: capped at 9999 */
    s32 unk1D0[35];     /* 0x1D0 */
    s32 files;          /* 0x25C */
    s32 cur;            /* 0x260 */
    f32 fx[35];         /* 0x264: the wheel's turn */
    f32 tx[35];         /* 0x2F0 */
    s32 angle[35];      /* 0x37C */
    s32 speed[35];      /* 0x408 */
    f32 dx[35];         /* 0x494 */
    f32 dh[35];         /* 0x520 */
    f32 dw[35];         /* 0x5AC */
    f32 dy[35];         /* 0x638 */
    u8 unk6C4[0x750 - 0x6C4];
    s32 order[35];      /* 0x750: the files' places on the wheel */
    s32 order2[35];     /* 0x7DC: during a turn */
    u8 unk868[0x8F4 - 0x868];
    s32 tex[0x1B];      /* 0x8F4: select.tex pictures */
    u8 unk960[0x974 - 0x960];
#ifdef VERSION_F2
    u8 f2_unk974[0x20];
#endif
    UiElem elems[283];  /* 0x974 */
    u8 unk590C[0x7574 - 0x590C];
    s32 extraCount;     /* 0x7574: extra characters unlocked (File 2: 0x7598, the opened unlock files) */
#ifdef VERSION_F2
    s32 f2_unk759C;     /* 0x759C */
#endif
    s32 extras[0x80];   /* 0x7578 (File 2: 0x75A0) */
    u8 unk7778[0x77A0 - 0x7778];
#ifdef VERSION_F2
    u8 f2_unk77C8[4];
    s32 wheel[10];      /* 0x77CC: the wheel entries' places (File 2's wheel has up to ten) */
    f32 cfx[10];        /* 0x77F4: the wheel's turn */
    f32 ctx[10];        /* 0x781C */
    s32 cangle[10];     /* 0x7844 */
    f32 cshown[10];     /* 0x786C: cfx as a whole number, where each entry is drawn */
    s32 cspeed[10];     /* 0x7894 */
    f32 cdx[10];        /* 0x78BC */
    s32 cnear[10];      /* 0x78E4: the entry's move is shorter than 100 */
    s32 wheelCount;     /* 0x790C: entries on the wheel */
    s32 frames;         /* 0x7910 */
    s32 costume[8][8];  /* 0x7914: costumes available, per character (-1 ends the list) */
    s32 costumes[8];    /* 0x7A14 */
#else
    s32 wheel[9];       /* 0x77A0: the characters' places */
    f32 cfx[9];         /* 0x77C4: the wheel's turn */
    f32 ctx[9];         /* 0x77E8 */
    s32 cangle[9];      /* 0x780C */
    s32 cspeed[9];      /* 0x7830 */
    f32 cdx[9];         /* 0x7854 */
    s32 frames;         /* 0x7878 */
    s32 costume[8][3];  /* 0x787C: costumes available, per character */
    s32 costumes[8];    /* 0x78DC */
#endif
    s32 anim[8];        /* 0x78FC: the difficulty/scenario screens' pictures: 1 coming in, 2 going out */
    f32 open[8];        /* 0x791C: how far each is in, 0..1 */
    s32 blink2;         /* 0x793C */
    s32 back;           /* 0x7940: came back from the next step */
#ifdef VERSION_F2
    s32 back2;          /* 0x7A7C: as back, for the second character's pick */
    s32 back3;          /* 0x7A80: as back, for the third character's pick */
#endif
    s8 items[35][64];   /* 0x7944 (File 2: 0x7A84) */
    u8 unk8204[0x8290 - 0x8204];
    s32 itemCount[35];  /* 0x8290 (File 2: 0x83D0) */
    s16 itemBarHeight[35]; /* 0x831C: the item list's scroll bar height, per file (0: no bar) */
    s16 itemBarStep[35];  /* 0x8362: how far the bar moves per line scrolled */
#ifdef VERSION_F2
    s16 extraBarHeight[35]; /* File 2: the second item list's bar, as itemBarHeight and itemBarStep */
    s16 extraBarStep[35];
#endif
    s32 scroll;         /* 0x83A8: item list scroll (File 2: 0x8574) */
    s32 unk83AC[35];    /* 0x83AC: per file, the percentage of its items found */
    u8 unk8438[35][8];  /* 0x8438 */
    s32 unk8550;        /* 0x8550: from D_002F88D1 */
    s32 unk8554;        /* 0x8554: copied from the byte at 0x2F88B1 */
    s32 movieTimer;     /* 0x8558 */
    s32 movieStep;      /* 0x855C */
    s32 idle;           /* 0x8560 */
    s32 moviePlaying;   /* 0x8564: background movie (2: stopped for the restart) */
    s16 blink;          /* 0x8568 */
    u8 unk856A[2];
    s32 saveTex;        /* 0x856C: save.tm2 */
#ifdef VERSION_F2
    s32 f2_unk873C;         /* 0x873C */
    s32 pickList[8][0x20];  /* 0x8740: File 2's ids picked so far, per row (-1: free) */
    s32 pickCount[8];       /* 0x8B40 */
    s32 f2_unk8B60;         /* 0x8B60: entries in the row the extra-entry step moves along */
    s32 f2_unk8B64;         /* 0x8B64: which of the three picks the extra-entry step is for (0 to 2) */
    s32 pickPlace[3];       /* 0x8B68: the wheel place picked for each of the three characters */
    s32 pickRow[3];         /* 0x8B74: and the costume row picked with it */
    s32 extraEntry;         /* 0x8B80: the wheel place of the extra entry, or -1 */
    u8 f2_unk8B84[8];
    s32 extraItems[35][60]; /* 0x8B8C: File 2's second item list, message ids per file (-1 ends it) */
    s32 extraItemCount[35]; /* 0xAC5C */
    s32 extraScroll;    /* 0xACE8: its scroll */
    s32 f2_unkACEC;
    s32 f2_unkACF0;     /* 0xACF0: the partner step goes on to state 0xD instead of starting the game */
    s32 f2_unkACF4;
    s32 f2_unkACF8;
    u8 f2_unkACFC[4];
#endif
} SelectWork;           /* 0x8570 (File 2: 0xAD00) */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[2];
    s16 unk6;
    s16 unk8;
    s16 unkA;
#ifdef VERSION_F2
    u8 f2_unkC[8 + SCREEN_MORE];      /* File 2: the saved options are at 0x14 */
#endif
    u8 sound;           /* 0x0C: the options the demo saved (Title_RestoreDemoOptions puts them back) */
    u8 bgmVol;          /* 0x0D */
    u8 seVol;           /* 0x0E */
    u8 unk2C;           /* 0x0F: Options.unk2C */
    u8 vibration;       /* 0x10 */
    u8 brightness;      /* 0x11 */
    s8 adjustX;         /* 0x12 */
    s8 adjustY;         /* 0x13 */
    u8 unk14[4];
    s32 tex2;           /* 0x18: copies of the title's textures 2 and 3 */
    s32 tex3;           /* 0x1C */
    s32 unk20;          /* 0x20: the sliding puzzle's picture */
#ifdef VERSION_F2
    s32 f2_pics[3];     /* File 2: unk20 and these hold the task's textures 5 to 8 */
    u8 unk24[0x58 - 0x30];
#else
    u8 unk24[0x58 - 0x24];
#endif
    s32 state;          /* 0x58: the puzzle's step (run_sliding_puzzle) */
    s32 wait;           /* 0x5C */
    s32 frame;          /* 0x60: the corner's frame shows */
    s32 picture;        /* 0x64: which of the nine */
    s32 five;           /* 0x68: a 5 by 5 grid of 32 pixel tiles (else 4 by 4 of 40) */
    s32 n;              /* 0x6C: tiles a side */
    s32 home[5][5];     /* 0x70: the solved grid */
    s32 grid[5][5];     /* 0xD4: per cell, its tile (-1: the hole) */
    s16 u;              /* 0x138: the picture's corner in the texture */
    s16 v;              /* 0x13A */
    u8 unk13C[0x188 - 0x13C];
#ifdef VERSION_F2
    u8 f2_unk188[0x198 - 0x190];    /* File 2's offsets from here */
    s32 hits0;                      /* 0x198: func_350660(0), here func_350660 */
    s32 hits1;                      /* 0x19C: the same for 1 */
    s32 perShot0;                   /* 0x1A0: func_350B80(0), here func_350B80 */
    s32 perShot1;                   /* 0x1A4: the same for 1 */
    u8 f2_unk1A8[0x624 - 0x1A8 + SCREEN_MORE * 2];
#endif
} DemoWork;             /* 0x188; File 2: 0x624 */

typedef struct {
    u8 unk0[4];
    s32 room;               /* 0x04 */
    s16 movie;              /* 0x08 */
    s16 scene;              /* 0x0A */
    s8 *voices;             /* 0x0C: id, two numbers; id 0x63 is Movie_QueueContinue */
    s8 *tracks;             /* 0x10 */
} DemoCut;                  /* 0x14 */

/* File 2's mode list step (step_main_menu_list) reads the title task and the select work through these. */
typedef struct {
    u8 unk0[0xE];
    u8 cursor;              /* 0xE */
    u8 count;               /* 0xF: entries in the list */
} ModeListTask;

typedef struct {
    u8 unk0[8];
    s8 screen;              /* 0x8 */
    s8 step;                /* 0x9 */
    u8 unkA[4];
    u16 pressed;            /* 0xE */
    u16 nav;                /* 0x10: pressed or repeating */
    u8 unk12[0x24 - 0x12];
    s32 wait;               /* 0x24 */
    s32 confirmed;          /* 0x28 */
    u8 unk2C[0x998 - 0x2C];
    UiElem elems[0x108];    /* 0x998 */
    u8 unk53D8[0x7A34 - 0x53D8];
    s32 anim[0x14];         /* 0x7A34 */
    u8 unk7A84[0xACEC - 0x7A84];
    s32 unkACEC;            /* 0xACEC */
    s32 unkACF0;            /* 0xACF0 */
    s32 unkACF4;
    s32 unkACF8;            /* 0xACF8 */
} ModeListWork;

#endif

/* --- include/menus_collection_decls.h --- */
/* BOTH GAMES | include > menus_collection_decls.h */
#ifndef MENUS_COLLECTION_DECLS_H
#define MENUS_COLLECTION_DECLS_H

#include "common.h"
#include "collection.h"
#include "demopages.h"
#include "demoui.h"
#include "object.h"

void CollectionChoice_Draw(void);
void CollectionChoice_RunTask(s8 *w);
void CollectionEntry_MarkUnlockedFiles(u32 i);
s32 CollectionFlagsA_IsSet(s32 row, s32 n);
s8 CollectionFlagsA_IsSetByte(s32 row, s32 n);
s8 CollectionFlagsB_IsSetByte(s32 row, s32 n);
void CollectionPictures_Enter(s32 sel);
void CollectionPreview_Enter(s32 sel);
void Collection_ClearFlag(s32 row, s32 n);
void Collection_FreeModels(s32 keep);
void Collection_LoadPictures(void);
void Collection_RequestExit(void);
void Collection_ResetView(void);
void Collection_RunTask(s8 *w);
void Collection_SetFlagBit(s32 row, s32 n);
s32 Collection_SwitchScreen(void *w);
void MovieSubtitles_Start(s32 a, s32 b, s32 c, s32 d);
void MovieSubtitles_Tick(void);
void Shop_DrawScreen(void);
void Shop_ReadPickedEntry(ShopWork *w);
void UnlockList_Build(ShopWork *l);
void clear_collection_menu_context(void);
s32 finish_scene_when_movie_ends(void);
void func_00544B50(void);
void func_0054D140(u8 *w, u32 i);
void fill_wheel_pictures(WheelState *s, WheelListWork *w);
void func_0054D770(u32 i);
void func_0054D8C0(s32 n);
void func_0054D8F0(s32 bits);
void func_0054D910(s32 n);
void func_0054DC70(u8 *w, u32 i);
void func_00551840(void *task);
void func_00554870(void);
void func_0055BC70(u8 *task);
void func_005627B0(void *p, u16 pad, u16 hold);
extern MenuText2 gCollectionLayout[];
extern ShopWork *gShopWork;
void run_collection_menu_task(s8 *c);
void set_frame_wait_and_remember(s32 a);
s32 start_recorded_scene(s8 *rec);
s32 wait_scene_stream_ready(void);

#ifdef VERSION_F2
void Frame_RunSystemFrames(s32 n);
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);
void func_001A83F0(void);
void func_1DAC70(void);
void func_1DAC90(void);
s32 func_0034E4B0(u16 stage);
u8 func_00350CE0(u8 id);
u32 *func_00546870(u32 *p, u32 color);
s32 func_00548370(DrawObjFull *o);
void func_00548AC0(DrawObjFull *o);
void func_00549040(DrawObjFull *o);
void func_005548E0(TitleWork *w, SelectWork *s);
void func_00555450(TitleWork *w, SelectWork *s);
void func_00552340(SelectWork *s);
void func_00553C30(TitleWork *w, SelectWork *s);
void func_0055ADC0(SelectWork *w);
void func_0055AF40(SelectWork *w);
void func_0055AF50(SelectWork *w);
void func_34C200(void);
void func_0055B870(UiElem *e, s32 n);
s32 func_34E530(s32 n);
void func_0055D7A0(void);
s32 func_00561230(s32 player);
void func_00562A20(void *p, u16 pad, u16 hold, s32 how);
void func_005638A0(void);
void func_00563450(RecordWork *w);
extern MenuText D_0056B1E0[50];  /* the record lists' boxes and pictures */
extern MenuText D_0056B440[29];  /* the boxes of the records list's last page */
char *get_message_string_second(s32 id);
char **get_character_log_tab_text(void);
char *get_plain_yes_no_label_unchecked(s32 n);
void set_current_asset_registry_key(s32 id);
extern u8 *D_0023BE34;
extern f32 D_00249198;
extern f32 D_002491B4;          /* a turn of 0x10000 in radians */
extern f32 D_00249210;          /* the zoom's step */
extern f32 D_00249224;
extern s32 *D_002496A0[2];
extern u32 D_002496B0;
extern u32 D_002496B4;
extern s16 D_002496B8[2][2];
extern s16 D_002496C8[2][2];      /* the two prompts' places on the records list's last page */
extern char *D_002496D0;
extern s32 D_0024AC78;              /* the interrupt handler to remove */
extern s32 D_0024B088;
extern DemoPages *D_0024B090;
extern s32 D_0028FCB8[];
/* The left stick's x and y (File 1's addresses) in the four pads' 0x30-byte records that start at gCtrl (pads 1 to 3
   at D_00306500, D_00306530, D_00306560): [p][0] is pad p's. Sized: Collection_ReadStick reads them again after
   each store, as the original does, only with their size known. */
extern s16 D_003064FC[4][0x18];
extern s16 D_003064FE[4][0x18];
extern u8 D_00308071[];
extern u8 D_00308072[];
extern u8 D_00308078[];
extern s16 D_00308080[];
extern u8 D_00308088[];
extern s16 D_0030808C[];
extern s16 D_0030808E[];
extern u8 D_00308092[];
extern u8 D_0030809A[];
extern u8 D_00311D38[];
extern u32 D_00311D40[];
extern u32 D_00311D58[];
extern u32 D_00311D80[][2];
extern u8 D_00311E18[];
extern u8 D_00311E28[];
extern u8 D_00311E38[];
extern u8 D_00311E98[];
extern u8 D_00311EA0[];
extern u32 D_0031313C[][5];
extern u8 D_003137B1[];
/* The unlockable list of the second screen. */
extern UnlockItem D_00565450[];
extern u8 D_00567250[];
extern char *D_005684D0[];      /* the lines under them, NULL-ended */
extern char *D_005684F0[];
extern u8 D_00568530[];
extern u8 D_00568570[], D_005685B6[], D_005685C4[];
extern SpriteBox D_00568AE0[];  /* the message box's 15 pieces */
/* A line of a character's profile on File 2's character step: where it starts and its letter size. */
typedef struct {
    s16 x, y, size;
} ProfileLine;
extern ProfileLine D_00568C20[5];
extern u8 D_0056941C[];
extern UiDef D_00569B60;        /* element 151's picture on the character step */
extern UiDef D_00569B74;        /* and on the partner step */
extern UiDef D_00569354[];         /* wheel elements 9 to 18 (select_layout_f2.c) */
extern UiDef D_00568C70[13];    /* the twelve scenarios' pictures (lists_f2.c) */
extern UiDef D_00568D74[];      /* the select screen's elements from 35 on (title_tables_f2.c) */
extern UiDef D_005692A0[9];     /* wheel elements 0 to 8 (lists_f2.c); the set-up runs on into D_00569354 */
extern const UiDef D_00569A98[];    /* element 234's picture (select_layout_f2.c) */
extern UiDef D_00569B90[];      /* elements 256 on (demo_table_data_f2.c) */
extern UiDef D_00569E00[];
extern s16 D_00569FA0[5];       /* where elements 154 to 158 sit (0: hidden): with one costume each, */
extern s16 D_00569FAA[5];       /* with a choice of costumes or picks, */
extern s16 D_00569FB4[5];       /* and when gBootInfo[6] is 0 */
extern s16 D_002496A8[2];       /* where the costume's name is written */
char **get_character_profile_text(void);
char **get_costume_names(void);
char *get_alternate_character_name(s32 n);
extern s16 D_00569F70[][2];   /* the wheel's places: position, and another value */
extern s16 D_00569F72[][2];     /* D_00569F70's second column, addressed on its own */
extern u8 D_0056A4C0[];
extern u8 D_0056A508[];          /* a choice's box, as three pairs */
extern s16 D_0056A560[];        /* each line's y */
extern s16 D_0056A5B0[];
extern u8 D_0056AB10[];         /* the sound screen's boxes (0xC apart) */
extern s16 D_0056AC20[][2];     /* each line's place */
extern u8 D_0056AC50[], D_0056ACD4[], D_0056ACE0[];
extern u8 D_0056AC98[];         /* the two answers' boxes (0xC apart) */
extern s16 D_0056ADA0[][2];     /* each line's place */
extern s16 D_0056ADA2[];        /* the first line's y */
extern s16 D_0056B010[][2];     /* the four prompts' places */
extern u8 D_0056B020[];
extern u8 D_0056B068[];
extern u8 D_0056B080[];
extern u8 D_0056B08C[];
extern s16 D_0056B108[][2];
extern s16 D_0056B120[][2];
extern s16 D_0056B130[][2];     /* its lines' places */
extern s16 D_0056B148[];
extern s16 D_0056B14A[];
extern s32 *D_0056B870[];           /* per character, the items listed under it (-1 ends) */
extern char D_0056BC80[];       /* a file name made from an entry's */
extern char D_0056C030[];       /* a path format */
extern char D_0056C040[];
extern char D_0056C050[];       /* the subtitle file's path format */
extern char D_0056C520[], D_0056C538[];
extern char D_0056C608[], D_0056C610[], D_0056C618[], D_0056C620[], D_0056C628[], D_0056C630[];
extern char D_0056C6C0[];       /* a format with two answers */
extern char D_0056C8C8[];           /* formats */
extern char D_0056C8D0[];
extern char D_0056CA10[];
extern char D_0056CA18[];
extern char D_0056CA20[];
extern char D_0056CA90[][0x100];    /* the menu's text lines */
extern char D_0056CB90[];           /* line 1 */
extern u8 gAutosaveOn[];         /* (File 2's options, +0xC6) */
extern u8 gOptionsUnsaved[];
extern u8 gSaveJustLoaded[];
#endif

#ifdef VERSION_F2
extern PlayCounts D_0031274C[];
extern MenuBox D_00567320[];
extern MenuBox D_0056734A[];
extern MenuBox D_00567360[];
extern MenuBox D_0056736E[];
extern MenuBox D_00567380[];
extern MenuBox D_0056738E[];
extern SubtitleAdd D_00568950[];
#endif

#ifdef VERSION_F2
extern UnlockFile D_0035A080[];
#endif
u32 *append_gs_image_upload_dma_packet();

#endif

/* --- include/menus_decls.h --- */
/* BOTH GAMES | include > menus_decls.h */
#ifndef MENUS_DECLS_H
#define MENUS_DECLS_H

#include "common.h"

extern f32 D_0024B098;
extern f32 D_0024B09C;
extern u8 D_003137DD[];
extern u8 D_0048C00C[];
extern u8 D_0048C00E[];
void func_00557110(void);

#endif

/* --- include/menus_title_screen_decls.h --- */
/* BOTH GAMES | include > menus_title_screen_decls.h */
#ifndef MENUS_TITLE_SCREEN_DECLS_H
#define MENUS_TITLE_SCREEN_DECLS_H

#include "common.h"
#include "collection.h"
#include "sprite2d.h"
#include "demoui.h"
#include "object.h"
#include "options.h"

void Collection_SetFlag(s32 row, s32 n, s32 on);
void Shop_DrawTitle(void);
void draw_filled_rectangle(Rect2D *r, s32 z);
void draw_scrolling_menu_background(void);
void draw_scrolling_menu_background_part(void);
void draw_shaded_boxes(MenuText2 *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3);
void func_00544650(ShopWork *w);
void func_00544670(ShopWork *w);
void func_005447C0(ShopWork *w);
void func_00544B40(void);
void func_00546170(void);
s32 func_00546180(void);
void func_00546190(void);
s32 func_005461A0(void);
void func_005461B0(void);
s32 func_005461C0(void);
void func_00547C50(s32 all);
void func_005488F0(void);
void func_00548CE0(void);
s32 DemoCut_Start(s32 n);
void Title_StopDemoMusicAndMovie(void);
void Title_SaveDemoOptions(void);
void func_0054A0C0(void);
s32 Title_MoveListCursor(u16 pad, s32 cur, s32 n, s32 step);
s32 func_0054A680(u16 pad, s32 cur, s32 n, s32 step);
void func_0054C240(void);
void func_0054D050(void);
void func_0054D970(u32 n);
void func_0054F3D0(void);
void func_00550C10(void);
s32 func_005516E0(s32 n);
void func_0055BAE0(void);
void func_0055C2F0(void);
s32 func_0055D3C0(u16 pad, s32 cur, s32 n, s32 step);
s32 func_0055D4B0(u16 pad, s32 cur, s32 n, s32 step);
void func_0055F720(void);
s32 is_demo_cutscene_done(void);
s32 is_demo_stream_ready(void);
s32 is_hdd_option_disabled(void);
void publish_secondary_scene_color(void);

void AreaFade_ResetAndClearPause(void);
void Loading_DrawPictureThrice(void);
void func_34E3E0(s32 which);  /* SUBMAIN: an attract movie */
void Movie_PlayTitle(void);   /* SUBMAIN: start the movie */
void Movie_StartMenuLoop(void);   /* SUBMAIN: the menu's background movie */
s32 Sprite2D_DrawTexTriScreen(Tri2D *t);
void abort_hdd_install();
void adxm_lock_counted(void);
void adxm_unlock_counted(void);
void apply_saved_options(void);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
char **get_scenario_description_lines(s32 file);                        /* a file's description lines */
void go_to_network_screens(void);       /* start the game (network) */
void init_hdd_install_job();
void load_scenario_movie_archive(void);
extern f32 D_002491B4;          /* pi * 2 (gp) */
extern f32 D_002491B4;          /* 2 pi */
extern f32 D_00239CBC;          /* 0.2: how fast the pictures come in */
extern s16 D_0023A438[2];       /* where the costume name goes */
extern char *D_0023A440[2];     /* the partner choices' names */
extern s16 D_0023A458[4];       /* the corner frame: x, y, w, h */
extern s32 gDemoMusicPart;          /* which part of the demo's music is playing */
extern s16 D_002F88CC[];
extern u8 D_002F88D1[];
extern u8 D_00301D7F[];
extern u8 D_003065C2[];         /* (Options) */
extern u8 D_003065C3[];     /* (Options) */
extern u8 D_0030665B[];         /* (Options) */
extern u8 D_00558070[];
extern u8 D_00558073[];
extern u8 D_0055807D[];
extern u8 *D_00558300[];        /* per save file: the character/costume pairs */
extern char *D_00558318[];      /* costume names */
extern char *D_00558330[];      /* profile text, five lines per character */
extern s16 D_005583F0[5][3];    /* the profile lines: x, y, font size */
extern char *D_00558410[];      /* debug: file names */
extern UiDef D_00558494;        /* an empty file */
extern UiDef D_005584A8[];      /* the select screen's pictures */
extern s32 D_00558B28;
extern s16 gCharWheelPlaces[][2];     /* the character wheel's places */
extern s16 D_005594F2[][2];   /* gCharWheelPlaces[][1] through its own symbol */
extern s16 D_00559520[2][5];    /* the costume arrows' places */
extern Sprite2D D_005595B0;     /* the save data picture */
extern char *D_005595D0[4];     /* the question's lines */
extern char *D_005595F0[];      /* debug menu texts */
extern char *D_00559620[];      /* the difficulty names */
extern char *D_00559630[];      /* debug: names for gBootInfo[2], the difficulty */
extern u8 D_0055A400[];        /* the puzzle window's frame (func_0054BFF0's items) */
extern char D_0055FC70[];       /* "demo/battle.adx" */
extern char D_0055FC80[];       /* "demo/hint.adx" */
extern char D_00560130[];           /* "%s%s" */
extern char D_00560140[];           /* "data\rom\tex\etc\prize\" */
extern char D_00560580[];           /* "data\rom\scene\pit_tex\save.tm2" */
extern char D_005606A0[], D_005606A8[], D_005606B0[], D_005606B8[];   /* yes / no, highlighted or not */
extern char D_00560720[];       /* no items */
extern char D_00560740[];       /* "%3d%%" (found) */
extern char D_00560810[], D_00560828[], D_00560830[], D_00560848[], D_00560850[], D_00560860[],
    D_00560868[], D_00560870[], D_00560880[], D_00560890[], D_00560898[], D_005608A0[], D_005608D0[],
    D_005608E0[];
extern char D_00560930[], D_00560940[], D_00560950[], D_00560970[];
extern char D_00560A58[];       /* "E3-Bio_Mix.adx" */
extern char D_00560A70[];       /* "demo/s414000a.adx" */
extern char D_00560A88[];       /* a voice's file name format */
extern char D_00560AA0[];       /* a music file's */
extern char D_00560AB8[];       /* its extension */
extern char D_00560F68[];
extern char D_00560F70[];
extern char D_00560F80[];
extern u8 gHasSuspendedGame[];         /* (Options) */
extern u8 gOptionsMovieKind[];
#ifdef VERSION_F2
s32 Sprite2D_DrawGradientRect();
void func_001AA1F0(s32 file, DrawObjFull *o);
void func_001B5090(char *s);
void func_001DAC60(void);
void func_0034E0C0(void);
void func_0054E6B0(f32 u, Sprite2D *s);
void func_00553420(void);
void func_00557DC0(void);
void return_to_main_menu();
extern f32 D_00249214;
extern f32 D_00249218;
extern s32 D_0024B084;                  /* the music's state */
extern u8 D_00311D53[];                 /* unlock flags */
extern f32 D_00313590[];
extern u8 D_00491359[];
extern MenuText2 D_005658CE[];
extern char *D_00568480[];
extern Sprite2D D_00568AB0;
#endif

extern DemoCut D_0055AAC0[];

#ifdef VERSION_F2
void func_0054FE60(TitleWork *w);
#endif
void begin_render_pass_once(void);
void flCompact(void);
void stop_three_stream_channels(void);
void set_blend_mode(s32 a, s32 b);
void set_active_font_palette_index(s32 clut);
extern u8 D_003065BB[]; /* (Options) */
void func_001B69B0(void);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void load_demo_common_pictures(s32 *p);
void release_common_ui_keys_1_to_6(void);
void clear_frame_callbacks(void);
void AreaFade_Start(s32 id);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 frames);
void Movie_Destroy(void); /* SUBMAIN: stop it */
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b); /* play an ADX file */
void conditionally_release_stream_start_wait(s32 stream); /* stop an ADX stream */
void start_pad0_vibration(s32 a);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);
void set_current_asset_registry_key(s32 base);
void release_assets_by_key_range(s32 base, s32 n);
void clear_collection_menu_context(void);
s32 load_item_message_event_list(u32 addr);
void func_34DB10(void); /* SUBMAIN: the select screen's movie */
void release_selection_textures(s32 n);
s32 func_34E4F0(s32 i);
u8 func_350CE0(u8 n);
void Vram_DeleteAllTextures(void);
extern s16 D_0023BB98;
void go_to_game(void); /* start the game (single player) */
extern u8 gSavedOptions[];
void stop_stream_channel_after_backend_noop(s32 n);
void Movie_PlayEnding(s32 a);
void restart_stream_backend(s32 n);
s32 pause_ADXT_channel(s32 n);
extern s32 gDemoMusicState; /* the demo's music: 0 none, 1 started here, 2 ... */
void load_scenario_env_archive(s32 scenario);
s32 Movie_QueueContinue(void);
s32 Movie_FindMessageMovieId(const char *name);
s32 Movie_IsRunning(void);
s32 query_stream_channel_start_ready(s32 a);
s32 restore_channel_level_and_unpause(s32 a);
void set_session_byte_3243CD(void);

#ifdef VERSION_F2
s8 func_350660(s32 n);          /* func_350660 */
u8 func_350B80(s32 n);          /* func_350B80 */
extern char *D_005581A0[68];
extern UiDef D_00558430[5];     /* a save file's frame, per kind */
extern UiDef D_005589C0[];
extern UiDef D_00559120[];
extern UiDef D_00559190[];
extern s16 D_005593B0[35], D_00559400[35], D_00559450[35], D_005594A0[35];   /* wheel places */
extern s32 D_00559540[27];
extern u8 D_0056896A[];
extern u8 D_0056896B[];
extern u8 D_0056896E[];
extern u8 D_0056896F[];
extern Sprite2D D_00568A38;
extern Sprite2D D_00568A4C;
extern Sprite2D D_00568A88;
extern Sprite2D D_00568A9C;
extern u16 D_00568C10[5];       /* the code */
extern char D_0056C070[];
extern char D_0056C0B0[];
extern char D_0056C0D0[];
extern char D_0056C110[];
extern u16 D_0056CA80[5];       /* the last five buttons pressed (the newest is the last one) */
extern Sprite2D gTitleSprites[14];
#endif

#endif

/* --- include/shared_decls.h --- */
/* BOTH GAMES | include > shared_decls.h */
#ifndef SHARED_DECLS_H
#define SHARED_DECLS_H

#include "common.h"

extern s32 D_0021C954[];
extern f32 D_00239CDC;
extern f32 D_00239CF0;
extern s8 D_0023BD84;
extern s8 D_0023BD85;
extern u8 D_0023BE2C;
extern s32 D_0024B544;
extern s32 D_00281DC0[];
extern u8 D_002F88B6[];
extern u8 D_003065A1[];
extern s8 D_003065A7[];
extern u8 D_00306659[];
extern u8 D_00308075[];
extern u8 D_00308076[];
extern u8 D_00311D55[];
extern u8 D_00361810[];
extern u8 D_00389695[];
extern u8 D_00389696[];
extern u8 D_0048AE10[];
extern u8 D_0048AEA3[];
extern u8 D_0048AEA5[];
extern u8 D_0048B9C0[];
extern u16 gShownMapLevels[];
extern u8 D_0048BF89[];
extern u8 D_0048BFC2[];
extern u8 D_0048C015[];
extern u8 D_0048C026[];
extern u16 D_00491190[];
extern u8 D_00491291[];
extern u8 D_0071A00B[];
extern u8 D_00760607[];
extern u8 D_00760610[];
extern u8 D_00760611[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760614[];
extern u8 D_00760615[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern s8 D_008B90A3[];
extern s8 MyEtherInitMode;
extern u8 gFilesFromHddOption[];
extern u8 gGamePlayerNo[];
extern u8 gRoomVariant[];
extern s32 gScriptIfDepth[];
extern s16 gUsbKbReady;
extern f32 kTwoPi;

#endif

/* --- include/engine_maths_decls.h --- */
/* BOTH GAMES | include > engine_maths_decls.h */
#ifndef ENGINE_MATHS_DECLS_H
#define ENGINE_MATHS_DECLS_H

#include "common.h"

s16 Angle_GetTurnStep(u16 from, u16 to, s16 n);
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step);
s32 Camera_IsPointOnScreen(const f32 *pos);
void EffectMovie_Request(s32 id);
void EffectMovie_StartRequested(void);
s16 Effect_FindModelIndex(s16 id);
f32 Math_EaseBetween(f32 a, f32 b, f32 t, f32 k);
void Mtx_MakeFacing(const f32 *up, const f32 *from, const f32 *to, f32 *m);
u8 NormalClipCheckF3(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
s32 Polygon_ContainsPoint(const f32 (*poly)[2], const f32 *p, s32 n);
s32 Polygon_ContainsPointInt(s32 (*pts)[2], const s32 *p, s32 n);
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, f32 r, s32 n);
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void draw_message_screen(void);
void find_nearest_point_on_line_3d(const f32 *a, const f32 *b, const f32 *p, f32 *out);
f32 flFraction(f32 x);
f32 flSin(f32 x);
void flmatScaleVector33(f32 *m, const f32 *scale);
void Geom_UseMovieTexture(void);
s16 RoomModel_FindRoot(s16 id);
u16 get_matrix_yaw(const f32 *m);
u16 get_pitch_between_points(const f32 *a, const f32 *b);
s32 get_triangle_normal(const f32 *a, const f32 *b, const f32 *c, f32 *out);
u8 * plBMPGetPixelAddressFromImage(u8 *bmp);
void pull_point_into_positive_xz(const f32 *a, f32 *b);
f32 truncate_float(f32 x);

#endif

/* --- include/engine_drawing_decls.h --- */
/* BOTH GAMES | include > engine_drawing_decls.h */
#ifndef ENGINE_DRAWING_DECLS_H
#define ENGINE_DRAWING_DECLS_H

#include "common.h"
#include "cri/stdio_2.h"
#include "drawcb.h"
#include "model.h"
#include "sprite2d.h"

void DrawCb_RunFrame(void);
void Backdrop_DrawBarsAndFade(void);
void select_draw_list(s32 alt);
void Text_WidenToDoubleByte();
/* SUBMAIN.BIN, File 2: one short function. Its place in the network wrapper comes from its address only: it waits
for the DMA and clears video memory lists, and nothing in the code ties it to the network. */
int flPS2DmaWait();
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
void AreaFade_Start(s32);
void AreaFade_ResetAndClearPause(void);
void Loading_DrawPicture(void);
void Loading_DrawPictureThrice(void);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Mtx_RotAngles();
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
s32 Sprite2D_DrawTexRectGame();
void Camera_SetDefaults(void);
void Camera_MoveAndAim(void);
void Camera_SendToRenderer(void);
int Render_ApplyState(u8 state, u32 value);
s32 Sprite2D_DrawRectScreen();
extern u32 adxt; /* image read-back: destination */
extern u32 gStoreImageQuadwords; /* image read-back: quadwords */
extern u64 gStoreImageSavedImr; /* GS IMR saved during a read-back */
extern u32 gDmaChannelChcr[10]; /* each DMA channel's CHCR register address */
extern u128 gVifPath3UnmaskCode; /* VIF code MSKPATH3 0 */
extern u32 gMipmapL;
extern u32 gAlphaReference;
extern u32 gFadeColour; /* colour (cmd 0x67) */
extern s32 gAmbientColour; /* colour (cmd 0x0E) */
extern Material gRsMaterials[32];
s32 Gs_SendTexRegisters(u32 v);
extern u32 filter_mode_265[2];
/* The texture-state packet in .data: a header and six A+D writes (TEXA, TEX1, TEX0, CLAMP,
MIPTBP1, MIPTBP2) that Gs_SendTexRegisters fills in for one texture and sends. */
extern u32 gTextureRegisterPacket[];
extern u64 gTexaWrite[];
extern u64 gTex1Write[];
extern u64 gTex0Write[];
extern u64 gClampWrite[];
extern u64 gMiptbp1Write[];
extern u64 gMiptbp2Write[];
extern Sprite2D D_00217340[2]; /* 512 wide (logo 1) and 640 wide (logos 2, 3) */
extern Sprite2D D_002168A0; /* the same picture and place again */
void plplInit(s32 count, u32 *items); /* ordering_table.c */
extern u32 gDrawCallbackBuckets[0xA0];
extern u8 D_0023BB7C;
extern u16 *gCallbackIdTop; /* top of the id stack */
extern DrawCb gDrawCallbackPool[0x100]; /* the callbacks; the id stack grows down from here */
extern s16 gCallbackIdCount; /* ids on the stack */
extern s16 D_0023BB74;
u32 plplNext(u32 *list); /* ordering_table.c */
void plplAdd(u32 *item, u32 *list); /* ordering_table.c */
extern s32 gScreenOffsetX[]; /* the screen's x offset */
extern s32 gScreenOffsetY[]; /* and y */
extern f32 gSysZMax[]; /* (an array: read absolutely) */

#endif

/* --- include/lobby_rooms_and_floors_f1_decls.h --- */
/* BOTH GAMES | include > lobby_rooms_and_floors_f1_decls.h */
#ifndef LOBBY_ROOMS_AND_FLOORS_F1_DECLS_H
#define LOBBY_ROOMS_AND_FLOORS_F1_DECLS_H

#include "common.h"
#include "ctrl.h"

void SavedMembers_StepDelete();
s32 wrap_index_mod(u8 *o, s32 i);
s32 lookup_id_to_byte(s32 id);
extern u8 D_005ECF38[];
extern s32 D_003063E8[];
void func_34DB10(void);
extern f32 D_00239EB8; /* 0.001f, in the game's small data */
void Room_SendMatchData(struct NetFrontWork *w);
void Handoff_RunMemberScreen();
void func_005B3B30();
void handle_room_member_names_answer();
s32 RoomSlot_FindNextListed(s32 i, s32 dir);
void MemberList_DrawTexts();
extern s8 D_0023B814[4]; /* rows shown per page kind */
s32 test_requested_held_menu_input_mask(s32);
extern s8 D_0062E680[];
extern s32 D_0062EAFC[];
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
s32 SaveNetFile_ForLobby();
extern char D_005FA620[], D_005FA630[]; /* RoomDetail_DrawText's formats */
extern char **D_005DE248[], **D_005DE24C[], **D_005DE260[];
/* Avatar_UpdateHangingBones: the four bones the pairs hang from, then the four that hang (the second list is for
   the zombie form), where on a bone each of a pair hangs, and how far the first and the second hang. The lists and
   the two distances are in the main program's small data. */
extern s8 D_0023B408[8], D_0023B410[8];
extern f32 D_005D61E0[2][3];
extern f32 D_00239E98, D_00239E9C;

#endif

/* --- include/online_front_end_small_decls.h --- */
/* BOTH GAMES | include > online_front_end_small_decls.h */
#ifndef ONLINE_FRONT_END_SMALL_DECLS_H
#define ONLINE_FRONT_END_SMALL_DECLS_H

#include "common.h"
#include "model.h"
#include "netwk_widget.h"

void clear_fade_work(void);
extern s32 D_0062EB74[];
extern s8 gNetBlackOverlay[];
extern u8 gLobbyRecord[];
extern s32 D_005D6080[];
void hk_get_key_state(u8 *);
s32 stop_stream_channel(s32);
extern u8 gNetUsbKey[];
void cnLBS_Init_LobbyBgProcess(void);
void cnLBS_Init_LobbyBgBurstProcess(void);
void flCalcTransSI();
extern u8 D_005D62E8[];
void Avatar_HoldAction();
s32 query_stream_channel(s32, s32);
s32 start_ADXT_archive_member(s32, s32, s32);
void LobbyConnect_Reset(void);
s32 poll_lobby_connect(void);
void arm_screen_state1_mode7(void);
s32 reset_net_session_state(void);
s32 cnLBS_RecvData(s32);
void FrontEnd_RunSecondScreen();
void run_lobby_subscreen();
void dispatch_joined_room_modes();
void FrontMenu_Run();
void run_game_start_screen();
void dispatch_handoff_frontend();
void route_connection_ended_steps();
void run_member_notice();
void enter_lobby_levels();
void service_auto_room_flow();
void init_auto_frontend_mode12(void);
void FrontEnd_RestartSecondScreen(void);
void set_active_font_render_flag(s32);
void CharList_RunTask();
void init_auto_frontend_mode13();
void FrontEnd_GoToScreen10(u8 *w);
s32 CharSelect_Step(void);
void CharSelect_Init(void);
void DemoWork_Setup(s32);
s32 func_005D4A70(void);
extern WidgetDef D_005D60F0[];
extern s8 D_23B3F8[4];
extern s16 D_23B400[4];
extern s16 D_0023B3F0[4];
/* The front end's overlay dialog, while one is queued at 0xB57C and the screen allows it: runs it by its state
0xB88E; 1 while it is up. */
extern s8 D_0062E6CE[][2];
extern char D_005ED620[];
extern char D_005ED638[];
extern char **D_005DE2D8[];
extern char **D_005DE1F4[];
/* The overlay dialog's confirm step: on button 0x20 (sound 1) waits six frames, then calls cnLBS_AnswerAdminMessage and
moves the dialog on. */
extern char D_005ED640[];
void start_game_start_screen();
void open_member_notice_screen();
extern u16 D_0023C038;
extern u16 D_0023C03A;
extern u16 D_0023C03C;
extern u16 D_0023C03E;
extern u16 gListCursorDelay;
extern s32 gNetPadPressed[];
extern char D_005ED6F0[];
void copy_mapped_input_to_actor();
void Avatar_StickToButtons();
void AvatarGrid_SlideStep(f32 *, f32 *, f32 *, s32);
void Avatar_UpdateHangingBones();
extern f32 D_005D6180[];
void Avatar_ShowTextLines();
void Avatar_WalkToPlace();
void Avatar_RunMotionEvents(u8 *);
s32 resolve_current_selection_entry(s8 i);
void SubMenu_BuildWidgets(u8 *w);
u8 read_session_selection_count(s32 i);
void latch_anim_target_frame_cross(u8 *o, f32 a);
void play_random_sound_at_frame(s32 n, u8 *o);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Mtx_RotAngles();
s32 Anim_PoseLayer(FlBone *root, u16 id, f32 frame);
u8 blend_actor_motion_track(DrawObjFull *o, u16 layer);
f32 flArcTan2(f32 y, f32 x);
extern s16 D_005D6300[];
extern char **D_005DE244[];
void LobbyLights_PickTwo(u8 *, u32);
extern s8 D_0062E67A[];
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
s32 Sprite2D_DrawTexRectGame();
s32 flExecuteClay(u32 n, s32 unused);
void replace_lobby_room_texture_key(s32, s32, s32);
void AvatarScene_LoadLights();
void AvatarScene_LoadFog();
void initialize_model_part_record_arena(s32);
void reset_packet_groups_in_use(void);
void reset_memory_handles_in_use(void);
void zero_motion_stores_reset_id_map(void);
void func_001B0230(void);
void func_001B02B0(void);
void Camera_SetDefaults(void);
extern f32 D_00306380[];
extern char D_005ED8C0[];
void load_texture_list_file(u32 arg, s32 id);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
u8 *record_pool_reserve(s32 count, s32 owner);
void Loading_Request(void);
void Avatar_LoadModelFile();
extern char D_005ED8F0[];
extern char D_005ED910[];
extern char D_005ED930[];
extern char D_005ED950[];
void AvatarScene_MoveDebugCamera(void);
void Camera_MoveAndAim(void);
void Camera_SendToRenderer(void);
f32 flCos(f32 x);
void LobbyLogin_RunStep();
void LoginWarning_RunStep();
void LobbyPatch_RunStep();
void AccountChoice_RunStep();
void TopInfo_StepNotice();
void LoginFinish_RunStep();
void save_personal_data_and_load_dictionary();
void cnLbc_Init_NgServerId(void);
extern s8 D_0062DCF4[];
extern char D_0062E124[];
extern NetMenuPos D_005DE4F0[];
extern f32 D_005DE510[][2];
extern f32 D_005DE514[][2];
extern u8 D_0062E66F[];
extern char D_005F2AF0[];
extern u8 D_005FFF94[];
extern u8 D_00639AC7[];
extern u16 D_005DF1B0[];
extern s16 D_0023B58C[2];
extern f32 D_00239EB4;
void Han2zen(char *, char *);
void sk_yn_kigou_func();
void hk_kbd_input_sub(u8 *);
void cmd_kakutei_all(void);
extern f32 D_005D61A0[];
void set_screen_page_1();
void reset_frontend_phases_and_set_mode_two();
void FrontEnd_SetMode3();
void set_screen_page_6();
void set_screen_page_7();
extern s32 D_005DF1A0[][2];
extern s8 D_0062E670[];
extern s8 D_0062E65F[];
extern s16 D_005D6320[];
extern u8 D_005DE560[];
extern f32 D_005DE570[];
extern u8 D_0064AA00[];

#endif

/* --- include/boot_info.h --- */
/* BOTH GAMES | include > boot_info.h */
#ifndef BOOT_INFO_H
#define BOOT_INFO_H

#include "common.h"

/* How the game is started (gBootInfo): what the title and select screens (or the online lobby) chose, which
   Players_SetUpFromBootInfo turns into the players. The save keeps a copy (save_data.c, 0x30 bytes at 0x17000).
   File 1's is 0x30 bytes, File 2's 0x36; the first 0x20 are the same in both games. */
typedef struct BootInfo {
    u8 unk0;
    u8 flags;                   /* 0x01: copied to gGame.unkC6. File 1: bit 0, the title menu's second entry was
                                   taken. File 2: bits 0, 1 and 3 from the online option screen (apply_option_flags) */
    u8 difficulty;              /* 0x02 */
    u8 scenario;                /* 0x03 */
    u8 playerCount;             /* 0x04: players picked (1 offline) */
    u8 partnerCount;            /* 0x05: computer-played partners, 0 to 2 */
    u8 file;                    /* 0x06: the scenario file picked, 0 none */
    u8 pad7;
    u8 playerCharacter[4];      /* 0x08 */
    u8 playerCostume[4];        /* 0x0C */
    s16 playerModel[4];         /* 0x10: an NPC model played as (its id + 1), 0 none */
    u8 partnerCharacter[2];     /* 0x18 */
    u8 partnerCostume[2];       /* 0x1A */
    s16 partnerModel[2];        /* 0x1C */
#ifdef VERSION_F2
    u8 extraChoice[2];          /* 0x20: the two yes/no lists after the partner step, once unlocked (1: the top row) */
    u8 resume;                  /* 0x22: go on with the suspended game (GamePhase_Start goes to the return-to-room
                                   phase) */
    s8 unk23;                   /* 0x23 to 0x27: the online option screen's choices (apply_option_flags) */
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28[0x36 - 0x28];
#else
    u8 resume;                  /* 0x20: go on with the suspended game (GamePhase_Start goes to the return-to-room
                                   phase) */
    u8 titleCursor;             /* 0x21: the title menu's cursor, kept across the select screens
                                   (D_002F88D1) */
    u8 suspended;               /* 0x22: the save holds a suspended game: 1 asks whether to go on with it */
    u8 unk23[0x30 - 0x23];
#endif
} BootInfo;

extern BootInfo gBootInfo;

#endif

/* --- include/menus_collection_f2_decls.h --- */
/* BOTH GAMES | include > menus_collection_f2_decls.h */
#ifndef MENUS_COLLECTION_F2_DECLS_H
#define MENUS_COLLECTION_F2_DECLS_H

#include "common.h"
#include "collection.h"

void draw_transition_panel_10(void);
void set_active_font_draw_order(s32 a);
void draw_scrolling_menu_background(void);
void func_00548CE0(void);
/* match: Collection_SwitchScreen passes its screen to these, as the original does, so they have no prototypes here. */
void func_00546170();
void func_00546190();
void func_005461B0();
void func_00544B40(void);
void func_00547C50(s32 a);
void return_to_main_menu();
void func_001DAC60(void);
void Shop_DrawTitle();
void func_005488F0(void);
void start_timed_text(s32 a);
void func_1C2920(void);
void func_1C2930(void);
void advance_queued_text_lifetimes(void);
extern u32 D_003130BC[];
extern u32 D_003130D8[][5]; /* 0xA0 flags per row */
extern s32 gCollectionFonts[];
s32 Movie_IsRunning(void);
void stop_stream_channel_after_backend_noop(s32 n);
extern u8 *D_0031381C[];
s32 restore_channel_level_and_unpause(s32 a);
s32 query_stream_channel_start_ready(s32 a);
void conditionally_release_stream_start_wait(s32 a);
void register_unique_render_callback_up(void (*fn)(void));
void func_1AEDF0(void);
void start_voice_member_5_stream(s32 a, s32 b);
void reset_data_check_state(void);
void reset_update_patch_pointers(void);
char **get_sound_settings_text(void);
s32 sceGsSyncPath(s32 mode, u16 timeout);
void flPADDestroy(void);
void DisableDmac(s32 ch);
s32 DisableIntc(s32 ch);
void end_movie_playback(void);
s32 sceCdInit(s32 mode);
void LoadExecPS2(const char *name, s32 argc, char **argv);
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);
void func_0034E310(void);
void func_34DC50(s32 n);
void Movie_PlayOpening(s32 english);
void restart_stream_backend(s32 n);
void load_scenario_env_archive(s32 scenario);
void func_34D220(void);
void set_text_no_shadow(s32 a);
char **get_character_log_sp_item_text(void);
char *func_1C1EC0(s32 id);
char *func_1C1EF0(s32 id);
char *decode_event_list_text(s32 id, s32 i);
void func_350A70(u8 player, u8 *out);
void Movie_Destroy(void);
extern ShopWork *gShopWork;
extern f32 D_00568730[3];
extern char *D_005684BC[]; /* three prompts */
extern s32 D_00565FA4[];
extern char D_0056BC40[]; /* the screen's picture file */
void Collection_SetFlag(s32 a, s32 b, s32 c);
extern MenuText2 gCollectionLayout[];
extern u8 D_00565F18[];
extern char *D_00568488[]; /* the yes/no prompt's three lines */
extern char *D_00568494[];
extern char *D_005684B8[];
extern u8 D_00568870[2][5][2]; /* dim and lit tabs */
extern char D_0056BF10[];
void CollectionPictures_Enter(s32 sel);
void CollectionPreview_Enter(s32 sel);
s8 CollectionFlagsA_IsSetByte(s32 kind, s32 id);
s8 CollectionFlagsB_IsSetByte(s32 kind, s32 id);
void func_0054B2A0(ShopWork *w);
void Shop_DrawPoints();
void func_0054DC70(u8 *w, u32 i);
extern u16 D_0056493C[]; /* D_00564FC0's count */
extern ShopShow D_00249698; /* shown after entry 0x89 */
extern UiBox D_00568890[];
extern s32 D_0024B07C; /* the D_00567F00 entry being shown (-1) */
void set_frame_wait_and_remember(s32 a);
void initialize_model_part_record_arena(s32 a);
void draw_queued_messages(void);
s32 play_sound_table_entry(s32 a, s32 b);
void Collection_RequestExit(void);
void func_005447C0(ShopWork *w);
void func_00544B50(void);
void func_0054D770(u32 i);
void CollectionEntry_MarkUnlockedFiles(u32 i);
void func_0054D970(u32 n);
void UnlockList_Build(ShopWork *w);
void MovieSubtitles_Start(s32 a, s32 b, s32 c, s32 d);
void MovieSubtitles_Tick(void);
s32 start_recorded_scene();
s32 finish_scene_when_movie_ends(void);
s32 wait_scene_stream_ready(void);
void func_0055C2F0(void);
void draw_shaded_boxes();
extern char D_0056BFD8[]; /* a setting's format */
extern char *D_0056849C[];
extern char *D_005684A8[];
extern char *D_005684C8[];
extern char *D_00568484[];
extern char *D_0056848C[];
extern char *D_00568498[];
extern char *D_005684B4[];
extern char *D_005684A4[];
extern char *D_005684AC[];
extern char D_0056BF60[]; /* the cost's format */
extern s16 D_00569FBE[];  /* the scenario step's four header pieces' x (0: hidden) for file 0 */
extern u32 D_00569FC8[];  /* description colours */
extern char D_0056C360[]; /* " " */
extern char D_0056C368[]; /* the item count's format */
extern UiDef D_00568DB0[];
char **get_button_action_names(void);
char ***get_button_layout_lists(void);
extern MenuText D_0056A650[]; /* the controller settings screen's boxes */
extern TextSpan D_0056A5D0[]; /* its texts' places */
extern u32 D_0056A8C0[];      /* the button layout's colour, per layout */
char **get_achievement_list_text(void);
char *get_message_table_entry_text(s32 id);
char **func_1C1A40(s32 n);
extern char *D_00568C40[];  /* debug: scenario names */
extern UiDef D_00569CBC[];      /* the difficulty step's two fading pictures */
extern UiDef D_00569DAC[];      /* the partner step's, in select state 0xC */
extern UiDef D_00569DD4[];      /* the partner step's, otherwise */
extern f32 D_002491B0;          /* how far a select row opens or closes each frame */
char *func_1C17A0(s32 n);
char **get_difficulty_names(void);

/* The play summary page (func_00561230): its texts, the two shares it asks SUBMAIN for, its formats and
   the system save's columns it reads. */
char **get_character_log_basic_text(void);
void func_350920(u8 player, u8 *out);
void func_350770(u8 player, u8 *out);
extern char D_0056C730[];
extern char D_0056C740[];
char *get_character_first_name(s32 id);     /* only on the US and PAL discs (regional/) */
extern char D_0056C750[];
extern char D_0056C790[];
extern char D_0056C7D0[];
extern char D_0056C800[];
extern char D_0056C840[];
extern char D_0056C880[];
extern char D_0056C8B0[];
extern char D_0056C8B8[];
extern char D_0056C8C0[];
extern u8 D_00311E10[];             /* per player (0x964 apart): the play time, in frames */
extern u8 D_00311E14[];             /* per player: the distance */

extern u16 D_00564938[];        /* per shop list, how many entries it has */
extern u8 D_00565FE0[];         /* the unlocked items' pictures (record_tables_f2.c) */
extern MenuText2 D_00567240;    /* the unlocked item's picture as it starts */

#endif

/* --- include/netwk_char_select.h --- */
/* BOTH GAMES | include > netwk_char_select.h */
#ifndef NETWK_CHAR_SELECT_H
#define NETWK_CHAR_SELECT_H

#include "common.h"
#include "demoui.h"

/* The lobby's character screen: its controller state and pictures (the lobby's smaller copy of the select screen's
   work, title.c's SelectWork; D_003065FC points to it). */
typedef struct {
    u8 unk0[4];
    s32 cursor;                 /* 0x04: the character chosen (8: none) */
    s32 subSel;                 /* 0x08: which of the character's costumes */
    u8 unkC[8];
    s8 state;                   /* 0x14 */
    s8 sel;                     /* 0x15 */
    s8 sub;                     /* 0x16: which way the carousel turns */
    s8 unk17;                   /* 0x17 */
    s16 held;                   /* 0x18 */
    u16 pressed;                /* 0x1A */
    u16 nav;                    /* 0x1C: pressed or repeating */
    u8 unk1E[2];
    s32 timer;                  /* 0x20 */
    u8 unk24[0xC];
    s32 timer2;                 /* 0x30 */
    s32 result;                 /* 0x34: 1 when the choice was cancelled */
    u8 unk38[4];
    s32 tex[27];                /* 0x3C: the screen's texture handles */
    u8 unkA8[0x14];
    UiElem elem[60];            /* 0xBC: the screen's pictures */
    u8 unk119C[0x22A4 - 0x119C];
    s32 order[8];               /* 0x22A4: each carousel picture's slot */
    u8 unk22C4[0x237C - 0x22C4];
    s32 frames;                 /* 0x237C */
    s32 costume[8][3];          /* 0x2380: costumes available, per character */
    s32 costumes[8];            /* 0x23E0: how many of them */
    s32 idle;                   /* 0x2400: frames on the screen; at 9000 the choice confirms itself */
    s16 blink;                  /* 0x2404 */
    u8 unk2406[2];
} NetSelectWork;                /* 0x2408 */

#endif

/* --- include/character_portrait_f1_decls.h --- */
/* BOTH GAMES | include > character_portrait_f1_decls.h */
#ifndef CHARACTER_PORTRAIT_F1_DECLS_H
#define CHARACTER_PORTRAIT_F1_DECLS_H

#include "common.h"
#include "demoui.h"

extern u16 D_003063F8[];
extern UiDef D_005ECDD0[];
void CharSelect_RunChoice(NetSelectWork *s);
extern NetSelectWork *D_003065FC[];

#endif

/* --- include/afs_files_decls.h --- */
/* BOTH GAMES | include > afs_files_decls.h */
#ifndef AFS_FILES_DECLS_H
#define AFS_FILES_DECLS_H

#include "common.h"

extern char D_005F80F0[];
extern u8 *D_003137FC[];

#endif


s32 sprintf(char *buf, const char *fmt, ...);
void Frame_RunSystemFrames(s32 a);
void AreaFade_Start(s32 a);
void AreaFade_ResetAndClearPause(void);
void set_background_colour(s32 i);
void flCompact(void);


extern u16 D_003137BA[];

#endif
