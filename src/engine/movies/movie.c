/* BOTH GAMES | engine > movies > movie.c */
#include "common.h"
#include "options.h"
#include "sce.h"
#include "ps2mem.h"
#include "libgraph.h"
#include "libdma.h"
#include "cri.h"
#include "game.h"

/* SUBMAIN.BIN: the game's movie player on CRI Sofdec. Movies come from the AFS archives; each
   decoded frame (RGBA, 16x16 macroblocks one after another) is uploaded to GS memory and drawn
   as a sprite. */

/* The player */
typedef struct {
    MwPly *ply;             /* 0x00 */
    MwsfdCrePrm cprm;       /* 0x04 */
    MwsfdFrmObj frm;        /* 0x34: the last frame shown */
    u8 stat;                /* 0x80 */
    u8 unk81[0xB];
    s16 width;              /* 0x8C */
    s16 height;             /* 0x8E */
    u8 unk90;
    s8 unk91;               /* 0x91 */
    u8 unk92[4];
    u16 errFrames;          /* 0x96: frames in state 1 */
} Movie;

/* Its memory: Sofdec's work area, then the GS packets */
typedef struct {
    u32 work;               /* 0x00: Sofdec's work area (64-byte aligned) */
    u32 workSize;           /* 0x04 */
    s16 width;              /* 0x08 */
    s16 height;             /* 0x0A */
    u32 *upload;            /* 0x0C: upload packet (and the end of the work area) */
    u128 *sprite[2];        /* 0x10: two sprite packets, used in turn */
    u32 vram;               /* 0x18: GS block address of the picture */
    s32 which;              /* 0x1C */
    u32 *blocks;            /* 0x20: the upload packet's per-macroblock part */
    s32 packetSize;         /* 0x24 */
} MovieMem;

extern Movie gMovieWork;
extern Movie *gMovie;
extern s32 D_0023BC74;
extern s32 D_0023BD18;      /* picture width */
extern s32 gMovieHeight;      /* picture height */
extern s32 D_0023BD20;      /* frame number (for the debug display) */
extern u32 D_0023BD24;      /* the frame being shown */
extern MovieMem *gMovieMem;
extern s32 D_0023A148;
extern s8 gMovieFileName[];
extern s8 D_0048BF88[];
extern u8 D_0048BF9B[];
extern s8 D_0048BF9C[];
extern struct { u8 used, id; } D_0035C810[0x14];

/* Options */
extern u8 D_003065A5[];     /* run update_movie every frame */
extern u8 gOptionsMovieKind[];     /* movie kind: 0 none, 1/2 full screen, 3 small */
extern u8 D_003065CD[];     /* English titles */
extern u8 D_003065CF[];     /* the movie is preparing */
extern u8 D_003065D5[];     /* GS memory for movies: 0 none, 1 small, 2 a movie's */
extern u16 D_003065E6[];    /* its GS address */
extern s32 D_003065E8[];    /* its size */
extern u32 gOptionsWorkMemory[];
extern u32 D_0030662C[];

/* SysWork */
extern s32 D_00281DBC[];    /* width */
extern s32 D_00281DC0[];    /* display height */
extern void *D_0028217C[];  /* the GIF DMA channel */

s32 lookup_sound_archive_name(const char *name);
s32 disabled_feature_query_zero(s32 slot);
void Frame_RunSystemFrames(s32 a);
u32 Vram_AllocBlock(u32 size);
void release_vram_block(u32 addr);
s32 flPS2psAddQueue(u32 *pkt);
s32 flPS2DmaWait(void);
void draw_debug_text_colored(s32 a, s32 line, s32 color, const char *s);

#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
extern s32 gMovieSpeedUp;       /* 1: the movie plays faster, for a 60 Hz picture on the PAL disc */
void set_movie_speed_up(s32 on);
#define MOVIE_SPEED_UP(on) set_movie_speed_up(on);
#else
#define MOVIE_SPEED_UP(on)
#endif
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
extern u8 gOptionsPictureRate[];    /* 1: the player chose the 60 Hz picture */
s32 mwPlySetSpeed(MwPly *ply, s32 speed);   /* in thousandths */
#endif
#ifdef VERSION_F2_PAL
void func_00197A90(void);
#endif
#ifdef VERSION_F1_PAL
extern u8 gOptionsLanguage[];
extern char *D_00206A50[];          /* per language, the letters its movie file names end with */
extern u8 D_0032DACF[];
extern s32 D_006F8FE8;
extern s32 D_00257F30;
s32 is_overlay_loaded(s32 a, s32 b);
#endif

void func_003479A0(void);
void func_003478F0(void);
void alloc_movie_gs_memory(s32 w, s32 h);
void release_movie_gs_memory(void);
u32 *build_movie_upload_packet(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h);
void point_movie_upload_at_frame(u32 *p, u32 src, s32 w, s32 h);
u32 *build_movie_sprite_packet(u32 *p, s32 x, s32 y, s32 z, s32 w, s32 h);
void rebuild_movie_packets(void);
void upload_and_draw_movie_frame(u32 frame, s32 w, s32 h, s32 justDraw);
void draw_movie_frame(u32 frame, s32 w, s32 h);
void redraw_movie_frame(u32 frame, s32 w, s32 h);
void setup_movie_player_memory(s16 w, s16 h);
void create_movie_player(s16 w, s16 h);
void Movie_StopPlayback(void);
void Movie_Destroy(void);

#ifdef VERSION_F2
char D_0035BA70[16] = "r400000.sfd";

char D_0035BA80[16] = "r060103_EX.sfd";

char D_0035BAF8[16] = "DROP FRM = %d";

char D_0035BB08[16] = "SKIP DEC = %d";

char D_0035BB18[16] = "SKIP DISP= %d";

char D_0035BB28[16] = "SKIP EMPB= %d";

char D_0035BB38[16] = "NO SUPPLY= %d";

char D_0035BB48[16] = "PS2select.sfd";
#else
char D_0035BA98[] = "STOP   ";

char D_0035BA50[16] = "PS2continue.sfd";

char D_0035BA60[16] = "%02d_%d_%d";

char D_0035BA70[16] = "PS2opening.sfd";

char D_0035BA80[24] = "PS2opening_Evl.sfd";

char D_0035BAC0[16] = "TIME = %d";

char D_0035BAD0[16] = "FRM  = %d";

char D_0035BAE0[16] = "STAT = %s";

char D_0035BAF0[176] =
    "%s (%d)\0"
    "DROP FRM = %d\0\0\0"
    "SKIP DEC = %d\0\0\0"
    "SKIP DISP= %d\0\0\0"
    "SKIP EMPB= %d\0\0\0"
    "NO SUPPLY= %d\0\0\0"
    "PS2select.sfd\0\0\0"
    "PS2ending.sfd\0\0\0"
    "PS2end2.sfd\0\0\0\0\0"
    "PS2youdead.sfd\0\0"
    "demo\\Died.adx";

char D_0035BBA0[32] = "demo/continue.adx";

char D_0035BBC0[32] = "PS2title1_jpn.sfd";

char D_0035BBE0[32] = "PS2title2_jpn.sfd";

char D_0035BC00[32] = "PS2title1_eng.sfd";

char D_0035BC20[24] = "PS2title2_eng.sfd";
#endif

#ifdef VERSION_F2
u32 D_00358EA0[20] = {
    0, 0, 0, 0, 0, 4, 8, 0, 255, 8, 8, 255, 8, 16, 255, 8, 24, 255, 0, 0,
};
#else
u32 D_00358EA0[18] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000004U, 0x00000008U, 0x00000000U,
    0x000000FFU, 0x00000008U, 0x00000008U, 0x000000FFU, 0x00000008U, 0x00000010U, 0x000000FFU, 0x00000008U,
    0x00000018U, 0x000000FFU,
};
#endif

/* Empties the 20 movie slots: each unused and numbered by its place.
   Both games. */
void func_003479A0(void) {
    s32 i;

    for (i = 0; i < 20; i++) {
        D_0035C810[i].used = 0;
        D_0035C810[i].id = i;
    }
}

