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

extern Movie D_003209B0;
extern Movie *D_0023BC70;
extern s32 D_0023BC74;
extern s32 D_0023BD18;      /* picture width */
extern s32 D_0023BD1C;      /* picture height */
extern s32 D_0023BD20;      /* frame number (for the debug display) */
extern u32 D_0023BD24;      /* the frame being shown */
extern MovieMem *D_0023BD28;
extern s32 D_0023A148;
extern s8 D_0035D350[];
extern s8 D_0048BF88[];
extern u8 D_0048BF9B[];
extern s8 D_0048BF9C[];
extern struct { u8 used, id; } D_0035C810[0x14];

/* Options */
extern u8 D_003065A5[];     /* run show_next_movie_frame every frame */
extern u8 D_003065CC[];     /* movie kind: 0 none, 1/2 full screen, 3 small */
extern u8 D_003065CD[];     /* English titles */
extern u8 D_003065CF[];     /* the movie is preparing */
extern u8 D_003065D5[];     /* GS memory for movies: 0 none, 1 small, 2 a movie's */
extern u16 D_003065E6[];    /* its GS address */
extern s32 D_003065E8[];    /* its size */
extern u32 D_003065DC[];
extern u32 D_0030662C[];

/* SysWork */
extern s32 D_00281DBC[];    /* width */
extern s32 D_00281DC0[];    /* display height */
extern void *D_0028217C[];  /* the GIF DMA channel */

s32 lookup_sound_archive_name(const char *name);
s32 disabled_feature_query_zero(s32 slot);
void func_001B9140(s32 a);
u32 Vram_AllocBlock(u32 size);
void release_vram_block(u32 addr);
s32 flPS2psAddQueue(u32 *pkt);
s32 flPS2DmaWait(void);
void draw_debug_text_colored(s32 a, s32 line, s32 color, const char *s);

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
void get_movie_player_memory(s16 w, s16 h);
void create_movie_player(s16 w, s16 h);
void func_00349DE0(void);
void func_00349E20(void);

void func_003479A0(void) {
    s32 i;

    for (i = 0; i < 20; i++) {
        D_0035C810[i].used = 0;
        D_0035C810[i].id = i;
    }
}

/* Frees the movies' GS memory. */
void func_00347950(void) {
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

/* GS memory for a full-width 448-line picture. */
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

s32 flPS2DeleteAllVramList(void);

/* Drops the textures cached in GS memory. */
void func_00348DA0(void) {
    flPS2DeleteAllVramList();
}

/* GS memory for a w x h movie. */
void alloc_movie_gs_memory(s32 w, s32 h) {
#ifdef VERSION_F2
    s32 rows;

#endif
    if (disabled_feature_query_zero(0xE) == 0) {
        func_001B9140(3);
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
        D_0023BD1C = h;
    }
}

/* Frees the movies' GS memory when it is held (File 2 first waits for the DMA); with D_00306590.unk0 set it takes the
   full-width picture memory again. */
void release_movie_gs_memory(void) {
    if (D_003065D5[0] != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
        func_001B9140(3);
#endif
        release_vram_block(D_003065E6[0]);
        D_003065D5[0] = 0;
        D_003065E6[0] = 0;
        D_003065E8[0] = 0;
        if (D_00306590.unk0 != 0) {
            func_003478F0();
        }
    }
}

/* The upload packet: a w x h picture of psm to dbp, as 16x16 IMAGE transfers of 0x40
   quadwords each, column by column (their source addresses are filled in per frame). */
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
    D_0023BD28->blocks = p;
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

/* Points the upload packet's macroblock transfers at a frame. */
void point_movie_upload_at_frame(u32 *p, u32 src, s32 w, s32 h) {
    s32 x = 0;
    s32 y;
    s32 bh = h / 16;
    s32 bw = w / 16;

    /* macroblocks column by column */
    for (; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            p[21] = src;
            p += 24;
            src += 0x400;
        }
        if (D_0023BD1C == 0x1E0) {
            src += 0x800;
        }
    }
}

#ifdef NON_MATCHING   /* the packet's last values are scheduled differently (39 instructions) */
/* A GS vertex position: x, y (12.4) and z. */
static inline u64 GsXyz(s32 x, s32 y, s32 z) {
    return ((u64)z << 32) | ((s64)x | ((s64)y << 16));
}

