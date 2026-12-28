/* BOTH GAMES | engine > starting up > bootinit.c */
/* Boot, after the save-data check: reset the scene state, start the system tasks and load the
   textures the title needs. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "task.h"
#include "tim2.h"

/* Two columns of one table of {first texture, count} pairs, each read through its own symbol. */
typedef struct {
    s32 v;
    s32 pad;
} TexRange;
extern TexRange D_00218DA0[], D_00218DA4[];
extern s8 D_003065A7[];
extern u16 gOptionsScenario[];
void load_texture_list_file(u32 arg, s32 id);
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);

void Loading_Request(void);
void flSetRenderState(s32 cmd, u32 arg);
void DrawCb_Init(void);
void DrawCb_Reset(void);
void select_font6_reset_text_workspace(void);
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void load_common_sound_bank(void);
void LevelFade_Update(Task *t);
void Letterbox_Update(Task *t);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
typedef struct TexSlot TexSlot;

extern u8 D_003065D0[];     /* (Options) */
extern void *gLabelFile[];
extern void *D_00306654[];
extern char D_002381C0[];
extern char D_002381F0[];
extern u8 D_003065D1[];
extern u8 D_003065D2[];
extern u8 D_003065D3[];

/* Background colour presets (r, g, b). */
u8 gBackgroundColourPresets[16][3] = {
    { 0, 0, 0 },
    { 192, 0, 0 },
    { 0, 192, 0 },
    { 0, 0, 192 },
    { 192, 192, 0 },
    { 0, 192, 192 },
    { 192, 0, 192 },
    { 192, 192, 192 },
    { 64, 0, 0 },
    { 0, 64, 0 },
    { 0, 0, 64 },
    { 0, 64, 32 },
    { 64, 64, 64 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

extern u8 gBackgroundColour[];

/* Loaded textures: 256 slots of {texture, id, ...}. */
struct TexSlot {
    s32 tex;            /* texture handle */
    s32 id;
    s16 w, h;
    s16 bpp;
    s16 refs;
};

extern TexSlot gTextureCache[0x100];
extern u8 D_0023BE2C;
extern s32 gAssetKeyBase;          /* texture id base for the next loads */
s32 flReleaseTextureHandle(u32 tex);
s32 flReleasePaletteHandle(u32 pal);
void *memset(void *dst, s32 c, u32 n);
s32 Tex_CreateFromTim2(void *tim, u32 owner);
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle);
u32 flCreateTextureFromBMP_mem(u8 *bmp, u32 flag);
extern u8 *gOptionsWorkMemory[];    /* (Options) work memory */
#if defined(VERSION_F1_PAL)
#define SHARED_TEXTURES 2
#define DEMO_WORK (void *)buf
#define DEMO_FIRST_TEXTURE 0x121840
#define UI_TEXTURES 4
#elif defined(VERSION_F1_US)
#define SHARED_TEXTURES 3
#define DEMO_WORK gOptionsWorkMemory[0]
#define DEMO_FIRST_TEXTURE 0x1E2740
#define UI_TEXTURES 5
#else
#define SHARED_TEXTURES 3
#define DEMO_WORK gOptionsWorkMemory[0]
#define DEMO_FIRST_TEXTURE 0x1E2740
#define UI_TEXTURES 3
#endif
#ifdef VERSION_F1_PAL
extern char *gLanguageSuffixes[];   /* "_e", "_f", ... (scenario.c) */
#endif
#ifdef VERSION_F2
extern s32 D_00218E60[3];
#elif defined(VERSION_F1_PAL)
s32 D_00218E60[2] = { 0x0, 0x131ec0 };
#else
s32 D_00218E60[3] = { 0x0, 0x40440, 0xe1340 };
#endif   /* offsets in the file */
#ifdef VERSION_F2
extern s32 D_00218E70[3];
#elif defined(VERSION_F1_PAL)
s32 D_00218E70[2] = { 1, 3 };
#else
s32 D_00218E70[3] = { 1, 2, 3 };
#endif   /* texture ids */
extern s8 DP_end, DP_cnt, DP_r_no, DR_NO_0;

/* The DNAS check (in NETDNAS.BIN), run a step per frame during the logos: 1 nothing to check,
   2 passed, -1 failed, 0 still running. */
typedef struct {
    u8 unk0[0x14];
    s32 size;           /* 0x14: bytes to check (0: none) */
} DnasData;

extern DnasData gUpdatePatchInfo;
extern u8 gUpdatePatch[0x8000];
extern u8 gUpdatePatchWork[0x8000];
s32 func_743F50(s8 *a, s8 *b, u8 *data, s32 size, s32 bufSize);
#ifdef VERSION_F1_US
void PatchInit(void);
#endif
void PatchInitCS(void);
void apply_overlay_patch(s32 a);
void *memcpy(void *dst, const void *src, u32 n);
void flCompact(void);
#ifdef VERSION_F2
extern s32 D_00218E80[6];
#elif defined(VERSION_F1_PAL)
s32 D_00218E80[6] = { 0x40440, 0x60940, 0xa0e40, 0xe1340, -1, 0x129d40 };   /* -1: the PAL game has none */
#else
s32 D_00218E80[6] = { 0x80940, 0xa0e40, 0x121840, 0x161d40, 0x1a2240, 0x1eac40 };
#endif   /* offsets in the file */
#ifdef VERSION_F2
extern s32 D_00218EA0[6];
#else
s32 D_00218EA0[6] = { 1, 2, 3, 4, 5, 6 };
#endif   /* texture ids */
extern char D_00238560[];   /* "data\rom\scene\pit_tex\select.tex" */
extern u32 D_00306650[];    /* (Options) the event list */
extern char D_00238190[];   /* "data\rom\scene\item_msg\evelist.dat" */
s32 func_0034A380(s32 a);
extern u8 *gTextureLoadBuffer;      /* the load buffer */
extern u8 *gTextureListBuffer;

/* Texture file names, by texture id range (see build_texture_file_name); kind 0 is a texture (DATA\ROM\TEX\
   ... .TEX), 1 a model (DATA\ROM\MODEL\...). */
extern char *gAssetNamePrefixes[2];

extern char gAssetFileName[];   /* the name */
char D_00237F50[] = "%s%s%02d";   /* "%s%s%02d" */
char D_00237F60[] = "%s%s%03d";   /* "%s%s%03d" */
extern char kTexSuffix[];   /* ".TEX" */
char D_00237F78[] = "%s%s%02d_%02d";   /* "%s%s%02d_%02d" */
char D_00237F88[] = "%s%s%03d_%02d";   /* "%s%s%03d_%02d" */
char D_00237FA0[] = "%sST\\R%03d\\R%03d%02d%02d";   /* "%sST\R%03d\R%03d%02d%02d" */
char D_00237FC0[] = "%sST\\R%03d\\E%03d%02d%02d";   /* "%sST\R%03d\E%03d%02d%02d" */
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
#ifdef VERSION_F2
extern char *D_002187F0[144];
#else
char *D_002187F0[144] = {
    "DATA\\ROM\\TEX\\EM\\E00\\E00_00.TEX", "DATA\\ROM\\TEX\\EM\\E00\\E00_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_00.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_03.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_07.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_08.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_09.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_10.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_11.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_12.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_13.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_14.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_15.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_16.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_17.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_18.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_19.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_20.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_21.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_22.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_23.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_24.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_25.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_26.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_27.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_28.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_29.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_30.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_31.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_32.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_33.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_34.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_35.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_36.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_37.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_38.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_39.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_40.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_41.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_42.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_43.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_44.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_45.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_46.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_47.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_48.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_49.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_50.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_51.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_52.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_53.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_54.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_55.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_56.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_57.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_58.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_59.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_60.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N200.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N201.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N202.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N203.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N204.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N205.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N206.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N207.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N29.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N16.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N35.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E02\\E02_01.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_02.TEX",
    "DATA\\ROM\\TEX\\EM\\E02\\E02_03.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E03\\E03_00.TEX", "DATA\\ROM\\TEX\\EM\\E04\\E04_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E05\\E05_00.TEX", "DATA\\ROM\\TEX\\EM\\E06\\E06_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E07\\E07_00.TEX", "DATA\\ROM\\TEX\\EM\\E08\\E08_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E09\\E09_00.TEX", "DATA\\ROM\\TEX\\EM\\E10\\E10_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E11\\E11_00.TEX", "DATA\\ROM\\TEX\\EM\\E12\\E12_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E13\\E13_00.TEX", "DATA\\ROM\\TEX\\EM\\E14\\E14_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E16\\E16_00.TEX", "DATA\\ROM\\TEX\\EM\\E16\\E16_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E17\\E17_00.TEX", "DATA\\ROM\\TEX\\EM\\E17\\E17_10.TEX",
    "DATA\\ROM\\TEX\\EM\\E18\\E18_00.TEX", "DATA\\ROM\\TEX\\EM\\E19\\E19_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E20\\E20_00.TEX", "DATA\\ROM\\TEX\\EM\\E21\\E21_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E22\\E22_00.TEX", "DATA\\ROM\\TEX\\EM\\E22\\E22_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E23\\E23_00.TEX", "DATA\\ROM\\TEX\\EM\\E25\\E25_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E26\\E26_00.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_01.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_02.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_03.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_05.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_06.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_07.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_08.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_09.TEX", "DATA\\ROM\\TEX\\EM\\E28\\E28_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E29\\E29_00.TEX", "DATA\\ROM\\TEX\\EM\\E29\\E29_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E31\\E31_00.TEX", "DATA\\ROM\\TEX\\EM\\E32\\E32_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E33\\E33_00.TEX", "DATA\\ROM\\TEX\\EM\\E33\\E33_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E34\\E34_00.TEX", "DATA\\ROM\\TEX\\EM\\E35\\E35_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E36\\E36_00.TEX", "DATA\\ROM\\TEX\\EM\\E36\\E36_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E38\\E38_00.TEX", "DATA\\ROM\\TEX\\EM\\E39\\E39_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E40\\E40_00.TEX", "DATA\\ROM\\TEX\\EM\\E41\\E41_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E42\\E42_00.TEX", "DATA\\ROM\\TEX\\EM\\E43\\E43_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E43\\E43_01.TEX", "DATA\\ROM\\TEX\\EM\\E45\\E45_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E46\\E46_00.TEX", "DATA\\ROM\\TEX\\EM\\E47\\E47_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E48\\E48_00.TEX", "DATA\\ROM\\TEX\\EM\\E49\\E49_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E50\\E50_00.TEX", "DATA\\ROM\\TEX\\EM\\E53\\E53_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E54\\E54_00.TEX", "DATA\\ROM\\TEX\\EM\\E55\\E55_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E56\\E56_00.TEX", "DATA\\ROM\\TEX\\EM\\E58\\E58_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E58\\E58_01.TEX", "DATA\\ROM\\TEX\\EM\\E59\\E59_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E61\\E61_00.TEX", "DATA\\ROM\\TEX\\EM\\E61\\E61_01.TEX",
};
#endif
#ifdef VERSION_F2
extern char *D_00218A30[32];
#else
char *D_00218A30[32] = {
    "DATA\\ROM\\TEX\\EM\\HE00\\HE00_00.TEX", "DATA\\ROM\\TEX\\EM\\HE00\\HE00_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_00.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_03.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_04.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_06.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_07.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_08.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_09.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_10.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_11.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_12.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_13.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_15.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_17.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_56.TEX", "DATA\\ROM\\TEX\\EM\\HE02\\HE02_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE02\\HE02_02.TEX", "DATA\\ROM\\TEX\\EM\\HE02\\HE02_03.TEX",
    "DATA\\ROM\\TEX\\EM\\HE03\\HE03_00.TEX", "DATA\\ROM\\TEX\\EM\\HE06\\HE06_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE07\\HE07_00.TEX", "DATA\\ROM\\TEX\\EM\\HE09\\HE09_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE18\\HE18_00.TEX", "DATA\\ROM\\TEX\\EM\\HE22\\HE22_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE23\\HE23_00.TEX", "DATA\\ROM\\TEX\\EM\\HE29\\HE29_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE36\\HE36_00.TEX", "DATA\\ROM\\TEX\\EM\\HE43\\HE43_01.TEX", 0, 0,
};
#endif
#ifdef VERSION_F2
extern char *D_00218AB0[156];
#else
char *D_00218AB0[156] = {
    "DATA\\ROM\\MODEL\\EM\\E00_00", "DATA\\ROM\\MODEL\\EM\\E00_01",
    "DATA\\ROM\\MODEL\\EM\\E01_00", "DATA\\ROM\\MODEL\\EM\\E01_01",
    "DATA\\ROM\\MODEL\\EM\\E01_03", "DATA\\ROM\\MODEL\\EM\\E01_04",
    "DATA\\ROM\\MODEL\\EM\\E01_07", "DATA\\ROM\\MODEL\\EM\\E01_08",
    "DATA\\ROM\\MODEL\\EM\\E01_09", "DATA\\ROM\\MODEL\\EM\\E01_10",
    "DATA\\ROM\\MODEL\\EM\\E01_11", "DATA\\ROM\\MODEL\\EM\\E01_12",
    "DATA\\ROM\\MODEL\\EM\\E01_13", "DATA\\ROM\\MODEL\\EM\\E01_14",
    "DATA\\ROM\\MODEL\\EM\\E01_15", "DATA\\ROM\\MODEL\\EM\\E01_16",
    "DATA\\ROM\\MODEL\\EM\\E01_17", "DATA\\ROM\\MODEL\\EM\\E01_18",
    "DATA\\ROM\\MODEL\\EM\\E01_19", "DATA\\ROM\\MODEL\\EM\\E01_20",
    "DATA\\ROM\\MODEL\\EM\\E01_21", "DATA\\ROM\\MODEL\\EM\\E01_22",
    "DATA\\ROM\\MODEL\\EM\\E01_23", "DATA\\ROM\\MODEL\\EM\\E01_24",
    "DATA\\ROM\\MODEL\\EM\\E01_25", "DATA\\ROM\\MODEL\\EM\\E01_26",
    "DATA\\ROM\\MODEL\\EM\\E01_27", "DATA\\ROM\\MODEL\\EM\\E01_28",
    "DATA\\ROM\\MODEL\\EM\\E01_29", "DATA\\ROM\\MODEL\\EM\\E01_30",
    "DATA\\ROM\\MODEL\\EM\\E01_31", "DATA\\ROM\\MODEL\\EM\\E01_32",
    "DATA\\ROM\\MODEL\\EM\\E01_33", "DATA\\ROM\\MODEL\\EM\\E01_34",
    "DATA\\ROM\\MODEL\\EM\\E01_35", "DATA\\ROM\\MODEL\\EM\\E01_36",
    "DATA\\ROM\\MODEL\\EM\\E01_37", "DATA\\ROM\\MODEL\\EM\\E01_38",
    "DATA\\ROM\\MODEL\\EM\\E01_39", "DATA\\ROM\\MODEL\\EM\\E01_40",
    "DATA\\ROM\\MODEL\\EM\\E01_41", "DATA\\ROM\\MODEL\\EM\\E01_42",
    "DATA\\ROM\\MODEL\\EM\\E01_43", "DATA\\ROM\\MODEL\\EM\\E01_44",
    "DATA\\ROM\\MODEL\\EM\\E01_45", "DATA\\ROM\\MODEL\\EM\\E01_46",
    "DATA\\ROM\\MODEL\\EM\\E01_47", "DATA\\ROM\\MODEL\\EM\\E01_48",
    "DATA\\ROM\\MODEL\\EM\\E01_49", "DATA\\ROM\\MODEL\\EM\\E01_50",
    "DATA\\ROM\\MODEL\\EM\\E01_51", "DATA\\ROM\\MODEL\\EM\\E01_52",
    "DATA\\ROM\\MODEL\\EM\\E01_53", "DATA\\ROM\\MODEL\\EM\\E01_54",
    "DATA\\ROM\\MODEL\\EM\\E01_55", "DATA\\ROM\\MODEL\\EM\\E01_56",
    "DATA\\ROM\\MODEL\\EM\\E01_57", "DATA\\ROM\\MODEL\\EM\\E01_58",
    "DATA\\ROM\\MODEL\\EM\\E01_59", "DATA\\ROM\\MODEL\\EM\\E01_60",
    "DATA\\ROM\\MODEL\\NPC\\N200", "DATA\\ROM\\MODEL\\NPC\\N201",
    "DATA\\ROM\\MODEL\\NPC\\N202", "DATA\\ROM\\MODEL\\NPC\\N203",
    "DATA\\ROM\\MODEL\\NPC\\N204", "DATA\\ROM\\MODEL\\NPC\\N205",
    "DATA\\ROM\\MODEL\\NPC\\N206", "DATA\\ROM\\MODEL\\NPC\\N207",
    "DATA\\ROM\\MODEL\\NPC\\N29", "DATA\\ROM\\MODEL\\NPC\\N16",
    "DATA\\ROM\\MODEL\\NPC\\N35", "DATA\\ROM\\MODEL\\EM\\E02_00",
    "DATA\\ROM\\MODEL\\EM\\E02_01", "DATA\\ROM\\MODEL\\EM\\E02_02",
    "DATA\\ROM\\MODEL\\EM\\E02_03", "DATA\\ROM\\MODEL\\EM\\E02_04",
    "DATA\\ROM\\MODEL\\EM\\E03_00", "DATA\\ROM\\MODEL\\EM\\E03_01",
    "DATA\\ROM\\MODEL\\EM\\E04_00", "DATA\\ROM\\MODEL\\EM\\E05_00",
    "DATA\\ROM\\MODEL\\EM\\E06_00", "DATA\\ROM\\MODEL\\EM\\E07_00",
    "DATA\\ROM\\MODEL\\EM\\E08_00", "DATA\\ROM\\MODEL\\EM\\E09_00",
    "DATA\\ROM\\MODEL\\EM\\E10_00", "DATA\\ROM\\MODEL\\EM\\E11_00",
    "DATA\\ROM\\MODEL\\EM\\E12_00", "DATA\\ROM\\MODEL\\EM\\E13_00",
    "DATA\\ROM\\MODEL\\EM\\E14_00", "DATA\\ROM\\MODEL\\EM\\E16_00",
    "DATA\\ROM\\MODEL\\EM\\E16_01", "DATA\\ROM\\MODEL\\EM\\E17_00",
    "DATA\\ROM\\MODEL\\EM\\E17_01", "DATA\\ROM\\MODEL\\EM\\E17_10",
    "DATA\\ROM\\MODEL\\EM\\E18_00", "DATA\\ROM\\MODEL\\EM\\E19_00",
    "DATA\\ROM\\MODEL\\EM\\E20_00", "DATA\\ROM\\MODEL\\EM\\E21_00",
    "DATA\\ROM\\MODEL\\EM\\E22_00", "DATA\\ROM\\MODEL\\EM\\E22_01",
    "DATA\\ROM\\MODEL\\EM\\E23_00", "DATA\\ROM\\MODEL\\EM\\E24_00",
    "DATA\\ROM\\MODEL\\EM\\E25_00", "DATA\\ROM\\MODEL\\EM\\E26_00",
    "DATA\\ROM\\MODEL\\EM\\E27_00", "DATA\\ROM\\MODEL\\EM\\E27_01",
    "DATA\\ROM\\MODEL\\EM\\E27_02", "DATA\\ROM\\MODEL\\EM\\E27_03",
    "DATA\\ROM\\MODEL\\EM\\E27_04", "DATA\\ROM\\MODEL\\EM\\E27_05",
    "DATA\\ROM\\MODEL\\EM\\E27_06", "DATA\\ROM\\MODEL\\EM\\E27_07",
    "DATA\\ROM\\MODEL\\EM\\E27_08", "DATA\\ROM\\MODEL\\EM\\E27_09",
    "DATA\\ROM\\MODEL\\EM\\E28_00", "DATA\\ROM\\MODEL\\EM\\E29_00",
    "DATA\\ROM\\MODEL\\EM\\E29_01", "DATA\\ROM\\MODEL\\EM\\E29_02",
    "DATA\\ROM\\MODEL\\EM\\E31_00", "DATA\\ROM\\MODEL\\EM\\E32_00",
    "DATA\\ROM\\MODEL\\EM\\E33_00", "DATA\\ROM\\MODEL\\EM\\E33_01",
    "DATA\\ROM\\MODEL\\EM\\E34_00", "DATA\\ROM\\MODEL\\EM\\E35_00",
    "DATA\\ROM\\MODEL\\EM\\E36_00", "DATA\\ROM\\MODEL\\EM\\E36_01",
    "DATA\\ROM\\MODEL\\EM\\E37_00", "DATA\\ROM\\MODEL\\EM\\E37_01",
    "DATA\\ROM\\MODEL\\EM\\E38_00", "DATA\\ROM\\MODEL\\EM\\E39_00",
    "DATA\\ROM\\MODEL\\EM\\E40_00", "DATA\\ROM\\MODEL\\EM\\E41_00",
    "DATA\\ROM\\MODEL\\EM\\E42_00", "DATA\\ROM\\MODEL\\EM\\E43_00",
    "DATA\\ROM\\MODEL\\EM\\E43_01", "DATA\\ROM\\MODEL\\EM\\E45_00",
    "DATA\\ROM\\MODEL\\EM\\E46_00", "DATA\\ROM\\MODEL\\EM\\E46_01",
    "DATA\\ROM\\MODEL\\EM\\E46_02", "DATA\\ROM\\MODEL\\EM\\E47_00",
    "DATA\\ROM\\MODEL\\EM\\E47_01", "DATA\\ROM\\MODEL\\EM\\E48_00",
    "DATA\\ROM\\MODEL\\EM\\E49_00", "DATA\\ROM\\MODEL\\EM\\E50_00",
    "DATA\\ROM\\MODEL\\EM\\E53_00", "DATA\\ROM\\MODEL\\EM\\E54_00",
    "DATA\\ROM\\MODEL\\EM\\E55_00", "DATA\\ROM\\MODEL\\EM\\E56_00",
    "DATA\\ROM\\MODEL\\EM\\E58_00", "DATA\\ROM\\MODEL\\EM\\E58_01",
    "DATA\\ROM\\MODEL\\EM\\E59_00", "DATA\\ROM\\MODEL\\EM\\E61_00",
    "DATA\\ROM\\MODEL\\EM\\E61_01", 0, 0, 0,
};
#endif
#ifdef VERSION_F2
extern char *D_00218D20[32];
#else
char *D_00218D20[32] = {
    "DATA\\ROM\\MODEL\\EM\\HE00_00", "DATA\\ROM\\MODEL\\EM\\HE00_01",
    "DATA\\ROM\\MODEL\\EM\\HE01_00", "DATA\\ROM\\MODEL\\EM\\HE01_01",
    "DATA\\ROM\\MODEL\\EM\\HE01_03", "DATA\\ROM\\MODEL\\EM\\HE01_04",
    "DATA\\ROM\\MODEL\\EM\\HE01_06", "DATA\\ROM\\MODEL\\EM\\HE01_07",
    "DATA\\ROM\\MODEL\\EM\\HE01_08", "DATA\\ROM\\MODEL\\EM\\HE01_09",
    "DATA\\ROM\\MODEL\\EM\\HE01_10", "DATA\\ROM\\MODEL\\EM\\HE01_11",
    "DATA\\ROM\\MODEL\\EM\\HE01_12", "DATA\\ROM\\MODEL\\EM\\HE01_13",
    "DATA\\ROM\\MODEL\\EM\\HE01_15", "DATA\\ROM\\MODEL\\EM\\HE01_17",
    "DATA\\ROM\\MODEL\\EM\\HE01_56", "DATA\\ROM\\MODEL\\EM\\HE02_01",
    "DATA\\ROM\\MODEL\\EM\\HE02_02", "DATA\\ROM\\MODEL\\EM\\HE02_03",
    "DATA\\ROM\\MODEL\\EM\\HE03_00", "DATA\\ROM\\MODEL\\EM\\HE06_00",
    "DATA\\ROM\\MODEL\\EM\\HE07_00", "DATA\\ROM\\MODEL\\EM\\HE09_00",
    "DATA\\ROM\\MODEL\\EM\\HE18_00", "DATA\\ROM\\MODEL\\EM\\HE22_00",
    "DATA\\ROM\\MODEL\\EM\\HE23_00", "DATA\\ROM\\MODEL\\EM\\HE29_00",
    "DATA\\ROM\\MODEL\\EM\\HE36_00", "DATA\\ROM\\MODEL\\EM\\HE43_01", 0, 0,
};
#endif
extern char D_00320B50[][0x40];
extern char D_00320F50[][0x40];
char D_00238070[] = "MOVIE64.TM2";   /* "MOVIE64.TM2" */
char D_00238080[] = "MOVIE128.TM2";   /* "MOVIE128.TM2" */
extern char D_00238090[];   /* ".tm2" */

TexRange D_00218DA0[18] = {
    { 0, 256 },
    { 256, 3824 },
    { 4080, 16 },
    { 4096, 256 },
    { 4352, 256 },
    { 4608, 256 },
    { 4864, 256 },
    { 5120, 512 },
    { 5632, 512 },
    { 6144, 2048 },
    { 8192, 256 },
    { 8448, 768 },
    { 9216, 256 },
    { 9472, 16 },
    { 9728, 512 },
    { 10752, 1536 },
    { 12288, 256 },
    { 0, 0 },
};

char D_00236620[32] = "DATA\\ROM\\TEX\\IT\\OBJS01.TEX";

char D_00236640[32] = "DATA\\ROM\\TEX\\IT\\OBJS02.TEX";

#ifdef VERSION_F2
char D_002454C0[32] = "DATA\\ROM\\TEX\\IT\\OBJS06.TEX";

char D_002454E0[32] = "DATA\\ROM\\TEX\\IT\\OBJS10.TEX";

char D_00245500[32] = "DATA\\ROM\\TEX\\IT\\OBJS15.TEX";

char D_00245520[32] = "DATA\\ROM\\TEX\\IT\\OBJS20.TEX";

char D_00245540[32] = "DATA\\ROM\\TEX\\IT\\OBJS21.TEX";

char D_00245560[32] = "DATA\\ROM\\TEX\\IT\\OBJS22.TEX";

char D_00245580[32] = "DATA\\ROM\\TEX\\IT\\OBJS23.TEX";
#endif

char D_00236660[32] = "DATA\\ROM\\TEX\\IT\\OBJS24.TEX";

char D_00236680[32] = "DATA\\ROM\\TEX\\IT\\OBJS26.TEX";

#ifdef VERSION_F2
char D_002455E0[32] = "DATA\\ROM\\TEX\\IT\\OBJS27.TEX";
#endif

char D_002366A0[32] = "DATA\\ROM\\TEX\\IT\\OBJS28.TEX";

#ifdef VERSION_F2
char D_00245620[32] = "DATA\\ROM\\TEX\\IT\\OBJS29.TEX";

char D_00245640[32] = "DATA\\ROM\\TEX\\IT\\OBJS30.TEX";
#endif

char D_002366C0[32] = "DATA\\ROM\\TEX\\IT\\OBJS35.TEX";

#ifdef VERSION_F2
char D_00245680[32] = "DATA\\ROM\\TEX\\IT\\OBJS40.TEX";
#endif

char D_002366E0[32] = "DATA\\ROM\\TEX\\IT\\OBJS41.TEX";

char D_00236700[32] = "DATA\\ROM\\ETC\\DE01.TEX";

char D_00236720[48] = "DATA\\ROM\\SCENE\\PIT_TEX\\GAME_ETC.TEX";

char D_00237E30[32] = "DATA\\ROM\\MODEL\\IT\\OBJS01";

char D_00237E50[32] = "DATA\\ROM\\MODEL\\IT\\OBJS02";

#ifdef VERSION_F2
char D_00246FF0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS06";

char D_00247010[32] = "DATA\\ROM\\MODEL\\IT\\OBJS10";

char D_00247030[32] = "DATA\\ROM\\MODEL\\IT\\OBJS15";

char D_00247050[32] = "DATA\\ROM\\MODEL\\IT\\OBJS20";

char D_00247070[32] = "DATA\\ROM\\MODEL\\IT\\OBJS21";

char D_00247090[32] = "DATA\\ROM\\MODEL\\IT\\OBJS22";

char D_002470B0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS23";
#endif

char D_00237E70[32] = "DATA\\ROM\\MODEL\\IT\\OBJS24";

char D_00237E90[32] = "DATA\\ROM\\MODEL\\IT\\OBJS26";

#ifdef VERSION_F2
char D_00247110[32] = "DATA\\ROM\\MODEL\\IT\\OBJS27";
#endif

char D_00237EB0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS28";

#ifdef VERSION_F2
char D_00247150[32] = "DATA\\ROM\\MODEL\\IT\\OBJS29";

char D_00247170[32] = "DATA\\ROM\\MODEL\\IT\\OBJS30";
#endif

char D_00237ED0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS35";

#ifdef VERSION_F2
char f2_D_002471B0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS40";
#endif

char D_00237EF0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS41";

char D_00237F10[24] = "DATA\\ROM\\ETC\\DE01";

#ifndef VERSION_F2
char D_00237F28[] = "DATA\\ROM\\TEX\\";

char D_00238190[48] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\151\164\145\155\137"
    "\155\163\147\134\145\166\145\154\151\163\164\056\144\141\164"
};