/* Frees the screen-sized video memory block that movie frames and shadow drawing share.
   Both games. */
void Movie_FreeGsMemory(void) {
    if (D_003065D5[0] != 0) {
        release_vram_block(D_003065E6[0]);
        D_003065D5[0] = 0;
        D_003065E6[0] = 0;
        D_003065E8[0] = 0;
    }
}

#ifdef VERSION_F2
extern s32 D_0024B004;      /* File 2: cleared whenever the picture's memory is asked for */
#endif

/* GS memory for a full-width 448-line picture.
   Both games. */
#ifdef VERSION_F2_PAL
extern s32 pal_movie_D_00281DBC[];
#define D_00281DBC pal_movie_D_00281DBC
#endif
void func_003478F0(void) {
#ifdef VERSION_F2   /* File 2 also clears D_0024B004 and runs func_003479A0 when the memory is already there */
    if (D_003065D5[0] != 0) {
        D_0024B004 = 0;
        func_003479A0();
    } else {
        D_003065E8[0] = D_00281DBC[0] * 0x380;
        D_003065E6[0] = Vram_AllocBlock(D_003065E8[0]);
        D_0024B004 = 0;
        D_003065D5[0] = 1;
        func_003479A0();
    }
#else
    if (D_003065D5[0] == 0) {
        D_003065E8[0] = D_00281DBC[0] * 0x380;
        D_003065E6[0] = Vram_AllocBlock(D_003065E8[0]);
        D_003065D5[0] = 1;
        func_003479A0();
    }
#endif
}
#ifdef VERSION_F2_PAL
#undef D_00281DBC
#endif

s32 flPS2DeleteAllVramList(void);

/* Vram_DeleteAllTextures: graphics memory delete all textures.
   Drops the textures cached in GS memory.
   File 1, and PAL File 2. */
void Vram_DeleteAllTextures(void) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    flPS2DmaWait();
    Frame_RunSystemFrames(1);
#endif
    flPS2DeleteAllVramList();
}

/* GS memory for a w x h movie.
   Both games. */
void alloc_movie_gs_memory(s32 w, s32 h) {
#ifdef VERSION_F2
    s32 rows;

#endif
    if (disabled_feature_query_zero(0xE) == 0) {
#if !defined(VERSION_F1_PAL) && !defined(VERSION_F2_PAL)
        Frame_RunSystemFrames(3);
#endif
#ifdef VERSION_F1_US_200
        flPS2DmaWait();
#endif
        if (D_003065D5[0] != 0) {
            release_vram_block(D_003065E6[0]);
            D_003065D5[0] = 0;
            D_003065E6[0] = 0;
            D_003065E8[0] = 0;
        }
#ifdef VERSION_F2
        /* File 2 rounds the height up to whole 32-line GS pages. */
        rows = h;
        if (h % 32 != 0) {
            rows = (h / 32 + 1) * 32;
        }
        D_003065E8[0] = w * rows * 4;
#else
        D_003065E8[0] = w * h * 4;
#endif
        D_003065E6[0] = Vram_AllocBlock(D_003065E8[0]);
        D_003065D5[0] = 2;
        D_0023BD18 = w;
        gMovieHeight = h;
    }
}

/* Frees the movies' GS memory when it is held (File 2 first waits for the DMA); with gOptions.unk0 set it takes the
   full-width picture memory again.
   Both games. */
void release_movie_gs_memory(void) {
    if (D_003065D5[0] != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
        Frame_RunSystemFrames(3);
#endif
        release_vram_block(D_003065E6[0]);
        D_003065D5[0] = 0;
        D_003065E6[0] = 0;
        D_003065E8[0] = 0;
        if (gOptions.inGame != 0) {
            func_003478F0();
        }
    }
}

/* The upload packet: a w x h picture of psm to dbp, as 16x16 IMAGE transfers of 0x40
   quadwords each, column by column (their source addresses are filled in per frame).
   Both games. */
#ifdef VERSION_F2_PAL
u32 *build_movie_upload_packet(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h) {
    s32 x;
    s32 bh;
    s32 bw;
    s32 y;
    s32 fbw = D_0023BD18 / 64;  /* match: read before the header's stores; declaration order sets the registers */

    *p++ = 0x10000004;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    *((u64 *)p)++ = 0x8003 | ((u64)0x10000000 << 32);
    *((u64 *)p)++ = 0xE;
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = 0x3F;
    *((u64 *)p)++ = ((u64)psm << 56) | (((u64)dbp << 32) | ((u64)fbw << 48));
    *((u64 *)p)++ = 0x50;
    *((u64 *)p)++ = 0x10 | ((u64)0x10 << 32);
    *((u64 *)p)++ = 0x52;
    x = 0;
    gMovieMem->blocks = p;
    bh = h / 16;
    bw = w / 16;
    for (; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            *p++ = 0x10000004;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
            *((u64 *)p)++ = 2 | ((u64)0x10000000 << 32);
            *((u64 *)p)++ = 0xE;
            *((u64 *)p)++ = ((u64)(x * 16) << 32) | ((u64)(y * 16) << 48);
            *((u64 *)p)++ = 0x51;
            *((u64 *)p)++ = 0;
            *((u64 *)p)++ = 0x53;
            *((u64 *)p)++ = 0x8040 | ((u64)0x08000000 << 32);
            *((u64 *)p)++ = 0;
            *p++ = 0x30000040;
            *p++ = src;
            *p++ = 0;
            *p++ = 0x51000040;
        }
    }
    *p++ = 0x70000000;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    return p;
}
#else
u32 *build_movie_upload_packet(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h) {
    s32 x;
    s32 bh;
    s32 bw;
    s32 y;
    s32 fbw = D_0023BD18 / 64;  /* match: read before the header's stores; declaration order sets the registers */

    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    ((u64 *)p)[2] = 0x8003 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((u64)psm << 56) | (((u64)dbp << 32) | ((u64)fbw << 48));
    ((u64 *)p)[7] = 0x50;
    ((u64 *)p)[8] = 0x10 | ((u64)0x10 << 32);
    ((u64 *)p)[9] = 0x52;
    x = 0;
    p += 20;
    gMovieMem->blocks = p;
    bh = h / 16;
    bw = w / 16;
    for (; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            p[0] = 0x10000004;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            ((u64 *)p)[2] = 2 | ((u64)0x10000000 << 32);
            ((u64 *)p)[3] = 0xE;
            ((u64 *)p)[4] = ((u64)(x * 16) << 32) | ((u64)(y * 16) << 48);
            ((u64 *)p)[5] = 0x51;
            ((u64 *)p)[6] = 0;
            ((u64 *)p)[7] = 0x53;
            ((u64 *)p)[8] = 0x8040 | ((u64)0x08000000 << 32);
            ((u64 *)p)[9] = 0;
            p[20] = 0x30000040;
            p[21] = src;
            p[22] = 0;
            p[23] = 0x51000040;
            p += 24;
        }
    }
    p[0] = 0x70000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}
#endif

/* Points the upload packet's macroblock transfers at a frame.
   Both games. */
void point_movie_upload_at_frame(u32 *p, u32 src, s32 w, s32 h) {
    s32 x = 0;
    s32 y;
    s32 bh = h / 16;
    s32 bw = w / 16;

    /* macroblocks column by column */
    for (; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            p[21] = src;
#ifdef VERSION_F2_PAL
            p = (u32 *)((u64 *)p + 11);
            src += 0x400;
            p = (u32 *)((u64 *)p + 1);
#else
            p += 24;
            src += 0x400;
#endif
        }
        if (gMovieHeight == 0x1E0) {
            src += 0x800;
        }
    }
}

/* A GS vertex position: x, y (12.4) and z.
   Both games. */
static inline u64 GsXyz(s32 x, s32 y, s32 z) {
    return ((s64)z << 32) | ((s64)x | ((s64)y << 16));
}

/* The sprite packet: the picture at (x, y), w x h on screen.
   match: the top edge's texture row is scaled into tv and u is then used again for the right edge's column, before
   the packet's last six words are written.
   Both games. */
