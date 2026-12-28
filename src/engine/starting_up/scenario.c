/* BOTH GAMES | engine > starting up > scenario.c */
#include "world_state.h"
/* BOTH GAMES | engine > starting up > scenario.c */
/* Loading a scenario's files: its sound bank, environment and movie archives, room scripts. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "object.h"

extern char D_00238D50[];
s32 func_34B0C0();
void flSndSetRev(s32 core, s32 mode, s32 depth, s32 delay, s32 feedback);

extern char D_00238638[];   /* "s%02d_com" */
extern char D_002319D0[];   /* "s%02denv.afs" */
extern char D_002319E0[];   /* "movie%03d.afs" */
extern char D_00238650[];   /* "%s/r%03d.evb" */
extern char D_00238660[];   /* "data/rom/scene/script" */
extern char D_00238678[];   /* "r%03d.evb" */
extern char D_00238688[];   /* "%s/r%03d.sgl" */
extern char D_002386A0[];   /* "data/rom/scene/single" */
extern char D_002386B8[];   /* "r%03d.sgl" */

s32 sprintf(char *buf, const char *fmt, ...);
void read_snd_file_and_install_bank(const char *name, u32 slot);
s32 load_nested_archive_partition(const char *name, void *part, s32 a, s32 b);
/* The game overlay's room lighting, by the names main links them under. */
void func_67FB70(u8 *file, s32 size);   /* RoomLightSet_Load */
void func_680090(u8 *file, s32 size);   /* RoomLight_Load */
void func_6814A0(void);                 /* instantiate_default_lighting_handles */
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 read_room_file(const char *name, void *buf);
s32 is_session_offline(void);

extern u8 D_00294C80[];
extern char D_00231A08[];   /* "vo001%02d.afs" */
s32 lookup_sound_archive_name(const char *name);

typedef struct {
    u8 data[0x10C0];
} VoicePt;

extern VoicePt *D_00306638[];     /* (Options.voice) */
s32 request_voice_archive_member(s32 player, s32 kind);
extern u8 D_0035C580[];         /* (SUBMAIN.BIN) */
void func_0065A370(void);
void func_0065A2B0(void);
extern s32 D_008534C0[];        /* (SINGLE.BIN) the offline script */
void func_008263B0(void);
void func_00825E30(s32 a);

typedef struct {
    s32 a;              /* 0x00 */
    s32 b;
    s32 c;
    s32 type;           /* 0x0C */
    f32 pos[3];         /* 0x10 */
    s32 unk1C;
    s32 d;              /* 0x20 */
    s32 mode;           /* 0x24: 0-2 */
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34[4];       /* 0x34 */
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
} NpcEntry;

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
    u16 unk22;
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

extern char D_002388D0[];   /* "%s/r%03d.npc" */
extern char D_002388E0[];   /* "data/rom/scene/npc_set" */
extern char D_002388F8[];   /* "r%03d.npc" */
extern NpcSet D_003614F0[0x40];
void flMemcpy(void *dst, void *src, s32 size);
void decode_npc_set_file_to_spawns(void);
extern char D_002385D8[]; /* "weapon%02d" */
extern char D_00238618[]; /* "pl%02d_voi" */
s8 func_00584790(u8 item);
void func_00682750(u8 kind, s32 weapon);
s32 enqueue_sound_bank_load(char *name, s32 slot);
#ifdef VERSION_F1_PAL
/* The PAL game's file names end in the language: "_e" and "e.bin" for English, then French, German, Italian and
   Spanish. */
