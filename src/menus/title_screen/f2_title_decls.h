/* FILE 2 ONLY | src/menus/title_screen/f2_title_decls.h */
#ifndef F2_TITLE_DECLS_H
#define F2_TITLE_DECLS_H

#include "ctrl.h"
extern Ctrl gMenuPad;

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

/* --- include/engine_starting_up_types.h --- */
/* BOTH GAMES | include > engine_starting_up_types.h */
#ifndef ENGINE_STARTING_UP_TYPES_H
#define ENGINE_STARTING_UP_TYPES_H

#include "common.h"

/* Two columns of one table of {first texture, count} pairs, each read through its own symbol. */
typedef struct {
    s32 v;
    s32 pad;
} TexRange;

/* Loaded textures: 256 slots of {texture, id, ...}. */
struct TexSlot {
    s32 tex;            /* texture handle */
    s32 id;
    s16 w, h;
    s16 bpp;
    s16 refs;
};

typedef struct {
    u8 unk0[0x14];
    s32 size;           /* 0x14: bytes to check (0: none) */
} DnasData;

typedef struct {
    f32 v0[3], v1[3];
} AxisLine;             /* 0x18 */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x640];   /* 0x4 */
} RosterMotions;        /* 0xC84 */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x1F4];   /* 0x4 */
} RosterMotions2;       /* 0x3EC */

/* Heap marks: up to 8 nested save points of the main heap, each with how much was taken since. */
typedef struct {
    u32 *mark;
    s32 size;
} HeapMark;

typedef struct {
    char build[10];     /* "YYMMDDhh" */
    char version[10];   /* "1000" */
    s32 unk14;
} BuildInfo;

typedef struct {
    u32 a3065D8;
    u32 a3065DC;
    u32 a3065E0;
    u8 pad3065E4[0xc];
    u32 a3065F0;
    u32 a3065F4;
    u32 a3065F8;
    u32 a3065FC;
    u32 a306600;
    u32 a306604;
    u32 a306608;
    u32 a30660C;
    u32 a306610;
    u32 a306614;
    u32 a306618;
    u32 a30661C;
    u32 a306620;
    u32 a306624;
    u32 a306628;
    u32 a30662C;
    u32 a306630;
    u32 a306634;
    u32 a306638;
    u32 a30663C;
    u32 a306640;
} GameAreas;

/* The build-id delimiters " :\t\n" (see func_001B98A0). */
typedef struct {
    char s[5];
} Delims;

typedef struct {
    s32 target;
    u8 pad[0x14];
} AdxStreamTarget;

/* The ADX streams: 0 BGM, 1 and 2 sound effects. */
typedef struct {
    s8 paused;     /* 0x00: 1 while the stream is paused */
    s8 nch;        /* 0x01 */
    s8 wait;       /* 0x02: started paused, waiting for the go */
    s8 started;    /* 0x03 */
    s32 vol;       /* 0x04 */
    s32 target;    /* 0x08 */
    f32 speed;     /* 0x0C: volume fade per frame */
    f32 fvol;      /* 0x10 */
    s32 limit;     /* 0x14: the fade stops here */
} AdxStream;

/* A second view of gAdxStreams's volumes, read through their own symbol. */
typedef struct {
    s32 vol;
    u8 pad[0x14];
} AdxStreamVol;

typedef struct {
    u8 data[0x10C0];
} VoicePt;

typedef struct {
    s8 a;               /* 0x00 */
    s8 b;
    s8 c;
    s8 d;
    u16 type;           /* 0x04 */
    s8 mode;            /* 0x06 */
    u8 unk7;
    f32 pos[3];         /* 0x08 */
    s16 unk14;
    s16 unk16;
    u8 unk18[2];
    s16 unk1A;          /* 0x1A */
    u8 unk1C[2];
    s8 unk1E;
    s8 unk1F;
    u8 unk20[2];
    u16 flags2;         /* 0x22: flags (0x10: File 2 copies it into unk7) */
    u8 unk24[4];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 unk34;
    u8 unk35[0x54 - 0x35];
    s16 unk54;          /* 0x54 */
    s16 unk56;
    s8 unk58;
    u8 unk59[3];
    s32 unk5C[4];       /* 0x5C */
    s32 unk6C;
    u8 unk70[8];
} NpcSet;               /* 0x78 */