char D_002381C0[48] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\151\164\145\155\137"
    "\155\163\147\134\163\160\151\164\145\155\056\144\141\164"
};

char D_002381F0[40] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\151\164\145\155\137"
    "\155\163\147\134\151\164\155\163\147\056\144\141\164"
};

char D_00238560[48] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\160\151\164\137\164"
    "\145\170\134\163\145\154\145\143\164\056\164\145\170"
};
#endif

char D_00238090[16] =
    ".tm2\0\0\0\0"
    ".AMO";

#ifdef VERSION_F2
char D_00247208[] = "DATA\\ROM\\TEX\\";
#else
s32 gAssetKeyBase = -1;
#endif

#ifdef VERSION_F2
#endif

#ifdef VERSION_F2
char *D_00249600[2] = {
    f2_D_002471B0, (char *)D_00237EF0,
};

char *D_00249608[1] = {
    (char *)D_00237F10,
};

s32 gAssetKeyBase = -1;
#endif

/* Default render state: fog from 500 to 10000 etc. With keep set only the last few.
   Both games. */
void init_cached_render_mode(s32 keep) {
    f32 fogNear;
    f32 fogFar;
    s32 n = 10000;

    fogNear = 500.0f;
    fogFar = n;
    Loading_Request();
    if (keep == 0) {
        flSetRenderState(0xE, 0);
        flSetRenderState(1, 0x200);
        flSetRenderState(0x15, 2);
        flSetRenderState(0x12, 0);
        flSetRenderState(0xF, 0x80FFFFFF);
        flSetRenderState(0x10, *(u32 *)&fogNear);
        flSetRenderState(0x11, *(u32 *)&fogFar);
        flSetRenderState(0xC, 0);
        flSetRenderState(0x66, 0);
        flSetRenderState(0x62, 0);
        flSetRenderState(2, 0);
        flSetRenderState(0, 0);
    }
    D_003065D2[0] = 0;
    D_003065D0[0] = 4;
    D_003065D1[0] = 5;
    D_003065D3[0] = 0xFF;
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x63, 0x10000);
}