extern char *gLanguageBinSuffixes[];
extern char *gLanguageSuffixes[];
#endif
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);   /* adds the language to a file name */
#endif
extern char D_002386C8[]; /* "%s/r%03d.bin" */
extern char D_002386E0[]; /* "data/rom/scene/message" */
extern char D_002386F8[]; /* "%s/r%03du.bin" */
extern char D_00238708[]; /* "r%03d.bin" */
extern char D_00238718[]; /* "r%03du.bin" */
extern char D_002388A0[]; /* "data/rom/scene/rtp/r%02d.rtp" */
extern char D_002388C0[]; /* "r%02d.rtp" */
extern char D_002389C8[]; /* "%s/r%02d.epp" */
extern char D_002389E0[]; /* "data/rom/scene/em_set" */
extern char D_002384F0[]; /* "data\rom\scene\pit_tex\cockpit.tex" */
extern char D_00238518[]; /* "%ssii_%03d.tm2" */
extern char D_00238530[]; /* "data\rom\scene\item_msg\" */
extern char D_00238550[]; /* "sii_%03d.itt" */
extern s32 D_00218E50[4]; /* offsets of the cockpit's 4 textures */
char *strcpy(char *dst, const char *src);
void lz_decompress_halfwords(s32 src, s32 dst);
void rescache_alloc_load_variantA(s32 tex, s32 addr);
void load_texture_file_by_id(const char *name, s32 tex, s32 flags);
extern char D_00238760[]; /* "data/rom/scene/spk/r%03d/sp%02d%02d%02d.bin" */
extern char D_00238790[]; /* "sp%02d%02d%02d.bin" */
extern char D_002387B0[]; /* "data/rom/scene/spk/r%03d/sp%02d%02d08.bin" */
extern char D_002387E0[]; /* "sp%02d%02d08.bin" */
extern char D_00238800[]; /* "data/rom/scene/spk/r%03d/spm%02d%02d%02d.bin" */
extern char D_00238830[]; /* "spm%02d%02d%02d.bin" */
extern char D_00238850[]; /* "data/rom/scene/spk/r%03d/spm%02d%02d08.bin" */
extern char D_00238880[]; /* "spm%02d%02d08.bin" */
extern u32 D_0023BE14;
extern DrawObjFull gPlayers[];
extern u8 D_0048AEA4[];
s32 lookup_scene_auxiliary_resource_index(void);
void reset_scene_auxiliary_work_pools(void);
void bind_actor_or_common_spk_subtables(u8 *data, s32 kind, s32 slot);
void refresh_spk_spm_resource_tables(void);
extern char D_00238D48[];

#ifdef VERSION_F2
char *gLobbyPictureFiles[24] = {
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\061\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\062\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\063\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\064\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\065\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\066\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\067\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\070\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\065\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\066\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\067\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\067\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\070\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\071\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\060\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\061\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\062\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\063\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\064\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\065\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\062"
    "\066\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\142\141"
    "\143\153\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\160\154\141\171\145\162\137"
    "\061\071\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\163\141\166\145\056\164\155\062",
};

char D_00238C00[32] = "data/rom/netwk/player_11.tm2";

char D_00238C20[32] = "data/rom/netwk/player_12.tm2";

char D_00238C40[32] = "data/rom/netwk/player_15.tm2";

char D_00238C60[32] = "data/rom/netwk/player_13.tm2";

char D_00238C80[32] = "data/rom/netwk/player_14.tm2";

char D_00238CA0[32] = "data/rom/netwk/player_16.tm2";

char D_00238CC0[32] = "data/rom/netwk/player_17.tm2";

char D_00238CE0[32] = "data/rom/netwk/player_18.tm2";
#else
s32 D_00218E50[4] = {
    0, 66816, 133632, 139008,
};

char *gLobbyPictureFiles[16] = {
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\061\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\062\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\063\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\064\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\065\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\066\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\067\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\070\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\060"
    "\071\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\060\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\061\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\062\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\137\061"
    "\063\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\154\157\142\142\171\142\141"
    "\143\153\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\160\154\141\171\145\162\137"
    "\060\061\056\164\155\062",
    "\144\141\164\141\057\162\157\155\057\156\145\164\167\153\057\163\141\166\145\056\164\155\062",
};

char D_00238C00[32] = "data/rom/netwk/player_03.tm2";

char D_00238C20[32] = "data/rom/netwk/player_04.tm2";

char D_00238C40[32] = "data/rom/netwk/player_06.tm2";

char D_00238C60[32] = "data/rom/netwk/player_05.tm2";

char D_00238C80[32] = "data/rom/netwk/player_02.tm2";

char D_00238CA0[32] = "data/rom/netwk/player_07.tm2";

char D_00238CC0[32] = "data/rom/netwk/player_09.tm2";

char D_00238CE0[32] = "data/rom/netwk/player_08.tm2";
#endif

char D_00238D00[32] = "data/rom/netwk/player_10.tm2";

char *gLobbyPlayerPictureFiles[12] = {
    (char *)D_00238C00, (char *)D_00238C20, (char *)D_00238C40, (char *)D_00238C60, (char *)D_00238C80,
    (char *)D_00238CA0, (char *)D_00238CC0, (char *)D_00238CE0, (char *)D_00238D00, NULL, NULL, NULL,
};

char D_002319D0[] = "s%02denv.afs";

#ifdef VERSION_F2
char D_00231A08[] = "vo002%02d.afs";
#else
char D_002319E0[16] = "movie%03d.afs";

char D_00231A08[] = "vo001%02d.afs";

char D_002384F0[40] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\160\151\164\137\164"
    "\145\170\134\143\157\143\153\160\151\164\056\164\145\170"
};

char D_00238518[] = "%ssii_%03d.tm2";

char D_00238530[32] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\151\164\145\155\137"
    "\155\163\147\134"
};

char D_00238550[16] = "sii_%03d.itt";

char D_002385D8[] = "weapon%02d";
#endif

char D_00238650[16] = "%s/r%03d.evb";

