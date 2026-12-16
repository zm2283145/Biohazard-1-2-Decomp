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

extern s8 D_00306390[0x10];        /* options as saved */
s8 D_00231B30[16] = { 0, 7, 7, 0, 1, -128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

void func_001B6970(void);
extern s32 D_0028216C[];
extern s32 D_00282170[];
s32 SdrSeMasterVol(u16 vol);
s32 SdrMasterVol(u8 ch, u16 vol);
s32 SdrAllMute(s32 mute);
s32 SdrSetOutputMode(s32 on);
extern s32 D_0023BB0C;   /* everything muted */
void ADXT_SetOutputMono(void);

/* The ADX streams: 0 BGM, 1 and 2 sound effects. */
typedef struct {
    s8 active;     /* 0x00 */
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
extern AdxStream D_0029B060[3];
extern void *D_0029B0A8[4];      /* work areas */
extern void *D_0029B0B8[3];      /* ADXT handles */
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
};
void clear_all_four_room_sound_work_records(void);
extern u8 D_3938F0[0xF0];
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

extern DrawObjFull D_00476DD0[];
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
extern s32 *D_00217084[]; /* D_00217080[1] */
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
extern char D_00231B18[];
extern char D_00231FB0[]; /* "vo001%02d.afs" */
s32 request_voice_archive_member(s32 player, s32 kind);
extern s8 D_0023BB90;
s32 test_port_status_and_device_id(s32 pad);
extern s8 D_0023BB38[8]; /* per character: its pad */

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
extern s32 *D_00217080[];
extern f32 D_003062E0[16]; /* the camera's view matrix */
extern f32 D_00239CFC;
void flSetRenderState(s32 cmd, u32 arg);
f32 func_00341860(f32 x);
s32 request_linked_sound_descriptor_events(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 change_linked_sound_descriptor_events(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);

/* Puts each saved option back in range: an invalid button layout, sound or vibration flag, volume, screen offset
   or brightness is reset. */
void clamp_saved_options(void) {
    Options *o = &D_00306590;

    if (o->unk2C > 5) {
        o->unk2C = 0;
    }
    o->vibration &= 1;
    o->sound &= 1;
    if (o->bgmVol > 7) {
        o->bgmVol = 7;
    }
    if (o->seVol > 7) {
        o->seVol = 7;
    }
    if (o->adjustX < -10 || o->adjustX > 10) {
        o->adjustX = 0;
    }
    if (o->adjustY < -10 || o->adjustY > 10) {
        o->adjustY = 0;
    }
    if (o->brightness < 0x38 || o->brightness > 0xA4) {
        o->brightness = 0x80;
    }
}

/* Resets the settings block that the save keeps to its defaults. */
void reset_saved_settings(void) {
    memset(D_00306390, 0, sizeof(D_00306390));
    memcpy(D_00306390, D_00231B30, sizeof(D_00306390));
    func_001B6970();
}

/* Empty function. */
void func_001B6970(void) {
}

/* Empty function (File 2 has it in not_sorted_yet/stubs_f2.c as func_001B7A80). */
#ifdef VERSION_F2
#define func_001B6990 func_001B7A80
void func_001B7A80(s32 id);
#else
void func_001B6990(s32 id) {
}
#endif

/* Stores two display values, the second with its lowest bit cleared. */
void store_two_gs_words(s32 x, s32 y) {
    D_0028216C[0] = x;
    D_00282170[0] = y & ~1;
}

/* Stores two GS words. */
void tail_adapter_to_198C60(s32 x, s32 y) {
    store_two_gs_words(x, y);
}

/* Sound effect master volume (ch -1) or one channel's; volume 0 mutes everything. */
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

/* Sets the sound driver's output mode: stereo when mono is 0, mono otherwise. */
void queue_sdr_toggle_command_42(s32 mono) {
    SdrSetOutputMode(mono ^ 1);
}

/* Sets the music stream output to mono; returns 0. */
s32 forward_stream_parameter_and_return_zero(s32 unused) {
    ADXT_SetOutputMono();
    return 0;
}

/* Applies the stereo or mono option to the sound driver and to the music streams. */
void apply_stereo_mono_option(s32 sound) {
    queue_sdr_toggle_command_42(sound);
    forward_stream_parameter_and_return_zero(sound);
}

/* Sets the output volume of music stream channel n from the volume table and lowers its current level to the new
   maximum when it is above it. */
s32 set_stream_channel_max_level(s32 n, s32 vol) {
    vol &= 0x7F;
    ADXT_SetOutVol(D_0029B0B8[n], D_00216570[vol] / 10);
    D_0029B060[n].target = vol;
    if (vol < D_0029B060[n].vol) {
        D_0029B060[n].vol = vol;
    }
    if (D_0029B060[n].fvol > vol) {
        D_0029B060[n].fvol = vol;
    }
    return 0;
}

/* SE volume (0-7) */
#ifdef VERSION_F2
void apply_se_volume(s32 vol) {
    s32 i;

    for (i = 1; i < 3; i++) {
        set_stream_channel_max_level(i, (s32)(127.0f * ((f32)vol / 7.0f)));
    }
}

/* BGM volume (0-7); File 2 sets the streams' volume here */
void apply_bgm_volume(s32 vol) {
    f32 f = (f32)vol / 7.0f;

    set_sound_effect_volume(-1, (s32)(256.0f * f));
    set_stream_channel_max_level(0, (s32)(127.0f * f));
}
#else
/* Applies a master volume of 0 to 7: the sound effects' master gain and the maximum level of stream channels 1 and
   2. */
void apply_se_volume(s32 vol) {
    f32 f = (f32)vol / 7.0f;
    s32 i;

    set_sound_effect_volume(-1, (s32)(256.0f * f));
    for (i = 1; i < 3; i++) {
        set_stream_channel_max_level(i, (s32)(127.0f * ((f32)vol / 7.0f)));
    }
}

/* BGM volume (0-7) */
void apply_bgm_volume(s32 vol) {
    set_stream_channel_max_level(0, (s32)(127.0f * ((f32)vol / 7.0f)));
}
#endif

/* Sets the sound effects' master gain from the saved effect volume and clears the room sound records. */
void apply_saved_effect_gain(void) {
    set_sound_effect_volume(-1, (s32)(256.0f * (D_00306590.seVol / 7.0f)));
    clear_all_four_room_sound_work_records();
}

/* Clears the four room sound records. */
void clear_all_four_room_sound_work_records(void) {
    memset(D_3938F0, 0, sizeof(D_3938F0));
}

/* Start a session's options from the saved ones. */
void start_session_options(void) {
#ifdef VERSION_F2   /* match: File 2 sets these in another order */
    D_00306590.unk3D = 0;
    D_00306590.unk3 = 0;
    D_00306590.unkF = 1;
    D_00306590.unkC = 1;
    D_00306590.unkB5 = 1;
    D_00306590.unk4 = 1;
#else
    D_00306590.unkB5 = 0;
    D_00306590.unk3D = 0;
    D_00306590.unkF = 1;
    D_00306590.unkC = 1;
    D_00306590.unk3 = 0;
    D_00306590.unk4 = 1;
#endif
    D_00306590.unk7 = 0;
    D_00306590.unk8 = 0;
    D_00306590.unk2 = 1;
    D_00306590.unk1 = 0;
    D_00306590.unk6 = 1;
    D_00306590.unkB = 1;
    D_00306590.sound = D_00306390[0];
    D_00306590.bgmVol = D_00306390[1];
    D_00306590.seVol = D_00306390[2];
    D_00306590.unk2C = D_00306390[3];
    D_00306590.vibration = D_00306390[4];
    D_00306590.adjustX = D_00306390[6];
    D_00306590.adjustY = D_00306390[7];
    D_00306590.brightness = D_00306390[5];
    clamp_saved_options();
    D_00306590.online = 0;
    D_00306590.scenario = 0xFFFF;
    D_00306590.unk18 = 0;
    D_00306590.unk19 = 0;
    D_00306590.unk1C = 0;
    D_00306590.unk1E = 0;
    D_00306590.unk20 = 0;
    D_00306590.unk22 = 0;
    D_00306590.unk24 = 0;
    D_00306590.unk26 = 0;
    D_00306590.unk28 = 0;
    D_00306590.unk29 = 0;
    D_00306590.unk2A = 0;
    D_00306590.unk3A = 0;
    D_00306590.unk3B = 0;
    func_001B6990(0x1B);
    func_001B6990(0x50);
    func_001B6990(0x51);
    func_001B6990(0x54);
    tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
    apply_stereo_mono_option(D_00306590.sound);
    apply_se_volume(D_00306590.seVol);
    apply_bgm_volume(D_00306590.bgmVol);
}

/* Takes the saved options into the running ones and applies the screen position and volumes. */
void apply_saved_options(void) {
    D_00306590.sound = D_00306390[0];
    D_00306590.bgmVol = D_00306390[1];
    D_00306590.seVol = D_00306390[2];
    D_00306590.unk2C = D_00306390[3];
    D_00306590.vibration = D_00306390[4];
    D_00306590.adjustX = D_00306390[6];
    D_00306590.adjustY = D_00306390[7];
    D_00306590.brightness = D_00306390[5];
    tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
    apply_stereo_mono_option(D_00306590.sound);
    apply_se_volume(D_00306590.seVol);
    apply_bgm_volume(D_00306590.bgmVol);
}

/* Stop streams that are playing */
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
        h = &D_0029B0B8[i];
#ifdef VERSION_F2
        /* File 2 stops every stream, playing or not */
        if ((s = *h) != NULL) {
            D_0029B060[i].active = 0;
            D_0029B060[i].started = 0;
            ADXT_Pause(s, 0);
            ADXT_Stop(*h);
        }
#else
        if (*h != NULL && ADXT_GetStat(*h) == 3) {
            D_0029B060[i].active = 0;
            ADXT_Pause(*h, 0);
            ADXT_Stop(*h);
        }
#endif
        i++;
    } while (i < 3);
}