/* The sprite packet: the picture at (x, y), w x h on screen. */
u32 *build_movie_sprite_packet(u32 *p, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 x1;
    s32 x0;
    s32 y0;
    s32 tw;
    s32 r;
    s32 y1;
    s32 u;
    s32 v;
    s32 th;
    s32 ox;

    v = D_0023BD18;
    for (tw = 0; v >= 2; tw++) {
        r = v % 2;
        v /= 2;
    }
    if (r != 0) {
        tw++;
    }
    v = D_0023BD1C;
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
    ((u64 *)p)[10] = D_0023BD28->vram | ((u64)(D_0023BD18 / 64) << 14) | ((u64)tw << 26) | ((u64)th << 30) |
                     ((u64)1 << 35);
    ((u64 *)p)[11] = 6;             /* TEX0_1 */
    ((u64 *)p)[12] = 0;
    ((u64 *)p)[13] = 0x14;          /* TEX1_1 */
    ((u64 *)p)[14] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[15] = 0x535310;
    x0 = x * 16;
    x1 = (x + w) * 16;
    y0 = y * 16;
    y1 = (y + h) * 16;
    ox = (0x1000 - D_00281DBC[0]) / 2 * 16;
    if (D_003065CC[0] == 3) {
        u = 0;
        h = D_0023BD1C;
    } else {
        u = 0;
    }
    ((u64 *)p)[16] = 0x116;
    ((u64 *)p)[17] = (0x80808080) | ((u64)0x3F800000 << 32);
    ((u64 *)p)[18] = u * 16 << 16;
    ((u64 *)p)[19] = GsXyz(ox + x0, y0 + 0x7200, z);
    ((u64 *)p)[20] = (D_0023BD18 * 16) | ((s64)(h * 16) << 16);
    ((u64 *)p)[21] = GsXyz(ox + x1, y1 + 0x7200, z);
    return p + 44;
}
#endif