/* Takes background colour preset i, keeps it, and sets the render state's clear colour to it at full alpha.
   Both games. */
void set_background_colour(s32 i) {
    u8 *c = gBackgroundColourPresets[i];

#ifdef VERSION_F2_PAL
    gBackgroundColour[0] = *c++;
    gBackgroundColour[1] = *c++;
    gBackgroundColour[2] = *c;
#else
    gBackgroundColour[0] = c[0];
    gBackgroundColour[1] = c[1];
    gBackgroundColour[2] = c[2];
#endif
    flSetRenderState(0x14,
                     (gBackgroundColour[0] << 16) | 0xFF000000 | (gBackgroundColour[1] << 8) | gBackgroundColour[2]);
}

/* Decompresses 16-bit LZ data: a flag word per 16 items, set = copy (offset 11 bits, length
   5 bits or the next word; offset 0 = run of zeros), clear = literal. */
// src: PAL-SERVER 0x001A79B0 GUESS (confidence: high)
/* Unpacks a stream of 16-bit words: flag bits choose between copying a word, repeating earlier output at an
   offset, or writing zeros; a zero offset with a zero count ends it.
   Both games. */
void lz_decompress_halfwords(u16 *src, u16 *dst) {
    s32 flags = 0;
    s32 bit = 0;
    u32 n;
    u32 off;
    u16 *from;

    for (;;) {
        if (bit == 0) {
            flags = *(s16 *)src++;
            bit = 0x8000;
        }
        if (flags & bit) {
            off = *src++;
            n = off >> 11;
            if (n != 0) {
                off &= 0x7FF;
            } else {
                n = *src++;
            }
            if (off == 0) {
                if (n == 0) {
                    return;
                }
                do {
                    *dst++ = 0;
                    n--;
                } while (n != 0);
            } else {
                from = dst - off;
                do {
                    n--;
                    *dst++ = *from++;
                } while (n != 0);
            }
        } else {
            *dst++ = *src++;
        }
        bit >>= 1;
    }
}

/* Texture ids 0x2100-0x23FF are per player (0x30 each) and map to 0x1800 + 0x80 per player.
   Both games. */
static s32 normalize_asset_key_range(s32 id) {
    if (id >= 0x2100 && id < 0x2400) {
        id -= D_0023BE2C * 0x30 + 0x2100;
        id += (D_0023BE2C << 7) + 0x1800;
    }
    return id;
}