#ifdef VERSION_F2_PAL     /* centred on the screen's own height, which differs between 50 and 60 Hz */
#define SPRITE_Y(y) (oy + (y))
#else
#define SPRITE_Y(y) ((y) + 0x7200)
#endif
u32 *build_movie_sprite_packet(u32 *p, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 tw;
    s32 r;
    s32 y1;
    s32 u;
    s32 v;
    s32 th;
    s32 ox;
#ifdef VERSION_F2_PAL
    s32 oy;
    s32 th2;
#endif
    s32 tv;

    v = D_0023BD18;
    for (tw = 0; v >= 2; tw++) {
        r = v % 2;
        v /= 2;
    }
    if (r != 0) {
        tw++;
    }
    v = gMovieHeight;
    th = 0;
    if (v > 0x100 && v < 0x200) {
        v = 0x200;
    }
    for (; v >= 2; th++) {
        r = v % 2;
        v /= 2;
    }
    if (r != 0) {
        th++;
    }
#ifdef VERSION_F2_PAL
    *p++ = 0xF000000A;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x5100000A;
    *((u64 *)p)++ = 5 | ((u64)0x10000000 << 32);
    *((u64 *)p)++ = 0xE;
    *((u64 *)p)++ = 0x44;
    *((u64 *)p)++ = 0x42;           /* ALPHA_1 */
    *((u64 *)p)++ = 5;
    *((u64 *)p)++ = 8;              /* TEST_1 */
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = 0x3F;           /* TEXFLUSH */
    *((u64 *)p)++ = gMovieMem->vram | ((u64)(D_0023BD18 / 64) << 14) | ((u64)tw << 26) | ((u64)th << 30) | ((u64)1 << 35);
    *((u64 *)p)++ = 6;             /* TEX0_1 */
    *((u64 *)p)++ = 0x20;
    *((u64 *)p)++ = 0x14;          /* TEX1_1 */
    *((u64 *)p)++ = 0x8001 | ((u64)0x64000000 << 32);
    *((u64 *)p)++ = 0x535310;
#else
    p[0] = 0xF000000A;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x5100000A;
    ((u64 *)p)[2] = 5 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;           /* ALPHA_1 */
    ((u64 *)p)[6] = 5;
    ((u64 *)p)[7] = 8;              /* TEST_1 */
    ((u64 *)p)[8] = 0;
    ((u64 *)p)[9] = 0x3F;           /* TEXFLUSH */
    ((u64 *)p)[10] = gMovieMem->vram | ((u64)(D_0023BD18 / 64) << 14) | ((u64)tw << 26) | ((u64)th << 30) |
                     ((u64)1 << 35);
    ((u64 *)p)[11] = 6;             /* TEX0_1 */
    ((u64 *)p)[12] = 0;
    ((u64 *)p)[13] = 0x14;          /* TEX1_1 */
    ((u64 *)p)[14] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[15] = 0x535310;
#endif
    x0 = x * 16;
    x1 = (x + w) * 16;
    y0 = y * 16;
    y1 = (y + h) * 16;
    ox = (0x1000 - D_00281DBC[0]) / 2 * 16;
#ifdef VERSION_F2_PAL
    oy = (0x1000 - D_00281DC0[0]) / 2 * 16;
    if (gMovieHeight == 0xF0) {
        u = 0;
        th2 = gMovieHeight;
    } else {
        th2 = h;
        u = 0;
    }
#else
    if (gOptionsMovieKind[0] == 3) {
        u = 0;
        h = gMovieHeight;
    } else {
        u = 0;
    }
#endif
    tv = u * 16;
    u = D_0023BD18 * 16;
#ifdef VERSION_F2_PAL
    *((u64 *)p)++ = 0x116;
    *((u64 *)p)++ = (0x80808080) | ((u64)0x3F800000 << 32);
    *((u64 *)p)++ = (u64)tv << 16;
    *((u64 *)p)++ = GsXyz(ox + x0, SPRITE_Y(y0), z);
    *((u64 *)p)++ = u | ((u64)(th2 * 16) << 16);
    *((u64 *)p)++ = GsXyz(ox + x1, SPRITE_Y(y1), z);
    return p;
#else
    ((u64 *)p)[16] = 0x116;
    ((u64 *)p)[17] = (0x80808080) | ((u64)0x3F800000 << 32);
    ((u64 *)p)[18] = (u64)tv << 16;
    ((u64 *)p)[19] = GsXyz(ox + x0, SPRITE_Y(y0), z);
    ((u64 *)p)[20] = u | ((u64)(h * 16) << 16);
    ((u64 *)p)[21] = GsXyz(ox + x1, SPRITE_Y(y1), z);
    return p + 44;
#endif
}

/* (Re)builds the packets for the current picture size.
   Both games. */