/* DRIVE.DAT: packed IOP modules */
typedef struct {
    s32 offset;
    s32 size;
} DriveEntry;

/* sceCdCLOCK: the console's real-time clock, BCD */
typedef struct {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} sceCdCLOCK;

#endif

/* --- include/engine_starting_up_decls.h --- */
/* BOTH GAMES | include > engine_starting_up_decls.h */
#ifndef ENGINE_STARTING_UP_DECLS_H
#define ENGINE_STARTING_UP_DECLS_H

#include "common.h"
#include "enemy.h"
#include "model.h"
#include "task.h"
#include "sprite2d.h"
#include "tim2.h"

void PatchInitCS(void);
void PatchLoadinDNAS_Init(void);
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void add_memory_handle_in_use(s32 handle);
u32 alloc_front_arena_bytes(u32 size);
void announce_player_left_room(s32 player);
void apply_saved_effect_gain(void);
void apply_stereo_mono_option(s32 sound);
void bind_render_resource_in_arrays(u32 n, s32 i, s32 tex);
void boot_sequence_step(Task *t);
char * build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);
void clear_all_four_room_sound_work_records(void);
void clear_fade_work(void);
void clear_frame_callbacks(void);
void clear_fullscreen_fade(void);
void clear_heap_checkpoints(void);
void clear_model_part_arena(void);
void clear_model_part_span(u8 *buf);
void clear_resident_callback_slots(void);
void clear_resource_selectors_reset_ids(void);
void clear_scene_resource_trackers(void);
void clear_session_byte_3243CD(void);
void clear_two_shared_motion_bank_cursors(void);
void clear_voice_archive_slot_bytes(void);
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
void conditionally_release_stream_start_wait(s32 n);
void copy_saved_settings(void);
void destroy_model_nodes_and_parts(Slot1468 *m);
s32 disabled_positioned_debug_text_sink(s32 a, s32 b, s32 c, ...);
void draw_debug_text_at_cursor(s32 x, s32 y, const char *fmt, ...);
void draw_debug_text_colored(s32 x, s32 y, s32 color, const char *fmt, ...);
void end_movie_playback(void);
void end_render_pass(void);
s32 find_asset_handle_at_offset(s32 n);
void flSetFPS(s32 wait);
void func_001AB970(u16 scenario);
void func_001B0230(void);
void func_001B02B0(void);
void CharMotions_ReleaseAll(void);
void func_001B1D30(Slot1468 *m);
void RoomEnemies_CollectKinds(void);
void func_001B28A0(void);
void func_001B69B0(void);
void BootTask_End(void);
void Movie_DecodeFrame(void);
void func_001CF590(void);
void func_001CF5A0(s16 *p);
void func_001CFC50(void);
void StatusScreen_LoadTextures(void);
s32 UpdatePatch_LoadStep(void);
extern char *gAssetNamePrefixes[2];
extern s8 gPlayerCount;
s32 get_current_asset_registry_key(void);
void go_to_game(void);
void go_to_network_screens_second_task(void);
void init_cached_render_mode(s32 keep);
void init_movie_player(void);
void init_transition_frontend(void);
void initialize_model_part_record_arena(s32 count);
void invoke_overlay_810F40_in_mode1(void);
s32 is_player_in_session(s32 i);
void load_cutscene_texture_list_key_3000(u8 n);
void load_default_texture_list_at_key_2500(void);
void load_demo_common_pictures(s32 *tex);
void load_demo_shared_textures(void);
void load_effect_texture_list(void);
void load_effect_texture_list_2(void);
s32 load_event_list(u32 addr);
s32 load_event_list_to_addr(u32 addr);
void load_font_file(u32 n);
s32 load_item_message_event_list(u32 addr);
void load_item_message_text_table(void *buf);
void load_lobby_player_textures(s32 a, s32 b, s8 *list);
void load_lobby_sound_bank(void);
void load_missing_lobby_textures(void);
void load_model_materials(Slot1468 *m, void *model, s16 *tex);
void load_model_parts(Slot1468 *m, void *model, u8 mode);
void load_named_assets_pair(void);
void load_relocate_dispatch_room_sections(void);
void load_room_lighting(void);
void load_scenario_common_sound_bank_slot1(u16 scenario);
void load_scenario_env_archive(s32 scenario);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);
void load_special_item_message_table(void *buf);
s32 load_texture_file_by_id(const char *name, s32 id, s32 mode);
void load_texture_list_file(u32 arg, s32 id);
void load_voice_archive_slot(s32 player, s32 kind);
void pop_front_arena_checkpoint(u32 *mark);
void printf_at_in_color(s32 x, s32 y, s32 size, s32 color, const char *fmt, ...);
void push_front_arena_checkpoint(u32 *mark);
s32 query_stream_channel(s32 n, s32 what);
s32 query_stream_channel_start_ready(s32 n);
u8 * record_pool_reserve(s32 count, s32 owner);
void refresh_spk_spm_resource_tables(void);
s32 register_texture_bytes(u32 tim, s32 id);
void release_active_model_record(s8 *held);
void release_all_motion_cache_tokens(void);
void release_all_motion_handles(u16 *anims);
void release_asset_key_range_from_pair_table(s32 n);
void release_cached_models(void);
void release_common_ui_keys_1_to_6(void);
void release_extra_motion_stores(void);
void release_model_alt_status_gate(Slot1468 *m);
void release_model_and_node_ownership(Slot1468 *m);
void release_model_parts_and_motion(Slot1468 *m);
void release_model_parts_keep_motion(Slot1468 *m);
void release_motion_store_pairs(void);
void release_scene_caches_variant(void);
void release_scene_motion_resources(void);
void release_scene_subsystems(void);
void release_selection_textures(s32 n);
void reload_motion_banks_on_room_change(void);
void remove_memory_handle_in_use(s32 handle);
void remove_resident_callback_slot(s16 slot);
void replace_lobby_room_texture_key(s32 a, s32 b, s32 c);
void replace_resident_callback_slot(void (*fn)(Task *), s16 slot);
void request_overlays(s8 ovl, s8 ovl2);
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
s32 request_voice_archive_member(s32 player, s32 kind);
void rescache2_release_by_handle(s32 handle);
s32 rescache_lookup_by_index_array(s16 *tex, s32 n);
void reset_memory_handles_in_use(void);
void reset_packet_groups_in_use(void);
void reset_saved_settings(void);
void resource_release_low_high_handles(s32 handle);
void restart_stream_backend(s32 n);
s32 restore_channel_level_and_unpause(s32 n);
void return_to_front_end(void);
void run_boot_task(Task *t);
void run_frame_tasks(void);
void select_stream_backend_afs_entry_by_name(s32 slot, const char *name);
void service_adx_vblank(void);
void service_sound_bank_queue(void);
void service_stream_volume_ramps(void);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void set_clay_buffer_address(s32 value);
void set_screen_adjust(s32 x, s32 y);
s32 set_stream_channel_level(s32 n, s32 vol);
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid);
void start_boot_systems(void);
void start_front_end_task(void);
void start_owned_e3_mix_adx_on_channel_zero(void);
void start_session_options(void);
void stop_stream_channel_after_backend_noop(s32 n);
u16 take_material_slot(void);
u8 * take_node_block(void);
s32 test_any_room_owner_by_session_mode(s32 player);
s32 test_scene_record_in_active_group(EnemySet *e);
void unpause_three_nonnull_stream_channels(void);
void update_all_controllers(void);
void zero_motion_stores_reset_id_map(void);
s32 rescache_lookup_current(s32 id);
void Frame_RunSystemFrames(s32);