/* Sets up the three ADX audio streams and their buffers; stops them and returns -1 when they were already set up. */
s32 init_audio_streams(void) {
    s32 i;
    s32 size;
    void **work;
    s8 *nch;
    void **handle;

    if (D_0023BB10 != 0) {
        stop_three_stream_channels();
        return -1;
    }
    for (i = 2; i >= 0; i--) {
        D_0029B050[i] = 0;
    }
    memset(D_0029B060, 0, sizeof(D_0029B060));
    push_front_arena_checkpoint(D_0023BB18);
    for (i = 0; i < 3; i++) {
        D_0029B060[i].active = 0;
        if (i == 0) {
            D_0029B060[i].vol = D_0029B060[i].target = D_00306590.bgmVol * 127 / 100;
            D_0029B060[i].fvol = (f32)(D_00306590.bgmVol * 127) / 100.0f;
        } else {
            D_0029B060[i].vol = D_0029B060[i].target = D_00306590.seVol * 127 / 100;
            D_0029B060[i].fvol = (f32)(D_00306590.seVol * 127) / 100.0f;
        }
        D_0029B060[i].speed = 0;
        /* match: the channel count, work area and handle are read through pointers, as the original keeps them */
        nch = &D_0029B060[i].nch;
        *nch = D_00239F50[i];
        if (*nch == 2) {
            size = ADXT_WORK_BYTES(*nch, 4, 48000);
        } else {
            size = ADXT_WORK_BYTES(*nch, 3, 24000);
        }
        work = &D_0029B0A8[i];
        *work = (void *)alloc_front_arena_bytes(size);
        handle = (void **)&D_0029B0B8[i];
        while ((*handle = ADXT_Create(*nch, *work, size)) == NULL) {
        }
        if (*nch == 2) {
            ADXT_SetReloadSct(*handle, 25);
        }
        ADXT_SetAutoRcvr(*handle, 2);
        ADXT_SetSvrFreq(*handle, 30);
    }
    D_0023BB10 = 1;
    return 0;
}

