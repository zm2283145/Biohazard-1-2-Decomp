// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > starting up > options.c */
/* Game options and sound start-up: the options block, master/BGM/SE volumes, the three ADX
   streams the game keeps for music and sound effects. */
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    s32 target;
    u8 pad[0x14];
} AdxStreamTarget;
extern AdxStreamTarget D_0029B068[];
s32 ADXT_GetNumFiles(void *adxt);
void ADXT_SetSeamlessLp(void *adxt, s32 n);
void ADXT_StartSeamless(void *adxt);

void func_00821400(s32 player, s32 a, s32 b);
s32 func_00821C30(s32 player);
s32 func_008214A0(s32 player);
s32 func_00821C80(s32 player);
s32 func_008214F0(s32 player);
s32 get_session_mode_byte(void);
s32 set_stream_channel_level(s32 n, s32 vol);

s32 disabled_feature_query_zero(s32 id);
s32 lookup_sound_archive_name(const char *name);
s32 ADXT_EntryAfs(void *adxt, s32 pt, s32 fid);

extern u8 D_48C001[], D_48C002[], D_48C003[], D_48C004[], D_48C005[]; /* (SUBMAIN.BIN) */

extern s8 gSavedOptions[0x10];        /* options as saved */
/* The saved options that only some US and PAL games have: PAL games save the language too. */
#if defined(VERSION_F2_PAL)
#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOptions[8], gOptions.unk3D = gSavedOptions[9])
#elif defined(VERSION_F2_US)
#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOptions[8])
#elif defined(VERSION_F1_PAL)
#define LOAD_REGIONAL_OPTIONS() (gOptions.unk3D = gSavedOptions[8])
#else
#define LOAD_REGIONAL_OPTIONS() ((void)0)
#endif
s8 D_00231B30[16] = { 0, 7, 7, 0, 1, -128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };        /* default saved options */

void func_001B6970(void);
extern s32 D_0028216C[];
extern s32 D_00282170[];
s32 SdrSeMasterVol(u16 vol);
s32 SdrMasterVol(u8 ch, u16 vol);
s32 SdrAllMute(s32 mute);
s32 SdrSetOutputMode(s32 on);
extern s32 D_0023BB0C;   /* everything muted */
void ADXT_SetOutputMono(int flag);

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

extern s32 D_0029B050[3];
extern AdxStream gAdxStreams[3];
extern void *D_0029B0A8[4];      /* work areas */
extern void *gAdxt[3];      /* ADXT handles */
s32 D_00216570[128] = {
    -10000, -3612, -3260, -3010, -2816, -2658, -2524, -2408,
    -2305, -2214, -2131, -2056, -1986, -1922, -1862, -1806,
    -1753, -1703, -1656, -1612, -1569, -1529, -1490, -1453,
    -1418, -1384, -1351, -1320, -1289, -1260, -1231, -1204,
    -1177, -1151, -1126, -1101, -1078, -1054, -1032, -1010,
    -988, -967, -947, -927, -907, -888, -870, -851,
    -834, -816, -799, -782, -765, -749, -733, -718,
    -702, -687, -672, -658, -643, -629, -615, -602,
    -588, -575, -562, -549, -536, -524, -511, -499,
    -487, -475, -464, -452, -441, -430, -419, -408,
    -397, -386, -376, -365, -355, -345, -335, -325,
    -315, -305, -296, -286, -277, -268, -258, -249,
    -240, -231, -223, -214, -205, -197, -188, -180,
    -172, -163, -155, -147, -139, -131, -123, -115,
    -108, -100, -93, -85, -78, -70, -63, -56,
    -48, -41, -34, -27, -20, -13, -6, 0,
};         /* volume (0-127) to ADX attenuation, x10 */
void clear_all_four_room_sound_work_records(void);
extern u8 gRoomSounds[0xF0];
extern s32 D_0023BB10;   /* streams created */
extern u32 D_0023BB18[2]; /* sized, so it is addressed through $gp */
extern s8 D_00239F50[3]; /* channels per stream */
void push_front_arena_checkpoint(u32 *mark);
u32 alloc_front_arena_bytes(u32 size);
void ADXT_SetAutoRcvr(void *adxt, s32 n);

/* ADXT_CALC_WORK for one stream: input buffer for 1.2 MB (stereo) or 0.6 MB (mono) a second,
   sector aligned, plus the output buffer. */
/* CRI's work size for one stream played from disc (ADXT_CALC_WORK in cri_adxt.h). */
#define ADXT_IBUF_BYTES(nch, nstm, sfreq)                                                                              \
    ((25000 * (nch) * ((sfreq) / 1000) / 44 * ((nstm) + 1) + 2048) / 2048 * 2048 + 0x24)
#define ADXT_OBUF_BYTES(nch) (0x2060 * (nch) * sizeof(s16))
#define ADXT_WORK_BYTES(nch, nstm, sfreq) (ADXT_IBUF_BYTES(nch, nstm, sfreq) * 1 + ADXT_OBUF_BYTES(nch) + 64)

s32 lookup_sound_archive_name(const char *name);
s32 disabled_feature_query_zero(s32 slot);

/* Stops stream n. */
#ifdef VERSION_F2
typedef struct {
    s8 started;
    u8 unk1[0x18 - 1];
} AdxStreamStarted;             /* AdxStream from its started field */
extern AdxStreamStarted D_0029B063[3];
#endif

extern u32 D_0023BE14;          /* players */
extern u8 D_00476DC5[];         /* per player: a pending reset (D_00470090 + 0x6D35) */
extern u8 D_00470090[];

typedef struct {
    u8 unk0[0x6D35];
    u8 pend;
} PendAt;