/* The loaded texture with this id, or NULL. */
// src: PAL-SERVER 0x001CBCB0 GUESS (confidence: high)
/* Returns the texture handle cached under this id, or 0 when none is loaded.
   Both games. */
s32 rescache_lookup_current(s32 id) {
    TexSlot *t;
    s32 i;

    id = normalize_asset_key_range(id);
    t = gTextureCache;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

/* The loaded texture numbered n from the texture base, or 0.
   Both games. */
s32 find_asset_handle_at_offset(s32 n) {
    TexSlot *t;
    s32 i;
    s32 id;

    id = n + normalize_asset_key_range(gAssetKeyBase);
    t = gTextureCache;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

/* The loaded texture of entry n (< 6) of a model's texture list, or 0. */
// src: PAL-SERVER 0x001CBD20 GUESS (confidence: high)
/* Returns the cached texture handle for entry n (0 to 5) of an id array, or 0 when the entry is -1 or not loaded.
   Both games. */
s32 rescache_lookup_by_index_array(s16 *tex, s32 n) {
    TexSlot *t;
    s32 i;
    s32 id;

    if (n > 5) {
        return 0;
    }
    id = tex[n];
    if (id == -1) {
        return 0;
    }
    t = gTextureCache;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

/* A free slot. */
// src: PAL-SERVER 0x001CB4E0 GUESS (confidence: high)
/* Returns the first unused slot of the 256-slot texture cache, or NULL when it is full.
   Both games. */
static TexSlot *rescache_find_free_slot(void) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 0; i < 256; i++, t++) {
        if (t->tex == 0) {
            return t;
        }
    }
    return NULL;
}

/* Frees a texture handle's texture and palette. */
// src: PAL-SERVER 0x001CB490 GUESS (confidence: high)
/* Releases the texture (low half) and palette (high half) of a combined handle.
   Both games. */
void resource_release_low_high_handles(s32 handle) {
    s32 tex = handle & 0xFFFF;
    u32 pal;

    if (tex != 0) {
        flReleaseTextureHandle(tex);
    }
    pal = (u32)(handle & 0xFFFF0000) >> 16;
    if (pal != 0) {
        flReleasePaletteHandle(pal);
    }
}

/* Drops a reference; frees the texture with the last. */
// src: PAL-SERVER 0x001CB530 GUESS (confidence: high)
/* Drops one reference to a cached texture and, at zero, releases it and clears its slot.
   Both games. */
void rescache_decref_and_free(TexSlot *t) {
    if (t->tex != 0) {
        t->refs--;
        if (t->refs <= 0) {
            resource_release_low_high_handles(t->tex);
            memset(t, 0, sizeof(TexSlot));
        }
    }
}

/* Frees every texture slot but the first, and forgets the texture id base.
   Both games. */
void func_001CFC50(void) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 1, t++; i < 256; i++, t++) {
        if (t->tex != 0) {
            resource_release_low_high_handles(t->tex);
        }
        memset(t, 0, 0x10);
    }
    gAssetKeyBase = -1;
}

/* The loaded texture with this id, with one more reference; NULL when it isn't loaded. */
// src: PAL-SERVER 0x001CB590 GUESS (confidence: high)
/* Finds the cached texture with this id and takes another reference to it; NULL when it is not loaded.
   Both games. */
static TexSlot *rescache_find_by_id_incref(s32 id) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            t->refs++;
            return t;
        }
    }
    return NULL;
}

/* Loads the TIM2 picture at addr as texture id. */
// src: PAL-SERVER 0x001CB5F0 GUESS (confidence: high)
/* Creates a texture from a TIM2 picture in memory, records its id and size in a free cache slot and returns the
   slot; NULL when the cache is full or the load fails.
   Both games. */
TexSlot *rescache_alloc_load_variantA(s32 id, u32 addr) {
    PixFormat fmt;
    s32 ok;
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = Tex_CreateFromTim2((void *)addr, 4);
    if ((ok = t->tex) != 0) {
        if (flRetrieveTextureInfo(&fmt, ok & 0xFFFF) == 1) {
            t->id = id;
            t->w = fmt.width;
            t->h = fmt.height;
            t->bpp = fmt.bpp;
            t->refs = 1;
        }
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

/* The same as rescache_alloc_load_variantA with flCreateTextureFromBMP_mem making the texture.
   Both games. */
TexSlot *rescache_alloc_load_variantB(s32 id, u32 addr) {
    PixFormat fmt;
    s32 ok;
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = flCreateTextureFromBMP_mem((void *)addr, 4);
    if ((ok = t->tex) != 0) {
        if (flRetrieveTextureInfo(&fmt, ok & 0xFFFF) == 1) {
            t->id = id;
            t->w = fmt.width;
            t->h = fmt.height;
            t->bpp = fmt.bpp;
            t->refs = 1;
        }
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

/* Loads the textures shared by the demo screens (texture 0) unless they're loaded. */
#ifdef VERSION_F2
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);   /* adds the language to a file name */
#endif
extern char D_00247810[];     /* "data\\rom\\scene\\pit_tex\\demo_com.tex" */

/* File 2 loads only the archive's last entry.
   File 2 only. */
void load_demo_common_texture(void) {
    char name[0x100];
    u32 out;
    u32 buf;
    u32 *e;
    s32 i;

    if (rescache_lookup_current(0) == 0) {
        buf = (u32)gOptionsWorkMemory[0];
        out = buf + 0x100000;
#ifdef VERSION_F2_PAL
        strcpy(name, localize_file_name(D_00247810));
#else
        strcpy(name, D_00247810);
#endif
        if (gfx_decode_image_dispatch(name, (u8 *)buf, 1, 0) != 0) {
            e = (u32 *)buf + 2;
            for (i = 0; i < ((s32 *)buf)[1] - 1; i++) {
                e += 2;
            }
            lz_decompress_halfwords((u16 *)(buf + e[0]), (u16 *)out);
            rescache_alloc_load_variantA(0, out);
        }
    }
}
#else
/* Loads the common demo texture file (data\rom\scene\pit_tex\demo_com.tex) unless it is already loaded.
   File 1 only. */
void load_demo_common_texture(void) {
    char name[0x100];
    u32 out;
    u32 buf;

    if (rescache_lookup_current(0) == 0) {
        buf = (u32)gOptionsWorkMemory[0];
        out = buf + 0x100000;
#ifdef VERSION_F1_PAL
        sprintf(name, "data\\rom\\scene\\pit_tex\\demo_com%s.tex", gLanguageSuffixes[gOptions.unk3D]);
#else
        strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
#endif
        if (gfx_decode_image_dispatch(name, DEMO_WORK, 1, 0) != 0) {
            lz_decompress_halfwords((u16 *)buf, (u16 *)out);
            rescache_alloc_load_variantA(0, out + DEMO_FIRST_TEXTURE);
        }
    }
}
#endif

/* Resets the graphics and render state, starts the letterbox and fade tasks, loads the common sound bank and picks
   font 6, ready for the front end.
   Both games. */
void reset_front_end_graphics(void) {
    DrawCb_Init();
    DrawCb_Reset();
    set_background_colour(0);
    init_cached_render_mode(0);
    Tsk_Execute(Letterbox_Update, 0xA);
    Tsk_Execute(LevelFade_Update, 0xB);
    gOptions.inGame = 0;
    load_common_sound_bank();
    load_demo_common_texture();
    select_font6_reset_text_workspace();
}

/* The demo screens' shared textures: three pictures in demo_com.tex.
   File 1 only. */
void load_demo_shared_textures(void) {
    char name[0x100];
    u32 out;
    u32 buf;
    s32 i;

    buf = (u32)gOptionsWorkMemory[0];
    out = buf + 0x100000;
#ifdef VERSION_F1_PAL
    sprintf(name, "data\\rom\\scene\\pit_tex\\demo_com%s.tex", gLanguageSuffixes[gOptions.unk3D]);
#else
    strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
#endif
    if (gfx_decode_image_dispatch(name, DEMO_WORK, 1, 0) == 0) {
        return;
    }
    lz_decompress_halfwords((u16 *)buf, (u16 *)out);
    for (i = 0; i < SHARED_TEXTURES; i++) {
        rescache_alloc_load_variantA(D_00218E70[i], out + D_00218E60[i]);
    }
#ifdef VERSION_F1_US
    buf = (u32)gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch("data\\rom\\scene\\pit_tex\\snap.tm2", (void *)buf, 1, 0) != 0) {
        rescache_alloc_load_variantA(4, buf);
    }
    if (gfx_decode_image_dispatch("data\\rom\\scene\\pit_tex\\esrb.tm2", gOptionsWorkMemory[0], 1, 0) != 0) {
        rescache_alloc_load_variantA(5, buf);
    }
#endif
}

/* Resets the step counters of the DNAS data loading.
   File 1 only. */
// src: MH1 0x0028CAC0
void PatchLoadinDNAS_Init(void) {
    DR_NO_0 = 0;
    DP_r_no = 0;
    DP_cnt = 0;
    DP_end = 0;
}

/* Runs one step of loading the DNAS data block and returns the status once it has finished.
   File 1 only. */
s32 func_001D99C0(void) {
    s32 r;
    DnasData *f = &gUpdatePatchInfo;

    if (DP_end != 0) {
        return (s8)(s32)DP_end;
    }
    switch (DR_NO_0) {
    case 0:
        if (f->size == 0) {
            DP_end = 1;
            break;
        }
        DR_NO_0++;
        DP_r_no = 0;
        DP_cnt = 0;
        memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
    case 1:
        DR_NO_0++;
        break;
    case 2:
        DR_NO_0++;
    case 3:
        r = func_743F50(&DP_r_no, &DP_cnt, gUpdatePatchWork, f->size, 0x8000);
        if (r > 0) {
            apply_overlay_patch(0);
            DR_NO_0 = 0;
            DP_end = 2;
            DP_r_no = 0;
            DP_cnt = 0;
        } else if (r < 0) {
#ifdef VERSION_F1_US
            PatchInit();
#endif
            PatchInitCS();
            DR_NO_0 = 0;
            DP_end = -1;
            DP_r_no = 0;
            DP_cnt = 0;
        }
        break;
    }
    return DP_end;
}

/* Releases textures first..first+n-1.
   Both games. */
void release_assets_by_key_range(s32 first, s32 n) {
    TexSlot *t;
    s32 i, j;
    s32 id;

    for (i = 0; i < n; i++) {
        id = first + i;
        for (j = 0, t = gTextureCache; j < 256; j++, t++) {
            if (t->tex != 0 && t->id == id) {
                rescache_decref_and_free(t);
                break;
            }
        }
    }
}

/* Releases the cached texture slot (1..255) holding handle.
   Both games. */
void rescache2_release_by_handle(s32 handle) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 1, t++; i < 256; i++, t++) {
        if (t->tex == handle) {
            resource_release_low_high_handles(t->tex);
            memset(t, 0, 0x10);
            break;
        }
    }
}

/* Releases the textures of entry n of the table at D_00218DA0.
   Both games. */
void release_asset_key_range_from_pair_table(s32 n) {
    release_assets_by_key_range(D_00218DA0[n].v, D_00218DA4[n].v);
}

/* The logos' textures.
   File 1 only. */
void release_common_ui_keys(void) {
    release_assets_by_key_range(1, UI_TEXTURES);
    flCompact();
}