char D_00238660[24] = "data/rom/scene/script";

char D_00238678[] = "r%03d.evb";

char D_00238688[] = "%s/r%03d.sgl";

char D_002386A0[24] = "data/rom/scene/single";

char D_002386B8[] = "r%03d.sgl";

char D_002386C8[] = "%s/r%03d.bin";

char D_002386E0[24] = "data/rom/scene/message";

char D_002386F8[] = "%s/r%03du.bin";

char D_00238708[] = "r%03d.bin";

char D_00238718[] = "r%03du.bin";

char D_00238760[48] = "data/rom/scene/spk/r%03d/sp%02d%02d%02d.bin";

char D_00238790[32] = "sp%02d%02d%02d.bin";

char D_002387B0[48] = "data/rom/scene/spk/r%03d/sp%02d%02d08.bin";

char D_002387E0[32] = "sp%02d%02d08.bin";

char D_00238800[48] = "data/rom/scene/spk/r%03d/spm%02d%02d%02d.bin";

char D_00238830[32] = "spm%02d%02d%02d.bin";

char D_00238850[48] = "data/rom/scene/spk/r%03d/spm%02d%02d08.bin";

char D_00238880[32] = "spm%02d%02d08.bin";

char D_002388A0[32] = "data/rom/scene/rtp/r%02d.rtp";

char D_002388C0[16] = "r%02d.rtp";

char D_002388D0[16] = "%s/r%03d.npc";

char D_002388E0[24] = "data/rom/scene/npc_set";

char D_002388F8[] = "r%03d.npc";

char D_00238910[32] = "%s/r%03d/r%03d%02d%02d.lig";

char D_00238930[32] = "data/rom/scene/edit/lig";

char D_00238950[32] = "%s/r%03d/r%03d%02d%02d.fog";

char D_00238970[32] = "data/rom/scene/edit/fog";

char D_00238990[32] = "r%03d%02d%02d.lig";

char D_002389B0[24] = "r%03d%02d%02d.fog";

char D_002389C8[] = "%s/r%02d.epp";

char D_002389E0[32] = "data/rom/scene/em_set";

#ifndef VERSION_F2
char D_00238D20[32] = "data/rom/netwk/lobby_r%03d.tm2";
#endif

char D_00238D40[16] =
    "s02_com\0"
    "lobby";

#ifdef VERSION_F2
const char D_0023DA28[] = "BIN/%02d.dat";
#else
char D_00238D50[16] = "s%02d_lobby";
#endif

/* Left empty in the release.
   Both games. */
void func_001AB970(u16 scenario) {
}

/* The scenario's common sound bank.
   Both games. */
void load_scenario_common_sound_bank_slot1(u16 scenario) {
    char name[0x80];

    sprintf(name, D_00238638, gOptions.scenario);
    read_snd_file_and_install_bank(name, 1);
}

/* Loads the room's lighting: its light sets, then its lights.
   Both games. */
void load_room_lighting(void) {
    char name[0x100];
    u8 *buf = (u8 *)gOptions.workMemory;
    Options *opt = &gOptions;
    s32 n;
    char *path;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238910, D_00238930, opt->scenario, opt->scenario, opt->room, opt->roomVariant);
        path = name;
        n = gfx_decode_image_dispatch(path, buf, 1, 0);
        if (n > 0) {
            func_67FB70(buf, n);
        }
        sprintf(name, D_00238950, D_00238970, opt->scenario, opt->scenario, opt->room, opt->roomVariant);
        n = gfx_decode_image_dispatch(path, buf, 1, 0);
        if (n > 0) {
            func_680090(buf, n);
        }
    } else {
        sprintf(name, D_00238990, opt->scenario, opt->room, opt->roomVariant);
        n = read_room_file(name, buf);
        if (n != 0) {
            func_67FB70(buf, n);
        }
        sprintf(name, D_002389B0, opt->scenario, opt->room, opt->roomVariant);
        n = read_room_file(name, buf);
        if (n != 0) {
            func_680090(buf, n);
        }
    }
    func_6814A0();
}

/* The scenario's environment archive.
   Both games. */
void load_scenario_env_archive(s32 scenario) {
    char name[0x10];

    sprintf(name, D_002319D0, scenario);
    load_nested_archive_partition(name, D_00294C80, 4, 1);
}

/* Player p's voice archive, from the sound archive (partition 3) into partition p + 5; waits
   for it. 0 when the file isn't there. */
/* Loads voice bank `kind` from its archive into the player's voice buffer and waits for it; 0 when the
   archive is not there.
   Both games. */