/* Pauses stream n. */
s32 pause_ADXT_channel(s32 n) {
    D_0029B060[n].active = 1;
    ADXT_Pause(D_0029B0B8[n], 1);
    return 0;
}

/* Stops music stream channel n and clears its active flag. */
s32 stop_stream_channel(s32 n) {
    D_0029B060[n].active = 0;
#ifdef VERSION_F2
    D_0029B063[n].started = 0;
#endif
    ADXT_Stop(D_0029B0B8[n]);
    return 0;
}

/* Lets go of stream n. */
void stop_stream_channel_after_backend_noop(s32 n) {
    if (disabled_feature_query_zero(0xE) == 0) {
        if (D_0029B0B8[n] != NULL) {
            ADXT_ReleaseSeamless(D_0029B0B8[n]);
            ADXT_Stop(D_0029B0B8[n]);
        }
    }
}

/* Sets stream n's volume now (vol 0-127, scaled by its set volume), stopping any fade. */
s32 set_stream_channel_level(s32 n, s32 vol) {
    s32 v;

    v = (s32)(((f32)vol / 127.0f) * (f32)D_0029B060[n].target) & 0x7F;
    ADXT_SetOutVol(D_0029B0B8[n], D_00216570[v] / 10);
    D_0029B060[n].vol = v;
    D_0029B060[n].fvol = v;
    D_0029B060[n].speed = 0.0f;
    return 0;
}