extern DrawObjFull gPlayers[];
void func_00540750(DrawObjFull *o);
void func_008201D0(s32 a);    /* SINGLE.BIN */
void func_00821B50(s32 a);    /* NETAQ.BIN */
void func_00820200(void);     /* SINGLE.BIN */
void func_00821D60(void);     /* NETAQ.BIN */
void func_00820820(void);     /* SINGLE.BIN */
void func_00822760(void);     /* NETAQ.BIN */
s32 func_00821750(void);      /* SINGLE.BIN */
s32 func_00820F20(void);      /* NETAQ.BIN */
s32 func_00821D00(s32 i);     /* SINGLE.BIN */
s32 func_00821570(s32 i);     /* NETAQ.BIN */
void func_00821170(s32 to, void *msg, s32 kind, s32 a3);  /* SINGLE.BIN */
void func_00820860(s32 to, void *msg, s32 kind, s32 a3);  /* NETAQ.BIN */
void func_00821B10(s32 player, s32 a, s32 b);  /* SINGLE.BIN */
void func_008212F0(s32 player, s32 a, s32 b);  /* NETAQ.BIN */
s32 func_00821D20(s32 room);   /* SINGLE.BIN */
s32 func_00821590(s32 room);   /* NETAQ.BIN */
void func_00820F30(void);     /* NETAQ.BIN */
void func_00821950(u8 player, s32 a, s32 b);  /* SINGLE.BIN */
void func_00821130(u8 player, s32 a, s32 b);  /* NETAQ.BIN */
void func_00820AA0(void);     /* SINGLE.BIN */
void func_008229C0(void);     /* NETAQ.BIN */
void ADXM_ExecMain(void);    /* CRI ADX: run the server */
extern u16 D_0023BBA0; /* random seed (game) */
extern u16 D_0023BB9C; /* random seed (sounds, effects) */
extern u8 D_0023BB28;
extern s32 D_0048BFB4[]; /* the music on each stream */
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid);
s32 ADXT_GetOutPan(ADXT adxt, s32 a);
s32 ADXT_GetErrCode(ADXT adxt);
s32 restore_channel_level_and_unpause(s32 n);
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
extern s32 *D_00217084[]; /* gSoundFalloffTables[1] */
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
extern char D_00231B18[];
extern char D_00231FB0[]; /* "vo001%02d.afs" */
s32 request_voice_archive_member(s32 player, s32 kind);
extern s8 gPlayerCount;
s32 is_pad_connected(s32 pad);
extern s8 gCharacterPads[8]; /* per character: its pad */

/* A sound at a place (an SE on bank 2, or music on stream 1): its volume and pan follow the
   listener (compute_placed_sound_volume_pan), eased over 4 frames. */
typedef struct {
    s8 unk0;
    s8 kind; /* 0x01: 0 an SE, else music */
#ifdef VERSION_F2
    u8 id; /* 0x02: unsigned in File 2 */
#else
    s8 id; /* 0x02 */
#endif
    s8 unk3;
    s8 state; /* 0x04 */
    u8 unk5[3];
    s16 tVol; /* 0x08: frames of easing left */
    s16 tPan; /* 0x0A */
    s32 curVol; /* 0x0C */
    s32 curPan; /* 0x10 */
    s32 vol; /* 0x14: what it eases to */
    s32 pan; /* 0x18 */
    f32 stepVol; /* 0x1C */
    f32 stepPan; /* 0x20 */
    u8 unk24[0x2C - 0x24];
    f32 pos[3]; /* 0x2C */
    s16 unk38; /* 0x38: D_00239F90 entry */
} PlacedSound;

#ifdef VERSION_F2
#define D_00239F90 D_00249428
#endif
extern s8 D_00239F90[8];
extern s32 *gSoundFalloffTables[];
extern f32 gViewMatrix[16]; /* the camera's view matrix */
extern f32 D_00239CFC;
void flSetRenderState(s32 cmd, u32 arg);
f32 Math_SafeSqrt(f32 x);
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);

/* Puts each saved option back in range: an invalid button layout, sound or vibration flag, volume, screen offset
   or brightness is reset.
   Both games. */
void clamp_saved_options(void) {
    Options *o = &gOptions;

    if (o->buttonType > 5) {
        o->buttonType = 0;
    }
    o->vibration &= 1;
    o->sound &= 1;
    if (o->bgmVol > 7) {
        o->bgmVol = 7;
    }
    if (o->seVol > 7) {
        o->seVol = 7;
    }
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
#define ADJUST_MAX 16
#else
#define ADJUST_MAX 10
#endif
    if (o->adjustX < -ADJUST_MAX || o->adjustX > ADJUST_MAX) {
        o->adjustX = 0;
    }
    if (o->adjustY < -ADJUST_MAX || o->adjustY > ADJUST_MAX) {
        o->adjustY = 0;
    }
    if (o->brightness < 0x38 || o->brightness > 0xA4) {
        o->brightness = 0x80;
    }
}

/* Resets the settings block that the save keeps to its defaults.
   Both games. */
void reset_saved_settings(void) {
    memset(gSavedOptions, 0, sizeof(gSavedOptions));
    memcpy(gSavedOptions, D_00231B30, sizeof(gSavedOptions));
    func_001B6970();
}

/* Empty function.
   Both games. */
void func_001B6970(void) {
}

/* Empty function (File 2 has it in not_sorted_yet/stubs_f2.c as func_001B7A80).
   File 1 only. */
#ifdef VERSION_F2
#define func_001B6990 func_001B7A80
void func_001B7A80(s32 id);
#else
void func_001B6990(s32 id) {
}
#endif

/* Stores two display values, the second with its lowest bit cleared.
   Both games. */
void store_screen_adjust(s32 x, s32 y) {
    D_0028216C[0] = x;
    D_00282170[0] = y & ~1;
}

/* Stores two GS words.
   Both games. */
void set_screen_adjust(s32 x, s32 y) {
    store_screen_adjust(x, y);
}

/* Sound effect master volume (ch -1) or one channel's; volume 0 mutes everything.
   Both games. */
s32 set_sound_effect_volume(s32 ch, s32 vol) {
    if (vol == 0) {
        if (SdrAllMute(1) < 0) {
            return -1;
        }
        D_0023BB0C = 1;
    } else if (D_0023BB0C != 0) {
        if (SdrAllMute(0) < 0) {
            return -1;
        }
        D_0023BB0C = 0;
    }
    if (ch == -1) {
        return SdrSeMasterVol(vol);
    }
    return SdrMasterVol(ch, vol);
}

/* Sets the sound driver's output mode: stereo when mono is 0, mono otherwise.
   Both games. */
void queue_sdr_toggle_command_42(s32 mono) {
    SdrSetOutputMode(mono ^ 1);
}

/* Passes the mono switch (1 mono, 0 stereo) on to the music stream library; returns 0. The original code never
   touches the argument register before the call, so the switch does reach the library.
   Both games. */