void Backdrop_DrawBarsAndFade(void);
void D_599570(Task *t);          /* NETWK.BIN */
void D_599730(Task *t);          /* NETWK.BIN */
void D_5CD580(Task *t);          /* GAME.BIN */
void DrawCb_Init(void);
void DrawCb_Reset(void);
void DrawCb_ResetAndRun(void);
void Fade_StepFullAndArea(void);
void Letterbox_Update(Task *t);
void LevelFade_Update(Task *t);
void Logo_Draw(s32 logo);
void Mat_CopySlot(Mat44 *dst, s32 n);
s32 Render_ApplyState(u8 cmd, u32 arg);
void allocate_game_system_memory(void);
void bind_actor_or_common_spk_subtables(u8 *data, s32 kind, s32 slot);
void flPS2VramFullClear(void);
void func_00820200(void);     /* SINGLE.BIN */
void func_00820820(void);     /* SINGLE.BIN */
void func_00820860(s32 to, void *msg, s32 kind, s32 a3);  /* NETAQ.BIN */
void func_00820AA0(void);     /* SINGLE.BIN */
void func_00820F30(void);     /* NETAQ.BIN */
void func_008212F0(s32 player, s32 a, s32 b);  /* NETAQ.BIN */
s32 func_00821590(s32 room);   /* NETAQ.BIN */
s32 func_00821750(void);      /* SINGLE.BIN */
void func_00821B10(s32 player, s32 a, s32 b);  /* SINGLE.BIN */
s32 func_00821D00(s32 i);     /* SINGLE.BIN */
s32 func_00821D20(s32 room);   /* SINGLE.BIN */
void func_008229C0(void);     /* NETAQ.BIN */
s32 func_34B0C0();
void func_5998C0(void);
/* The game overlay's room lighting, by the names main links them under. */
void func_67FB70(u8 *file, s32 size);   /* RoomLightSet_Load */
void func_680090(u8 *file, s32 size);   /* RoomLight_Load */
void func_6814A0(void);                 /* instantiate_default_lighting_handles */
s32 func_743F50(s8 *a, s8 *b, u8 *data, s32 size, s32 bufSize);
void init_boot_graphics_and_image(void);   /* system init: graphics, IOP modules, ... */
s32 lookup_scene_auxiliary_resource_index(void);
s32 project_and_emit_gouraud_line(WorldLine *l);
void read_snd_file_and_install_bank(const char *name, u32 slot);
void reset_scene_auxiliary_work_pools(void);
s32 run_system_frame_step(void);   /* per-frame work */
char *strtok(char *s, const char *delim);
extern s8 DP_end, DP_cnt, DP_r_no, DR_NO_0;
extern char *D_002167B0[];
extern s16 D_002167D0[];        /* bits set at start, -1 terminated */
extern u32 D_002167F0[];    /* blend flags of each source factor */
extern u32 D_00216820[];    /* and of each destination factor */
extern char *D_00216C20[];     /* the font files in ROMDATA.AFS */
extern char D_00217248[];       /* "Nov 17 2003" */
extern char D_00217258[];       /* "22:18:28" */
extern char *D_00217270[12];    /* "Jan" ... "Dec" */
extern s32 D_00218E50[4]; /* offsets of the cockpit's 4 textures */
extern char D_002319D0[];   /* "s%02denv.afs" */
extern char D_002319E0[];   /* "movie%03d.afs" */
extern char D_00231A08[];   /* "vo001%02d.afs" */
extern char D_00231A40[];        /* "cdrom0:\IOP\MODULES\DNAS280.IMG;1" (IOP replacement image) */
extern char D_00231A70[];        /* "cdrom0:\IOP\MODULES\DRIVE.DAT;1" (packed IOP modules) */
extern char D_00231A90[];        /* "cdrom0:\IOP\MODULES\USBD.IRX;1" */
extern char D_00231AB0[];        /* "cdrom0:\IOP\MODULES\USBKB.IRX;1" */
extern char D_00231AD0[];        /* "keybd=1" */
extern char D_00231B18[];
extern char D_00231C70[];       /* "%s" */
extern char D_00231FB0[]; /* "vo001%02d.afs" */
extern char D_00232020[];       /* "%02d" */
extern char D_00232028[];       /* "0%s" */
extern char D_00232030[];       /* "%s" */
extern char D_00232038[];       /* "%s%s%s%s%s" */
extern char D_00237FE0[];   /* "%sEFFECT\ef%02d" */
extern char D_00237FF0[];   /* "%sEFFECT\def%02d" */
extern char D_00238008[];   /* "NPC\LOW\N" */
extern char D_00238018[];   /* "NPC\N" */
extern char D_00238020[];   /* "PL\LOW\P" */
extern char D_00238030[];   /* "PL\P" */
extern char D_00238038[];   /* "PL\EP" */
extern char D_00238040[];   /* "PL\HIGH\HP" */
extern char D_00238050[];   /* "PL\HP" */
extern char D_00238058[];   /* "NPC\HIGH\HN" */
extern char D_00238068[];   /* "NPC\HN" */
extern char D_00238090[];
extern char D_00238190[];   /* "data\rom\scene\item_msg\evelist.dat" */
extern char D_002381C0[];
extern char D_002381F0[];
extern char D_002384F0[]; /* "data\rom\scene\pit_tex\cockpit.tex" */
extern char D_00238518[]; /* "%ssii_%03d.tm2" */
extern char D_00238530[]; /* "data\rom\scene\item_msg\" */
extern char D_00238550[]; /* "sii_%03d.itt" */
extern char D_00238560[];   /* "data\rom\scene\pit_tex\select.tex" */
extern char D_002385D8[]; /* "weapon%02d" */
extern char D_00238618[]; /* "pl%02d_voi" */
extern char D_00238638[];   /* "s%02d_com" */
extern char D_00238650[];   /* "%s/r%03d.evb" */
extern char D_00238660[];   /* "data/rom/scene/script" */
extern char D_00238678[];   /* "r%03d.evb" */
extern char D_00238688[];   /* "%s/r%03d.sgl" */
extern char D_002386A0[];   /* "data/rom/scene/single" */
extern char D_002386B8[];   /* "r%03d.sgl" */
extern char D_002386C8[]; /* "%s/r%03d.bin" */
extern char D_002386E0[]; /* "data/rom/scene/message" */
extern char D_002386F8[]; /* "%s/r%03du.bin" */
extern char D_00238708[]; /* "r%03d.bin" */
extern char D_00238718[]; /* "r%03du.bin" */
extern char D_00238760[]; /* "data/rom/scene/spk/r%03d/sp%02d%02d%02d.bin" */
extern char D_00238790[]; /* "sp%02d%02d%02d.bin" */
extern char D_002387B0[]; /* "data/rom/scene/spk/r%03d/sp%02d%02d08.bin" */
extern char D_002387E0[]; /* "sp%02d%02d08.bin" */
extern char D_00238800[]; /* "data/rom/scene/spk/r%03d/spm%02d%02d%02d.bin" */
extern char D_00238830[]; /* "spm%02d%02d%02d.bin" */
extern char D_00238850[]; /* "data/rom/scene/spk/r%03d/spm%02d%02d08.bin" */
extern char D_00238880[]; /* "spm%02d%02d08.bin" */
extern char D_002388A0[]; /* "data/rom/scene/rtp/r%02d.rtp" */
extern char D_002388C0[]; /* "r%02d.rtp" */
extern char D_002388D0[];   /* "%s/r%03d.npc" */
extern char D_002388E0[];   /* "data/rom/scene/npc_set" */
extern char D_002388F8[];   /* "r%03d.npc" */
extern char D_00238910[];
extern char D_00238930[];
extern char D_00238950[];
extern char D_00238970[];
extern char D_00238990[];
extern char D_002389B0[];
extern char D_002389C8[]; /* "%s/r%02d.epp" */
extern char D_002389E0[]; /* "data/rom/scene/em_set" */
extern char D_00238D20[];
extern char D_00238D40[];
extern char D_00238D48[];
extern char D_00238D50[];
extern char D_00239B90[];       /* "1000" */
extern f32 D_00239C88;    /* 59.94 Hz */
extern f32 D_00239CFC;
extern s8 D_00239F50[3]; /* channels per stream */
extern u8 D_00239F58[8];        /* name slots, 0xFF terminated */
extern u8 D_00239F68[2]; /* the debug text's font sizes (width, height) */
extern u8 D_00239F69[2];
extern s32 D_00239F98;          /* frames until the next clock read */
extern char *D_0023A080[1];
extern char *D_0023A084[1];
extern char *D_0023A088[1];
extern char *D_0023A08C[1];
extern char *D_0023A090[1];
extern char *D_0023A094[1];
extern char *D_0023A098[1];
extern char *D_0023A09C[1];
extern char *D_0023A0A0[1];
extern char *D_0023A0A4[1];
extern char *D_0023A0A8[1];
extern char *D_0023A0AC[1];
extern char *D_0023A0B0[1];
extern char *D_0023A0B4[1];
extern char *D_0023A0B8[1];
extern char *D_0023A0BC[1];
extern char *D_0023A0C0[1];
extern s32 D_0023BA98;       /* frames sent */
extern s32 D_0023BB0C;   /* everything muted */
extern s32 D_0023BB10;   /* streams created */
extern u32 D_0023BB18[2]; /* sized, so it is addressed through $gp */
extern s32 D_0023BB20;          /* deepest mark used */
extern s32 D_0023BB24;          /* most memory taken under one mark */
extern s32 D_0023BB2C;
extern s32 D_0023BB30;          /* per-frame callbacks registered (font.c) */
extern void *D_0023BB50;
extern f32 D_0023BB60;
extern u32 D_0023BB68[2];       /* heap mark for the game */
extern u16 D_0023BB9C; /* random seed (sounds, effects) */
extern u16 D_0023BBA8;
extern s32 gUpdatePatchResult;      /* UpdatePatch_LoadStep's answer (0: still working) */
extern s32 D_0028216C[];
extern s32 D_00282170[];
extern u8 D_00294C80[];
extern s32 D_0029B050[3];
extern void *D_0029B0A8[4];      /* work areas */
extern char D_0029B480[];
extern char D_0029BC80[];
extern char D_0029C480[];
extern char D_002F87F0[];
extern u8 D_003063A0[];   /* (in a structure not mapped yet) */
extern s32 D_003065C4[];   /* (Options) */
extern u8 D_003065D0[];     /* (Options) */
extern u8 D_003065D1[];
extern u8 D_003065D2[];
extern u8 D_003065D3[];
extern char D_00320B50[][0x40];
extern char D_00320F50[][0x40];
extern u8 D_0035C580[];         /* (SUBMAIN.BIN) */
extern s32 D_0048BFB4[]; /* the music on each stream */
extern char cng_netAQ[];   /* boot path: argv[0] */
extern char gAssetFileName[];   /* the name */
extern u8 gBackgroundColour[];
extern s32 gDiscLockOn;          /* a movie is playing (CRI Sofdec runs the frame) */
extern s32 gFrameStepPhase;
extern u16 gGamePaused;        /* the game is paused */
extern char *gLobbyPictureFiles[], *gLobbyPlayerPictureFiles[];
extern s8 gPendingMainOverlay;    /* overlay to load next frame (slot 0x540000), -1 none */
extern s8 gPendingSecondOverlay;    /* overlay to load next frame (slot 0x820000), -1 none */
extern s32 gRenderPassOpen;          /* drawing open (misc2.c) */
extern char kTexSuffix[];   /* ".TEX" */
#ifdef VERSION_F2
void D_00594220(Task *t);
s32 func_001DBDC0(Task *t);
extern s32 D_0021CC10[2][5];    /* two sprite descriptions */
extern char D_002472C0[];
extern char D_002472D0[];
extern char D_00247470[];
extern char D_002474A0[];
extern s16 D_00313884[];
#endif