/* The next start of stream n waits for release_stream_start_wait. */
void arm_stream_start_wait(s32 n) {
    D_0029B060[n].wait = 1;
    ADXT_SetWaitPlayStart(D_0029B0B8[n], D_0029B060[n].wait);
    D_0029B060[n].started = 0;
}

/* Lets stream n play, at its set volume. */
void release_stream_start_wait(s32 n) {
    D_0029B060[n].wait = 0;
    ADXT_SetWaitPlayStart(D_0029B0B8[n], D_0029B060[n].wait);
    set_stream_channel_level(n, D_0029B060[n].target);
    D_0029B060[n].started = 0;
}

/* Starts an ADX file on stream n, paused until conditionally_release_stream_start_wait: by name from partition 3, or
   (byId) file `file` of partition ptid (0 if negative). */
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid) {
    s32 fid;
    ADXT *h;

    if (byId == 0) {
        fid = lookup_sound_archive_name((const char *)file);
        if (fid < 0) {
            return;
        }
    }
    h = &D_0029B0B8[n];
    if (*h != NULL && disabled_feature_query_zero(0xE) == 0) {
        set_stream_channel_level(n, D_0029B060[n].target);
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
        D_0029B060[n].started = 1;
        ADXT_Pause(*h, 0);
    }
}

/* Whether stream n is ready to start (1 when there's nothing to wait for). */
s32 query_stream_channel_start_ready(s32 n) {
    if (disabled_feature_query_zero(0xE) != 0) {
        return 1;
    }
    if (D_0029B0B8[n] == NULL) {
        return 1;
    }
    if (D_0029B060[n].started == 0) {
        return 1;
    }
    return ADXT_IsReadyPlayStart(D_0029B0B8[n]);
}

/* Starts stream n playing. */
void conditionally_release_stream_start_wait(s32 n) {
    if (disabled_feature_query_zero(0xE) == 0 && D_0029B0B8[n] != NULL) {
        release_stream_start_wait(n);
    }
}