/* (Re)builds the packets for the current picture size. */
void rebuild_movie_packets(void) {
    u8 zero[0x400];
    s32 h;

    D_0023BD28->vram = D_003065E6[0];
    memset(zero, 0, sizeof(zero));
    D_0023BD28->sprite[0] = (u128 *)((u32)D_0023BD28->upload + D_0023BD28->packetSize);
    D_0023BD28->sprite[1] = (u128 *)((u32)D_0023BD28->upload + D_0023BD28->packetSize + 0xC0);
    h = D_0023BD1C;
    if (h > 0x1C0) {
        h = 0x1C0;
    }
    build_movie_upload_packet(D_0023BD28->upload, (u32)zero, D_0023BD28->vram, 0, D_0023BD18, h);
    if (D_003065CC[0] == 3) {
        build_movie_sprite_packet((u32 *)D_0023BD28->sprite[0], 0, 0, 1, D_0023BD18 * 2, D_0023BD1C * 2);
        build_movie_sprite_packet((u32 *)D_0023BD28->sprite[1], 0, 0, 1, D_0023BD18 * 2, D_0023BD1C * 2);
        return;
    }
    build_movie_sprite_packet((u32 *)D_0023BD28->sprite[0], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
    build_movie_sprite_packet((u32 *)D_0023BD28->sprite[1], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
}

/* Uploads frame (unless it's 0, or justDraw) and draws the picture. */
void upload_and_draw_movie_frame(u32 frame, s32 w, s32 h, s32 justDraw) {
    u32 *sprite;

    if (D_003065D5[0] == 2) {
        if (D_0023BD28->vram != D_003065E6[0]) {
            rebuild_movie_packets();
        }
        if (justDraw != 1) {
            if (frame != 0) {
                if (D_0023BD1C == 0x1E0) {
                    frame += 0x400;
                }
                D_0023BD24 = frame;
                point_movie_upload_at_frame(D_0023BD28->blocks, frame, w, h);
                ((sceDmaChan *)D_0028217C[0])->chcr.TTE = 0;
                FlushCache(0);
                flPS2DmaWait();
                sceDmaSend((sceDmaChan *)D_0028217C[0], D_0023BD28->upload);
                sceGsSyncPath(0, 0);
            }
            if (D_0023BD24 != 0) {
                sprite = (u32 *)(D_0023BD28->which != 0 ? D_0023BD28->sprite[0] : D_0023BD28->sprite[1]);
#ifdef VERSION_F2
                flPS2DmaWait();
#endif
                flPS2psAddQueue(sprite);
                D_0023BD28->which ^= 1;
            }
        }
    }
}

/* Uploads movie frame `frame` and draws it at w x h, rebuilding the movie's packets first when the size changed. */
void draw_movie_frame(u32 frame, s32 w, s32 h) {
    if (D_003065D5[0] == 2) {
        if (w != D_0023BD18 || h != D_0023BD1C) {
            D_0023BD18 = w;
            D_0023BD1C = h;
            rebuild_movie_packets();
        }
        upload_and_draw_movie_frame(frame, w, h, 0);
    }
}

/* The same, but draws the last picture again without uploading a frame. */
void redraw_movie_frame(u32 frame, s32 w, s32 h) {
    if (D_003065D5[0] == 2) {
        if (w != D_0023BD18 || h != D_0023BD1C) {
            D_0023BD18 = w;
            D_0023BD1C = h;
            rebuild_movie_packets();
        }
        upload_and_draw_movie_frame(frame, w, h, 1);
    }
}

/* The player's memory for movie kind D_003065CC. */
void get_movie_player_memory(s16 w, s16 h) {
    u32 size;
    s32 packets;

    switch (D_003065CC[0]) {
    case 0:
        size = 0x2C0000;
        packets = 0x10000;
        D_0023BD28 = (MovieMem *)D_003065DC[0];
        break;
    case 3:
        size = 0x1C0000;
        packets = 0x10000;
        D_0023BD28 = (MovieMem *)(D_003065DC[0] + 0x100000);
        break;
    case 1:
    case 2:
        size = 0x4E4000;
        D_0023BD28 = (MovieMem *)D_0030662C[0];
        packets = 0x16000;
        break;
    }
    memset(D_0023BD28, 0, size);
    D_0023BD28->work = ((u32)D_0023BD28 + 0x6B) & ~0x3F;
    D_0023BD28->packetSize = packets;
    D_0023BD28->workSize = size - ((packets + 0x1EB) & ~0x3F);
    D_0023BD28->upload = (u32 *)(D_0023BD28->work + D_0023BD28->workSize);
    D_0023BD28->width = w;
    D_0023BD28->height = h;
}

/* Creates the player for movies up to w x h. */
void create_movie_player(s16 w, s16 h) {
    MwsfdCrePrm *c;

    D_0023BD20 = 0;
    if (D_003065CC[0] == 0 && D_00306590.unk0 != 0 && D_0048BF88[0] != 0 && D_0048BF9B[0] == 0) {
        return;
    }
    get_movie_player_memory(w, h);
    D_0023BC70 = &D_003209B0;
    D_0023BC70->width = w;
    D_0023BC70->height = h;
    c = &D_0023BC70->cprm;
    memset(c, 0, sizeof(MwsfdCrePrm));
    c->unk20 = 0x11;
    c->ftype = 3;
    switch (D_003065CC[0]) {
    case 0:
    case 3:
        c->maxBps = 1500000;
        c->nfrmPool = 1;
        break;
    default:
        if (D_00306590.unk0 == 0) {
            c->nfrmPool = 2;
            c->maxBps = 4800000;
        } else if (D_003065CC[0] == 2) {
            c->nfrmPool = 2;
            c->maxBps = 4000000;
        } else {
            c->nfrmPool = 2;
            c->maxBps = 3000000;
        }
        break;
    }
    c->maxWidth = (u16)D_0023BD28->width;
    c->maxHeight = (u16)D_0023BD28->height;
    c->unk14 = 2;
    c->workSize = mwPlyCalcWorkCprmSfd(c);
    if (c->workSize >= D_0023BD28->workSize) {
        D_0023BD28 = NULL;
        return;
    }
    D_0023BC74 = D_0023BD28->work;
    c->work = D_0023BC74;
    alloc_movie_gs_memory((u16)D_0023BD28->width, (u16)D_0023BD28->height);
    if (D_003065D5[0] != 2) {
        D_0023BD28 = NULL;
        return;
    }
    D_0048BF9C[0] = 0;
    D_0023BD24 = 0;
    D_003065A5[0] = 1;
    D_0023BD28->vram = 0;
    redraw_movie_frame(0, (u16)D_0023BD28->width, (u16)D_0023BD28->height);
    D_0023BC70->ply = mwPlyCreateSofdec(c);
    if (D_0023BC70->ply == NULL) {
        D_0023BD28 = NULL;
        D_003065A5[0] = 0;
        return;
    }
    D_0023BC70->unk91 = 0;
    D_0023BC70->errFrames = 0;
    D_0035D350[0] = 0;
}

extern char D_0035BA70[];
extern char D_0035BA80[];           /* (English titles) */

/* An event's movie (the scenario's movie archive, file named by the two strings). File 2's caller passes
   which of the two names to use; File 1 reads it from D_003065CD. */
#ifdef VERSION_F2
void func_00349D00(s32 english) {
#else
void func_00349D00(void) {
#endif
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply == NULL) {
#ifdef VERSION_F2
        create_movie_player(0x200, 0x140);
#else
        create_movie_player(0x200, 0x170);
#endif
        if (D_0023BC70->ply == NULL) {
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
        func_00349E20();
        return;
    }
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
    mwPlySetLpFlg(D_0023BC70->ply, 0);
    mwPlyStartSeamless(D_0023BC70->ply);
    mwPlyReleaseSeamless(D_0023BC70->ply);
}

void set_palette_entry_opaque(s32 a);
char *strcpy(char *dst, const char *src);
s32 sprintf(char *s, const char *fmt, ...);
extern char D_0035BA50[];   /* "PS2continue.sfd" */
extern char D_0035BA60[];   /* "%02d_%d_%d" */

s32 strlen(const char *s);
s32 strcmp(const char *a, const char *b);

/* The message movies by room: names (each byte inverted) and their AFS file ids. */
typedef struct {
    char *name;
    u8 fid;
} MsgMovie;

typedef struct {
    s32 room;           /* -1 ends the table */
    MsgMovie *movies;   /* ends with a NULL name */
} RoomMsgMovies;

extern RoomMsgMovies D_00358B60[];

/* The AFS file id of this room's message movie name (-1: none; room 6: 0). */
s32 func_003418C0(const char *name) {
    char buf[0x100];
    RoomMsgMovies *r;
    MsgMovie *m;
    s32 len;
    s32 i;
    char *d;
    char *s;

    if (D_00306590.scenario == 6) {
        return 0;
    }
    m = NULL;
    for (r = D_00358B60; r->room >= 0; r++) {
        if (r->room == D_00306590.scenario) {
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

/* Queue the continue movie. */
s32 func_00349AF0(void) {
    strcpy((char *)D_0035D350, D_0035BA50);
    mwPlyEntryAfs(D_0023BC70->ply, 3, lookup_sound_archive_name((char *)D_0035D350));
    return 1;
}

/* Play the movies of the messages being shown ("<text>_<text>_<speaker>"; kind 0x63: the
   continue movie); none found stops the player. */
void func_00349B40(void);
void func_00349B40(void) {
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
    skip = 0;
    if (D_00306590.unk0 != 0 && D_003065CC[0] == 2) {
        skip = 1;
        D_003065CC[0] = 1;
    }
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply == NULL) {
        create_movie_player(0x200, 0x140);
        if (D_0023BC70->ply == NULL) {
            return;
        }
    }
    if (skip) {
        return;
    }
    D_0023BC70->unk91 = 1;
    n = 0;
    if (D_00306590.unk0 != 0) {
        for (i = 0; i < D_0048BF60.unk3B; i++) {
            t = D_0048BF60.msgs[i][1];
            c = D_0048BF60.msgs[i][2];
            a = D_0048BF60.msgs[i][0];
            if (a == 0x63) {
                if (func_00349AF0() == 0) {
                    continue;
                }
            } else {
                sprintf((char *)D_0035D350, D_0035BA60, a, t, c);
                if ((fid = func_003418C0((char *)D_0035D350)) == -1) {
                    continue;
                }
                D_0023A148 = fid;
                mwPlyEntryAfs(D_0023BC70->ply, 2, fid);
            }
            n++;
        }
        if (n == 0) {
            func_00349E20();
            return;
        }
    }
    mwPlySetLpFlg(D_0023BC70->ply, 0);
    mwPlyStartSeamless(D_0023BC70->ply);
    mwPlyReleaseSeamless(D_0023BC70->ply);
    D_0023BC70->unk91 = 0;
    set_palette_entry_opaque(0);
}

/* Stops the movie (it ends at its end). */
void func_00349DE0(void) {
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply != NULL) {
        D_0023BC70->ply->vtbl->stop(D_0023BC70->ply);
    }
}

/* Stops and destroys the player. */
void func_00349E20(void) {
    D_0023BC70 = &D_003209B0;
    D_0023A148 = -1;
    D_0035D350[0] = 0;
    if (D_0023BC70->ply != NULL) {
        D_0023BC70->ply->vtbl->stop(D_0023BC70->ply);
        D_0023BC70->ply->vtbl->destroy(D_0023BC70->ply);
        D_0023BC70->ply = NULL;
    }
    D_003065A5[0] = 0;
    D_0048BF9C[0] = 1;
    D_003065CC[0] = 0;
    release_movie_gs_memory();
    D_0023BD28 = NULL;
}

typedef struct {
    const char *n[5];
} StatNames;
extern StatNames D_00358E80;        /* state names */
extern char D_0035BAC0[], D_0035BAD0[], D_0035BAE0[], D_0035BAF0[], D_0035BAF8[], D_0035BB08[],
    D_0035BB18[], D_0035BB28[], D_0035BB38[];

/* Every frame while a movie plays: show its next frame. */
void show_next_movie_frame(void) {
    s32 time;           /* match: the declaration order sets the stack layout */
    s32 tunit;
    MwsfdFrmObj frm;
    StatNames names = D_00358E80;
    MwsfdPlyInf inf;
    char s[0x100];
    s32 t;
    s32 line;

    D_003065CF[0] = 0;
    if (D_0023BC70 != NULL && D_0023BC70->ply != NULL) {
        mwPlyGetPlyInf(D_0023BC70->ply, &inf);
        if (disabled_feature_query_zero(0x76) != 0) {
            D_0023BC70->ply->vtbl->getTime(D_0023BC70->ply, &time, &tunit);
            t = time / tunit;
        }
        D_0023BC70->stat = D_0023BC70->ply->vtbl->getStat(D_0023BC70->ply);
        switch (D_0023BC70->stat) {
        case 0:
            break;
        case 1:
            D_003065CF[0] = 1;
            D_0023BC70->errFrames++;
            if (D_0023BC70->errFrames >= 300) {
                func_00349E20();
            }
            break;
        case 2:
            mwPlyGetCurFrm(D_0023BC70->ply, &frm);
            draw_movie_frame(frm.bufadr, (u16)D_0023BC70->width, (u16)D_0023BC70->height);
            if (frm.bufadr != 0) {
                D_0023BC70->width = frm.width;
                D_0023BC70->height = frm.height;
                D_0023BD20 = frm.frmno;
                D_0023BC70->frm = frm;
                mwPlyRelCurFrm(D_0023BC70->ply);
            }
            break;
        case 3:
            func_00349E20();
            break;
        case 4:
            func_00349E20();
            break;
        }
        if (disabled_feature_query_zero(0xE) != 0) {
            func_00349DE0();
        }
        if (disabled_feature_query_zero(0x76) != 0) {
            line = 2;
            sprintf(s, D_0035BAC0, t);
            draw_debug_text_colored(0xA, line++, -1, s);
            sprintf(s, D_0035BAD0, D_0023BD20);
            draw_debug_text_colored(0xA, line++, -1, s);
            sprintf(s, D_0035BAE0, names.n[D_0023BC70->stat]);
            draw_debug_text_colored(0xA, line++, -1, s);
            if (D_00306590.unk0 != 0) {
                sprintf(s, D_0035BAF0, D_0035D350, D_0023A148);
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

/* 2 when no movie is playing, else its Sofdec state. */
u8 func_0034A290(void) {
    if (disabled_feature_query_zero(0xE) != 0) {
        return 2;
    }
    if (D_0023BC70 == NULL) {
        return 2;
    }
    if (D_0023BC70->ply == NULL) {
        return 2;
    }
    return D_0023BC70->stat;
}

/* A movie is loaded and running. */
s32 func_0034A2F0(void) {
    Movie *m = D_0023BC70;

    if (m->ply == NULL) {
        return 0;
    }
    return m->stat != 0;
}

extern char D_0035BBC0[], D_0035BBE0[], D_0035BC00[], D_0035BC20[];   /* PS2title1/2_jpn/eng.sfd */

/* The title movie (D_003065CD picks the language): part 1, then part 2 five times, without looping. */
void func_0034A7E0(void) {
    s32 fid1;
    s32 fid2;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    D_003065CC[0] = 2;
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (D_0023BC70->ply == NULL) {
            D_003065CC[0] = 0;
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
        func_00349E20();
        return;
    }
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid1);
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
    mwPlySetLpFlg(D_0023BC70->ply, 0);
    mwPlyStartSeamless(D_0023BC70->ply);
}

void func_0034A970(void);
/* The menu background: part 2 of the title movie, looping. */
void func_0034A970(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003065CC[0] = 2;
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        if (D_003065CD[0] == 0) {
            fid = lookup_sound_archive_name(D_0035BBE0);
        } else {
            fid = lookup_sound_archive_name(D_0035BC20);
        }
        if (fid == -1) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        mwPlySetLpFlg(D_0023BC70->ply, 1);
        mwPlyStartSeamless(D_0023BC70->ply);
    }
}

extern char D_0035BB48[];        /* "PS2select.sfd" */

void unpause_three_nonnull_stream_channels(void);
void func_001A8BA0(void);
s32 adxm_lock_counted(void);

/* Stops the movie, the streams and the DMA. */
void func_0034A320(void) {
    MwPly *ply = D_0023BC70->ply;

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
extern u32 D_00358EA0[4];
extern s32 D_00358EA4[];      /* width */
extern s32 D_00358EA8[];      /* height */
extern s32 D_00358EAC[];      /* bytes a line */
extern s32 D_0023BD14;
extern u32 D_0023BCB8;      /* its handle */
u32 flCreateTextureHandle(u32 *tex, u32 flag);

u32 func_0034A380(s32 unused, s32 w, s32 h) {
    D_00358EA4[0] = w;
    D_00358EA8[0] = h;
    D_00358EAC[0] = w * 4;
    D_0023BD14 = w;
    D_0023BCB8 = flCreateTextureHandle(D_00358EA0, 4);
    return D_0023BCB8;
}

void func_0034A3D0(void);
/* The select screen's background movie, looping. */
void func_0034A3D0(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003065CC[0] = 2;
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x1A0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035BB48)) == -1) {
            func_00349E20();
            return;
        }
        mwPlyStartAfsLp(D_0023BC70->ply, 3, fid);
    }
}

/* The small movie (256 x 224), looping AFS file 5 of archive 2. */
void func_0034AA60(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        D_003065CC[0] = 3;
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x100, 0xE0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        mwPlyStartAfsLp(D_0023BC70->ply, 2, 5);
    }
}

void load_font_and_start_text_list(u32 mode);
void set_active_font_control_word_a0(s32 a);

void func_0034AAE0(void) {
    func_00349E20();
    load_font_and_start_text_list(7);
    set_active_font_control_word_a0(1);
}

extern char D_0035BC38[];        /* "PS2option.sfd" */

/* The options screen's movie (small), looping. */
void func_0034AB10(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
#ifdef VERSION_F2   /* File 2 plays it full size */
        D_003065CC[0] = 2;
#else
        D_003065CC[0] = 3;
#endif
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
#ifdef VERSION_F2
            create_movie_player(0x200, 0x1C0);
#else
            create_movie_player(0x100, 0xE0);
#endif
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035BC38)) == -1) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        mwPlySetLpFlg(D_0023BC70->ply, 1);
        mwPlyStartSeamless(D_0023BC70->ply);
    }
}