extern AxisLine D_00216930[3];      /* the unit axes */
extern TexRange D_00218DA0[], D_00218DA4[];
extern Delims D_00239FA0;
extern AdxStreamVol D_0029B064[];
extern AdxStreamTarget D_0029B068[];
extern GameAreas D_003065D8;   /* addresses of the game's memory areas */
extern DriveEntry D_01000008[]; /* DRIVE.DAT's entries once it is loaded at 0x01000000 */
extern AdxStream gAdxStreams[3];
extern HeapMark gHeapCheckpoints[8];

extern sceCdCLOCK D_0023BB88;
extern s32 gAssetKeyBase; /* texture id base for the next loads */
s32 flReleaseTextureHandle(u32 tex);
s32 flReleasePaletteHandle(u32 pal);
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle);
u32 flCreateTextureFromBMP_mem(u8 *bmp, u32 flag);
s32 flInitialize(s32 w, s32 h);
s32 flPS2DmaWait(void);
extern s32 flHeight; /* screen height */
extern s32 flWidth; /* screen width */
extern u32 flPs2FBA;
extern s32 D_0029CC80[];
s32 init_audio_streams(void);
extern char D_00231C80[];
extern char D_00231CA0[];
void release_motion_families_one_and_two(void);
void load_character_motion_banks(u16 id);
extern u16 D_0048B7B0[];
extern u16 D_0048B8B0[];
extern u16 D_0048B9B0[];
extern u16 D_0048B9B2[];
extern u32 D_006D6150[];
extern s32 *CurDevice;
void update_player_ctrls(void);
void build_menu_input_snapshot(void);
void ADXT_SetOutputMono(int flag);
extern u8 D_00476DC5[]; /* per player: a pending reset (D_00470090 + 0x6D35) */
extern s32 *D_00217084[]; /* gSoundFalloffTables[1] */
s32 flPS2DmaInterrupt(s32 channel);
s32 flPADInitialize(void);
extern s32 D_0023BAA8;
extern s32 gClays;