s32 forward_stream_parameter_and_return_zero(s32 mono) {
    ADXT_SetOutputMono(mono);
    return 0;
}

/* Applies the stereo or mono option to the sound driver and to the music streams.
   Both games. */
void apply_stereo_mono_option(s32 sound) {
    queue_sdr_toggle_command_42(sound);
    forward_stream_parameter_and_return_zero(sound);
}

/* Sets the output volume of music stream channel n from the volume table and lowers its current level to the new
   maximum when it is above it.
   Both games. */
s32 set_stream_channel_max_level(s32 n, s32 vol) {
    vol &= 0x7F;
    ADXT_SetOutVol(gAdxt[n], D_00216570[vol] / 10);
    gAdxStreams[n].target = vol;
    if (vol < gAdxStreams[n].vol) {
        gAdxStreams[n].vol = vol;
    }
    if (gAdxStreams[n].fvol > vol) {
        gAdxStreams[n].fvol = vol;
    }
    return 0;
}

/* apply_se_volume: apply sound effect volume.
   SE volume (0-7)
   File 2 only. */
#ifdef VERSION_F2
void apply_se_volume(s32 vol) {
    s32 i;

    for (i = 1; i < 3; i++) {
        set_stream_channel_max_level(i, (s32)(127.0f * ((f32)vol / 7.0f)));
    }
}

/* apply_bgm_volume: apply background music volume.
   BGM volume (0-7); File 2 sets the streams' volume here
   File 2 only. */
void apply_bgm_volume(s32 vol) {
    f32 f = (f32)vol / 7.0f;

    set_sound_effect_volume(-1, (s32)(256.0f * f));
    set_stream_channel_max_level(0, (s32)(127.0f * f));
}
#else
/* apply_se_volume: apply sound effect volume.
   Applies a master volume of 0 to 7: the sound effects' master gain and the maximum level of stream channels 1 and
   2.
   File 1 only. */
void apply_se_volume(s32 vol) {
    f32 f = (f32)vol / 7.0f;
    s32 i;

    set_sound_effect_volume(-1, (s32)(256.0f * f));
    for (i = 1; i < 3; i++) {
        set_stream_channel_max_level(i, (s32)(127.0f * ((f32)vol / 7.0f)));
    }
}

/* apply_bgm_volume: apply background music volume.
   BGM volume (0-7)
   File 1 only. */
void apply_bgm_volume(s32 vol) {
    set_stream_channel_max_level(0, (s32)(127.0f * ((f32)vol / 7.0f)));
}
#endif

/* Sets the sound effects' master gain from the saved effect volume and clears the room sound records.
   Both games. */
void apply_saved_effect_gain(void) {
    set_sound_effect_volume(-1, (s32)(256.0f * (gOptions.seVol / 7.0f)));
    clear_all_four_room_sound_work_records();
}

/* Clears the four room sound records.
   Both games. */
void clear_all_four_room_sound_work_records(void) {
    memset(gRoomSounds, 0, sizeof(gRoomSounds));
}

/* Start a session's options from the saved ones.
   Both games. */
#ifdef VERSION_F2_PAL   /* in the language of the setup screen, else English */
void start_session_options(void) {
    Options *o;

    gOptions.language = gSavedOptions[9];
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unkB5 = 1;
    o = &gOptions;
    if (gOptions.language == 0) {
        o->language = 1;
    }
    o->unk3 = 2;
    o->unk4 = 1;
    o->unk7 = 0;
    o->unk8 = 0;
    o->unk2 = 1;
    o->unk1 = 0;
    o->unk6 = 1;
    o->sound = gSavedOptions[0];
    o->bgmVol = gSavedOptions[1];
    o->seVol = gSavedOptions[2];
    o->buttonType = gSavedOptions[3];
    o->vibration = gSavedOptions[4];
    o->adjustX = gSavedOptions[6];
    o->adjustY = gSavedOptions[7];
    o->brightness = gSavedOptions[5];
    o->unkB = 1;
    clamp_saved_options();
    o->online = 0;
    o->unk18 = 0;
    o->unk19 = 0;
    o->scenario = 0;
    o->room = 0;
    o->roomVariant = 0;
    o->unk20 = 0;
    o->nextRoom = 0;
    o->unk24 = 0;
    o->unk26 = 0;
    o->unk28 = 0;
    o->unk29 = 0;
    o->unk2A = 0;
    o->sessionReady = 0;
    o->unk3B = 0;
    o->scenario = 0xFFFF;
    func_001B6990(0x1B);
    func_001B6990(0x50);
    func_001B6990(0x51);
    func_001B6990(0x54);
    set_screen_adjust(o->adjustX, o->adjustY);
    apply_stereo_mono_option(gOptions.sound);
    apply_se_volume(gOptions.seVol);
    apply_bgm_volume(gOptions.bgmVol);
}
#else
void start_session_options(void) {
    /* match: each version sets these in another order. The US and PAL games start in English. */
#ifdef VERSION_F2_US
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unkB5 = 1;
    gOptions.unk3D = 1;
    gOptions.unk3 = 1;
    gOptions.unk4 = 1;
#elif defined(VERSION_F1_US)
    gOptions.unkB5 = 0;
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
#ifndef VERSION_F1_US_200
    gOptions.unk3D = 1;
#endif
    gOptions.unk3 = 1;
    gOptions.unk4 = 1;
#elif defined(VERSION_F1_PAL)
    gOptions.unkB5 = 0;
    gOptions.unkF = 1;
    gOptions.unk3 = 2;
    gOptions.halfRate = 1;
    gOptions.unk4 = 1;
#elif defined(VERSION_F2)
    gOptions.unk3D = 0;
    gOptions.unk3 = 0;
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unkB5 = 1;
    gOptions.unk4 = 1;
#else
    gOptions.unkB5 = 0;
    gOptions.unk3D = 0;
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unk3 = 0;
    gOptions.unk4 = 1;
#endif
    gOptions.unk7 = 0;
    gOptions.unk8 = 0;
    gOptions.unk2 = 1;
    gOptions.unk1 = 0;
    gOptions.unk6 = 1;
#ifdef VERSION_F1_US_200
    gOptions.unk3D = 1;
#endif
    gOptions.unkB = 1;
    gOptions.sound = gSavedOptions[0];
    gOptions.bgmVol = gSavedOptions[1];
    gOptions.seVol = gSavedOptions[2];
    gOptions.buttonType = gSavedOptions[3];
    gOptions.vibration = gSavedOptions[4];
    gOptions.adjustX = gSavedOptions[6];
    gOptions.adjustY = gSavedOptions[7];
    gOptions.brightness = gSavedOptions[5];
    LOAD_REGIONAL_OPTIONS();
    clamp_saved_options();
    gOptions.online = 0;
    gOptions.scenario = 0xFFFF;
    gOptions.unk18 = 0;
    gOptions.unk19 = 0;
    gOptions.room = 0;
    gOptions.roomVariant = 0;
    gOptions.unk20 = 0;
    gOptions.nextRoom = 0;
    gOptions.unk24 = 0;
    gOptions.unk26 = 0;
    gOptions.unk28 = 0;
    gOptions.unk29 = 0;
    gOptions.unk2A = 0;
    gOptions.sessionReady = 0;
    gOptions.unk3B = 0;
    func_001B6990(0x1B);
    func_001B6990(0x50);
    func_001B6990(0x51);
#ifndef VERSION_F1_PAL
    func_001B6990(0x54);
#endif
    set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
    apply_stereo_mono_option(gOptions.sound);
    apply_se_volume(gOptions.seVol);
    apply_bgm_volume(gOptions.bgmVol);
}
#endif

