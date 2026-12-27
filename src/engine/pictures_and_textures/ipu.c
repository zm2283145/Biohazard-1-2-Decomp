/* BOTH GAMES | engine > pictures and textures > ipu.c */
/* Effect movies: short movies (data\rom\eff_mov\eff_NNN.mov) decoded one picture a frame by the IPU, the PS2's MPEG
   decoder, and written to a texture. load_effect_movie sets one up, decode_effect_movie_picture is the frame step
   (it calls decode_movie_next_picture), and release_effect_movie lets it go. The IPU and its DMA channels are driven
   through their registers (HW_REG32). The movie's work, gMovieWork, is shared with the other movie player in
   engine/movies/movie.c. */
#include "common.h"
#include "options.h"
#include "ps2mem.h"


/* This file's view of the movie work (src/engine/movies/movie.c's Movie is the other): 0x98 bytes, of which the
   effect movies use the first word (non-zero while one is set up) and the texture asset key at 0x84. */
typedef struct {
    s32 active;
    u8 unk4[0x80];
    s32 textureAsset;       /* 0x84: key of the texture the decoded pictures go to */
    u8 unk88[0x10];
} MovieWork;

extern MovieWork gMovieWork;
extern MovieWork *gMovie;
void decode_movie_next_picture(u8 *dec);

typedef struct {
    s32 unk0;
    u32 stream;     /* 0x04 */
    s32 size;       /* 0x08 */
    u32 pictureWidth;       /* 0x0C: the picture's width in pixels */
    u32 pictureHeight;      /* 0x10: its height in pixels */
    u32 frames;     /* 0x14 */
    u32 frame;      /* 0x18 */
    s32 width;      /* 0x1C */
    s32 height;     /* 0x20 */
    s32 flag;       /* 0x24: toggled each time a picture is handed on */
    u32 chain;      /* 0x28 */
    u32 out;        /* 0x2C */
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 env[1];     /* 0x40 */
} IpuMovie;

extern IpuMovie *gEffectMovieDecoder;
s32 sceIpuSync(s32 mode, u16 timeout);
void sceIpuStopDMA(void *env);
void sceIpuRestartDMA(void *env);
void build_movie_ipu_ref_dma_chain(u32 tag, u32 addr, s32 size);
void start_movie_ipu_input_chain(u32 addr);
void start_movie_ipu_output_dma(u32 addr, s32 size);
u32 peek_movie_ipu_byte(void);
void store_decoded_picture_in_texture(IpuMovie *m);
void write_movie_frame_to_texture(); /* SUBMAIN.BIN: write_movie_frame_to_texture */
extern s32 D_0023BCB8;
s32 sprintf(char *s, const char *fmt, ...);
s32 flFileLength(const char *name);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);

void Movie_Destroy(void);       /* SUBMAIN.BIN: the movie stops */
void release_assets_by_key_range(s32 first, s32 n);
void *memset(void *p, s32 c, u32 n);

char gEffectMovieFileFmt[32] = {
    "\144\141\164\141\134\162\157\155\134\145\146\146\137\155\157\166\134\145\146\146"
    "\137\045\060\063\144\056\155\157\166"
};

/* Decodes the next picture of the playing movie when one is loaded.
   File 1 only. */
void decode_effect_movie_picture(void) {
    gMovie = &gMovieWork;
    if (gMovie != NULL && gMovie->active != 0 && gMovie->textureAsset != 0) {
        decode_movie_next_picture((u8 *)gMovie);
    }
}

/* Decodes the movie's next picture through the IPU (first feeding the whole stream), waits for the picture's DMA,
   hands it on (store_decoded_picture_in_texture) and counts frames round.
   File 1 only. */
void decode_movie_next_picture(u8 *dec) {
    u32 r;

    if (gEffectMovieDecoder != NULL) {
        if (gEffectMovieDecoder->frame == 0) {
            build_movie_ipu_ref_dma_chain(gEffectMovieDecoder->chain, gEffectMovieDecoder->stream + 0x10,
                    gEffectMovieDecoder->size);
            HW_REG32(0x10002010) = 0x40000000;
            sceIpuSync(0, 0);
            HW_REG32(0x10002000) = 0;
            sceIpuSync(0, 0);
            start_movie_ipu_input_chain(gEffectMovieDecoder->chain);
            HW_REG32(0x10002010) = 0;
            sceIpuStopDMA(&gEffectMovieDecoder->env);
        }
        sceIpuRestartDMA(&gEffectMovieDecoder->env);
        start_movie_ipu_output_dma(gEffectMovieDecoder->out, gEffectMovieDecoder->width * gEffectMovieDecoder->height);
        r = peek_movie_ipu_byte();
        HW_REG32(0x10002010) = (r & ~4) << 16;
        HW_REG32(0x10002000) = (((r >> 2) & 1) << 24) | 0x10010000;
        sceIpuSync(0, 0);
        while ((HW_REG32(0x1000B000) >> 8) & 1) {
        }
        HW_REG32(0x10002000) = 0x40000020;
        sceIpuSync(0, 0);
        sceIpuStopDMA(&gEffectMovieDecoder->env);
        store_decoded_picture_in_texture(gEffectMovieDecoder);
        if (++gEffectMovieDecoder->frame >= gEffectMovieDecoder->frames) {
            gEffectMovieDecoder->frame = 0;
        }
    }
}