void rebuild_movie_packets(void) {
    u8 zero[0x400];
    s32 h;

    gMovieMem->vram = D_003065E6[0];
    memset(zero, 0, sizeof(zero));
    gMovieMem->sprite[0] = (u128 *)((u32)gMovieMem->upload + gMovieMem->packetSize);
    gMovieMem->sprite[1] = (u128 *)((u32)gMovieMem->upload + gMovieMem->packetSize + 0xC0);
    h = gMovieHeight;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    /* match: written as a self-assigning ternary the branch keeps its delay slot empty. */
    h = h > 0x1C0 ? 0x1C0 : h;
#else
    if (h > 0x1C0) {
        h = 0x1C0;
    }
#endif
    build_movie_upload_packet(gMovieMem->upload, (u32)zero, gMovieMem->vram, 0, D_0023BD18, h);
#ifdef VERSION_F2_PAL
    if (gMovieHeight == 0xF0) {
        h = 0x140;
    }
#else
    if (gOptionsMovieKind[0] == 3) {
        build_movie_sprite_packet((u32 *)gMovieMem->sprite[0], 0, 0, 1, D_0023BD18 * 2, gMovieHeight * 2);
        build_movie_sprite_packet((u32 *)gMovieMem->sprite[1], 0, 0, 1, D_0023BD18 * 2, gMovieHeight * 2);
        return;
    }
#endif
    build_movie_sprite_packet((u32 *)gMovieMem->sprite[0], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
    build_movie_sprite_packet((u32 *)gMovieMem->sprite[1], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
}

/* Uploads frame (unless it's 0, or justDraw) and draws the picture.
   Both games. */
void upload_and_draw_movie_frame(u32 frame, s32 w, s32 h, s32 justDraw) {
    u32 *sprite;

    if (D_003065D5[0] == 2) {
        if (gMovieMem->vram != D_003065E6[0]) {
            rebuild_movie_packets();
        }
        if (justDraw != 1) {
#ifdef VERSION_F1_US_200
            flPS2DmaWait();
#endif
            if (frame != 0) {
                if (gMovieHeight == 0x1E0) {
                    frame += 0x400;
                }
                D_0023BD24 = frame;
                point_movie_upload_at_frame(gMovieMem->blocks, frame, w, h);
                ((sceDmaChan *)D_0028217C[0])->chcr.TTE = 0;
                FlushCache(0);
                flPS2DmaWait();
                sceDmaSend((sceDmaChan *)D_0028217C[0], gMovieMem->upload);
                sceGsSyncPath(0, 0);
            }
            if (D_0023BD24 != 0) {
                sprite = (u32 *)(gMovieMem->which != 0 ? gMovieMem->sprite[0] : gMovieMem->sprite[1]);
#ifdef VERSION_F2
                flPS2DmaWait();
#endif
                flPS2psAddQueue(sprite);
                gMovieMem->which ^= 1;
            }
        }
    }
}

/* Uploads movie frame `frame` and draws it at w x h, rebuilding the movie's packets first when the size changed.
   Both games. */
void draw_movie_frame(u32 frame, s32 w, s32 h) {
    if (D_003065D5[0] == 2) {
        if (w != D_0023BD18 || h != gMovieHeight) {
            D_0023BD18 = w;
            gMovieHeight = h;
            rebuild_movie_packets();
        }
        upload_and_draw_movie_frame(frame, w, h, 0);
    }
}

/* The same, but draws the last picture again without uploading a frame.
   Both games. */
void redraw_movie_frame(u32 frame, s32 w, s32 h) {
    if (D_003065D5[0] == 2) {
        if (w != D_0023BD18 || h != gMovieHeight) {
            D_0023BD18 = w;
            gMovieHeight = h;
            rebuild_movie_packets();
        }
        upload_and_draw_movie_frame(frame, w, h, 1);
    }
}

/* Clears the movie player's memory (2.9 to 5 MB) and lays out its work and upload areas for movie kind
   gOptionsMovieKind.
   Both games. */
void setup_movie_player_memory(s16 w, s16 h) {
    u32 size;
    s32 packets;

    switch (gOptionsMovieKind[0]) {
    case 0:
#ifdef VERSION_F1_PAL
        size = 0x3C0000;
#else
        size = 0x2C0000;
#endif
        packets = 0x10000;
        gMovieMem = (MovieMem *)gOptionsWorkMemory[0];
        break;
    case 3:
#ifdef VERSION_F1_PAL
        size = 0x2C0000;
#else
        size = 0x1C0000;
#endif
        packets = 0x10000;
        gMovieMem = (MovieMem *)(gOptionsWorkMemory[0] + 0x100000);
        break;
    case 1:
    case 2:
        size = 0x4E4000;
        gMovieMem = (MovieMem *)D_0030662C[0];
        packets = 0x16000;
        break;
    }
    memset(gMovieMem, 0, size);
    gMovieMem->work = ((u32)gMovieMem + 0x6B) & ~0x3F;
    gMovieMem->packetSize = packets;
    gMovieMem->workSize = size - ((packets + 0x1EB) & ~0x3F);
    gMovieMem->upload = (u32 *)(gMovieMem->work + gMovieMem->workSize);
    gMovieMem->width = w;
    gMovieMem->height = h;
}

/* Creates the player for movies up to w x h.
   Both games. */
void create_movie_player(s16 w, s16 h) {
    MwsfdCrePrm *c;

    D_0023BD20 = 0;
    if (gOptionsMovieKind[0] == 0 && gOptions.inGame != 0 && D_0048BF88[0] != 0 && D_0048BF9B[0] == 0) {
        return;
    }
    setup_movie_player_memory(w, h);
    gMovie = &gMovieWork;
    gMovie->width = w;
    gMovie->height = h;
    c = &gMovie->cprm;
    memset(c, 0, sizeof(MwsfdCrePrm));
    c->unk20 = 0x11;
    c->ftype = 3;
    switch (gOptionsMovieKind[0]) {
    case 0:
    case 3:
#if defined(VERSION_F1_PAL)
        c->maxBps = 3000000;
        c->nfrmPool = 2;
#elif defined(VERSION_F2_PAL)
        if (gOptionsPictureRate[0] == 1) {
            c->maxBps = 1500000;
            c->nfrmPool = 2;
        } else {
            c->maxBps = 1500000;
            c->nfrmPool = 1;
        }
#else
        c->maxBps = 1500000;
        c->nfrmPool = 1;
#endif
        break;
    default:
        if (gOptions.inGame == 0) {
            c->nfrmPool = 2;
            c->maxBps = 4800000;
        } else if (gOptionsMovieKind[0] == 2) {
            c->nfrmPool = 2;
            c->maxBps = 4000000;
        } else {
            c->nfrmPool = 2;
            c->maxBps = 3000000;
        }
        break;
    }
    c->maxWidth = (u16)gMovieMem->width;
    c->maxHeight = (u16)gMovieMem->height;
    c->unk14 = 2;
    c->workSize = mwPlyCalcWorkCprmSfd(c);
    if (c->workSize >= gMovieMem->workSize) {
        gMovieMem = NULL;
#ifdef VERSION_F2_PAL
        func_00197A90();
#endif
        return;
    }
    D_0023BC74 = gMovieMem->work;
    c->work = D_0023BC74;
    alloc_movie_gs_memory((u16)gMovieMem->width, (u16)gMovieMem->height);
    if (D_003065D5[0] != 2) {
        gMovieMem = NULL;
        return;
    }
    D_0048BF9C[0] = 0;
    D_0023BD24 = 0;
    D_003065A5[0] = 1;
    gMovieMem->vram = 0;
    redraw_movie_frame(0, (u16)gMovieMem->width, (u16)gMovieMem->height);
    gMovie->ply = mwPlyCreateSofdec(c);
    if (gMovie->ply == NULL) {
        gMovieMem = NULL;
        D_003065A5[0] = 0;
        return;
    }
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    if (gOptionsPictureRate[0] == 1) {
        mwPlySetSpeed(gMovie->ply, 1198);
    }
#endif
    gMovie->unk91 = 0;
    gMovie->errFrames = 0;
    gMovieFileName[0] = 0;
}

extern char D_0035BA70[];
extern char D_0035BA80[];           /* (English titles) */

/* Plays the opening movie once, from the movie archive: PS2opening.sfd (D_0035BA70), or with english
   PS2opening_Evl.sfd (D_0035BA80). File 2's caller passes which name to use; File 1 reads it from D_003065CD.
   Both games. */
#ifdef VERSION_F2
void Movie_PlayOpening(s32 english) {
#else
void Movie_PlayOpening(void) {
#endif
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    MOVIE_SPEED_UP(1)
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
#ifdef VERSION_F2
        create_movie_player(0x200, 0x140);
#else
        create_movie_player(0x200, 0x170);
#endif
        if (gMovie->ply == NULL) {
            return;
        }
    }
#ifdef VERSION_F2
    if (english == 0) {
#else
    if (D_003065CD[0] == 0) {
#endif
        fid = lookup_sound_archive_name(D_0035BA70);
    } else {
        fid = lookup_sound_archive_name(D_0035BA80);
    }
    if (fid == -1) {
        Movie_Destroy();
        return;
    }
    mwPlyEntryAfs(gMovie->ply, 3, fid);
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
}

void set_background_colour(s32 a);
char *strcpy(char *dst, const char *src);
s32 sprintf(char *s, const char *fmt, ...);
extern char D_0035BA50[];   /* "PS2continue.sfd" */
extern char D_0035BA60[];   /* "%02d_%d_%d" */

s32 strlen(const char *s);
s32 strcmp(const char *a, const char *b);

/* The message movies by scenario: names (each byte inverted) and their AFS file ids. */
typedef struct {
    char *name;
    u8 fid;
} MsgMovie;

typedef struct {
    s32 scenario;       /* -1 ends the table */
    MsgMovie *movies;   /* ends with a NULL name */
} ScenarioMsgMovies;

extern ScenarioMsgMovies D_00358B60[];

/* The AFS file id of this scenario's message movie name (-1: none; scenario 6: 0).
   File 1 only. */
s32 Movie_FindMessageMovieId(const char *name) {
    char buf[0x100];
    ScenarioMsgMovies *r;
    MsgMovie *m;
    s32 len;
    s32 i;
    char *d;
    char *s;

    if (gOptions.scenario == 6) {
        return 0;
    }
    m = NULL;
    for (r = D_00358B60; r->scenario >= 0; r++) {
        if (r->scenario == gOptions.scenario) {
            m = r->movies;
            break;
        }
    }
    if (m == NULL) {
        return -1;
    }
    for (; (s = m->name) != NULL; m++) {
        len = strlen(s);
        d = buf;
        for (i = 0; i < len; i++) {
            if (*s == 0) {
                break;
            }
            *d++ = *s++ ^ 0xFF;
        }
        *d = 0;
        if (strcmp(buf, name) == 0) {
            return m->fid;
        }
    }
    return -1;
}

/* Queue the continue movie.
   File 1 only. */
s32 Movie_QueueContinue(void) {
#ifdef VERSION_F1_PAL
    sprintf((char *)gMovieFileName, D_0035BA50, D_00206A50[gOptionsLanguage[0]]);
#else
    strcpy((char *)gMovieFileName, D_0035BA50);
#endif
    mwPlyEntryAfs(gMovie->ply, 3, lookup_sound_archive_name((char *)gMovieFileName));
    return 1;
}

/* Play the movies of the messages being shown ("<text>_<text>_<speaker>"; kind 0x63: the
   continue movie); none found stops the player.
   File 1 only. */
void Movie_PlayMessageMovies(void);
void Movie_PlayMessageMovies(void) {
    s32 skip;
    s32 i;
    s32 n;
    s32 fid;
    u8 a;
    u8 t;
    u8 c;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    MOVIE_SPEED_UP(1)
    skip = 0;
    if (gOptions.inGame != 0 && gOptionsMovieKind[0] == 2) {
        skip = 1;
        gOptionsMovieKind[0] = 1;
    }
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x140);
        if (gMovie->ply == NULL) {
            return;
        }
    }
    if (!skip) {
        gMovie->unk91 = 1;
        n = 0;
        if (gOptions.inGame != 0) {
            for (i = 0; i < gGame.msgCount; i++) {
                t = gGame.msgs[i][1];
                c = gGame.msgs[i][2];
                a = gGame.msgs[i][0];
                if (a == 0x63) {
                    if (Movie_QueueContinue() == 0) {
                        continue;
                    }
                } else {
                    sprintf((char *)gMovieFileName, D_0035BA60, a, t, c);
                    if ((fid = Movie_FindMessageMovieId((char *)gMovieFileName)) == -1) {
                        continue;
                    }
                    D_0023A148 = fid;
                    mwPlyEntryAfs(gMovie->ply, 2, fid);
                }
                n++;
            }
            if (n == 0) {
                Movie_Destroy();
                return;
            }
        }
        mwPlySetLpFlg(gMovie->ply, 0);
        mwPlyStartSeamless(gMovie->ply);
        mwPlyReleaseSeamless(gMovie->ply);
        gMovie->unk91 = 0;
        set_background_colour(0);
    }
#ifdef VERSION_F1_PAL
    if (is_overlay_loaded(2, 0) != 0) {
        if (gOptionsPictureRate[0] == 1 && D_0032DACF[0] == 4 && D_006F8FE8 == 0) {
            D_006F8FE8 = 1;
        }
    }
    D_00257F30 = 1;
#endif
}

#ifdef VERSION_F1_US_200
/* Whether the movie plays faster: never, on this disc.
   US File 1 v2.00 and PAL File 1. */
void set_movie_speed_up(s32 on) {
    gMovieSpeedUp = 0;
}
#endif

#ifdef VERSION_F1_PAL
/* Whether the movie plays faster: when it is asked for and the picture is 60 Hz.
   US File 1 v2.00 and PAL File 1. */
void set_movie_speed_up(s32 on) {
    if (on == 0) {
        gMovieSpeedUp = 0;
    } else if (gOptionsPictureRate[0] == 1) {
        gMovieSpeedUp = 1;
    } else {
        gMovieSpeedUp = 0;
    }
}
#endif

/* Tells the movie player to stop; the player stays loaded (Movie_Destroy removes it).
   Both games. */
void Movie_StopPlayback(void) {
    gMovie = &gMovieWork;
    MOVIE_SPEED_UP(0)
    if (gMovie->ply != NULL) {
        gMovie->ply->vtbl->stop(gMovie->ply);
    }
}

/* Stops and destroys the player.
   Both games. */
void Movie_Destroy(void) {
    gMovie = &gMovieWork;
    D_0023A148 = -1;
    gMovieFileName[0] = 0;
    if (gMovie->ply != NULL) {
        gMovie->ply->vtbl->stop(gMovie->ply);
        gMovie->ply->vtbl->destroy(gMovie->ply);
        gMovie->ply = NULL;
    }
    D_003065A5[0] = 0;
    D_0048BF9C[0] = 1;
    gOptionsMovieKind[0] = 0;
    release_movie_gs_memory();
    gMovieMem = NULL;
    MOVIE_SPEED_UP(0)
}

typedef struct {
    const char *n[5];
} StatNames;
extern StatNames D_00358E80;        /* state names */
extern char D_0035BAC0[], D_0035BAD0[], D_0035BAE0[], D_0035BAF0[], D_0035BAF8[], D_0035BB08[],
    D_0035BB18[], D_0035BB28[], D_0035BB38[];

/* Every frame while a movie plays: shows its next frame and runs the player's state (counts frames that fail, and
   destroys the player after 300 of them or when the movie ends).
   Both games. */
void update_movie(void) {
    s32 time;           /* match: the declaration order sets the stack layout */
    s32 tunit;
    MwsfdFrmObj frm;
    StatNames names = D_00358E80;
    MwsfdPlyInf inf;
    char s[0x100];
    s32 t;
    s32 line;

    D_003065CF[0] = 0;
    if (gMovie != NULL && gMovie->ply != NULL) {
        mwPlyGetPlyInf(gMovie->ply, &inf);
        if (disabled_feature_query_zero(0x76) != 0) {
            gMovie->ply->vtbl->getTime(gMovie->ply, &time, &tunit);
            t = time / tunit;
        }
        gMovie->stat = gMovie->ply->vtbl->getStat(gMovie->ply);
        switch (gMovie->stat) {
        case 0:
            break;
        case 1:
            D_003065CF[0] = 1;
            gMovie->errFrames++;
            if (gMovie->errFrames >= 300) {
                Movie_Destroy();
            }
            break;
        case 2:
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
            frm.bufadr = 0;
#endif
            mwPlyGetCurFrm(gMovie->ply, &frm);
            draw_movie_frame(frm.bufadr, (u16)gMovie->width, (u16)gMovie->height);
            if (frm.bufadr != 0) {
                gMovie->width = frm.width;
                gMovie->height = frm.height;
                D_0023BD20 = frm.frmno;
                gMovie->frm = frm;
                mwPlyRelCurFrm(gMovie->ply);
            }
            break;
        case 3:
            Movie_Destroy();
            break;
        case 4:
            Movie_Destroy();
            break;
        }
        if (disabled_feature_query_zero(0xE) != 0) {
            Movie_StopPlayback();
        }
        if (disabled_feature_query_zero(0x76) != 0) {
            line = 2;
            sprintf(s, D_0035BAC0, t);
            draw_debug_text_colored(0xA, line++, -1, s);
            sprintf(s, D_0035BAD0, D_0023BD20);
            draw_debug_text_colored(0xA, line++, -1, s);
            sprintf(s, D_0035BAE0, names.n[gMovie->stat]);
            draw_debug_text_colored(0xA, line++, -1, s);
            if (gOptions.inGame != 0) {
                sprintf(s, D_0035BAF0, gMovieFileName, D_0023A148);
                draw_debug_text_colored(0xA, line++, -1, s);
            }
            if (disabled_feature_query_zero(0x56) != 0) {
                sprintf(s, D_0035BAF8, inf.dropFrm);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB08, inf.skipDec);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB18, inf.skipDisp);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB28, inf.unkC);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB38, inf.unk10);
                draw_debug_text_colored(0xA, line, -1, s);
            }
        }
    }
}