/* Takes the saved options into the running ones and applies the screen position and volumes.
   Both games. */
void apply_saved_options(void) {
    gOptions.sound = gSavedOptions[0];
    gOptions.bgmVol = gSavedOptions[1];
    gOptions.seVol = gSavedOptions[2];
    gOptions.buttonType = gSavedOptions[3];
    gOptions.vibration = gSavedOptions[4];
    gOptions.adjustX = gSavedOptions[6];
    gOptions.adjustY = gSavedOptions[7];
    gOptions.brightness = gSavedOptions[5];
    LOAD_REGIONAL_OPTIONS();
    set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
    apply_stereo_mono_option(gOptions.sound);
    apply_se_volume(gOptions.seVol);
    apply_bgm_volume(gOptions.bgmVol);
}

/* Stop streams that are playing
   Both games. */
void stop_three_stream_channels(void) {
#ifdef VERSION_F2
    void **h;
    s32 i = 0;
    void *s;
#else
    s32 i = 0;
    void **h;
#endif

    do {
        h = &gAdxt[i];
#ifdef VERSION_F2
        /* File 2 stops every stream, playing or not */
        if ((s = *h) != NULL) {
            gAdxStreams[i].paused = 0;
            gAdxStreams[i].started = 0;
            ADXT_Pause(s, 0);
            ADXT_Stop(*h);
        }
#else
        if (*h != NULL && ADXT_GetStat(*h) == 3) {
            gAdxStreams[i].paused = 0;
            ADXT_Pause(*h, 0);
            ADXT_Stop(*h);
        }
#endif
        i++;
    } while (i < 3);
}

/* Sets up the three ADX audio streams and their buffers; stops them and returns -1 when they were already set up.
   Both games. */
s32 init_audio_streams(void) {
    s32 i;
    s32 k;
    s32 size;
    void **work;
#ifdef VERSION_F2_PAL
#define STREAM_CHANNELS gAdxStreams[k].nch
#else
    s8 *nch;
#define STREAM_CHANNELS (*nch)
#endif
    void **handle;

    if (D_0023BB10 != 0) {
        stop_three_stream_channels();
        return -1;
    }
#ifdef VERSION_F2_PAL
    for (i = 0; i < 3; i++) {
#else
    for (i = 2; i >= 0; i--) {
#endif
        D_0029B050[i] = 0;
    }
    memset(gAdxStreams, 0, sizeof(gAdxStreams));
    push_front_arena_checkpoint(D_0023BB18);
    for (k = 0; k < 3; k++) {
        gAdxStreams[k].paused = 0;
        if (k == 0) {
            gAdxStreams[k].vol = gAdxStreams[k].target = gOptions.bgmVol * 127 / 100;
            gAdxStreams[k].fvol = (f32)(gOptions.bgmVol * 127) / 100.0f;
        } else {
            gAdxStreams[k].vol = gAdxStreams[k].target = gOptions.seVol * 127 / 100;
            gAdxStreams[k].fvol = (f32)(gOptions.seVol * 127) / 100.0f;
        }
        gAdxStreams[k].speed = 0;
        /* match: the channel count, work area and handle are read through pointers, as the original keeps them */
#ifndef VERSION_F2_PAL
        nch = &gAdxStreams[k].nch;
#endif
        STREAM_CHANNELS = D_00239F50[k];
        if (STREAM_CHANNELS == 2) {
            size = ADXT_WORK_BYTES(STREAM_CHANNELS, 4, 48000);
        } else {
            size = ADXT_WORK_BYTES(STREAM_CHANNELS, 3, 24000);
        }
        work = &D_0029B0A8[k];
        *work = (void *)alloc_front_arena_bytes(size);
        handle = (void **)&gAdxt[k];
        while ((*handle = ADXT_Create(STREAM_CHANNELS, *work, size)) == NULL) {
        }
        if (STREAM_CHANNELS == 2) {
            ADXT_SetReloadSct(*handle, 25);
        }
        ADXT_SetAutoRcvr(*handle, 2);
        ADXT_SetSvrFreq(*handle, 30);
    }
    D_0023BB10 = 1;
    return 0;
}

/* Pauses stream n.
   Both games. */
s32 pause_ADXT_channel(s32 n) {
    gAdxStreams[n].paused = 1;
    ADXT_Pause(gAdxt[n], 1);
    return 0;
}

/* Stops music stream channel n and clears its paused flag.
   Both games. */
s32 stop_stream_channel(s32 n) {
    gAdxStreams[n].paused = 0;
#ifdef VERSION_F2
    D_0029B063[n].started = 0;
#endif
    ADXT_Stop(gAdxt[n]);
    return 0;
}

/* Lets go of stream n.
   Both games. */
void stop_stream_channel_after_backend_noop(s32 n) {
    if (disabled_feature_query_zero(0xE) == 0) {
        if (gAdxt[n] != NULL) {
            ADXT_ReleaseSeamless(gAdxt[n]);
            ADXT_Stop(gAdxt[n]);
        }
    }
}

/* Sets stream n's volume now (vol 0-127, scaled by its set volume), stopping any fade.
   Both games. */
s32 set_stream_channel_level(s32 n, s32 vol) {
    s32 v;

    v = (s32)(((f32)vol / 127.0f) * (f32)gAdxStreams[n].target) & 0x7F;
    ADXT_SetOutVol(gAdxt[n], D_00216570[v] / 10);
    gAdxStreams[n].vol = v;
    gAdxStreams[n].fvol = v;
    gAdxStreams[n].speed = 0.0f;
    return 0;
}

/* The next start of stream n waits for release_stream_start_wait.
   Both games. */
void arm_stream_start_wait(s32 n) {
    gAdxStreams[n].wait = 1;
    ADXT_SetWaitPlayStart(gAdxt[n], gAdxStreams[n].wait);
    gAdxStreams[n].started = 0;
}

/* Lets stream n play, at its set volume.
   Both games. */
void release_stream_start_wait(s32 n) {
    gAdxStreams[n].wait = 0;
    ADXT_SetWaitPlayStart(gAdxt[n], gAdxStreams[n].wait);
    set_stream_channel_level(n, gAdxStreams[n].target);
    gAdxStreams[n].started = 0;
}

/* Starts an ADX file on stream n, paused until conditionally_release_stream_start_wait: by name from partition 3, or
   (byId) file `file` of partition ptid (0 if negative).
   Both games. */
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid) {
    s32 fid;
    ADXT *h;

    if (byId == 0) {
        fid = lookup_sound_archive_name((const char *)file);
        if (fid < 0) {
            return;
        }
    }
    h = &gAdxt[n];
    if (*h != NULL && disabled_feature_query_zero(0xE) == 0) {
        set_stream_channel_level(n, gAdxStreams[n].target);
        arm_stream_start_wait(n);
        if (byId == 1) {
            if (ptid < 0) {
                ADXT_StartAfs(*h, 0, file);
            } else {
                ADXT_StartAfs(*h, ptid, file);
            }
        } else {
            ADXT_StartAfs(*h, 3, fid);
        }
        gAdxStreams[n].started = 1;
        ADXT_Pause(*h, 0);
    }
}