/* Boot task end.
   File 1 only. */
void func_001BB200(void) {
    release_common_ui_keys();
}

/* The title's textures (six pictures in demo_com.tex), their handles to tex[].
   File 1 only. */
void load_demo_common_textures(s32 *tex) {
    char name[0x100];
    u32 out;
    u32 buf;
    s32 i;

    buf = (u32)gOptionsWorkMemory[0];
    out = buf + 0x100000;
#ifdef VERSION_F1_PAL
    sprintf(name, "data\\rom\\scene\\pit_tex\\demo_com%s.tex", gLanguageSuffixes[gOptions.unk3D]);
#else
    strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
#endif
    if (gfx_decode_image_dispatch(name, (void *)buf, 1, 0) != 0) {
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < 6; i++) {
#ifdef VERSION_F1_PAL
            if (D_00218E80[i] == -1) {
                *tex++ = 0;
                continue;
            }
#endif
            rescache_alloc_load_variantA(D_00218EA0[i], out + D_00218E80[i]);
            *tex++ = rescache_lookup_current(D_00218EA0[i]);
        }
    }
}

/* Releases the common interface assets registered under keys 1 to 6 (1 to 15 in File 2) and compacts memory.
   Both games. */
void release_common_ui_keys_1_to_6(void) {
#ifdef VERSION_F2
    release_assets_by_key_range(1, 0xF);
#else
    release_assets_by_key_range(1, 6);
#endif
    flCompact();
}

/* Frees the n textures loaded from select.tex.
   Both games. */
// src: PAL-SERVER 0x001D1610 GUESS (confidence: medium)
void release_selection_textures(s32 n) {
    release_assets_by_key_range(0x4200, n);
    flCompact();
}

/* Sets the base key that new assets are registered under.
   Both games. */
void set_current_asset_registry_key(s32 base) {
    gAssetKeyBase = base;
}

/* Loads select.tex (LZ packed) and registers n of its pictures, at the given offsets, as
   textures 0x4200 + i; their handles go to tex.
   File 1 only. */
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n) {
    u32 out;
    u32 buf;
    s32 i;
#ifdef VERSION_F1_PAL
    char name[0x100];
#endif

    set_current_asset_registry_key(0x4200);
    buf = (u32)gOptionsWorkMemory[0];
    out = buf + 0x100000;
#ifdef VERSION_F1_PAL
    sprintf(name, D_00238560, gLanguageSuffixes[gOptions.unk3D]);
    if (gfx_decode_image_dispatch(name, (void *)buf, 1, 0) != 0) {
#else
    if (gfx_decode_image_dispatch(D_00238560, (void *)buf, 1, 0) != 0) {
#endif
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < n; i++) {
            rescache_alloc_load_variantA(i + 0x4200, out + *offsets);
            *tex = rescache_lookup_current(i + 0x4200);
            offsets++;
            tex++;
        }
    }
}

/* Loads the event list to addr.
   File 1 only. */
s32 load_item_message_event_list(u32 addr) {
    D_00306650[0] = addr;
    return gfx_decode_image_dispatch(D_00238190, (void *)addr, 1, 0);
}

/* Loads the two boot files into buf and keeps the address.
   File 1 only. */
void load_special_item_message_table(void *buf) {
    D_00306654[0] = buf;
    gfx_decode_image_dispatch(D_002381C0, buf, 1, 0);
}

/* Loads the item message text file into buf and remembers where it is.
   File 1 only. */
void load_item_message_text_table(void *buf) {
    gLabelFile[0] = buf;
    gfx_decode_image_dispatch(D_002381F0, buf, 1, 0);
}

/* A movie texture (w x h, from SUBMAIN's func_0034A380) as texture id.
   Both games. */
// src: PAL-SERVER 0x001CB750 GUESS (confidence: high)
TexSlot *rescache_alloc_load_type4(s32 id, s32 w, s32 h) {
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = func_0034A380(0);
    if (t->tex != 0) {
        t->id = id;
        t->w = w;
        t->h = h;
        t->bpp = 4;
        t->refs = 1;
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

/* Loads a texture file as texture id (-1: the current base id) and returns its handle; when
   it's loaded already it only gets another reference. mode (low 16 bits): 0 a TIM2 file, 1 the
   same LZ packed (with 0x10000 in mode), 2 a TIM2 already in memory (name is its address), 3
   and 4 a file whose id is its word 2 (these return the id).
   Both games. */
s32 load_texture_file_by_id(const char *name, s32 id, s32 mode) {
    TexSlot *t;
    s32 *hdr;

    if (mode < 3) {
        if (id == -1) {
            id = gAssetKeyBase;
            if (id == -1) {
                return 0;
            }
        }
        if ((t = rescache_find_by_id_incref(id)) != NULL) {
            return t->tex;
        }
    }
    switch (mode & 0xFFFF) {
    case 0:
        if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) > 0) {
            t = rescache_alloc_load_variantA(id, (u32)gTextureLoadBuffer);
        }
        break;
    case 1:
        if (mode & 0x10000) {
            if (gfx_decode_image_dispatch(name, gTextureLoadBuffer + 0x100000, mode, 0) <= 0) {
                break;
            }
            lz_decompress_halfwords((u16 *)(gTextureLoadBuffer + 0x100000), (u16 *)gTextureLoadBuffer);
        } else if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) <= 0) {
            break;
        }
        t = rescache_alloc_load_variantA(id, (u32)gTextureLoadBuffer);
        break;
    case 2:
        t = rescache_alloc_load_variantA(id, (u32)name);
        break;
    case 3:
        t = NULL;
        if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) > 0) {
            hdr = (s32 *)gTextureLoadBuffer + 2;
            if ((t = rescache_find_by_id_incref(*hdr)) == NULL) {
                t = rescache_alloc_load_variantA(*hdr, (u32)gTextureLoadBuffer);
            }
        }
        break;
    case 4:
        if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) > 0) {
            hdr = (s32 *)gTextureLoadBuffer + 2;
            if ((t = rescache_find_by_id_incref(*hdr)) == NULL) {
                t = rescache_alloc_load_variantA(*hdr, (u32)gTextureLoadBuffer);
            }
        }
        break;
    }
    if (t == NULL) {
        return 0;
    }
    if (mode > 2) {
        return t->id;
    }
    return t->tex;
}

/* Builds the file name of a numbered asset (kind and prefix given) in a shared text buffer and returns it.
   Both games. */