#ifdef VERSION_F2
s32 begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(s32 ptid, const char *name, void *dir, void *buf);
void func_001B5920(void);
extern char *D_002187F0[];
extern char *D_00218A30[];
extern char *D_00218AB0[];
extern char *D_00218D20[];
extern s32 D_00218E60[3];
extern s32 D_00218E70[3];
extern s32 D_00218E80[6];
extern s32 D_00218EA0[6];
extern const char D_0023DA28[];
extern char D_00247810[];     /* "data\\rom\\scene\\pit_tex\\demo_com.tex" */
extern s32 D_0024AC9C;
extern void *D_0024ACD8, *D_0024ACDC;
extern u32 D_0024AD70[2];       /* heap mark for the game */
extern u32 D_003065F0[];
extern u32 D_0030661C[];
extern u32 D_00306634[];
/* File 2 keeps some of the area addresses with the options and the rest in a block of their own. */
extern u32 D_003137F8[];
extern u32 D_00313800[];
extern u32 D_00313820[];
extern u32 D_00313824[];
extern u32 D_00313830[];
extern u32 D_00313840[];
extern u32 D_00313844[];
extern u32 D_00313848[];
extern u32 D_0031388C[];
extern u8 D_541120[];
#endif

#ifdef VERSION_F2
/* build_texture_file_name's tables in File 2 (bootinit.c gives File 1's names to those both games have). */
extern char *D_00249570[1];
extern char *D_00249574[1];
extern char *D_00249578[1];
extern char *D_0024957C[1];
extern char *D_00249580[1];
extern char *D_00249584[1];
extern char *D_00249588[1];
extern char *D_0024958C[1];
extern char *D_00249590[1];
extern char *D_00249594[1];
extern char *D_00249598[1];
extern char *D_0024959C[1];
extern char *D_002495A0[1];
extern char *D_002495A4[1];
extern char *D_002495A8[1];
extern char *D_002495AC[1];
extern char *D_002495B0[1];
extern char *D_002495B4[1];
extern char *D_002495C0[1];
extern char *D_002495C4[1];
extern char *D_002495C8[1];
extern char *D_002495CC[1];
extern char *D_002495D0[1];
extern char *D_002495D4[1];
extern char *D_002495D8[1];
extern char *D_002495DC[1];
extern char *D_002495E0[1];
extern char *D_002495E4[1];
extern char *D_002495E8[1];
extern char *D_002495EC[1];
extern char *D_002495F0[1];
extern char *D_002495F4[1];
extern char *D_002495F8[1];
extern char *D_002495FC[1];
extern char *D_00249600[1];
extern char *D_00249604[1];
extern char *D_002495B8[1];
extern char *D_00249608[1];
extern char *D_002495BC[1];
extern char D_002472E8[];   /* "NPC\LOW\N" */
extern char D_002472F8[];   /* "NPC\N" */
extern char D_00247300[];   /* "PL\LOW\P" */
extern char D_00247310[];   /* "PL\P" */
extern char D_00247318[];   /* "PL\EP" */
extern char D_00247320[];   /* "PL\HIGH\HP" */
extern char D_00247330[];   /* "PL\HP" */
extern char D_00247338[];   /* "NPC\HIGH\HN" */
extern char D_00247348[];   /* "NPC\HN" */
extern char *D_0021F420[];
extern char *D_0021F710[];
extern char *D_0021F680[];
extern char *D_0021F9A0[];
char *Effect_MakeFileNameF2(s32 n, s32 kind);
char *Effect_MakeDefFileNameF2(s32 n, s32 kind);
#endif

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
    u8 f2_unkC[8];      /* File 2: the saved options are at 0x14 */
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
    u8 f2_unk1A8[0x624 - 0x1A8];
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
    u8 unk6[0x20 - 6];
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
    u8 unk160[0x624 - 0x160];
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
    u8 unk6[0x170 - 6];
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
    u8 unk64[0x154 - 0x64];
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
    u8 unk17[0x168 - 0x17];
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
    u8 unk0[0x158];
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
    u8 unkA[0x158 - 0xA];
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
    u8 unk16[0x15C - 0x16];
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
    u8 unk24[0x154 - 0x24];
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
    u8 unkA[0x160 - 0xA];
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
    u8 unk19[0x168 - 0x19];
    s32 timer;              /* 0x168 */
} SettingWork;