/* Stops the movie player. */
void func_0034ABE0(void) {
    func_00349E20();
}

/* A 512 x 128 movie, looping AFS file fid of archive 2. */
void func_0034ABF0(s32 fid) {
    if (disabled_feature_query_zero(0xE) == 0) {
        D_003065CC[0] = 0;
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x80);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        mwPlyStartAfsLp(D_0023BC70->ply, 2, fid);
    }
}

extern char D_0035BC48[], D_0035BC58[];     /* PS2demo01/02.sfd */

#ifndef VERSION_F2
/* As create_movie_player with a fixed 3 Mbps player held (unk91) at the start; -1 when it can't be made. */
s32 func_0034AE10(s16 w, s16 h) {
    MwsfdCrePrm *c;

    D_0023BD20 = 0;
    get_movie_player_memory(w, h);
    D_0023BC70 = &D_003209B0;
    D_0023BC70->width = w;
    D_0023BC70->height = h;
    c = &D_0023BC70->cprm;
    memset(c, 0, sizeof(MwsfdCrePrm));
    c->unk20 = 0x11;
    c->ftype = 3;
    c->nfrmPool = 2;
    c->maxBps = 3000000;
    c->maxWidth = (u16)D_0023BD28->width;
    c->maxHeight = (u16)D_0023BD28->height;
    c->unk14 = 2;
    c->workSize = mwPlyCalcWorkCprmSfd(c);
    if (c->workSize >= D_0023BD28->workSize) {
        D_0023BD28 = NULL;
        return -1;
    }
    D_0023BC74 = D_0023BD28->work;
    c->work = D_0023BC74;
    alloc_movie_gs_memory((u16)D_0023BD28->width, (u16)D_0023BD28->height);
    if (D_003065D5[0] != 2) {
        D_0023BD28 = NULL;
        return -1;
    }
    D_0048BF9C[0] = 0;
    D_0023BD24 = 0;
    D_003065A5[0] = 1;
    D_0023BD28->vram = 0;
    redraw_movie_frame(0, (u16)D_0023BD28->width, (u16)D_0023BD28->height);
    D_0023BC70->ply = mwPlyCreateSofdec(c);
    if (D_0023BC70->ply == NULL) {
        D_0023BD28 = NULL;
        D_003065A5[0] = 0;
        return -1;
    }
    D_0023BC70->unk91 = 1;
    D_0023BC70->errFrames = 0;
    D_0035D350[0] = 0;
    return 0;
}
#endif