char *build_numbered_asset_name(s32 kind, s32 n, const char *prefix) {
    if (n < 100) {
        sprintf(gAssetFileName, D_00237F50, gAssetNamePrefixes[kind], prefix, n);
    } else {
        sprintf(gAssetFileName, D_00237F60, gAssetNamePrefixes[kind], prefix, n);
    }
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of a numbered asset with a sub-index; bit 15 of the number selects a variant.
   Both games. */
char *build_numbered_asset_name_sub(s32 kind, s32 n, s32 sub, const char *prefix) {
    if (n & 0x8000) {
        if ((n & ~0x8000) < 100) {
            sprintf(gAssetFileName, D_00237F50, gAssetNamePrefixes[kind], prefix, n & 0x7FFF);
        } else {
            sprintf(gAssetFileName, D_00237F60, gAssetNamePrefixes[kind], prefix, n & 0x7FFF);
        }
    } else if (n < 100) {
        sprintf(gAssetFileName, D_00237F78, gAssetNamePrefixes[kind], prefix, n, sub);
    } else {
        sprintf(gAssetFileName, D_00237F88, gAssetNamePrefixes[kind], prefix, n, sub);
    }
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of the room's texture list (ST\R%03d\R%03d%02d%02d).
   Both games. */
char *build_room_texture_file_name(s32 kind) {
    sprintf(gAssetFileName, D_00237FA0, gAssetNamePrefixes[kind], gOptions.scenario, gOptions.scenario,
            gOptions.room,
            gOptions.roomVariant);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name for a room and a 16-bit number split into its two bytes.
   Both games. */
char *build_room_asset_name(s32 room, u32 n, s32 kind) {
    sprintf(gAssetFileName, D_00237FC0, gAssetNamePrefixes[kind], room, room, (n >> 8) & 0xFF, n & 0xFF);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of asset n of the given kind in a shared text buffer and returns it.
   File 1 only. */
char *func_001D0880(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_00237FE0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of asset n of the given kind, with another format, in a shared text buffer and returns it.
   File 1 only. */
char *func_001D08F0(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_00237FF0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* The file name for texture id (kind 0) or model (kind 1); arg is the id's argument (low 16
   bits a number, high 16 bits a sub-number).
   File 1 only. */
#ifdef VERSION_F2
extern char D_00238008[], D_00238018[], D_00247300[], D_00247310[], D_00247318[], D_00247320[], D_00247330[], D_00247338[], D_00247348[];
extern char *D_0021F420[], *D_0021F710[], *D_0021F680[], *D_0021F9A0[];
extern char *D_00249570[1], *D_00249574[1], *D_00249578[1], *D_0024957C[1], *D_00249580[1], *D_00249584[1], *D_00249588[1], *D_0024958C[1];
extern char *D_00249590[1], *D_00249594[1], *D_00249598[1], *D_0024959C[1], *D_002495A0[1], *D_002495A4[1], *D_002495A8[1], *D_002495AC[1];
extern char *D_002495B0[1], *D_002495B4[1], *D_002495B8[1], *D_002495BC[1];
extern char *D_002495C0[1], *D_002495C4[1], *D_002495C8[1], *D_002495CC[1], *D_002495D0[1], *D_002495D4[1], *D_002495D8[1], *D_002495DC[1];
extern char *D_002495E0[1], *D_002495E4[1], *D_002495E8[1], *D_002495EC[1], *D_002495F0[1], *D_002495F4[1], *D_002495F8[1], *D_002495FC[1];
extern char *D_00249600[], *D_00249604[1], *D_00249608[1];
char *func_001D4060(s32 n, s32 kind);
char *func_001D40D0(s32 n, s32 kind);
#define D_0023A09C D_002495B8
#define D_0023A0C0 D_00249608
#define D_00238008 D_00238008
#define D_00238018 D_00238018
#define D_00238020 D_00247300
#define D_00238030 D_00247310
#define D_00238038 D_00247318
#define D_00238040 D_00247320
#define D_00238050 D_00247330
#define D_002187F0 D_0021F420
#define D_00218AB0 D_0021F710
#define D_00218A30 D_0021F680
#define D_00218D20 D_0021F9A0
#define D_00238058 D_00247338
#define D_00238068 D_00247348
#define func_001D0880 func_001D4060
#define func_001D08F0 func_001D40D0
#define D_0023A0A0 D_002495BC
#endif
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt) {
    u32 sub = (arg & 0xFFFF0000) >> 16;

    if (id >= 0x100 && id < 0xFF0) {
        if (kind == 0) {
            return D_0023A09C[arg & 0xFFFF];
        }
        return D_0023A0C0[arg & 0xFFFF];
    }
    if (id >= 0x1000 && id < 0x1100) {
        if (arg & 0x8000) {
            if (kind == 0) {
                return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238008);
            }
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238018);
        }
        if (kind == 0) {
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238020);
        }
        if (alt == 0) {
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238030);
        }
        return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238038);
    }
    if (id >= 0x1100 && id < 0x1200) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238040);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238050);
    }
    if (id >= 0x1200 && id < 0x1300) {
        if (kind == 0) {
            return D_002187F0[arg & 0xFFFF];
        }
        return D_00218AB0[arg & 0xFFFF];
    }
    if (id >= 0x1300 && id < 0x1400) {
        if (kind == 0) {
            return D_00218A30[arg & 0xFFFF];
        }
        return D_00218D20[arg & 0xFFFF];
    }
    if (id >= 0x1400 && id < 0x1600) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238008);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238018);
    }
    if (id >= 0x1600 && id < 0x1800) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238058);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238068);
    }
    if (id >= 0x1800 && id < 0x2000) {
        return build_room_texture_file_name(kind);
    }
    if (id >= 0x2100 && id < 0x2400) {
        return build_room_asset_name(sub, arg & 0xFFFF, kind);
    }
    if (id >= 0x2000 && id < 0x2100) {
        return func_001D0880(arg & 0xFFFF, kind);
    }
    if (id >= 0x2400 && id < 0x2500) {
        return func_001D08F0(arg & 0xFFFF, kind);
    }
    if (id >= 0x2A00 && id < 0x3000) {
#ifdef VERSION_F2
if (kind == 0) {
            switch (sub) {
            case 0:
                return D_002495B0[arg & 0xFFFF];
            case 1:
                return D_00249570[arg & 0xFFFF];
            case 2:
                return D_00249574[arg & 0xFFFF];
            case 6:
                return D_00249578[arg & 0xFFFF];
            case 10:
                return D_0024957C[arg & 0xFFFF];
            case 15:
                return D_00249580[arg & 0xFFFF];
            case 20:
                return D_00249584[arg & 0xFFFF];
            case 21:
                return D_00249588[arg & 0xFFFF];
            case 22:
                return D_0024958C[arg & 0xFFFF];
            case 23:
                return D_00249590[arg & 0xFFFF];
            case 24:
                return D_00249594[arg & 0xFFFF];
            case 26:
                return D_00249598[arg & 0xFFFF];
            case 27:
                return D_0024959C[arg & 0xFFFF];
            case 28:
                return D_002495A0[arg & 0xFFFF];
            case 29:
                return D_002495A4[arg & 0xFFFF];
            case 30:
                return D_002495A8[arg & 0xFFFF];
            case 35:
                return D_002495AC[arg & 0xFFFF];
            case 40:
                return D_002495B0[arg & 0xFFFF];
            case 41:
                return D_002495B4[arg & 0xFFFF];
            default:
                return D_00249594[arg & 0xFFFF];
            }
        }
        switch (sub) {
        case 0:
            return D_00249600[arg & 0xFFFF];
        case 1:
            return D_002495C0[arg & 0xFFFF];
        case 2:
            return D_002495C4[arg & 0xFFFF];
        case 6:
            return D_002495C8[arg & 0xFFFF];
        case 10:
            return D_002495CC[arg & 0xFFFF];
        case 15:
            return D_002495D0[arg & 0xFFFF];
        case 20:
            return D_002495D4[arg & 0xFFFF];
        case 21:
            return D_002495D8[arg & 0xFFFF];
        case 22:
            return D_002495DC[arg & 0xFFFF];
        case 23:
            return D_002495E0[arg & 0xFFFF];
        case 24:
            return D_002495E4[arg & 0xFFFF];
        case 26:
            return D_002495E8[arg & 0xFFFF];
        case 27:
            return D_002495EC[arg & 0xFFFF];
        case 28:
            return D_002495F0[arg & 0xFFFF];
        case 29:
            return D_002495F4[arg & 0xFFFF];
        case 30:
            return D_002495F8[arg & 0xFFFF];
        case 35:
            return D_002495FC[arg & 0xFFFF];
        case 40:
            return D_00249600[arg & 0xFFFF];
        case 41:
            return D_00249604[arg & 0xFFFF];
        default:
            return D_002495E4[arg & 0xFFFF];
        }
#else
if (kind == 0) {
            switch (sub) {
            case 0:
                return D_0023A080[arg & 0xFFFF];
            case 1:
                return D_0023A080[arg & 0xFFFF];
            case 2:
                return D_0023A084[arg & 0xFFFF];
            case 24:
                return D_0023A088[arg & 0xFFFF];
            case 26:
                return D_0023A08C[arg & 0xFFFF];
            case 28:
                return D_0023A090[arg & 0xFFFF];
            case 35:
                return D_0023A094[arg & 0xFFFF];
            case 41:
                return D_0023A098[arg & 0xFFFF];
            default:
                return D_0023A088[arg & 0xFFFF];
            }
        }
        switch (sub) {
        case 0:
            return D_0023A0A4[arg & 0xFFFF];
        case 1:
            return D_0023A0A4[arg & 0xFFFF];
        case 2:
            return D_0023A0A8[arg & 0xFFFF];
        case 24:
            return D_0023A0AC[arg & 0xFFFF];
        case 26:
            return D_0023A0B0[arg & 0xFFFF];
        case 28:
            return D_0023A0B4[arg & 0xFFFF];
        case 35:
            return D_0023A0B8[arg & 0xFFFF];
        case 41:
            return D_0023A0BC[arg & 0xFFFF];
        default:
            return D_0023A0AC[arg & 0xFFFF];
        }
#endif
    }
    if (id >= 0x3000 && id < 0x3100) {
        if (kind == 0) {
            return D_00320F50[arg & 0xFFFF];
        }
        return D_00320B50[arg & 0xFFFF];
    }
    if (id >= 0x2500 && id < 0x2510) {
        return D_0023A0A0[arg & 0xFFFF];
    }
    return NULL;
}

/* Movie textures: 0x40 for MOVIE64.TM2, 0x80 for MOVIE128.TM2, else -1.
   Both games. */
// src: PAL-SERVER 0x001CCB10 GUESS (confidence: high)
s32 classify_asset_extension(const char *path) {
    char name[0x100];

    strcpy(name, strrchr(path, '\\') + 1);
    strupr(name);
    if (strcmp(name, D_00238070) == 0) {
        return 0x40;
    }
    if (strcmp(name, D_00238080) == 0) {
        return 0x80;
    }
    return -1;
}

/* Loads the textures a list file names (one per line, from build_texture_file_name(id, arg)) as ids
   id, id + 1, ...; movie textures become placeholders.
   Both games. */
void load_texture_list_file(u32 arg, s32 id) {
    char dir[0x100];
    char path[0x100];
    char line[0x100];
    s32 size;
    s32 pos;
    char *s;
    char *list;
    char *q;
    s32 c;
    char *p;
    s32 movie;

    if (id == -1) {
        id = gAssetKeyBase;
        if (id == -1) {
            return;
        }
    }
    list = build_texture_file_name(id, arg, 0, 0);
    if (list != NULL && strlen(list) != 0) {
        strcpy(dir, list);
        strrchr(dir, '\\')[1] = 0;
        s = (char *)gTextureListBuffer;
        size = gfx_decode_image_dispatch(list, s, 1, 0);
        pos = 0;
        if (size != 0) {
            for (;;) {
                strcpy(path, dir);
                p = line;
                while ((c = *s) != '\n' && c != 0) {
                    pos++;
                    *p = c;
                    s++;
                    p++;
                    if (pos >= size) {
                        return;
                    }
                }
                *p = 0;
                s++;
                pos++;
                q = strrchr(line, '.');
                if (q == NULL) {
                    q = strrchr(line, ',');
                    if (q != NULL) {
                        *q = 0;
                    }
                } else {
                    *q = 0;
                }
                if (strlen(line) == 0) {
                    return;
                }
                q = strrchr(line, '/');
                if (q != NULL) {
                    strcat(path, q + 1);
                } else {
                    strcat(path, line);
                }
                strcat(path, D_00238090);
                movie = classify_asset_extension(path);
                if (movie < 0) {
                    load_texture_file_by_id(path, id, 1);
                } else {
                    rescache_alloc_load_type4(0xFF0, movie, movie);
                }
                id++;
            }
        }
    }
}

/* The room's textures (only with loose files; the release has them in its models).
   Both games. */
void load_effect_texture_list(void) {
    if (gOptions.useArchives == 0) {
        load_texture_list_file(gOptions.scenario, 0x2000);
    }
}

/* Loads the current scenario's texture list under key 0x2400 when no skip flag is set.
   Both games. */
void load_effect_texture_list_2(void) {
    if (D_003065A7[0] == 0) {
        load_texture_list_file(gOptionsScenario[0], 0x2400);
    }
}

/* Loads texture list 0 under key 0x2500.
   Both games. */
void load_default_texture_list_at_key_2500(void) {
    load_texture_list_file(0, 0x2500);
}

/* Loads texture list n under key 0x3000 plus n times 8 when no skip flag is set.
   Both games. */
void load_cutscene_texture_list_key_3000(u8 n) {
    if (D_003065A7[0] == 0) {
        load_texture_list_file(n, n * 8 + 0x3000);
    }
}

/* Registers the TIM2 picture at tim as texture id (-1: the current base), or adds a reference
   when it is loaded.
   Both games. */
s32 register_texture_bytes(u32 tim, s32 id) {
    TexSlot *t;

    if (id == -1) {
        id = gAssetKeyBase;
        if (id == -1) {
            return 0;
        }
    }
    if ((t = rescache_find_by_id_incref(id)) != NULL) {
        return t->tex;
    }
    t = rescache_alloc_load_variantA(id, tim);
    return t->tex;
}

/* Returns the base key that new assets are registered under.
   Both games. */
s32 get_current_asset_registry_key(void) {
    return gAssetKeyBase;
}

