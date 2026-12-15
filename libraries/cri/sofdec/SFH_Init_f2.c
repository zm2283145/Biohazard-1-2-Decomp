// cc: ee-gcc2.96 -O2 -g2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_Init_f2.c */
/* CRI Sofdec movies: starting the header reader.
   From a matched decomp.me scratch (decomp.me/scratch/tFn8R). */
#define sfh_init_cont sfh_init_cnt
#define sfh_objinf sfh_pool
#define sfhlib_version_dummy sfh_verstr_ptr

typedef unsigned char Uint8;
typedef int Sint32;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef struct {
    Sint32 max_handles;
    Sint32 num_handles_in_use;
    SfhObj* work;
} SfhObjInfo;

extern Sint32 sfh_init_cont;
extern SfhObjInfo sfh_objinf;
/* match: Uint8 *, not the char * that SFH_GetSbverStr returns; with char * the compiler orders the stores and saves its
   registers differently. */
extern Uint8* sfhlib_version_dummy;

char* SFH_GetSbverStr();
void initLibWork(Sint32 num_handles, SfhObj* work);
void initObjInf(SfhObjInfo*, Sint32 num_handles, SfhObj* work);

/* Sets up the header reader with room for num_handles headers in work. Only the first call does it. */
// src: DECOMPME tFn8R.c SFH_Init
void SFH_Init(Sint32 num_handles, void* work) {
    if (sfh_init_cont <= 0) {
        sfh_init_cont++;
        sfhlib_version_dummy = SFH_GetSbverStr();
        initLibWork(num_handles, work);
        initObjInf(&sfh_objinf, num_handles, work);
    }
}