/* An attract-mode movie. */
void func_0034AFB0(s32 which) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003065CC[0] = 2;
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        if (which == 0) {
            fid = lookup_sound_archive_name(D_0035BC48);
        } else {
            fid = lookup_sound_archive_name(D_0035BC58);
        }
        if (fid == -1) {
            func_00349E20();
            return;
        }
        mwPlyStartAfs(D_0023BC70->ply, 3, fid);
    }
}

extern char D_0035BB78[];   /* the first one's name */
extern char D_0035BB88[];
extern char D_0035BBA0[];
void start_named_AFS_member(s32 a, const char *name);
void pause_ADXT_channel(s32 n);

#ifndef VERSION_F2
extern char D_0035BB58[], D_0035BB68[];

/* Plays the opening movie once: full size (D_0035BB58), or with english the 0x140-high one (D_0035BB68). */
void func_0034A480(s32 english) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    D_003065CC[0] = 2;
    if (english == 0) {
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BB58);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        }
    } else {
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BB68);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        }
    }
    mwPlySetLpFlg(D_0023BC70->ply, 0);
    mwPlyStartSeamless(D_0023BC70->ply);
    mwPlyReleaseSeamless(D_0023BC70->ply);
    D_0023BC70->unk91 = 0;
    set_palette_entry_opaque(0);
}
#endif