/* 2 when no movie is playing, else its Sofdec state.
   Both games. */
u8 Movie_GetState(void) {
    if (disabled_feature_query_zero(0xE) != 0) {
        return 2;
    }
    if (gMovie == NULL) {
        return 2;
    }
    if (gMovie->ply == NULL) {
        return 2;
    }
    return gMovie->stat;
}

/* A movie is loaded and running.
   Both games. */
s32 Movie_IsRunning(void) {
    Movie *m = gMovie;

    if (m->ply == NULL) {
        return 0;
    }
    return m->stat != 0;
}

extern char D_0035BBC0[], D_0035BBE0[], D_0035BC00[], D_0035BC20[];   /* PS2title1/2_jpn/eng.sfd */

/* The title movie (D_003065CD picks the language): part 1, then part 2 five times, without looping.
   File 1 only. */
void Movie_PlayTitle(void) {
    s32 fid1;
    s32 fid2;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    MOVIE_SPEED_UP(0)
    gOptionsMovieKind[0] = 2;
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (gMovie->ply == NULL) {
            gOptionsMovieKind[0] = 0;
            return;
        }
    }
    if (D_003065CD[0] == 0) {
        fid1 = lookup_sound_archive_name(D_0035BBC0);
        fid2 = lookup_sound_archive_name(D_0035BBE0);
    } else {
        fid1 = lookup_sound_archive_name(D_0035BC00);
        fid2 = lookup_sound_archive_name(D_0035BC20);
    }
    if (fid1 == -1 || fid2 == -1) {
        Movie_Destroy();
        return;
    }
    mwPlyEntryAfs(gMovie->ply, 3, fid1);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
}