#ifndef VERSION_F2
extern char D_00236620[];
extern char D_00236640[];
extern char D_00236660[];
extern char D_00236680[];
extern char D_002366A0[];
extern char D_002366C0[];
extern char D_002366E0[];
extern char D_00236700[];
extern char D_00236720[];
extern char D_00237E30[];
extern char D_00237E50[];
extern char D_00237E70[];
extern char D_00237E90[];
extern char D_00237EB0[];
extern char D_00237ED0[];
extern char D_00237EF0[];
extern char D_00237F10[];
extern char D_00237F28[];
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char *D_0021F420[149] = {
    "DATA\\ROM\\TEX\\EM\\E00\\E00_00.TEX", "DATA\\ROM\\TEX\\EM\\E00\\E00_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_00.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_03.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_07.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_08.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_09.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_10.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_11.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_12.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_13.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_14.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_15.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_16.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_17.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_18.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_19.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_20.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_21.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_22.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_23.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_24.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_25.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_26.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_27.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_28.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_29.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_30.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_31.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_32.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_33.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_34.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_35.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_36.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_37.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_38.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_39.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_40.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_41.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_42.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_43.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_44.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_45.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_46.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_47.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_48.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_49.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_50.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_51.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_52.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_53.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_54.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_55.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_56.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_57.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_58.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_59.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_60.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N200.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N201.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N202.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N203.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N204.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N205.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N206.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N207.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N29.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N16.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N35.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E02\\E02_01.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_02.TEX",
    "DATA\\ROM\\TEX\\EM\\E02\\E02_03.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E03\\E03_00.TEX", "DATA\\ROM\\TEX\\EM\\E04\\E04_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E05\\E05_00.TEX", "DATA\\ROM\\TEX\\EM\\E06\\E06_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E07\\E07_00.TEX", "DATA\\ROM\\TEX\\EM\\E08\\E08_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E09\\E09_00.TEX", "DATA\\ROM\\TEX\\EM\\E10\\E10_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E11\\E11_00.TEX", "DATA\\ROM\\TEX\\EM\\E12\\E12_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E13\\E13_00.TEX", "DATA\\ROM\\TEX\\EM\\E14\\E14_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E16\\E16_00.TEX", "DATA\\ROM\\TEX\\EM\\E16\\E16_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E17\\E17_00.TEX", "DATA\\ROM\\TEX\\EM\\E17\\E17_10.TEX",
    "DATA\\ROM\\TEX\\EM\\E18\\E18_00.TEX", "DATA\\ROM\\TEX\\EM\\E18\\E18_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E19\\E19_00.TEX", "DATA\\ROM\\TEX\\EM\\E20\\E20_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E21\\E21_00.TEX", "DATA\\ROM\\TEX\\EM\\E22\\E22_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E22\\E22_01.TEX", "DATA\\ROM\\TEX\\EM\\E23\\E23_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E25\\E25_00.TEX", "DATA\\ROM\\TEX\\EM\\E26\\E26_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_00.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_02.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_03.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_04.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_05.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_06.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_07.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_08.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_09.TEX",
    "DATA\\ROM\\TEX\\EM\\E28\\E28_00.TEX", "DATA\\ROM\\TEX\\EM\\E29\\E29_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E29\\E29_01.TEX", "DATA\\ROM\\TEX\\EM\\E31\\E31_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E32\\E32_00.TEX", "DATA\\ROM\\TEX\\EM\\E33\\E33_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E33\\E33_01.TEX", "DATA\\ROM\\TEX\\EM\\E34\\E34_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E35\\E35_00.TEX", "DATA\\ROM\\TEX\\EM\\E36\\E36_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E36\\E36_01.TEX", "DATA\\ROM\\TEX\\EM\\E38\\E38_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E39\\E39_00.TEX", "DATA\\ROM\\TEX\\EM\\E40\\E40_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E41\\E41_00.TEX", "DATA\\ROM\\TEX\\EM\\E41\\E41_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E41\\E41_02.TEX", "DATA\\ROM\\TEX\\EM\\E41\\E41_03.TEX",
    "DATA\\ROM\\TEX\\EM\\E43\\E43_00.TEX", "DATA\\ROM\\TEX\\EM\\E43\\E43_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E44\\E44_00.TEX", "DATA\\ROM\\TEX\\EM\\E45\\E45_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E46\\E46_00.TEX", "DATA\\ROM\\TEX\\EM\\E47\\E47_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E48\\E48_00.TEX", "DATA\\ROM\\TEX\\EM\\E49\\E49_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E50\\E50_00.TEX", "DATA\\ROM\\TEX\\EM\\E53\\E53_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E54\\E54_00.TEX", "DATA\\ROM\\TEX\\EM\\E55\\E55_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E56\\E56_00.TEX", "DATA\\ROM\\TEX\\EM\\E58\\E58_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E58\\E58_01.TEX", "DATA\\ROM\\TEX\\EM\\E59\\E59_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E61\\E61_00.TEX", "DATA\\ROM\\TEX\\EM\\E61\\E61_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E65\\E65_00.TEX",
};

char *D_0021F680[34] = {
    "DATA\\ROM\\TEX\\EM\\HE00\\HE00_00.TEX", "DATA\\ROM\\TEX\\EM\\HE00\\HE00_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_00.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_03.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_04.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_06.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_07.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_08.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_09.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_10.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_11.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_12.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_13.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_14.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_15.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_17.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_24.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_56.TEX", "DATA\\ROM\\TEX\\EM\\HE02\\HE02_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE02\\HE02_02.TEX", "DATA\\ROM\\TEX\\EM\\HE02\\HE02_03.TEX",
    "DATA\\ROM\\TEX\\EM\\HE03\\HE03_00.TEX", "DATA\\ROM\\TEX\\EM\\HE06\\HE06_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE07\\HE07_00.TEX", "DATA\\ROM\\TEX\\EM\\HE09\\HE09_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE18\\HE18_00.TEX", "DATA\\ROM\\TEX\\EM\\HE22\\HE22_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE23\\HE23_00.TEX", "DATA\\ROM\\TEX\\EM\\HE29\\HE29_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE36\\HE36_00.TEX", "DATA\\ROM\\TEX\\EM\\HE41\\HE41_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE41\\HE41_01.TEX", "DATA\\ROM\\TEX\\EM\\HE43\\HE43_01.TEX",
};

char *D_0021F710[163] = {
    "DATA\\ROM\\MODEL\\EM\\E00_00", "DATA\\ROM\\MODEL\\EM\\E00_01",
    "DATA\\ROM\\MODEL\\EM\\E01_00", "DATA\\ROM\\MODEL\\EM\\E01_01",
    "DATA\\ROM\\MODEL\\EM\\E01_03", "DATA\\ROM\\MODEL\\EM\\E01_04",
    "DATA\\ROM\\MODEL\\EM\\E01_07", "DATA\\ROM\\MODEL\\EM\\E01_08",
    "DATA\\ROM\\MODEL\\EM\\E01_09", "DATA\\ROM\\MODEL\\EM\\E01_10",
    "DATA\\ROM\\MODEL\\EM\\E01_11", "DATA\\ROM\\MODEL\\EM\\E01_12",
    "DATA\\ROM\\MODEL\\EM\\E01_13", "DATA\\ROM\\MODEL\\EM\\E01_14",
    "DATA\\ROM\\MODEL\\EM\\E01_15", "DATA\\ROM\\MODEL\\EM\\E01_16",
    "DATA\\ROM\\MODEL\\EM\\E01_17", "DATA\\ROM\\MODEL\\EM\\E01_18",
    "DATA\\ROM\\MODEL\\EM\\E01_19", "DATA\\ROM\\MODEL\\EM\\E01_20",
    "DATA\\ROM\\MODEL\\EM\\E01_21", "DATA\\ROM\\MODEL\\EM\\E01_22",
    "DATA\\ROM\\MODEL\\EM\\E01_23", "DATA\\ROM\\MODEL\\EM\\E01_24",
    "DATA\\ROM\\MODEL\\EM\\E01_25", "DATA\\ROM\\MODEL\\EM\\E01_26",
    "DATA\\ROM\\MODEL\\EM\\E01_27", "DATA\\ROM\\MODEL\\EM\\E01_28",
    "DATA\\ROM\\MODEL\\EM\\E01_29", "DATA\\ROM\\MODEL\\EM\\E01_30",
    "DATA\\ROM\\MODEL\\EM\\E01_31", "DATA\\ROM\\MODEL\\EM\\E01_32",
    "DATA\\ROM\\MODEL\\EM\\E01_33", "DATA\\ROM\\MODEL\\EM\\E01_34",
    "DATA\\ROM\\MODEL\\EM\\E01_35", "DATA\\ROM\\MODEL\\EM\\E01_36",
    "DATA\\ROM\\MODEL\\EM\\E01_37", "DATA\\ROM\\MODEL\\EM\\E01_38",
    "DATA\\ROM\\MODEL\\EM\\E01_39", "DATA\\ROM\\MODEL\\EM\\E01_40",
    "DATA\\ROM\\MODEL\\EM\\E01_41", "DATA\\ROM\\MODEL\\EM\\E01_42",
    "DATA\\ROM\\MODEL\\EM\\E01_43", "DATA\\ROM\\MODEL\\EM\\E01_44",
    "DATA\\ROM\\MODEL\\EM\\E01_45", "DATA\\ROM\\MODEL\\EM\\E01_46",
    "DATA\\ROM\\MODEL\\EM\\E01_47", "DATA\\ROM\\MODEL\\EM\\E01_48",
    "DATA\\ROM\\MODEL\\EM\\E01_49", "DATA\\ROM\\MODEL\\EM\\E01_50",
    "DATA\\ROM\\MODEL\\EM\\E01_51", "DATA\\ROM\\MODEL\\EM\\E01_52",
    "DATA\\ROM\\MODEL\\EM\\E01_53", "DATA\\ROM\\MODEL\\EM\\E01_54",
    "DATA\\ROM\\MODEL\\EM\\E01_55", "DATA\\ROM\\MODEL\\EM\\E01_56",
    "DATA\\ROM\\MODEL\\EM\\E01_57", "DATA\\ROM\\MODEL\\EM\\E01_58",
    "DATA\\ROM\\MODEL\\EM\\E01_59", "DATA\\ROM\\MODEL\\EM\\E01_60",
    "DATA\\ROM\\MODEL\\NPC\\N200", "DATA\\ROM\\MODEL\\NPC\\N201",
    "DATA\\ROM\\MODEL\\NPC\\N202", "DATA\\ROM\\MODEL\\NPC\\N203",
    "DATA\\ROM\\MODEL\\NPC\\N204", "DATA\\ROM\\MODEL\\NPC\\N205",
    "DATA\\ROM\\MODEL\\NPC\\N206", "DATA\\ROM\\MODEL\\NPC\\N207",
    "DATA\\ROM\\MODEL\\NPC\\N29", "DATA\\ROM\\MODEL\\NPC\\N16",
    "DATA\\ROM\\MODEL\\NPC\\N35", "DATA\\ROM\\MODEL\\EM\\E02_00",
    "DATA\\ROM\\MODEL\\EM\\E02_01", "DATA\\ROM\\MODEL\\EM\\E02_02",
    "DATA\\ROM\\MODEL\\EM\\E02_03", "DATA\\ROM\\MODEL\\EM\\E02_04",
    "DATA\\ROM\\MODEL\\EM\\E03_00", "DATA\\ROM\\MODEL\\EM\\E03_01",
    "DATA\\ROM\\MODEL\\EM\\E04_00", "DATA\\ROM\\MODEL\\EM\\E05_00",
    "DATA\\ROM\\MODEL\\EM\\E06_00", "DATA\\ROM\\MODEL\\EM\\E07_00",
    "DATA\\ROM\\MODEL\\EM\\E08_00", "DATA\\ROM\\MODEL\\EM\\E09_00",
    "DATA\\ROM\\MODEL\\EM\\E10_00", "DATA\\ROM\\MODEL\\EM\\E11_00",
    "DATA\\ROM\\MODEL\\EM\\E12_00", "DATA\\ROM\\MODEL\\EM\\E13_00",
    "DATA\\ROM\\MODEL\\EM\\E14_00", "DATA\\ROM\\MODEL\\EM\\E15_00",
    "DATA\\ROM\\MODEL\\EM\\E16_00", "DATA\\ROM\\MODEL\\EM\\E16_01",
    "DATA\\ROM\\MODEL\\EM\\E17_00", "DATA\\ROM\\MODEL\\EM\\E17_01",
    "DATA\\ROM\\MODEL\\EM\\E17_10", "DATA\\ROM\\MODEL\\EM\\E18_00",
    "DATA\\ROM\\MODEL\\EM\\E18_01", "DATA\\ROM\\MODEL\\EM\\E19_00",
    "DATA\\ROM\\MODEL\\EM\\E20_00", "DATA\\ROM\\MODEL\\EM\\E21_00",
    "DATA\\ROM\\MODEL\\EM\\E22_00", "DATA\\ROM\\MODEL\\EM\\E22_01",
    "DATA\\ROM\\MODEL\\EM\\E22_02", "DATA\\ROM\\MODEL\\EM\\E23_00",
    "DATA\\ROM\\MODEL\\EM\\E24_00", "DATA\\ROM\\MODEL\\EM\\E25_00",
    "DATA\\ROM\\MODEL\\EM\\E26_00", "DATA\\ROM\\MODEL\\EM\\E27_00",
    "DATA\\ROM\\MODEL\\EM\\E27_01", "DATA\\ROM\\MODEL\\EM\\E27_02",
    "DATA\\ROM\\MODEL\\EM\\E27_03", "DATA\\ROM\\MODEL\\EM\\E27_04",
    "DATA\\ROM\\MODEL\\EM\\E27_05", "DATA\\ROM\\MODEL\\EM\\E27_06",
    "DATA\\ROM\\MODEL\\EM\\E27_07", "DATA\\ROM\\MODEL\\EM\\E27_08",
    "DATA\\ROM\\MODEL\\EM\\E27_09", "DATA\\ROM\\MODEL\\EM\\E28_00",
    "DATA\\ROM\\MODEL\\EM\\E29_00", "DATA\\ROM\\MODEL\\EM\\E29_01",
    "DATA\\ROM\\MODEL\\EM\\E29_02", "DATA\\ROM\\MODEL\\EM\\E31_00",
    "DATA\\ROM\\MODEL\\EM\\E32_00", "DATA\\ROM\\MODEL\\EM\\E33_00",
    "DATA\\ROM\\MODEL\\EM\\E33_01", "DATA\\ROM\\MODEL\\EM\\E34_00",
    "DATA\\ROM\\MODEL\\EM\\E35_00", "DATA\\ROM\\MODEL\\EM\\E36_00",
    "DATA\\ROM\\MODEL\\EM\\E36_01", "DATA\\ROM\\MODEL\\EM\\E37_00",
    "DATA\\ROM\\MODEL\\EM\\E37_01", "DATA\\ROM\\MODEL\\EM\\E38_00",
    "DATA\\ROM\\MODEL\\EM\\E39_00", "DATA\\ROM\\MODEL\\EM\\E40_00",
    "DATA\\ROM\\MODEL\\EM\\E41_00", "DATA\\ROM\\MODEL\\EM\\E41_01",
    "DATA\\ROM\\MODEL\\EM\\E41_02", "DATA\\ROM\\MODEL\\EM\\E41_03",
    "DATA\\ROM\\MODEL\\EM\\E42_00", "DATA\\ROM\\MODEL\\EM\\E43_00",
    "DATA\\ROM\\MODEL\\EM\\E43_01", "DATA\\ROM\\MODEL\\EM\\E44_00",
    "DATA\\ROM\\MODEL\\EM\\E45_00", "DATA\\ROM\\MODEL\\EM\\E46_00",
    "DATA\\ROM\\MODEL\\EM\\E46_01", "DATA\\ROM\\MODEL\\EM\\E46_02",
    "DATA\\ROM\\MODEL\\EM\\E47_00", "DATA\\ROM\\MODEL\\EM\\E47_01",
    "DATA\\ROM\\MODEL\\EM\\E48_00", "DATA\\ROM\\MODEL\\EM\\E49_00",
    "DATA\\ROM\\MODEL\\EM\\E50_00", "DATA\\ROM\\MODEL\\EM\\E53_00",
    "DATA\\ROM\\MODEL\\EM\\E54_00", "DATA\\ROM\\MODEL\\EM\\E55_00",
    "DATA\\ROM\\MODEL\\EM\\E56_00", "DATA\\ROM\\MODEL\\EM\\E58_00",
    "DATA\\ROM\\MODEL\\EM\\E58_01", "DATA\\ROM\\MODEL\\EM\\E59_00",
    "DATA\\ROM\\MODEL\\EM\\E61_00", "DATA\\ROM\\MODEL\\EM\\E61_01",
    "DATA\\ROM\\MODEL\\EM\\E62_00", "DATA\\ROM\\MODEL\\EM\\E63_00",
    "DATA\\ROM\\MODEL\\EM\\E65_00",
};