/* match: with the size in a local and opt_propagation off the offset stays a multiply. */
#pragma push
#pragma opt_propagation off
s32 request_voice_archive_member(s32 player, s32 kind) {
    char name[0x100];
    s32 fid;
    s32 pt;
    s32 size;

    sprintf(name, D_00231A08, kind);
    fid = lookup_sound_archive_name(name);
    if (fid < 0) {
        return 0;
    }
    pt = player + 5;
    size = sizeof(VoicePt);
    ADXF_LoadPtFromAfsNw(pt, 3, fid, (void *)((s32)D_00306638[0] + size * player));
    while (ADXF_GetPtStat(pt) != 3) {
    }
    return 1;
}
#pragma pop

#ifdef VERSION_F2
s32 func_34E4B0(u16 scenario);
s32 begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(s32 ptid, const char *name, void *dir, void *buf);
s32 ADXF_GetPtStat(s32 ptid);
extern const char D_0023DA28[];
extern u8 D_541120[];

/* The scenario's movie archive: partition 2, one of five.
   File 2 only. */
void load_scenario_movie_archive(void) {
    char name[0x10];
    s32 n = func_34E4B0(gOptions.scenario);

    if (n <= 0 || n > 5) {
        return;
    }
    sprintf(name, D_0023DA28, n);
    begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(2, name, 0, D_541120);
    while (ADXF_GetPtStat(2) != 3) {
    }
}
#elif defined(VERSION_F1_PAL)
s32 func_0034B080(u16 scenario);
s32 begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(s32 ptid, const char *name, void *dir, void *buf);
s32 ADXF_GetPtStat(s32 ptid);
extern const char kMovieArchiveName[];      /* "BIN/%02d.dat" */

/* The scenario's movie archive: partition 2, named by the scenario's place in the scenario list. */
void load_scenario_movie_archive(void) {
    char name[0x10];

    sprintf(name, kMovieArchiveName, func_0034B080(gOptions.scenario));
    begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(2, name, 0, D_0035C580);
    while (ADXF_GetPtStat(2) != 3) {
    }
}
#else
/* The scenario's movie archive.
   File 1 only. */
void load_scenario_movie_archive(void) {
    char name[0x10];

    sprintf(name, D_002319E0, gOptions.scenario);
    load_nested_archive_partition(name, D_0035C580, 2, 2);
}
#endif

/* The room script, from loose files or (the release) the AFS archives.
   Both games. */
// src: PAL-SERVER 0x001D3240 GUESS (confidence: high)
void load_room_script(void) {
    char name[0x80];
    Options *opt = &gOptions;
    u8 *buf = gOptions.script;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238650, D_00238660, opt->scenario);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) > 0) {
            func_0065A370();
        } else {
            func_0065A2B0();
        }
    } else {
        sprintf(name, D_00238678, opt->scenario);
        if (read_room_file(name, buf) != 0) {
            func_0065A370();
        } else {
            func_0065A2B0();
        }
    }
}

/* Offline: the scenario's single-player script.
   Both games. */
void load_single_player_script(void) {
    char name[0x80];
    Options *opt = &gOptions;
    s32 *buf;
    s32 n;

    if (is_session_offline() == 0) {
        return;
    }
    buf = D_008534C0;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238688, D_002386A0, opt->scenario);
        n = gfx_decode_image_dispatch(name, buf, 1, 0);
    } else {
        sprintf(name, D_002386B8, opt->scenario);
        n = read_room_file(name, buf);
    }
    if (n <= 0) {
        buf[0] = 0;
        return;
    }
    func_008263B0();
    func_00825E30(2);
}

/* A position, copied as one block. */
typedef struct {
    f32 x, y, z;
} NpcPos;

/* The room's NPC placements (r%03d.npc).
   Both games. */
