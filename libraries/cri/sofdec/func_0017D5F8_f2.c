// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > func_0017D5F8_f2.c */
/* CRI Sofdec effects: the tag information of the Z part.
   From a matched decomp.me scratch (decomp.me/scratch/G0aB2). */
#define NULL ((void *)0)

typedef signed char Sint8;
typedef int Sint32;
typedef float Float32;
typedef Sint32 Bool;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

typedef struct {
    Sint32 status;
    SJCK chunk;
    char _pad[4];
} SFXZ_INFO;

typedef struct {
    /* 0x0  */ Bool used;
    /* 0x4  */ char _pad_0x4[0x4];
    /* 0x8  */ SFXZ_INFO inf;
    /* 0x18 */ SFXZ_INFO hdr;
    /* 0x28 */ SFXZ_INFO frm;
    /* 0x34 */ char _pad_0x34[8];
    /* 0x3C */ Float32 z_clip_near;
    /* 0x40 */ Float32 z_clip_far;
} SFXZ_OBJ;

typedef SFXZ_OBJ *SFXZ;

/* Gives where the tag information is and its length; NULL and 0 unless its state is 1. */
// src: DECOMPME G0aB2.c SFXZ_GetTagInf
void SFXZ_GetTagInf(SFXZ sfxz, Sint8** inf_data, Sint32* inf_len) {
    SFXZ_INFO* tag_inf = &sfxz->inf;
    if (sfxz->inf.status != 1) {
        *inf_data = NULL;
        *inf_len = 0;
        return;
    }

    *inf_data = tag_inf->chunk.data;
    *inf_len = tag_inf->chunk.len;
}
