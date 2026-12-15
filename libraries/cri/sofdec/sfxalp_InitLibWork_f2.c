// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > sfxalp_InitLibWork_f2.c */
/* CRI Sofdec effects: the work of the alpha part.
   From a matched decomp.me scratch (decomp.me/scratch/xA8Ur). */
#define sfxa_work sfxa_lib
#define MAX_SFXA_HANDLES 0x8

typedef int Sint32;
typedef Sint32 Bool;

typedef enum {
	MWSFD_LUMIKEY_BLACK		= 0,
	MWSFD_LUMIKEY_WHITE		= 1,
	MWSFD_LUMIKEY_END
} MwsfdLumiKey;

typedef struct {
    MwsfdLumiKey lumi_key;
    Sint32 threshold_in;
    Sint32 threshold_out;
} AlphaKey;

typedef struct {
    Sint32 used;
    Bool need_updated_lumi_tbl;
    AlphaKey key;
} SFXA_OBJ;

typedef struct {
    Sint32 num_handles_allocated;
    Sint32 num_handles;
    SFXA_OBJ handles[MAX_SFXA_HANDLES];
} SFXA_LIBWORK;

extern SFXA_LIBWORK sfxa_work;

/* Clears the alpha work and gives it its eight handles. */
// src: DECOMPME xA8Ur.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void) {
    memset(&sfxa_work, 0, sizeof(SFXA_LIBWORK));
    sfxa_work.num_handles = MAX_SFXA_HANDLES;
}