/* Queues the AFS file name on ADXT slot (partition 3) unless sound is off (disabled_feature_query_zero(14)). */
void select_stream_backend_afs_entry_by_name(s32 slot, const char *name) {
    void **h;
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        h = &D_0029B0B8[slot];
        if (*h != NULL) {
            fid = lookup_sound_archive_name(name);
            if (fid >= 0) {
                ADXT_EntryAfs(*h, 3, fid);
            }
        }
    }
}

/* Fades stream n's volume to limit (at most its set volume) over the given frames. */
void configure_stream_channel_level_ramp(s32 n, s32 limit, s32 frames) {
    if (D_0029B060[n].target < limit) {
        limit = D_0029B060[n].target;
    }
    D_0029B060[n].speed = ((f32)limit - D_0029B060[n].fvol) / (f32)frames;
    D_0029B060[n].limit = limit;
}

/* Whether stream n is fading. */
s32 test_stream_channel_ramp_nonzero(s32 n) {
    if (D_0029B060[n].speed == 0.0f) {
        return 0;
    }
    return 1;
}

/* Returns the session mode that the options hold. */
s32 get_session_mode_byte(void) {
    return D_00306590.online;
}

/* 1 when Options.unk3B is 1 or 2 */
s32 is_session_submode_1_or_2(void) {
    s8 x = D_00306590.unk3B;

    if (x == 1 || x == 2) {
        return 1;
    }
    return 0;
}

/* 1 offline (SINGLE.BIN), 0 online */
// src: PAL-SERVER 0x001A8730 GUESS (confidence: medium)
/* Whether the session mode is 0. */
s32 is_idle(void) {
    return get_session_mode_byte() == 0;
}

/* Whether player o is played here: offline the first (the others are partners), online ours. */
s32 is_locally_controlled_actor(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_idle() == 1) {
        if (o->kind == 0) {
            return 1;
        }
    } else if (D_0048BF60.unk1D == o->kind) {
        return 1;
    }
    return 0;
}

/* Whether o (type 0) is a character other than the first while offline. */
s32 is_secondary_actor_in_mode_zero(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_idle() == 1) {
        if (o->kind != 0) {
            return 1;
        }
    }
    return 0;
}

/* The players whose reset is pending: offline all of them, online ours. */
void service_deferred_room_flag_clears(void) {
    u32 i;
    u8 k;

    if (is_idle() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            if (((PendAt *)(D_00470090 + i))->pend != 0) {
                func_00540750(&D_00476DD0[i]);
                ((PendAt *)(D_00470090 + i))->pend = 0;
            }
        }
        return;
    }
    k = D_0048BF60.unk1D;
    if (D_00476DC5[k] != 0) {
        func_00540750(&D_00476DD0[k]);
        D_00476DC5[D_0048BF60.unk1D] = 0;
    }
}

/* Sends a message to the others (offline: to the partners' code). */
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821170(to, msg, kind, a3);
        break;
    case 1:
        func_00820860(to, msg, kind, a3);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Player leaves the room (the others are told). */
void request_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
        func_008212F0(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

/* The session is up (always, outside the network modes). */
s32 is_session_up(void) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821750();
    case 1:
        return func_00820F20();
    case 2:
    case 3:
        break;
    }
    return 1;
}

/* Player i is in the session. */
s32 query_session_overlay(s32 i) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D00(i);
    case 1:
        return func_00821570(i);
    case 2:
    case 3:
        break;
    }
    return i == 0;
}

/* Which player is in room (-1: nobody; outside the network modes, us when it's ours). */
s32 get_first_room_owner(s32 room) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D20(room);
    case 1:
        return func_00821590(room);
    case 2:
    case 3:
        break;
    }
    return D_00306590.unk1C == room ? 0 : -1;
}