char *D_0021F9A0[34] = {
    "DATA\\ROM\\MODEL\\EM\\HE00_00", "DATA\\ROM\\MODEL\\EM\\HE00_01",
    "DATA\\ROM\\MODEL\\EM\\HE01_00", "DATA\\ROM\\MODEL\\EM\\HE01_01",
    "DATA\\ROM\\MODEL\\EM\\HE01_03", "DATA\\ROM\\MODEL\\EM\\HE01_04",
    "DATA\\ROM\\MODEL\\EM\\HE01_06", "DATA\\ROM\\MODEL\\EM\\HE01_07",
    "DATA\\ROM\\MODEL\\EM\\HE01_08", "DATA\\ROM\\MODEL\\EM\\HE01_09",
    "DATA\\ROM\\MODEL\\EM\\HE01_10", "DATA\\ROM\\MODEL\\EM\\HE01_11",
    "DATA\\ROM\\MODEL\\EM\\HE01_12", "DATA\\ROM\\MODEL\\EM\\HE01_13",
    "DATA\\ROM\\MODEL\\EM\\HE01_14", "DATA\\ROM\\MODEL\\EM\\HE01_15",
    "DATA\\ROM\\MODEL\\EM\\HE01_17", "DATA\\ROM\\MODEL\\EM\\HE01_24",
    "DATA\\ROM\\MODEL\\EM\\HE01_56", "DATA\\ROM\\MODEL\\EM\\HE02_01",
    "DATA\\ROM\\MODEL\\EM\\HE02_02", "DATA\\ROM\\MODEL\\EM\\HE02_03",
    "DATA\\ROM\\MODEL\\EM\\HE03_00", "DATA\\ROM\\MODEL\\EM\\HE06_00",
    "DATA\\ROM\\MODEL\\EM\\HE07_00", "DATA\\ROM\\MODEL\\EM\\HE09_00",
    "DATA\\ROM\\MODEL\\EM\\HE18_00", "DATA\\ROM\\MODEL\\EM\\HE22_00",
    "DATA\\ROM\\MODEL\\EM\\HE23_00", "DATA\\ROM\\MODEL\\EM\\HE29_00",
    "DATA\\ROM\\MODEL\\EM\\HE36_00", "DATA\\ROM\\MODEL\\EM\\HE41_00",
    "DATA\\ROM\\MODEL\\EM\\HE41_01", "DATA\\ROM\\MODEL\\EM\\HE43_01",
};
#else
char D_00237F40[16] = "DATA\\ROM\\MODEL\\";

char kTexSuffix[8] = ".TEX";

char D_00237FE0[16] = "\045\163\105\106\106\105\103\124\134\145\146\045\060\062\144";

char D_00237FF0[24] = "\045\163\105\106\106\105\103\124\134\144\145\146\045\060\062\144";
#endif

char D_00238008[] = "NPC\\LOW\\N";

char D_00238018[8] = "NPC\\N";

#ifdef VERSION_F2
char D_00247300[16] = "PL\\LOW\\P";

char D_00247310[8] = "PL\\P";

char D_00247318[8] = "PL\\EP";

char D_00247320[16] = "PL\\HIGH\\HP";

char D_00247330[8] = "PL\\HP";

char D_00247338[] = "NPC\\HIGH\\HN";

char D_00247348[8] = "NPC\\HN";
#else
char D_00238020[16] = "\120\114\134\114\117\127\134\120";

char D_00238030[16] =
    "PL\\P\0\0\0\0"
    "PL\\EP";

char D_00238040[16] = "\120\114\134\110\111\107\110\134\110\120";

char D_00238050[32] =
    "PL\\HP\0\0\0"
    "NPC\\HIGH\\HN\0\0\0\0\0"
    "NPC\\HN";

char *D_0023A080[1] = {
    D_00236620,
};

char *D_0023A084[1] = {
    D_00236640,
};

char *D_0023A088[1] = {
    D_00236660,
};

char *D_0023A08C[1] = {
    D_00236680,
};

char *D_0023A090[1] = {
    D_002366A0,
};

char *D_0023A094[1] = {
    D_002366C0,
};

char *D_0023A098[1] = {
    D_002366E0,
};

char *D_0023A09C[1] = {
    D_00236700,
};

char *D_0023A0A0[1] = {
    D_00236720,
};

char *D_0023A0A4[1] = {
    D_00237E30,
};

char *D_0023A0A8[1] = {
    D_00237E50,
};

char *D_0023A0AC[1] = {
    D_00237E70,
};

char *D_0023A0B0[1] = {
    D_00237E90,
};

char *D_0023A0B4[1] = {
    D_00237EB0,
};

char *D_0023A0B8[1] = {
    D_00237ED0,
};

char *D_0023A0BC[1] = {
    D_00237EF0,
};

char *D_0023A0C0[1] = {
    D_00237F10,
};

char *gAssetNamePrefixes[2] = {
    D_00237F28, (char *)D_00237F40,
};
#endif

#ifdef VERSION_F2
extern char D_00247208[];
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char D_00247220[16] = "DATA\\ROM\\MODEL\\";

char kTexSuffix[8] = ".TEX";

char *gAssetNamePrefixes[2] = {
    D_00247208, (char *)D_00247220,
};
#endif

#ifdef VERSION_F2

char *f2_D_00249570[1] = {
    D_00236620,
};

char *D_00249574[1] = {
    D_00236640,
};

char *D_00249578[1] = {
    D_002454C0,
};

char *D_0024957C[1] = {
    D_002454E0,
};

char *D_00249580[1] = {
    D_00245500,
};

char *D_00249584[1] = {
    D_00245520,
};

char *D_00249588[1] = {
    D_00245540,
};

char *D_0024958C[1] = {
    D_00245560,
};

char *D_00249590[1] = {
    D_00245580,
};

char *D_00249594[1] = {
    D_00236660,
};

char *D_00249598[1] = {
    D_00236680,
};

char *D_0024959C[1] = {
    D_002455E0,
};

char *D_002495A0[1] = {
    D_002366A0,
};

char *D_002495A4[1] = {
    D_00245620,
};

char *D_002495A8[1] = {
    D_00245640,
};

char *D_002495AC[1] = {
    D_002366C0,
};

char *D_002495B0[1] = {
    D_00245680,
};

char *D_002495B4[1] = {
    D_002366E0,
};

char *D_002495B8[1] = {
    D_00236700,
};

char *D_002495BC[1] = {
    D_00236720,
};

char *D_002495C0[1] = {
    D_00237E30,
};

char *D_002495C4[1] = {
    D_00237E50,
};

char *D_002495C8[1] = {
    D_00246FF0,
};

char *D_002495CC[1] = {
    D_00247010,
};

char *D_002495D0[1] = {
    D_00247030,
};

char *D_002495D4[1] = {
    D_00247050,
};

char *D_002495D8[1] = {
    D_00247070,
};

char *D_002495DC[1] = {
    D_00247090,
};

char *D_002495E0[1] = {
    D_002470B0,
};

char *D_002495E4[1] = {
    D_00237E70,
};

char *D_002495E8[1] = {
    D_00237E90,
};

char *D_002495EC[1] = {
    D_00247110,
};

char *D_002495F0[1] = {
    D_00237EB0,
};

char *D_002495F4[1] = {
    D_00247150,
};

char *D_002495F8[1] = {
    D_00247170,
};

char *D_002495FC[1] = {
    D_00237ED0,
};
#endif