/* Whether stream n is ready to start (1 when there's nothing to wait for).
   Both games. */
s32 query_stream_channel_start_ready(s32 n) {
    if (disabled_feature_query_zero(0xE) != 0) {
        return 1;
    }
    if (gAdxt[n] == NULL) {
        return 1;
    }
    if (gAdxStreams[n].started == 0) {
        return 1;
    }
    return ADXT_IsReadyPlayStart(gAdxt[n]);
}

/* Starts stream n playing.
   Both games. */
void conditionally_release_stream_start_wait(s32 n) {
    if (disabled_feature_query_zero(0xE) == 0 && gAdxt[n] != NULL) {
        release_stream_start_wait(n);
    }
}

/* Queues the AFS file name on ADXT slot (partition 3) unless sound is off (disabled_feature_query_zero(14)).
   Both games. */
void select_stream_backend_afs_entry_by_name(s32 slot, const char *name) {
    void **h;
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        h = &gAdxt[slot];
        if (*h != NULL) {
            fid = lookup_sound_archive_name(name);
            if (fid >= 0) {
                ADXT_EntryAfs(*h, 3, fid);
            }
        }
    }
}

/* Fades stream n's volume to limit (at most its set volume) over the given frames.
   Both games. */
void configure_stream_channel_level_ramp(s32 n, s32 limit, s32 frames) {
    if (gAdxStreams[n].target < limit) {
        limit = gAdxStreams[n].target;
    }
    gAdxStreams[n].speed = ((f32)limit - gAdxStreams[n].fvol) / (f32)frames;
    gAdxStreams[n].limit = limit;
}

/* Whether stream n is fading.
   Both games. */
s32 test_stream_channel_ramp_nonzero(s32 n) {
    if (gAdxStreams[n].speed == 0.0f) {
        return 0;
    }
    return 1;
}

/* Returns the session mode that the options hold.
   Both games. */
s32 get_session_mode_byte(void) {
    return gOptions.online;
}

/* 1 when Options.unk3B is 1 or 2
   Both games. */
s32 is_session_submode_1_or_2(void) {
    s8 x = gOptions.unk3B;

    if (x == 1 || x == 2) {
        return 1;
    }
    return 0;
}

/* 1 offline (SINGLE.BIN), 0 online */
// src: PAL-SERVER 0x001A8730 GUESS (confidence: medium)
/* Whether the session mode is 0.
   Both games. */
s32 is_session_offline(void) {
    return get_session_mode_byte() == 0;
}

/* Whether player o is played here: offline the first (the others are partners), online ours.
   Both games. */
s32 is_locally_controlled_actor(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_session_offline() == 1) {
        if (o->kind == 0) {
            return 1;
        }
    } else if (gGame.playerNo == o->kind) {
        return 1;
    }
    return 0;
}

/* Whether o (type 0) is a character other than the first while offline.
   Both games. */
s32 is_secondary_actor_in_mode_zero(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_session_offline() == 1) {
        if (o->kind != 0) {
            return 1;
        }
    }
    return 0;
}

/* The players whose reset is pending: offline all of them, online ours.
   File 1 only. */
void run_pending_player_resets(void) {
    u32 i;
    u8 k;

    if (is_session_offline() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            if (((PendAt *)(D_00470090 + i))->pend != 0) {
                func_00540750(&gPlayers[i]);
                ((PendAt *)(D_00470090 + i))->pend = 0;
            }
        }
        return;
    }
    k = gGame.playerNo;
    if (D_00476DC5[k] != 0) {
        func_00540750(&gPlayers[k]);
        D_00476DC5[gGame.playerNo] = 0;
    }
}

/* Sends a message to the others (offline: to the partners' code).
   Both games. */
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821170(to, msg, kind, a3);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00820860(to, msg, kind, a3);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Tells the other consoles that this console's player is leaving its room, through the overlay for the session mode
   (offline: the single-player handler, which does the same for player 0). Online it sends only for this console's
   own player; announce_player_left_room below sends for any player. Modes 2 and 3 do nothing. The name
   says "request room owner", but the message it sends is the leave message (message 4, sub-type 1).
   Both games. */