/* Hands a call to the loaded game mode's overlay. */
void route_session_op_8101D0_or_811BB0(s32 a) {
    switch (get_session_mode_byte()) {
    case 0:
        func_008201D0(a);
        break;
    case 1:
        func_00821B50(a);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Once a frame: the game mode overlay's work. */
void route_session_op_810200_or_811DE0(void) {
    if (D_00306590.unk3A == 0) {
        return;
    }
    switch (get_session_mode_byte()) {
    case 0:
        if (D_0048BF60.unkC4 == 0) {
            func_00820200();
        }
        break;
    case 1:
        func_00821D60();
        break;
    case 2:
    case 3:
        break;
    }
}

/* Once a frame, after the game's work: the game mode overlay's. */
void route_session_op_810840_or_812920(void) {
    if (D_00306590.unk3A == 0) {
        return;
    }
    switch (get_session_mode_byte()) {
    case 0:
        if (D_0048BF60.unkC4 == 0) {
            func_00820820();
        }
        break;
    case 1:
        func_00822760();
        break;
    case 2:
    case 3:
        break;
    }
}

/* Calls the overlay's entry at 0x820F30 when the session mode is 1. */
void invoke_overlay_810F40_in_mode1(void) {
    if (get_session_mode_byte() == 1) {
        func_00820F30();
    }
}

/* A player is in the room now. */
void route_session_op_two_zero_args(u8 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821950(player, 0, 0);
        break;
    case 1:
        func_00821130(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Calls the overlay entry for the session mode (0: 0x820AA0, 1: 0x8229C0); modes 2 and 3 do nothing. */
void route_session_op_810AC0_or_812B80(void) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00820AA0();
        break;
    case 1:
        func_008229C0();
        break;
    case 2:
    case 3:
        break;
    }
}

/* Unpauses the three ADXT streams that are open. */
void unpause_three_nonnull_stream_channels(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_0029B0B8[i] != NULL) {
            ADXT_Pause(D_0029B0B8[i], 0);
        }
    }
}

/* Volume fades of the three ADX streams, once a frame. */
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

    D_00306590.adxBusy = 0;
    i = 0;
    if (disabled_feature_query_zero(0xE) == 0) {
        for (j = 0, h = D_0029B0B8; j < 3; j++, h++) {
            if (h != NULL) {
                stat = ADXT_GetStat(*h);
                if (stat == 1 || stat == 2) {
                    D_00306590.adxBusy = 1;
                    break;
                }
            }
        }
        i = 0;
    }
    for (i = 0; i < 3; i++) {
        s = &D_0029B060[i];
        /* match: the speed and volume are written through pointers set here, as the original does */
        if (s->active == 0 && *(speed = &s->speed) != 0.0f) {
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
                ADXT_SetOutVol(D_0029B0B8[i], D_00216570[vol & 0x7F] / 10);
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
   (x * 176 mod 65363), 2 a byte the game keeps. */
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
   4 whether it's in use. */
s32 query_stream_channel(s32 n, s32 what) {
    s32 r = 0;

    switch (what) {
    case 0:
        r = ADXT_GetStat(D_0029B0B8[n]);
        break;
    case 1:
        r = D_0029B060[n].vol;
        break;
    case 2:
        r = ADXT_GetOutPan(D_0029B0B8[n], 0);
        break;
    case 3:
        r = ADXT_GetErrCode(D_0029B0B8[n]);
        break;
    case 4:
        r = D_0029B060[n].active;
        break;
    }
    return r;
}

#ifdef VERSION_F2   /* File 2's callers go through its wrapper (not_sorted_yet/stubs_f2.c) */
s32 func_001B98E0(s32 n, s32 fid, s32 ptid);
#define start_ADXT_archive_member func_001B98E0
#endif

/* Plays music `bgm` on stream n; if it's already playing (paused), fades it back in. */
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

/* Starts file `fid` of partition ptid (0 if negative) on stream n at its set volume. */
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid) {
    ADXT *h;

    if (disabled_feature_query_zero(0xE) != 0) {
        return 0;
    }
    if (disabled_feature_query_zero(0xA) != 0 && n == 0) {
        return 0;
    }
    set_stream_channel_level(n, D_0029B060[n].target);
    if (ptid < 0) {
        h = &D_0029B0B8[n];
        ADXT_StartAfs(*h, 0, fid);
    } else {
        h = &D_0029B0B8[n];
        ADXT_StartAfs(*h, ptid, fid);
    }
    ADXT_Pause(*h, 0);
    D_0029B060[n].active = 0;
    return 0;
}

/* Starts stream n on file name from the voice archive's partition 3, paused (nothing for stream 0 while slot 10
   is playing, or any while slot 14 is). */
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
    h = &D_0029B0B8[n];
    ADXT_StartAfs(*h, 3, fid);
    ADXT_Pause(*h, 0);
    return 0;
}