void Movie_StartMenuLoop(void);
/* The menu background: part 2 of the title movie, looping.
   File 1 only. */
void Movie_StartMenuLoop(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(0)
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if (D_003065CD[0] == 0) {
            fid = lookup_sound_archive_name(D_0035BBE0);
        } else {
            fid = lookup_sound_archive_name(D_0035BC20);
        }
        if (fid == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyEntryAfs(gMovie->ply, 3, fid);
        mwPlySetLpFlg(gMovie->ply, 1);
        mwPlyStartSeamless(gMovie->ply);
    }
}

extern char D_0035BB48[];        /* "PS2select.sfd" */

void unpause_three_nonnull_stream_channels(void);
void func_001A8BA0(void);
s32 adxm_lock_counted(void);

/* Stops the movie, the streams and the DMA.
   Both games. */
void Movie_StopAndSilence(void) {
    MwPly *ply = gMovie->ply;

    if (ply != NULL) {
        ply->vtbl->unk28(ply, 1);
    }
    unpause_three_nonnull_stream_channels();
    func_001A8BA0();
    ADXF_StopPtLd();
    adxm_lock_counted();
    flPS2DmaWait();
}

/* A texture for a w x h movie picture: its description (the fields each have their own symbol). */
extern u32 D_00358EA0[];
extern s32 D_00358EA4[];      /* width */
extern s32 D_00358EA8[];      /* height */
extern s32 D_00358EAC[];      /* bytes a line */
extern s32 D_0023BD14;
extern u32 D_0023BCB8;      /* its handle */
u32 flCreateTextureHandle(u32 *tex, u32 flag);

/* Creates the movie frame texture, w by h (the first argument is not used), and returns its handle.
   Both games. */
u32 func_0034A380(s32 unused, s32 w, s32 h) {
    D_00358EA4[0] = w;
    D_00358EA8[0] = h;
    D_00358EAC[0] = w * 4;
    D_0023BD14 = w;
    D_0023BCB8 = flCreateTextureHandle(D_00358EA0, 4);
    return D_0023BCB8;
}

void Movie_StartSelectLoop(void);
/* The select screen's background movie, looping.
   Both games. */
void Movie_StartSelectLoop(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(0)
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1A0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035BB48)) == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyStartAfsLp(gMovie->ply, 3, fid);
    }
}

/* The small movie (256 x 224), looping AFS file 5 of archive 2.
   File 1 only. */
void func_0034AA60(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 3;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x100, 0xE0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        mwPlyStartAfsLp(gMovie->ply, 2, 5);
    }
}

void load_font_and_start_text_list(u32 mode);
void load_big_font(void);
void set_active_font_render_flag(s32 a);

/* Ends the movie, then loads the font, starts the text list in mode 7 and sets the font control word to 1.
   File 1 only. */
void func_0034AAE0(void) {
    Movie_Destroy();
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    load_big_font();
#else
    load_font_and_start_text_list(7);
#endif
    set_active_font_render_flag(1);
}

#ifdef VERSION_F2
extern char D_0035BC38[];
#else
char D_0035BC38[] = "PS2option.sfd";
#endif

/* The options screen's movie (small), looping.
   Both games. */
void Movie_StartOptionsLoop(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(0)
#ifdef VERSION_F2   /* File 2 plays it full size */
        gOptionsMovieKind[0] = 2;
#else
        gOptionsMovieKind[0] = 3;
#endif
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
#ifdef VERSION_F2
            create_movie_player(0x200, 0x1C0);
#else
            create_movie_player(0x100, 0xE0);
#endif
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035BC38)) == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyEntryAfs(gMovie->ply, 3, fid);
        mwPlySetLpFlg(gMovie->ply, 1);
        mwPlyStartSeamless(gMovie->ply);
    }
}

/* Stops and destroys the movie player: it only calls Movie_Destroy.
   File 1 only. */
void Movie_StopAndDestroy(void) {
    Movie_Destroy();
}

/* A 512 x 128 movie, looping AFS file fid of archive 2.
   File 1 only. */
void func_0034ABF0(s32 fid) {
    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x80);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        mwPlyStartAfsLp(gMovie->ply, 2, fid);
    }
}

char D_0035BC48[] = "PS2demo01.sfd";
char D_0035BC58[] = "PS2demo02.sfd";

#ifndef VERSION_F2
/* As create_movie_player with a fixed 3 Mbps player held (unk91) at the start; -1 when it can't be made.
   File 1 only. */
s32 func_0034AE10(s16 w, s16 h) {
    MwsfdCrePrm *c;

    D_0023BD20 = 0;
    setup_movie_player_memory(w, h);
    gMovie = &gMovieWork;
    gMovie->width = w;
    gMovie->height = h;
    c = &gMovie->cprm;
    memset(c, 0, sizeof(MwsfdCrePrm));
    c->unk20 = 0x11;
    c->ftype = 3;
    c->nfrmPool = 2;
    c->maxBps = 3000000;
    c->maxWidth = (u16)gMovieMem->width;
    c->maxHeight = (u16)gMovieMem->height;
    c->unk14 = 2;
    c->workSize = mwPlyCalcWorkCprmSfd(c);
    if (c->workSize >= gMovieMem->workSize) {
        gMovieMem = NULL;
        return -1;
    }
    D_0023BC74 = gMovieMem->work;
    c->work = D_0023BC74;
    alloc_movie_gs_memory((u16)gMovieMem->width, (u16)gMovieMem->height);
    if (D_003065D5[0] != 2) {
        gMovieMem = NULL;
        return -1;
    }
    D_0048BF9C[0] = 0;
    D_0023BD24 = 0;
    D_003065A5[0] = 1;
    gMovieMem->vram = 0;
    redraw_movie_frame(0, (u16)gMovieMem->width, (u16)gMovieMem->height);
    gMovie->ply = mwPlyCreateSofdec(c);
    if (gMovie->ply == NULL) {
        gMovieMem = NULL;
        D_003065A5[0] = 0;
        return -1;
    }
#ifdef VERSION_F1_PAL
    if (gOptionsPictureRate[0] == 1) {
        mwPlySetSpeed(gMovie->ply, 1198);
    }
#endif
    gMovie->unk91 = 1;
    gMovie->errFrames = 0;
    gMovieFileName[0] = 0;
    return 0;
}
#endif

/* An attract-mode movie: PS2demo01.sfd or PS2demo02.sfd by which.
   Both games. */
void Movie_PlayDemo(s32 which) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(1)
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if (which == 0) {
            fid = lookup_sound_archive_name(D_0035BC48);
        } else {
            fid = lookup_sound_archive_name(D_0035BC58);
        }
        if (fid == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyStartAfs(gMovie->ply, 3, fid);
    }
}

extern char D_0035BB78[];   /* the first one's name */
extern char D_0035BB88[];
extern char D_0035BBA0[];
void start_named_AFS_member(s32 a, const char *name);
void pause_ADXT_channel(s32 n);

#ifndef VERSION_F2
extern char D_0035BB58[], D_0035BB68[];

/* Plays the ending movie once: PS2ending.sfd (D_0035BB58), or with english the 0x140-high PS2end2.sfd (D_0035BB68).
   File 1 only. */
void Movie_PlayEnding(s32 english) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    MOVIE_SPEED_UP(1)
    gOptionsMovieKind[0] = 2;
    if (english == 0) {
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BB58);
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
        }
    } else {
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BB68);
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
        }
    }
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
}
#endif

#ifndef VERSION_F2
/* Plays the game over movie PS2youdead.sfd (D_0035BB78) once, not while slot 0xE runs.
   File 1 only. */