void announce_own_player_left_room(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_008212F0(player, 0, 0);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* The session is up (always, outside the network modes).
   Both games. */
s32 is_session_up(void) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821750();
    case 1:
#ifdef VERSION_F1_PAL
        return 1;
#else
        return func_00820F20();
#endif
    case 2:
    case 3:
        break;
    }
    return 1;
}

/* Player i is in the session.
   Both games. */
s32 is_player_in_session(s32 i) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D00(i);
    case 1:
#ifdef VERSION_F1_PAL
        return 1;
#else
        return func_00821570(i);
#endif
    case 2:
    case 3:
        break;
    }
    return i == 0;
}

/* Which player is in room (-1: nobody; outside the network modes, us when it's ours).
   Both games. */
s32 get_first_room_owner(s32 room) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D20(room);
    case 1:
#ifdef VERSION_F1_PAL
        return 0;
#else
        return func_00821590(room);
#endif
    case 2:
    case 3:
        break;
    }
    return gOptions.room == room ? 0 : -1;
}

/* Hands a call to the loaded game mode's overlay.
   Both games. */
void route_session_op_8101D0_or_811BB0(s32 a) {
    switch (get_session_mode_byte()) {
    case 0:
        func_008201D0(a);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821B50(a);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Once a frame: the game mode overlay's work.
   Both games. */
void route_session_op_810200_or_811DE0(void) {
    if (gOptions.sessionReady == 0) {
        return;
    }
    switch (get_session_mode_byte()) {
    case 0:
        if (gGame.mapOpen == 0) {
            func_00820200();
        }
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821D60();
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Once a frame, after the game's work: the game mode overlay's.
   Both games. */
void route_session_op_810840_or_812920(void) {
    if (gOptions.sessionReady == 0) {
        return;
    }
    switch (get_session_mode_byte()) {
    case 0:
        if (gGame.mapOpen == 0) {
            func_00820820();
        }
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00822760();
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Calls the overlay's entry at 0x820F30 when the session mode is 1.
   Both games. */
void invoke_overlay_810F40_in_mode1(void) {
#ifdef VERSION_F1_PAL
    get_session_mode_byte();
#else
    if (get_session_mode_byte() == 1) {
        func_00820F30();
    }
#endif
}

/* A player is in the room now.
   Both games. */
void route_session_op_two_zero_args(u8 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821950(player, 0, 0);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821130(player, 0, 0);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Calls the overlay entry for the session mode (0: 0x820AA0, 1: 0x8229C0); modes 2 and 3 do nothing.
   Both games. */
void route_session_op_810AC0_or_812B80(void) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00820AA0();
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_008229C0();
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
void session_pair_op_offline(s32 a, s32 b);
void session_pair_op_online(s32 a, s32 b);

/* Hands two numbers to the overlay for the session mode; modes 2 and 3 do nothing. */
void route_session_pair_op(s32 a, s32 b) {
    switch (get_session_mode_byte()) {
    case 0:
        session_pair_op_offline(a, b);
        break;
    case 1:
        session_pair_op_online(a, b);
        break;
    case 2:
    case 3:
        break;
    }
}
#endif

/* Unpauses the three ADXT streams that are open.
   Both games. */
void unpause_three_nonnull_stream_channels(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gAdxt[i] != NULL) {
            ADXT_Pause(gAdxt[i], 0);
        }
    }
}

/* Volume fades of the three ADX streams, once a frame.
   Both games. */
void service_stream_volume_ramps(void) {
    s32 i;
    s32 j;
    void **h;
    f32 v;
    s32 stat;
    s32 vol;
    f32 *speed;
    f32 *fvol;
    AdxStream *s;

    gOptions.adxBusy = 0;
    i = 0;
    if (disabled_feature_query_zero(0xE) == 0) {
        for (j = 0, h = gAdxt; j < 3; j++, h++) {
            if (h != NULL) {
                stat = ADXT_GetStat(*h);
                if (stat == 1 || stat == 2) {
                    gOptions.adxBusy = 1;
                    break;
                }
            }
        }
        i = 0;
    }
    for (i = 0; i < 3; i++) {
        s = &gAdxStreams[i];
        /* match: the speed and volume are written through pointers set here, as the original does */
        if (s->paused == 0 && *(speed = &s->speed) != 0.0f) {
            v = s->fvol + s->speed;
            fvol = &s->fvol;
            if (v < 0.0f) {
                v = 0.0f;
            }
            vol = (v / 127.0f) * s->target;
            if (s->target < vol) {
                vol = s->target;
                v = s->target;
            }
            if (vol != s->vol) {
                ADXT_SetOutVol(gAdxt[i], D_00216570[vol & 0x7F] / 10);
            }
            s->vol = vol;
            *fvol = v;
            if ((s->vol >= s->limit && *speed > 0.0f) || (s->vol <= s->limit && *speed < 0.0f)) {
                *speed = 0.0f;
            }
        }
    }
    ADXM_ExecMain();
}

/* Random numbers: 0 the game seed as is, 1 and 3 the next number from each generator
   (x * 176 mod 65363), 2 a byte the game keeps.
   Both games. */
u16 random_number(s32 which) {
    u32 x;

    switch (which) {
    case 0:
        return D_0023BBA0;
    case 1:
        x = D_0023BB9C;
        if (x == 0) {
            x = 1;
        }
        x = (x * 176) % 0xFF53u;
        D_0023BB9C = x;
        return x;
    case 2:
        return D_0023BB28;
    case 3:
        x = D_0023BBA0;
        if (x == 0) {
            x = 1;
        }
        x = (x * 176) % 0xFF53u;
        D_0023BBA0 = x;
        return x;
    }
    return 0;
}

/* What stream n is doing: 0 its ADXT status, 1 its volume, 2 / 3 two more of its handle's,
   4 whether it's in use.
   Both games. */
s32 query_stream_channel(s32 n, s32 what) {
    s32 r = 0;

    switch (what) {
    case 0:
        r = ADXT_GetStat(gAdxt[n]);
        break;
    case 1:
        r = gAdxStreams[n].vol;
        break;
    case 2:
        r = ADXT_GetOutPan(gAdxt[n], 0);
        break;
    case 3:
        r = ADXT_GetErrCode(gAdxt[n]);
        break;
    case 4:
        r = gAdxStreams[n].paused;
        break;
    }
    return r;
}

#ifdef VERSION_F2   /* File 2's callers go through its wrapper (not_sorted_yet/stubs_f2.c) */
s32 func_001B98E0(s32 n, s32 fid, s32 ptid);
#define start_ADXT_archive_member func_001B98E0
#endif

/* Plays music `bgm` on stream n; if it's already playing (paused), fades it back in.
   Both games. */
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c) {
    s32 r;
    /* match: the id on the stream read into a local first gives the original's operand order in the compare. */
    s32 cur = D_0048BFB4[n];

    if (cur != bgm) {
        D_0048BFB4[n] = bgm;
        start_ADXT_archive_member(n, bgm, c);
    } else if (query_stream_channel(n, 4) != 0) {
        r = query_stream_channel(n, 0);
        if (r == 0 || r == 5) {
            start_ADXT_archive_member(n, bgm, c);
        } else {
            restore_channel_level_and_unpause(n);
            configure_stream_channel_level_ramp(n, 0x7F, 0x3C);
            return 1;
        }
    } else {
        start_ADXT_archive_member(n, bgm, c);
    }
    return 0;
}

#ifdef VERSION_F2   /* the function itself; File 2's name for it */
#undef start_ADXT_archive_member
#define start_ADXT_archive_member f2_func_001AD420
#endif

/* Starts file `fid` of partition ptid (0 if negative) on stream n at its set volume.
   Both games. */
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid) {
    ADXT *h;

    if (disabled_feature_query_zero(0xE) != 0) {
        return 0;
    }
    if (disabled_feature_query_zero(0xA) != 0 && n == 0) {
        return 0;
    }
    set_stream_channel_level(n, gAdxStreams[n].target);
    if (ptid < 0) {
        h = &gAdxt[n];
        ADXT_StartAfs(*h, 0, fid);
    } else {
        h = &gAdxt[n];
        ADXT_StartAfs(*h, ptid, fid);
    }
    ADXT_Pause(*h, 0);
    gAdxStreams[n].paused = 0;
    return 0;
}

/* Starts stream n on file name from the voice archive's partition 3, paused (nothing for stream 0 while slot 10
   is playing, or any while slot 14 is).
   Both games. */
s32 start_named_AFS_member(s32 n, const char *name) {
    s32 fid = lookup_sound_archive_name(name);
    ADXT *h;

    if (fid < 0) {
        return 0;
    }
    if (disabled_feature_query_zero(0xE) != 0) {
        return 0;
    }
    if (disabled_feature_query_zero(0xA) != 0 && n == 0) {
        return 0;
    }
    set_stream_channel_level(n, D_0029B068[n].target);
    h = &gAdxt[n];
    ADXT_StartAfs(*h, 3, fid);
    ADXT_Pause(*h, 0);
    return 0;
}

/* Says voice clip id for o on stream 2 (its character's archive, 5 for any but players), at the
   volume its distance gives (table 1); -1 if there's none or the stream is busy.
   File 1 only. */
s32 request_actor_voice_stream(DrawObjFull *o, s32 unused, s32 id) {
    s32 vol;
    s32 pan;
    s32 c;
    s32 c2;

    if (id < 0) {
        return -1;
    }
    c = 5;
    if (o->type == 0) {
        c = o->kind;
    }
    if (gGame.unkA1[c] == 0) {
        return -1;
    }
    c2 = query_stream_channel(2, 0);
    if (c2 == 1 || c2 == 2) {
        return -1;
    }
    if (request_stream_or_prior_transition(2, id, c + 5) == 0) {
        if (compute_placed_sound_volume_pan(o->pos, D_00217084[0], &vol, &pan) == 0) {
            set_stream_channel_level(2, 0);
            return 0;
        }
        set_stream_channel_level(2, vol);
    }
    return 0;
}

/* Clears the five bytes that say which voice archives are loaded.
   Both games. */
void clear_voice_archive_slot_bytes(void) {
    D_48C001[0] = 0;
    D_48C002[0] = 0;
    D_48C003[0] = 0;
    D_48C004[0] = 0;
    D_48C005[0] = 0;
}

/* Starts the stream for an event on the BGM stream (paused until it is ready).
   File 1 only. */
void start_owned_e3_mix_adx_on_channel_zero(void) {
    s32 fid;

    if (gAdxt[0] == NULL) {
        return;
    }
    set_stream_channel_level(0, gAdxStreams[0].target);
    arm_stream_start_wait(0);
    gAdxStreams[0].started = 1;
    ADXT_Pause(gAdxt[0], 0);
    fid = lookup_sound_archive_name(D_00231B18);
    if (fid != -1) {
        ADXT_StartAfs(gAdxt[0], 3, fid);
    }
}

/* Player p's voice archive (the name it builds is left unused).
   File 1 only. */
void load_voice_archive_slot(s32 player, s32 kind) {
    char name[0x100];

    if (player < 5) {
        sprintf(name, D_00231FB0, kind);
        if (request_voice_archive_member(player, kind) != 0) {
            gGame.unkA1[player] = kind + 1;
            return;
        }
        gGame.unkA1[player] = 0;
    }
}

/* set_object_pad: set object controller.
   Gives a character its pad.
   Both games. */
void set_object_pad(DrawObjFull *obj, s8 pad) {
    gCharacterPads[obj->kind] = pad;
}

/* Each character in the game is handed its pad.
   Both games. */
void func_001AFBB0(void) {
    s8 pad;
    s8 n;
    DrawObjFull *obj;

    for (pad = 0, n = 0; pad < gPlayerCount; pad++) {
        if (is_pad_connected(pad) == 1) {
            obj = &gPlayers[n];
            if (obj->active != 0) {
                n++;
                set_object_pad(obj, pad);
            }
        }
    }
}

/* A placed sound's volume (from tbl, one entry per 300 units, eased between) and pan (from where
   pos is on screen) as the camera hears it: 0 when out of range (4800) or silent.
   Both games. */
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan) {
    f32 d;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 p;
    s32 i;
    s32 v;
    f32 scr[4];
    Mat44 m;
    f32 inv[16];

    flmatInvert(inv, gViewMatrix);
    dx = pos[0] - inv[12];
    dy = pos[1] - inv[13];
    dz = pos[2] - inv[14];
    d = Math_SafeSqrt(dx * dx + dy * dy + dz * dz);
    p = 0x3F;
    *pan = p;
    *vol = 0;
    if (!(d < 4800.0f)) {
        return 0;
    }
    if (d <= 100.0f) {
        v = tbl[0];
    } else {
        flmatInit((f32 *)&m);
        flSetRenderState(0x1A, (u32)&m);
        flvecrRotTransPers(scr, pos);
        if (scr[0] < 0.0f) {
            scr[0] = 0.0f;
        }
        if (!(scr[0] <= 640.0f)) {
            scr[0] = 640.0f;
        }
        if (scr[3] < 0.0f) {
            scr[0] = 640.0f - scr[0];
        }
        p = scr[0] / D_00239CFC;
        i = flFloor(d / 300.0f);
        v = tbl[i] - (s32)((d - 300.0f * i) / 300.0f * (tbl[i] - tbl[i + 1]));
        if (v == 0) {
            return 0;
        }
    }
    *vol = v;
    *pan = p;
    return 1;
}

#ifdef VERSION_F2   /* the stream that positioned sounds play on, and File 2's names */
#define ROOM_SOUND_STREAM 0
#define service_room_sound_spatial f2_func_001B9240
#else
#define ROOM_SOUND_STREAM 1
#endif

/* Runs one positional room sound: plays it and adjusts its volume and pan as the player moves.
   Both games. */
void service_room_sound_spatial(PlacedSound *s) {
    s32 k = D_00239F90[s->unk38];
    s32 r;
    s32 changed;
    s32 vol;
    s32 pan;

    switch (s->state) {
    case 0:
        s->state++;
        r = compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &s->vol, &s->pan);
        s->curVol = s->vol;
        s->curPan = s->pan;
        if (s->kind == 0) {
            play_bank_sound(2, s->id, 0, s->vol, s->pan, -1, 0);
            change_bank_sound(2, s->id, 0, s->vol, s->pan, 0x2000);
        } else if (request_stream_or_prior_transition(ROOM_SOUND_STREAM, s->id, 4) == 0) {
            if (r == 0) {
                set_stream_channel_level(ROOM_SOUND_STREAM, 0);
            } else {
                set_stream_channel_level(ROOM_SOUND_STREAM, s->vol);
            }
        }
        s->tVol = 4;
    case 1:
        compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &vol, &pan);
        if (s->vol != vol) {
            s->stepVol = (vol - s->curVol) / 4.0f;
            s->vol = vol;
            s->tVol = 4;
        }
        if (s->pan != pan) {
            s->stepPan = (pan - s->curPan) / 4.0f;
            s->pan = pan;
            s->tPan = 4;
        }
        changed = 0;
        if (s->tVol != 0) {
            if (--s->tVol == 0) {
                s->curVol = s->vol;
            } else {
                s->curVol = s->curVol + s->stepVol;
            }
            changed = 1;
        }
        if (s->tPan != 0) {
            if (--s->tPan == 0) {
                s->curPan = s->pan;
            } else {
                s->curPan = s->curPan + s->stepPan;
            }
            changed = 1;
        }
        if (changed) {
            if (s->kind == 0) {
                change_bank_sound(2, s->id, 0, s->curVol, s->curPan, 0x2000);
            } else if (test_stream_channel_ramp_nonzero(ROOM_SOUND_STREAM) == 0) {
                set_stream_channel_level(ROOM_SOUND_STREAM, s->curVol);
            }
        }
        break;
    }
}