/* Says voice clip id for o on stream 2 (its character's archive, 5 for any but players), at the
   volume its distance gives (table 1); -1 if there's none or the stream is busy. */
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
    if (D_0048BF60.unkA1[c] == 0) {
        return -1;
    }
    c2 = query_stream_channel(2, 0);
    if (c2 == 1 || c2 == 2) {
        return -1;
    }
    if (request_stream_or_prior_transition(2, id, c + 5) == 0) {
        if (compute_placed_sound_volume_pan(o->unk38, D_00217084[0], &vol, &pan) == 0) {
            set_stream_channel_level(2, 0);
            return 0;
        }
        set_stream_channel_level(2, vol);
    }
    return 0;
}

/* Clears the five bytes that say which voice archives are loaded. */
void clear_voice_archive_slot_bytes(void) {
    D_48C001[0] = 0;
    D_48C002[0] = 0;
    D_48C003[0] = 0;
    D_48C004[0] = 0;
    D_48C005[0] = 0;
}

/* Starts the stream for an event on the BGM stream (paused until it is ready). */
void start_owned_e3_mix_adx_on_channel_zero(void) {
    s32 fid;

    if (D_0029B0B8[0] == NULL) {
        return;
    }
    set_stream_channel_level(0, D_0029B060[0].target);
    arm_stream_start_wait(0);
    D_0029B060[0].started = 1;
    ADXT_Pause(D_0029B0B8[0], 0);
    fid = lookup_sound_archive_name(D_00231B18);
    if (fid != -1) {
        ADXT_StartAfs(D_0029B0B8[0], 3, fid);
    }
}

/* Player p's voice archive (the name it builds is left unused). */
void load_voice_archive_slot(s32 player, s32 kind) {
    char name[0x100];

    if (player < 5) {
        sprintf(name, D_00231FB0, kind);
        if (request_voice_archive_member(player, kind) != 0) {
            D_0048BF60.unkA1[player] = kind + 1;
            return;
        }
        D_0048BF60.unkA1[player] = 0;
    }
}

/* Gives a character its pad. */
void set_object_pad(DrawObjFull *obj, s8 pad) {
    D_0023BB38[obj->kind] = pad;
}

/* Each character in the game is handed its pad. */
void func_001AFBB0(void) {
    s8 pad;
    s8 n;
    DrawObjFull *obj;

    for (pad = 0, n = 0; pad < D_0023BB90; pad++) {
        if (test_port_status_and_device_id(pad) == 1) {
            obj = &D_00476DD0[n];
            if (obj->active != 0) {
                n++;
                set_object_pad(obj, pad);
            }
        }
    }
}

/* A placed sound's volume (from tbl, one entry per 300 units, eased between) and pan (from where
   pos is on screen) as the camera hears it: 0 when out of range (4800) or silent. */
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

    flmatInvert(inv, D_003062E0);
    dx = pos[0] - inv[12];
    dy = pos[1] - inv[13];
    dz = pos[2] - inv[14];
    d = func_00341860(dx * dx + dy * dy + dz * dz);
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

