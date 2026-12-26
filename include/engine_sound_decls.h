#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > engine_sound_decls.h */
#ifndef ENGINE_SOUND_DECLS_H
#define ENGINE_SOUND_DECLS_H

#include "common.h"
#include "object.h"
#include "engine_sound_types.h"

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
extern HDINFO DstHd;           /* the merged bank's header and chunks (Capcom's name, Monster Hunter's symbols) */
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
extern HDINFO SrcHd[16];       /* the banks being merged (Capcom's name, Monster Hunter's symbols) */
extern SeInfo gBankSoundTable[14][128];
extern SdrSlot sndque_tbl[32];

#ifdef VERSION_F2
extern char *D_00219E10[];  /* File 2's name table for this lookup (0x73D names) */
#endif
void adxm_lock_counted(void);
void play_footstep_sound(DrawObjFull *o, s8 kind);
extern u8 D_48C001[];
extern u8 gOptionsVramKind[]; /* GS memory for movies: 2 a movie's */
void clear_one_room_sound_work_record(void *s);

#ifdef VERSION_F2
extern char D_002479E0[], D_002479F8[];     /* the bank's directory and extension */
extern u8 D_00724131[][0x14];
/* (GAME.BIN) per scenario: the sound for each of bank 2's */
extern s16 D_73D0D0[], D_73D290[], D_73D450[], D_73D610[], D_73D990[], D_73D7D0[], D_73DB50[], D_73DD10[];
#endif

#endif
#else
/* BOTH GAMES | include > engine_sound_decls.h */
#ifndef ENGINE_SOUND_DECLS_H
#define ENGINE_SOUND_DECLS_H

#include "common.h"
#include "object.h"
#include "engine_sound_types.h"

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
extern u8 gOptionsVramKind[]; /* GS memory for movies: 2 a movie's */
void clear_one_room_sound_work_record(void *s);

#ifdef VERSION_F2
extern char D_002479E0[], D_002479F8[];     /* the bank's directory and extension */
extern u8 D_00724131[][0x14];
/* (GAME.BIN) per scenario: the sound for each of bank 2's */
extern s16 D_73D0D0[], D_73D290[], D_73D450[], D_73D610[], D_73D990[], D_73D7D0[], D_73DB50[], D_73DD10[];
#endif

#endif
#endif