/* Starts the movie D_0035BB78 once (not while slot 0xE runs). */
void start_movie_once(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003065CC[0] = 0;
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (D_0023BC70->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BB78);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
            mwPlySetLpFlg(D_0023BC70->ply, 0);
            mwPlyStartSeamless(D_0023BC70->ply);
            mwPlyReleaseSeamless(D_0023BC70->ply);
        }
        start_named_AFS_member(1, D_0035BB88);
        pause_ADXT_channel(1);
        set_palette_entry_opaque(0);
    }
}

/* The same with D_0035BA50 ("PS2continue.sfd"). */
void start_continue_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003065CC[0] = 0;
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (D_0023BC70->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BA50);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
            mwPlySetLpFlg(D_0023BC70->ply, 0);
            mwPlyStartSeamless(D_0023BC70->ply);
            mwPlyReleaseSeamless(D_0023BC70->ply);
        }
        start_named_AFS_member(1, D_0035BBA0);
        pause_ADXT_channel(1);
        set_palette_entry_opaque(0);
    }
}

#include "fltex.h"
#include "system.h"

void flPS2DeleteVramList(FlTexture *t);
void flPS2_Mem_move64(u8 *src, u8 *dst, s32 n);

/* Copies a movie frame (w x h pixels, in 16 x 16 macroblocks) out of src. */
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

/* Writes a frame into texture h (1 up) and drops it from VRAM. */
void write_movie_frame_to_texture(u16 h, u8 *src, s32 w, s32 ht) {
    FlTexture *t = &flTexture[h - 1];

    copy_movie_frame_blocks((u8 *)flPS2GetSystemBuffAdrs(t->mem), src, w, ht);
    flPS2DeleteVramList(t);
}