void Movie_PlayGameOver(void) {
    s32 fid;
#ifdef VERSION_F1_PAL
    char name[0x80];
#endif

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(1)
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F1_PAL
        sprintf(name, D_0035BB78, D_00206A50[gOptionsLanguage[0]]);
        fid = lookup_sound_archive_name(name);
#else
        fid = lookup_sound_archive_name(D_0035BB78);
#endif
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(1, D_0035BB88);
        pause_ADXT_channel(1);
        set_background_colour(0);
    }
}
#endif

#ifndef VERSION_F2
/* The same for the continue movie PS2continue.sfd (D_0035BA50).
   File 1 only. */
void Movie_PlayContinue(void) {
    s32 fid;
#ifdef VERSION_F1_PAL
    char name[0x80];
#endif

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F1_PAL
        sprintf(name, D_0035BA50, D_00206A50[gOptionsLanguage[0]]);
        fid = lookup_sound_archive_name(name);
#else
        fid = lookup_sound_archive_name(D_0035BA50);
#endif
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(1, D_0035BBA0);
        pause_ADXT_channel(1);
        set_background_colour(0);
    }
}
#endif

#include "fltex.h"
#include "system.h"

void flPS2DeleteVramList(FlTexture *t);
void flPS2_Mem_move64();

/* Copies a movie frame (w x h pixels, in 16 x 16 macroblocks) out of src.
   File 1 only. */
/* match: the declaration order gives the original's registers. */
void copy_movie_frame_blocks(u8 *dst, u8 *src, s32 w, s32 h) {
    s32 by = 0;
    s32 bx;
    s32 i;
    s32 pitch;
    s32 bw = w / 16;
    s32 skip;
    s32 bh;

    pitch = bw * 16;
    skip = (pitch - bw) * 0x40;
    bh = h / 16;

    for (; by < bh; by++) {
        for (bx = 0; bx < bw; bx++) {
            for (i = 0; i < 16; i++) {
                flPS2_Mem_move64(src, dst + i * pitch * 4, 1);
                src += 0x40;
            }
            dst += 0x40;
        }
        dst += skip;
    }
}

/* Writes a frame into texture h (1 up) and drops it from VRAM.
   File 1 only. */
void write_movie_frame_to_texture(u16 h, u8 *src, s32 w, s32 ht) {
    FlTexture *t = &flTexture[h - 1];

    copy_movie_frame_blocks((u8 *)flPS2GetSystemBuffAdrs(t->mem), src, w, ht);
    flPS2DeleteVramList(t);
}

#ifndef VERSION_F2
typedef struct {
    char *name;
    u8 fid;
} RoomMsgMovieF1;
#endif

#ifdef VERSION_F2
extern u8 D_0035BAA0[];

extern u8 D_0035BAB0[];
#else
extern char D_0035BA98[];

extern u8 D_0035BAA8[];

extern u8 D_0035BAB8[];
#endif

#ifdef VERSION_F2
char D_0035BA98[16] =
    "STOP   \0"
    "PREP   ";

char D_0035BAA8[16] =
    "PLAYING\0"
    "PLAYEND";

char D_0035BAB8[64] =
    "ERROR  \0"
    "TIME = %d\0\0\0\0\0\0\0"
    "FRM  = %d\0\0\0\0\0\0\0"
    "STAT = %s\0\0\0\0\0\0\0"
    "%s (%d)";
#else
RoomMsgMovieF1 D_00358440[22] = {
    { "\317\316\240\317\240\317", 0 },
    { "\317\315\240\316\240\317", 1 },
    { "\317\315\240\315\240\317", 2 },
    { "\317\314\240\317\240\317", 3 },
    { "\317\307\240\317\240\317", 4 },
    { "\317\306\240\317\240\317", 5 },
    { "\316\316\240\316\240\317", 6 },
    { "\315\316\240\317\240\317", 7 },
    { "\315\313\240\317\240\317", 8 },
    { "\315\312\240\317\240\317", 9 },
    { "\315\311\240\316\240\317", 10 },
    { "\315\311\240\314\240\317", 11 },
    { "\315\310\240\317\240\317", 12 },
    { "\315\306\240\314\240\317", 13 },
    { "\315\306\240\314\240\316", 13 },
    { "\315\306\240\314\240\315", 13 },
    { "\315\306\240\314\240\314", 13 },
    { "\315\306\240\314\240\313", 13 },
    { "\315\306\240\314\240\312", 13 },
    { "\315\306\240\314\240\311", 13 },
    { "\315\306\240\314\240\310", 13 },
    { NULL, 255 },
};

RoomMsgMovieF1 D_003584F0[74] = {
    { "\317\317\240\312\240\317", 0 },
    { "\317\317\240\311\240\317", 1 },
    { "\317\316\240\317\240\317", 2 },
    { "\317\316\240\316\240\317", 3 },
    { "\317\316\240\316\240\316", 4 },
    { "\317\316\240\316\240\315", 5 },
    { "\317\316\240\316\240\314", 6 },
    { "\317\316\240\316\240\313", 7 },
    { "\317\316\240\316\240\312", 8 },
    { "\317\316\240\316\240\311", 9 },
    { "\317\316\240\316\240\310", 10 },
    { "\317\315\240\317\240\317", 11 },
    { "\317\315\240\316\240\317", 12 },
    { "\317\315\240\311\240\317", 13 },
    { "\317\315\240\310\240\317", 14 },
    { "\317\315\240\307\240\317", 15 },
    { "\317\315\240\307\240\316", 16 },
    { "\317\315\240\307\240\315", 17 },
    { "\317\315\240\307\240\314", 18 },
    { "\317\315\240\307\240\313", 19 },
    { "\317\315\240\307\240\312", 20 },
    { "\317\315\240\307\240\311", 21 },
    { "\317\315\240\307\240\310", 22 },
    { "\317\314\240\317\240\317", 23 },
    { "\317\311\240\317\240\317", 24 },
    { "\317\310\240\317\240\317", 25 },
    { "\317\310\240\316\240\317", 25 },
    { "\316\316\240\317\240\317", 26 },
    { "\316\315\240\317\240\317", 27 },
    { "\316\315\240\316\240\317", 28 },
    { "\316\314\240\316\240\317", 29 },
    { "\316\314\240\313\240\317", 30 },
    { "\316\314\240\312\240\317", 31 },
    { "\316\314\240\311\240\317", 32 },
    { "\316\306\240\317\240\317", 33 },
    { "\316\306\240\317\240\316", 33 },
    { "\316\306\240\317\240\315", 33 },
    { "\316\306\240\317\240\314", 33 },
    { "\316\306\240\317\240\313", 33 },
    { "\316\306\240\317\240\312", 33 },
    { "\316\306\240\317\240\311", 33 },
    { "\316\306\240\317\240\310", 33 },
    { "\315\317\240\315\240\317", 34 },
    { "\315\316\240\317\240\317", 35 },
    { "\315\314\240\316\240\317", 36 },
    { "\315\306\240\317\240\317", 37 },
    { "\314\317\240\317\240\317", 39 },
    { "\314\317\240\316\240\317", 38 },
    { "\314\315\240\317\240\317", 40 },
    { "\315\314\240\315\317\240\317", 41 },
    { "\315\314\240\315\317\240\316", 42 },
    { "\315\314\240\315\317\240\315", 43 },
    { "\315\314\240\315\317\240\314", 44 },
    { "\315\314\240\315\317\240\313", 45 },
    { "\315\314\240\315\317\240\312", 46 },
    { "\315\314\240\315\317\240\311", 47 },
    { "\315\314\240\315\317\240\310", 48 },
    { "\315\312\240\316\240\317", 49 },
    { "\315\312\240\316\240\316", 50 },
    { "\315\312\240\316\240\315", 51 },
    { "\315\312\240\316\240\314", 52 },
    { "\315\312\240\316\240\313", 53 },
    { "\315\312\240\316\240\312", 54 },
    { "\315\312\240\316\240\311", 55 },
    { "\315\312\240\316\240\310", 56 },
    { "\314\312\240\317\240\317", 57 },
    { "\314\312\240\317\240\316", 58 },
    { "\314\312\240\317\240\315", 59 },
    { "\314\312\240\317\240\314", 60 },
    { "\314\312\240\317\240\313", 61 },
    { "\314\312\240\317\240\312", 62 },
    { "\314\312\240\317\240\311", 63 },
    { "\314\312\240\317\240\310", 64 },
    { NULL, 255 },
};