#ifdef VERSION_F2
extern char D_002388D0[], D_002388E0[], D_002388F8[];
extern NpcSet D_00362C70[0x40];
#define D_002388D0 D_002388D0
#define D_002388E0 D_002388E0
#define D_002388F8 D_002388F8
#define D_003614F0 D_00362C70
#endif
void decode_npc_set_file_to_spawns(void) {
    NpcEntry *e;
    char name[256];
    u32 *grp;
    u32 ngroups;
    u32 count;
    u32 *file = (u32 *)gOptions.workMemory;
    u32 g;
    u32 j;
    u32 k;
    NpcSet *s;
    s32 *params;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_002388D0, D_002388E0, gOptions.scenario);
        if (gfx_decode_image_dispatch(name, file, 1, 0) <= 0) {
            return;
        }
    } else {
        sprintf(name, D_002388F8, gOptions.scenario);
        if (read_room_file(name, file) == 0) {
            return;
        }
    }
    ngroups = (u32)(file[0] >> 1) >> 2;
    for (k = 0, g = 0; g < ngroups; g++) {
        grp = (u32 *)((u8 *)file + file[g * 2]);
        count = grp[0];
        for (j = 0; j < count; j++, k++) {
            if (k >= 0x40) {
                break;
            }
            e = (NpcEntry *)((u8 *)grp + grp[1 + j]);
            s = &D_003614F0[k];
            D_003614F0[k].a = e->a;
            D_003614F0[k].b = e->b;
            D_003614F0[k].c = e->c;
            D_003614F0[k].d = e->d;
            D_003614F0[k].type = e->type;
            D_003614F0[k].mode = e->mode;
            *(NpcPos *)D_003614F0[k].pos = *(NpcPos *)e->pos;
            D_003614F0[k].unk14 = e->unk1C;
            D_003614F0[k].unk16 = e->unk48;
            D_003614F0[k].unk22 = e->unk4C;
            D_003614F0[k].unk1E = 0;
            D_003614F0[k].unk34 = e->unk50;
            D_003614F0[k].unk28 = -1;
            D_003614F0[k].unk30 = -1;
#ifdef VERSION_F2
            if (D_003614F0[k].type != 0x37 && D_003614F0[k].type != 0x2F) {
                D_003614F0[k].mode = e->mode = 0;
            }
            if (D_003614F0[k].unk22 & 0x10) {
                D_003614F0[k].unk7 |= 0x10;
            }
#else
            if (D_003614F0[k].type != 0x1D) {
                D_003614F0[k].mode = e->mode = 0;
            }
#endif
            switch (e->mode) {
            case 0:
                s->unk54 = e->unk2C;
                s->unk56 = e->unk30;
                s->unk58 = e->unk28;
                s->unk1F = e->unk34[0];
                break;
            case 1:
                s->unk58 = e->unk28;
                break;
            case 2:
                params = s->unk5C;
                flMemcpy(params, e->unk34, 4);
                s->unk6C = e->unk44;
                s->unk58 = e->unk28;
                s->unk1A = params[0];
                break;
            }
        }
    }
}

/* The character's weapon sound bank (slot kind + 8) and voice bank (slot kind + 4).
   File 1 only. */
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj) {
    char name[0x80];
    s32 item = obj->handItem;
    s32 w;

    if (item != 0xFF) {
        w = func_00584790(item);
        if (w != -1) {
            func_00682750(obj->kind, w);
            sprintf(name, D_002385D8, w);
            read_snd_file_and_install_bank(name, obj->kind + 8);
        }
    }
}

/* The same, loaded at once (enqueue_sound_bank_load).
   File 1 only. */
void queue_actor_weapon_sound_bank(DrawObjFull *obj) {
    char name[0x80];
    s32 item = obj->handItem;
    s32 w;

    if (item != 0xFF) {
        w = func_00584790(item);
        if (w != -1) {
            func_00682750(obj->kind, w);
            sprintf(name, D_002385D8, w);
            enqueue_sound_bank_load(name, obj->kind + 8);
        }
    }
}

/* Loads the actor's voice sound bank (named by its voice number) into bank slot 4 plus the actor's kind.
   File 1 only. */
void load_actor_voice_bank_slot4_plus(DrawObjFull *obj) {
    char name[0x80];

    sprintf(name, D_00238618, obj->character);
    read_snd_file_and_install_bank(name, obj->kind + 4);
}

/* The room's messages.
   Both games. */
void load_scenario_message_binary(void) {
    char name[0x80];
    Options *opt = &gOptions;
    s32 *buf = gOptions.message;

    if (gOptions.useArchives == 0) {
#ifdef VERSION_F1_PAL
        sprintf(name, D_002386C8, opt->scenario, gLanguageBinSuffixes[opt->unk3D]);
#else
        if (gOptions.unk3D == 0) {
            sprintf(name, D_002386C8, D_002386E0, opt->scenario);
        } else {
            sprintf(name, D_002386F8, D_002386E0, opt->scenario);
#ifdef VERSION_F2_PAL
            strcpy(name, localize_file_name(name));
#endif
        }
#endif
        if (gfx_decode_image_dispatch(name, buf, 1, 0) <= 0) {
            *buf = 0;
        }
    } else {
#ifdef VERSION_F1_PAL
        sprintf(name, D_00238708, opt->scenario, gLanguageBinSuffixes[opt->unk3D]);
#else
        if (gOptions.unk3D == 0) {
            sprintf(name, D_00238708, opt->scenario);
        } else {
            sprintf(name, D_00238718, opt->scenario);
#ifdef VERSION_F2_PAL
            strcpy(name, localize_file_name(name));
#endif
        }
#endif
        if (read_room_file(name, buf) <= 0) {
            *buf = 0;
        }
    }
}

/* The room's r%02d.rtp.
   Both games. */