/* The save-data screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3: which answer func_001C2A50's question starts on */
    u8 unk4[2];
    u16 line;               /* 0x6: 0 and 1 ask, 2 the setting */
    u8 unk8[0x164 - 8];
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
    u8 unkC[0x164 - 0xC];
    s32 unk164;
    s32 timer;              /* 0x168 */
} ConfirmWork;

/* The brightness screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[0x19 - 3];
    u8 brightness;          /* 0x19: the value being set */
    u8 unk1A[0x1D - 0x1A];
    u8 previous;            /* 0x1D: the value on entry */
    u8 unk1E;
    u8 unk1F[0x164 - 0x1F];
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
    u8 unk1C[0x164 - 0x1C];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
} AdjustWork;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x20 - 6];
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

/* --- include/menus_title_screen_f2_decls.h --- */
/* BOTH GAMES | include > menus_title_screen_f2_decls.h */
#ifndef MENUS_TITLE_SCREEN_F2_DECLS_H
#define MENUS_TITLE_SCREEN_F2_DECLS_H

#include "common.h"

/* extern PageWork *D_0023BE40; */ /* the demo screen's work (lists_f2.c) */
void func_00542F70(void *task);
extern f32 D_002491B4; /* a turn of 0x10000 in radians */
extern u8 gCharacterModelSlots[][0x1468];
extern f32 D_00568730[][5];
extern s32 D_0024B080;
extern s32 D_0024B08C; /* the title menu's work */
extern MenuFont gCollectionFonts[];
void func_00553420(void);
void func_0055A8A0(UiElem *e, s32 n);
void func_0055AAF0(SelectWork *w);
void func_0055ADA0(SelectWork *w);
void func_0055ADB0(SelectWork *w);
void hide_scenario_wheel_arrows(SelectWork *s);
void step_scenario_wheel_turn(SelectWork *s, s32 dir);
void start_scenario_wheel_turn(SelectWork *s, s32 dir);
void setup_rank_elements(SelectWork *w);
void func_00552B70(void *w);
void func_34C200(void);