/* Runs one positional room sound: plays it and adjusts its volume and pan as the player moves. */
void service_room_sound_spatial(PlacedSound *s) {
    s32 k = D_00239F90[s->unk38];
    s32 r;
    s32 changed;
    s32 vol;
    s32 pan;

    switch (s->state) {
    case 0:
        s->state++;
        r = compute_placed_sound_volume_pan(s->pos, D_00217080[k], &s->vol, &s->pan);
        s->curVol = s->vol;
        s->curPan = s->pan;
        if (s->kind == 0) {
            request_linked_sound_descriptor_events(2, s->id, 0, s->vol, s->pan, -1, 0);
            change_linked_sound_descriptor_events(2, s->id, 0, s->vol, s->pan, 0x2000);
        } else if (request_stream_or_prior_transition(ROOM_SOUND_STREAM, s->id, 4) == 0) {
            if (r == 0) {
                set_stream_channel_level(ROOM_SOUND_STREAM, 0);
            } else {
                set_stream_channel_level(ROOM_SOUND_STREAM, s->vol);
            }
        }
        s->tVol = 4;
    case 1:
        compute_placed_sound_volume_pan(s->pos, D_00217080[k], &vol, &pan);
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
                change_linked_sound_descriptor_events(2, s->id, 0, s->curVol, s->curPan, 0x2000);
            } else if (test_stream_channel_ramp_nonzero(ROOM_SOUND_STREAM) == 0) {
                set_stream_channel_level(ROOM_SOUND_STREAM, s->curVol);
            }
        }
        break;
    }
}

/* A second view of D_0029B060's volumes, read through their own symbol. */
typedef struct {
    s32 vol;
    u8 pad[0x14];
} AdxStreamVol;

extern AdxStreamVol D_0029B064[];

/* Stops stream n: its volume re-set, marked inactive and paused. */
s32 restore_channel_level_and_unpause(s32 n) {
    set_stream_channel_level(n, D_0029B064[n].vol);
    D_0029B060[n].active = 0;
    ADXT_Pause(D_0029B0B8[n], 0);
    return 0;
}

/* Removes a player from the room's owners through the overlay entry for the session mode; modes 2 and 3 do
   nothing. */
void remove_actor_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
        func_00821400(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Asks the overlay for the session mode whether the player is the first room owner; modes 2 and 3 answer 1. */
s32 test_first_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C30(player);
    case 1:
        return func_008214A0(player);
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Asks the overlay for the session mode whether the player owns any room; modes 2 and 3 answer 1. */
s32 test_any_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C80(player);
    case 1:
        return func_008214F0(player);
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Copies the settings the save keeps into D_00306390. */
void copy_saved_settings(void) {
    u8 a = D_00306590.sound;
    u8 b = D_00306590.bgmVol;
    u8 c = D_00306590.seVol;
    u8 d = D_00306590.unk2C;
    u8 e = D_00306590.vibration;
    s8 f = D_00306590.adjustX;

    D_00306390[0] = a;
    D_00306390[1] = b;
    D_00306390[2] = c;
    D_00306390[3] = d;
    D_00306390[4] = e;
    D_00306390[6] = f;
    D_00306390[7] = D_00306590.adjustY;
    D_00306390[5] = D_00306590.brightness;
}

/* Restarts stream n's playlist from its files, seamless, at its target volume. */
void restart_stream_backend(s32 n) {
    void **h;

    if (disabled_feature_query_zero(0xE) == 0) {
        h = &D_0029B0B8[n];
        if (*h != NULL) {
            ADXT_GetNumFiles(*h);
            ADXT_SetSeamlessLp(*h, 0);
            ADXT_StartSeamless(*h);
            set_stream_channel_level(n, D_0029B068[n].target);
        }
    }
}