void load_scenario_rtp_route_buffer(void) {
    char name[0x30];

    if (gOptions.useArchives == 0) {
        sprintf(name, D_002388A0, gOptions.scenario);
    } else {
        sprintf(name, D_002388C0, gOptions.scenario);
    }
    gfx_decode_image_dispatch(name, gOptions.rtp, 0x10001, 0);
}

extern char *gLobbyPictureFiles[], *gLobbyPlayerPictureFiles[];
extern char D_00238D20[];
extern s32 gOptionsWorkMemory[];
void func_5998C0(void);
s32 rescache_lookup_current(s32 id);
void release_assets_by_key_range(s32 id, s32 n);
void flCompact(void);

/* The room's enemy placements.
   Both games. */
void load_scenario_enemy_placement_epp(void) {
    char name[0x100];
    s8 *buf = gOptions.emSet;

    sprintf(name, D_002389C8, D_002389E0, gOptions.scenario);
    if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) <= 0) {
        *buf = -1;
        return;
    }
}

#ifdef VERSION_F2
#define FILE_PICS 24    /* File 2 has more */
#else
#define FILE_PICS 16
#endif

/* Loads the files gLobbyPictureFiles names into the resource cache (0x4000..) when they aren't there.
   Both games. */
void load_missing_lobby_textures(void) {
    s32 buf;
    s32 i;

    func_5998C0();
    buf = gOptionsWorkMemory[0];
    for (i = 0; i < FILE_PICS; i++) {
        if (!rescache_lookup_current(0x4000 + i)) {
#ifdef VERSION_F2_PAL
            s32 read;

            switch (i) {
            case 0:             /* the pictures with words on them */
            case 2:
            case 4:
            case 5:
            case 8:
            case 22:
                read = gfx_decode_image_dispatch(localize_file_name(gLobbyPictureFiles[i]), (void *)buf, 0x10001, 0);
                break;
            default:
                read = gfx_decode_image_dispatch(gLobbyPictureFiles[i], (void *)buf, 0x10001, 0);
                break;
            }
            if (read) {
                rescache_alloc_load_variantA(0x4000 + i, buf);
            }
#else
            if (gfx_decode_image_dispatch(gLobbyPictureFiles[i], (void *)buf, 0x10001, 0)) {
                rescache_alloc_load_variantA(0x4000 + i, buf);
            }
#endif
        }
    }
}

/* Loads the lobby picture lobby_r%03d.tm2 of room func_34B0C0(c) into the cache entry after those, replacing what
   is there.
   File 1 only. */
void replace_lobby_room_texture_key(s32 a, s32 b, s32 c) {
    char name[0x80];
    s32 buf;

    sprintf(name, D_00238D20, func_34B0C0(c));
    buf = gOptionsWorkMemory[0];
    if (rescache_lookup_current(0x4000 + FILE_PICS)) {
        release_assets_by_key_range(0x4000 + FILE_PICS, 1);
        flCompact();
    }
    if (gfx_decode_image_dispatch(name, (void *)buf, 0x10001, 0)) {
        rescache_alloc_load_variantA(0x4000 + FILE_PICS, buf);
    }
}

/* Loads the pictures of up to four entries of gLobbyPlayerPictureFiles listed in list (-1: none) into the entries
   after that.
   Both games. */
void load_lobby_player_textures(s32 a, s32 b, s8 *list) {
    s32 buf = gOptionsWorkMemory[0];
    s32 i = 0;
    s8 *p;

    for (p = list; i < 4; i++, p++) {
        if (*p >= 0) {
            if (gfx_decode_image_dispatch(gLobbyPlayerPictureFiles[*p], (void *)buf, 0x10001, 0)) {
                rescache_alloc_load_variantA(0x4001 + FILE_PICS + i, buf);
            }
        }
    }
}

/* The status screen's textures (the "cockpit") and the room's item pictures.
   File 1 only. */
void func_001D5200(void) {
    char name[0x100];
    s32 buf = gOptions.workMemory;
    s32 tex = 0x2600;
    s32 out = buf + 0x100000;
    s32 i;

#ifdef VERSION_F1_PAL
    sprintf(name, D_002384F0, gLanguageSuffixes[gOptions.unk3D]);
#else
    strcpy(name, D_002384F0);
#endif
    if (gfx_decode_image_dispatch(name, (void *)buf, 1, 0) == 0) {
        return;
    }
    lz_decompress_halfwords(buf, out);
    for (i = 0; i < 4; i++) {
        rescache_alloc_load_variantA(tex, out + D_00218E50[i]);
        tex++;
    }
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238518, D_00238530, gOptions.scenario);
        load_texture_file_by_id(name, tex, 1);
        return;
    }
    sprintf(name, D_00238550, gOptions.scenario);
    load_texture_file_by_id(name, tex, 0x10001);
}