extern u32 D_00568900[20];     /* the scrolling background strip's packet (func_0054E6B0) */

#endif

/* --- include/title_f2_decls.h --- */
/* BOTH GAMES | include > title_f2_decls.h */
#ifndef TITLE_F2_DECLS_H
#define TITLE_F2_DECLS_H

#include "common.h"
#include "ctrl.h"

void func_00551840(void *w);
void func_00552660(TitleWork *w);
void f2_func_00552CF0(TitleWork *w, SelectWork *s);
void func_00551980(TitleWork *w);
void func_00552C80(void *w);
void func_00553C30(TitleWork *w, SelectWork *s);
void func_005562C0(TitleWork *w, SelectWork *s);
void step_main_menu_list(ModeListTask *list, ModeListWork *w);
void func_00558430(ModeListTask *list, ModeListWork *w);
void func_00558970(ModeListTask *list, ModeListWork *w);
void func_00559050(TitleWork *w, SelectWork *s);
void func_0055BAE0(TitleWork *w);
void func_0055BC70(TitleWork *w);
void Movie_StartOptionsLoop(void);
void func_34DB10(void);
void Movie_Destroy(void);
/* match: the callers here were compiled with an int answer (no mask after the call); the function returns a byte */
s32 Movie_GetState(void);
s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 frames);
extern s32 D_003063E8[];    /* menu controls: held */
extern s32 D_003063F8[];    /* repeating */
extern u8 D_002F88D1[];
extern u32 D_003137FC[];
extern u8 gSaveJustLoaded[];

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


s32 sprintf(char *buf, const char *fmt, ...);
void Frame_RunSystemFrames(s32 a);
void AreaFade_Start(s32 a);
void AreaFade_ResetAndClearPause(void);
void set_background_colour(s32 i);
void flCompact(void);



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
                                   (gBootInfoTitleCursor) */
    u8 suspended;               /* 0x22: the save holds a suspended game: 1 asks whether to go on with it */
    u8 unk23[0x30 - 0x23];
#endif
} BootInfo;

extern BootInfo gBootInfo;

#endif

#endif