RoomMsgMovieF1 D_00358740[21] = {
    { "\317\317\240\316\240\317", 0 },
    { "\317\313\240\317\240\317", 1 },
    { "\316\317\240\317\240\317", 3 },
    { "\316\313\240\317\240\317", 2 },
    { "\316\312\240\317\240\317", 4 },
    { "\316\312\240\317\240\316", 5 },
    { "\316\312\240\317\240\315", 6 },
    { "\316\312\240\317\240\314", 7 },
    { "\316\312\240\317\240\313", 8 },
    { "\316\312\240\317\240\312", 9 },
    { "\316\312\240\317\240\311", 10 },
    { "\316\312\240\317\240\310", 11 },
    { "\316\311\240\317\240\317", 12 },
    { "\316\311\240\316\240\317", 13 },
    { "\316\311\240\315\240\317", 14 },
    { "\316\311\240\314\240\317", 15 },
    { "\316\311\240\313\240\317", 16 },
    { "\316\311\240\312\240\317", 17 },
    { "\316\311\240\311\240\317", 18 },
    { "\316\311\240\310\240\317", 19 },
    { NULL, 255 },
};

RoomMsgMovieF1 D_003587F0[23] = {
    { "\317\316\240\317\240\317", 0 },
    { "\317\314\240\317\240\317", 1 },
    { "\317\313\240\317\240\317", 2 },
    { "\317\312\240\317\240\317", 3 },
    { "\317\312\240\317\240\316", 4 },
    { "\317\312\240\317\240\315", 5 },
    { "\317\312\240\317\240\314", 6 },
    { "\317\312\240\317\240\313", 7 },
    { "\317\312\240\317\240\312", 8 },
    { "\317\312\240\317\240\311", 9 },
    { "\317\312\240\317\240\310", 10 },
    { "\317\312\240\316\240\317", 11 },
    { "\317\312\240\315\240\317", 12 },
    { "\317\312\240\314\240\317", 13 },
    { "\317\311\240\317\240\317", 3 },
    { "\317\311\240\317\240\316", 4 },
    { "\317\311\240\317\240\315", 5 },
    { "\317\311\240\317\240\314", 6 },
    { "\317\311\240\317\240\313", 7 },
    { "\317\311\240\317\240\312", 8 },
    { "\317\311\240\317\240\311", 9 },
    { "\317\311\240\317\240\310", 10 },
    { NULL, 255 },
};

RoomMsgMovieF1 D_003588B0[85] = {
    { "\317\317\240\317\240\317", 0 },
    { "\317\313\240\317\240\317", 1 },
    { "\317\312\240\317\240\317", 2 },
    { "\317\311\240\317\240\317", 3 },
    { "\317\310\240\317\240\317", 4 },
    { "\317\307\240\317\240\317", 5 },
    { "\317\306\240\317\240\317", 6 },
    { "\316\317\240\317\240\317", 7 },
    { "\316\316\240\317\240\317", 8 },
    { "\316\316\240\316\240\317", 9 },
    { "\316\315\240\317\240\317", 10 },
    { "\316\314\240\317\240\317", 11 },
    { "\316\313\240\317\240\317", 12 },
    { "\316\312\240\317\240\317", 13 },
    { "\316\311\240\317\240\317", 14 },
    { "\316\311\240\317\240\316", 15 },
    { "\316\311\240\317\240\315", 16 },
    { "\316\311\240\317\240\314", 17 },
    { "\316\311\240\317\240\313", 18 },
    { "\316\311\240\317\240\312", 19 },
    { "\316\311\240\317\240\311", 20 },
    { "\316\311\240\317\240\310", 21 },
    { "\316\310\240\317\240\317", 22 },
    { "\316\307\240\317\240\317", 23 },
    { "\316\306\240\317\240\317", 24 },
    { "\315\317\240\317\240\317", 25 },
    { "\315\316\240\317\240\317", 26 },
    { "\315\315\240\317\240\317", 27 },
    { "\315\314\240\317\240\317", 28 },
    { "\315\312\240\317\240\317", 29 },
    { "\315\312\240\317\240\316", 30 },
    { "\315\312\240\317\240\315", 31 },
    { "\315\312\240\317\240\314", 32 },
    { "\315\312\240\317\240\313", 33 },
    { "\315\312\240\317\240\312", 34 },
    { "\315\312\240\317\240\311", 35 },
    { "\315\312\240\317\240\310", 36 },
    { "\315\311\240\317\240\317", 37 },
    { "\315\311\240\317\240\316", 38 },
    { "\315\311\240\317\240\315", 39 },
    { "\315\311\240\317\240\314", 40 },
    { "\315\311\240\317\240\313", 41 },
    { "\315\311\240\317\240\312", 42 },
    { "\315\311\240\317\240\311", 43 },
    { "\315\311\240\317\240\310", 44 },
    { "\315\307\240\317\240\317", 45 },
    { "\314\315\240\317\240\317", 46 },
    { "\314\315\240\317\240\316", 46 },
    { "\314\315\240\317\240\315", 46 },
    { "\314\315\240\317\240\314", 46 },
    { "\314\315\240\317\240\313", 46 },
    { "\314\315\240\317\240\312", 46 },
    { "\314\315\240\317\240\311", 46 },
    { "\314\315\240\317\240\310", 46 },
    { "\314\314\240\317\240\317", 47 },
    { "\314\314\240\317\240\316", 48 },
    { "\314\314\240\317\240\315", 49 },
    { "\314\314\240\317\240\314", 50 },
    { "\314\314\240\317\240\313", 51 },
    { "\314\314\240\317\240\312", 52 },
    { "\314\314\240\317\240\311", 53 },
    { "\314\314\240\317\240\310", 54 },
    { "\314\313\240\317\240\317", 55 },
    { "\314\313\240\317\240\316", 56 },
    { "\314\313\240\317\240\315", 57 },
    { "\314\313\240\317\240\314", 58 },
    { "\314\313\240\317\240\313", 59 },
    { "\314\313\240\317\240\312", 60 },
    { "\314\313\240\317\240\311", 61 },
    { "\314\313\240\317\240\310", 62 },
    { "\314\312\240\317\240\317", 63 },
    { "\314\311\240\317\240\317", 64 },
    { "\314\310\240\317\240\317", 65 },
    { "\314\307\240\317\240\317", 66 },
    { "\314\306\240\317\240\317", 67 },
    { "\313\317\240\317\240\317", 68 },
    { "\313\316\240\317\240\317", 8 },
    { "\313\314\240\317\240\317", 63 },
    { "\313\313\240\317\240\317", 64 },
    { "\313\312\240\317\240\317", 65 },
    { "\313\311\240\317\240\317", 66 },
    { "\313\317\240\317\240\316", 69 },
    { "\313\317\240\317\240\315", 70 },
    { "\317\306\240\316\240\317", 6 },
    { NULL, 255 },
};

ScenarioMsgMovies D_00358B60[6] = {
    { 1, (MsgMovie *)D_003584F0 },
    { 2, (MsgMovie *)D_003587F0 },
    { 28, (MsgMovie *)D_00358740 },
    { 35, (MsgMovie *)D_00358440 },
    { 41, (MsgMovie *)D_003588B0 },
    { -1, NULL },
};

char D_0035BAA0[16] =
    "PREP   \0"
    "PLAYING";

char D_0035BAB0[16] =
    "PLAYEND\0"
    "ERROR  ";
#endif

StatNames D_00358E80 = {
    {
        (const char *)D_0035BA98, (const char *)D_0035BAA0, (const char *)D_0035BAA8, (const char *)D_0035BAB0,
        (const char *)D_0035BAB8,
    },
};