#ifdef VERSION_F2
typedef struct {
    u8 unk0[0xA34];
    u8 slotOfCharacter[8];  /* 0xA34 */
} TalkWorkSlots;
extern TalkWorkSlots gTalkWork;
#endif

#define SPK_FILES 0x6000
#define SPK_FILE_SIZE 0x12800
#define SPM_FILES 0x5C000
#define SPM_FILE_SIZE VER(0x5C00, 0x8000)

#ifdef VERSION_F2_PAL
extern char *gSpeechLanguageSuffixes[];
#define SPEECH_LANGUAGE , gSpeechLanguageSuffixes[o->unk3D]
#else
#define SPEECH_LANGUAGE
#endif

/* The PAL game of File 1 clears each buffer first and adds the language to the name of the file in the archive. */
#ifdef VERSION_F1_PAL
void add_language_to_file_name(char *name);
#define CLEAR_SPEECH(buf, size) memset((void *)(buf), 0, size)
#define ADD_SPEECH_LANGUAGE(name) add_language_to_file_name(name)
#else
#define CLEAR_SPEECH(buf, size)
#define ADD_SPEECH_LANGUAGE(name)
#endif

#ifndef VERSION_F2
/* Loads the room's sp and spm speech files into their places in gOptions.speech and binds their tables.
   File 1 only. */
void refresh_spk_spm_resource_tables(void) {
    char name[128];
    s32 i;
    u32 buf;
    Options *o = &gOptions;
    s32 v = lookup_scene_auxiliary_resource_index();
    char *path;

    if (D_0048AC10.speechPlayed == v) {
        return;
    }
    reset_scene_auxiliary_work_pools();
    if (v < 0) {
        return;
    }
    for (buf = (u32)gOptions.speech + SPK_FILES, i = 0, path = name; i < (s32)D_0023BE14;
         i++, buf += SPK_FILE_SIZE) {
        CLEAR_SPEECH(buf, SPK_FILE_SIZE);
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238760, o->scenario, o->scenario, v, gPlayers[i].character);
        } else {
            sprintf(name, D_00238790, o->scenario, v, gPlayers[i].character);
        }
        ADD_SPEECH_LANGUAGE(name);
        if (gfx_decode_image_dispatch(path, (u8 *)buf, 0x10001, 0) > 0) {
            bind_actor_or_common_spk_subtables((u8 *)buf, 0, i);
        }
    }
    buf = (u32)gOptions.speech + SPK_FILES;
    CLEAR_SPEECH(buf + 4 * SPK_FILE_SIZE, SPK_FILE_SIZE);
    if (gOptions.useArchives == 0) {
        sprintf(name, D_002387B0, o->scenario, o->scenario, v);
    } else {
        sprintf(name, D_002387E0, o->scenario, v);
    }
    ADD_SPEECH_LANGUAGE(name);
    if (gfx_decode_image_dispatch(path, (u8 *)(buf + 4 * SPK_FILE_SIZE), 0x10001, 0) > 0) {
        bind_actor_or_common_spk_subtables((u8 *)(buf + 4 * SPK_FILE_SIZE), 0, 4);
    }
    for (i = 0, buf = (u32)gOptions.speech + SPM_FILES; i < (s32)D_0023BE14; i++, buf += SPM_FILE_SIZE) {
        CLEAR_SPEECH(buf, SPM_FILE_SIZE);
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238800, o->scenario, o->scenario, v, gPlayers[i].character);
        } else {
            sprintf(name, D_00238830, o->scenario, v, gPlayers[i].character);
        }
        ADD_SPEECH_LANGUAGE(name);
        if (gfx_decode_image_dispatch(path, (u8 *)buf, 0x10001, 0) > 0) {
            bind_actor_or_common_spk_subtables((u8 *)buf, 1, i);
        }
    }
    buf = (u32)gOptions.speech + SPM_FILES;
    CLEAR_SPEECH(buf + 4 * SPM_FILE_SIZE, SPM_FILE_SIZE);
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238850, o->scenario, o->scenario, v);
    } else {
        sprintf(name, D_00238880, o->scenario, v);
    }
    ADD_SPEECH_LANGUAGE(name);
    if (gfx_decode_image_dispatch(path, (u8 *)(buf + 4 * SPM_FILE_SIZE), 0x10001, 0) > 0) {
        bind_actor_or_common_spk_subtables((u8 *)(buf + 4 * SPM_FILE_SIZE), 1, 4);
    }
    D_0048AC10.speechPlayed = v;
}
#else

