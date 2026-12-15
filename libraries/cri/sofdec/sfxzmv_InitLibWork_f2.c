// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > sfxzmv_InitLibWork_f2.c */
/* CRI Sofdec effects: the work of the Z movie part.
   From a matched decomp.me scratch (decomp.me/scratch/t9gxb). */
#define MAX_SFXZ_HANDLES 0x8

typedef signed char Sint8;
typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

typedef struct {
    /* 0x0  */ Bool used;
    /* 0x4  */ char _pad_0x4[0x28];
    /* 0x2C */ SJCK    sj_chunk;
    /* 0x34 */ char _pad_0x34[8];
    /* 0x3C */ float z_clip_near;
    /* 0x40 */ float z_clip_far;
} SFXZ_OBJ;

typedef struct {
    Sint32 num_handles_allocated;
    Sint32 zbuf_type;
    Sint32 num_handles;
    SFXZ_OBJ handles[MAX_SFXZ_HANDLES];
} SFXZ_LIBWORK;

extern SFXZ_LIBWORK sfxz_work;

/* Clears the Z movie work, gives it its eight handles and sets Z buffer type 0. */
// src: DECOMPME t9gxb.c sfxzmv_InitLibWork
void sfxzmv_InitLibWork(void) {
    memset(&sfxz_work, 0, sizeof(SFXZ_LIBWORK));
    sfxz_work.num_handles = MAX_SFXZ_HANDLES;
    SFXZ_SetZbufType(0);
}