/* Loads picture id's file (gEffectMovieFileFmt) into the work area and lays out the movie's buffers after it.
   Both games. */
/* match: one variable walks the buffers (the file's end, then each buffer aligned to 64 bytes in turn) */
void load_effect_movie(s32 id) {
    char path[0x100];
    u8 *file;
    u32 next;
    s32 size;
    u32 work;
    u32 n;

    gMovie = &gMovieWork;
    gMovie->textureAsset = D_0023BCB8;
    gEffectMovieDecoder = (IpuMovie *)(work = gOptions.workMemory);
    memset(gEffectMovieDecoder, 0, 0x64);
    file = (u8 *)((work + 0xA3) & ~0x3F);
    sprintf(path, gEffectMovieFileFmt, id);
    size = flFileLength(path);
    gfx_decode_image_dispatch(path, file, 1, size);
    gEffectMovieDecoder->stream = (u32)file;
    gEffectMovieDecoder->size = *(u32 *)(file + 4) - 8;
    gEffectMovieDecoder->pictureWidth = *(s16 *)(file + 8);
    gEffectMovieDecoder->pictureHeight = *(s16 *)(file + 0xA);
    gEffectMovieDecoder->frames = *(u32 *)(file + 0xC);
    gEffectMovieDecoder->frame = 0;
    gEffectMovieDecoder->width = gEffectMovieDecoder->pictureWidth >> 4;
    gEffectMovieDecoder->height = gEffectMovieDecoder->pictureHeight >> 4;
    next = (u32)file + size;
    next = (next + 0x3F) & ~0x3F;
    gEffectMovieDecoder->chain = next;
    next = (next + 0x7F) & ~0x3F;
    gEffectMovieDecoder->out = next;
    n = gEffectMovieDecoder->pictureWidth * gEffectMovieDecoder->pictureHeight * 4;
    gEffectMovieDecoder->unk0 = 0;
    next = (next + n + 0x3F) & ~0x3F;
    gEffectMovieDecoder->unk30 = next;
    next = (next + n + 0x3F) & ~0x3F;
    gEffectMovieDecoder->unk34 = next;
    next = (next + n + 0x3F) & ~0x3F;
    gEffectMovieDecoder->unk3C = next;
    gMovieWork.active = 1;
}


/* Starts DMA channel 4 (to the IPU) in chain mode from the tag at addr.
   File 1 only. */
void start_movie_ipu_input_chain(u32 addr) {
    HW_REG32(0x1000B430) = addr;
    HW_REG32(0x1000B420) = 0;
    HW_REG32(0x1000B400) = 0x105;
}

/* Releases the effect movie: frees its texture asset and clears its work. When the other movie player is running
   (an option is set), that one is stopped instead.
   Both games. */
void release_effect_movie(void) {
    gMovie = &gMovieWork;
    if (gOptions.unk15 != 0) {
        Movie_Destroy();
        return;
    }
    if (gMovie->active != 0) {
        if (gMovie->textureAsset != 0) {
            release_assets_by_key_range(0xFF0, 1);
            gMovie->textureAsset = 0;
        }
        gMovie->active = 0;
        memset(&gMovieWork, 0, sizeof(gMovieWork));
    }
}

/* A DMA chain at tag (written uncached) that sends size bytes from addr, at most 0xFFFF0 a link.
   File 1 only. */
void build_movie_ipu_ref_dma_chain(u32 tag, u32 addr, s32 size) {
    u64 *p = (u64 *)(tag | 0x20000000);
    s32 n;
    u32 id;

    while (size > 0) {
        n = size < 0xFFFF0 ? size : 0xFFFF0;
        size -= n;
        id = size != 0 ? 3 : 0;
        *p = (u64)(u32)(((n + 15) / 16 * 16) / 16) | (((u64)addr << 32) | ((u64)id << 28));
        addr += n;
        p += 2;
    }
}

/* Starts DMA channel 3 (from the IPU) into addr for size bytes (counted in 16-byte quadwords).
   File 1 only. */
void start_movie_ipu_output_dma(u32 addr, s32 size) {
    HW_REG32(0x1000B010) = addr;
    HW_REG32(0x1000B020) = (u32)(size << 10) >> 4;
    HW_REG32(0x1000B000) = 0x100;
}

#ifndef VERSION_F2
/* Peeks the next byte of the IPU's input (an FDEC of no bits), then takes its eight bits off (File 1 only).
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/game/unsorted/unit_00418390.c, func_00418AE0.
   File 1 only. */
u32 peek_movie_ipu_byte(void) {
    int byte;

    HW_REG32(0x10002000) = 0x40000000;
    sceIpuSync(0, 0);
    byte = (HW_REG32(0x10002000) >> 24) & 0xFF;
    sceIpuSync(0, 0);
    HW_REG32(0x10002000) = 0x40000008;
    sceIpuSync(0, 0);
    return byte;
}
#endif

/* Writes the decoded picture to the movie's texture, then flips the flag the next picture waits on.
   File 1 only. */
void store_decoded_picture_in_texture(IpuMovie *m) {
    s32 w = m->pictureWidth;
    s32 ht = m->pictureHeight;

    write_movie_frame_to_texture(gMovie->textureAsset, m->out, w, ht);
    m->flag ^= 1;
}