/* The file all characters share, after the four players'. */
#ifdef VERSION_F2_PAL
#define SPEECH_PTR u8 *
#define SHARED_FILE(buf, size) (buf + 4 * (size))
#else
#define SPEECH_PTR u32
#define SHARED_FILE(buf, size) ((u8 *)(buf + 4 * (size)))
#endif
void refresh_spk_spm_resource_tables(void) {
    char name[128];
    s32 i;
    SPEECH_PTR buf;
    Options *o = &gOptions;
    s32 v = lookup_scene_auxiliary_resource_index();
    u8 *kind;
    s32 ch;
    s32 n;
    char *path;
    u8 *kind2;
    u32 spm;
    s32 j;
    u16 model;

    if (D_0048AC10.speechPlayed == v) {
        return;
    }
    reset_scene_auxiliary_work_pools();
    if (v < 0) {
        return;
    }
    for (buf = (SPEECH_PTR)gOptions.speech + SPK_FILES, i = 0, path = name; i < (s32)D_0023BE14;
         i++, buf += SPK_FILE_SIZE) {
        if ((model = gPlayers[i].npcModel) != 0) {
            if (model == 0x5B) {
                kind = &gPlayers[i].character;
                ch = *kind;
            } else {
                kind = &gPlayers[i].character;
                ch = *kind + 9;
            }
        } else {
            kind = &gPlayers[i].character;
            ch = *kind;
        }
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238760, o->scenario, o->scenario, v, ch SPEECH_LANGUAGE);
        } else {
            sprintf(name, D_00238790, o->scenario, v, ch SPEECH_LANGUAGE);
        }
        n = gfx_decode_image_dispatch(path, (u8 *)buf, 0x10001, 0);
        if (n <= 0 || n > SPK_FILE_SIZE) {
            gTalkWork.slotOfCharacter[*kind] = 0xFF;
        } else {
            bind_actor_or_common_spk_subtables((u8 *)buf, 0, i);
        }
    }
    buf = (SPEECH_PTR)gOptions.speech + SPK_FILES;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_002387B0, o->scenario, o->scenario, v SPEECH_LANGUAGE);
    } else {
        sprintf(name, D_002387E0, o->scenario, v SPEECH_LANGUAGE);
    }
    n = gfx_decode_image_dispatch(path, SHARED_FILE(buf, SPK_FILE_SIZE), 0x10001, 0);
    if (n > 0 && n < 0xC000) {
        bind_actor_or_common_spk_subtables(SHARED_FILE(buf, SPK_FILE_SIZE), 0, 4);
    }
    for (spm = (u32)gOptions.speech + SPM_FILES, j = 0; j < (s32)D_0023BE14; j++, spm += SPM_FILE_SIZE) {
        if ((model = gPlayers[j].npcModel) != 0) {
            if (model == 0x5B) {
                kind2 = &gPlayers[j].character;
                ch = *kind2;
            } else {
                kind2 = &gPlayers[j].character;
                ch = *kind2 + 9;
            }
        } else {
            kind2 = &gPlayers[j].character;
            ch = *kind2;
        }
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238800, o->scenario, o->scenario, v, ch SPEECH_LANGUAGE);
        } else {
            sprintf(name, D_00238830, o->scenario, v, ch SPEECH_LANGUAGE);
        }
        n = gfx_decode_image_dispatch(path, (u8 *)spm, 0x10001, 0);
        if (n <= 0 || n > SPM_FILE_SIZE) {
            gTalkWork.slotOfCharacter[*kind2] = 0xFF;
        } else {
            bind_actor_or_common_spk_subtables((u8 *)spm, 1, j);
        }
    }
    buf = (SPEECH_PTR)((u32)gOptions.speech + SPM_FILES);
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238850, o->scenario, o->scenario, v SPEECH_LANGUAGE);
    } else {
        sprintf(name, D_00238880, o->scenario, v SPEECH_LANGUAGE);
    }
    n = gfx_decode_image_dispatch(path, SHARED_FILE(buf, SPM_FILE_SIZE), 0x10001, 0);
    if (n > 0 && n < 0x8000) {
        bind_actor_or_common_spk_subtables(SHARED_FILE(buf, SPM_FILE_SIZE), 1, 4);
    }
    D_0048AC10.speechPlayed = v;
}
#endif

/* Loads the two named files D_00238D40 (slot 1) and D_00238D48 (slot 12) */
// src: PAL-SERVER GUESS (the name)
/* Loads two fixed sound banks, into slots 1 and 12.
   Both games. */
void load_named_assets_pair(void) {
    read_snd_file_and_install_bank(D_00238D40, 1);
    read_snd_file_and_install_bank(D_00238D48, 0xC);
}

/* Loads the selected lobby sound bank into slot 12, then starts the reverb effect with the 0x2500 setting.
   File 1 only. */
void load_lobby_sound_bank(void) {
    char name[0x80];

    sprintf(name, D_00238D50, func_34B0C0());
    read_snd_file_and_install_bank(name, 0xC);
    flSndSetRev(1, 4, 0x2500, 0, 0);
}