/* A second view of gAdxStreams's volumes, read through their own symbol. */
typedef struct {
    s32 vol;
    u8 pad[0x14];
} AdxStreamVol;

extern AdxStreamVol D_0029B064[];

/* Resets stream n's volume level and takes it out of the paused state.
   Both games. */
s32 restore_channel_level_and_unpause(s32 n) {
    set_stream_channel_level(n, D_0029B064[n].vol);
    gAdxStreams[n].paused = 0;
    ADXT_Pause(gAdxt[n], 0);
    return 0;
}

/* Tells the other consoles that a player (0-3) is leaving its room, through the overlay for the session mode (the
   same message as above, but sent whichever console the player belongs to). Offline it is the same single-player
   handler as above. Modes 2 and 3 do nothing.
   Both games. */
void announce_player_left_room(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821400(player, 0, 0);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Asks the overlay for the session mode whether the player is the first room owner; modes 2 and 3 answer 1.
   Both games. */
s32 test_first_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C30(player);
    case 1:
#ifdef VERSION_F1_PAL
        return 1;
#else
        return func_008214A0(player);
#endif
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Asks the overlay for the session mode whether the player owns any room; modes 2 and 3 answer 1.
   Both games. */
s32 test_any_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C80(player);
    case 1:
#ifdef VERSION_F1_PAL
        return 0;
#else
        return func_008214F0(player);
#endif
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Copies the settings the save keeps into gSavedOptions.
   Both games. */
void copy_saved_settings(void) {
    u8 a = gOptions.sound;
    u8 b = gOptions.bgmVol;
    u8 c = gOptions.seVol;
    u8 d = gOptions.buttonType;
    u8 e = gOptions.vibration;
    s8 f = gOptions.adjustX;

    gSavedOptions[0] = a;
    gSavedOptions[1] = b;
    gSavedOptions[2] = c;
    gSavedOptions[3] = d;
    gSavedOptions[4] = e;
    gSavedOptions[6] = f;
    gSavedOptions[7] = gOptions.adjustY;
    gSavedOptions[5] = gOptions.brightness;
#ifdef VERSION_F1_PAL
    gSavedOptions[8] = gOptions.unk3D;
#endif
}

/* Restarts stream n's playlist from its files, seamless, at its target volume.
   Both games. */
void restart_stream_backend(s32 n) {
    void **h;

    if (disabled_feature_query_zero(0xE) == 0) {
        h = &gAdxt[n];
        if (*h != NULL) {
            ADXT_GetNumFiles(*h);
            ADXT_SetSeamlessLp(*h, 0);
            ADXT_StartSeamless(*h);
            set_stream_channel_level(n, D_0029B068[n].target);
        }
    }
}
