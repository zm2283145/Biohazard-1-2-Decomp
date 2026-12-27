// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_f2.c */
/* CRI Sofdec stream splitter: running it and its calls that are errors; with them one call of the movie streams and one
   of the video output.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c. */
#define SFMPS_ExecServer func_00169DF8
#define SFMPS_GetConcatCnt Sofdec_get_program_context_counter14_candidate
#define SFMPS_GetRead func_0016B6C8
#define SFMPS_GetWrite func_0016B688
#define sfvom_IsPrepEnd Sofdec_return_one_output_admission_leaf_178ED8_candidate
#include "cri/mps_2.h"
#include "cri/sfd_handle.h"
#define SFMPS_WORK(handle) ((SfmpsWork *)(handle)->transports[1].context)

typedef struct SfmpsWork {
    MpsHandle *decoder;
    int max_video_bound;
    int max_audio_bound;
    int video_pts_baseline;
    int audio_pts_baseline;
    int concat_count;
} SfmpsWork;

int ADXSTM_Start(void *stm);
int sfmps_ExecServerSub(SfdHandle *handle);
int sfd_ReportError(SfdHandle *handle, int code);

/* Starts the file stream of a movie stream. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684
int func_001641B0(void *stm) {
    ADXSTM_Start(stm);
    return 0;
}

/* Runs one step of the splitter. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664
int SFMPS_ExecServer(SfdHandle *handle) {
    return sfmps_ExecServerSub(handle);
}

/* The video output has nothing to wait for before it is prepared: always 1. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_25740
int sfvom_IsPrepEnd(SfdHandle *handle) {
    return 1;
}

/* The splitter has no output of its own to read: an error. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_25034
int SFMPS_GetRead(SfdHandle *handle, void *transfer) {
    return sfd_ReportError(handle, 0xFF000D0B);
}

/* The splitter's input cannot be written through it: an error. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C
int SFMPS_GetWrite(SfdHandle *handle, void *transfer) {
    return sfd_ReportError(handle, 0xFF000D0B);
}

/* How many joined movies the stream has gone through. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_24E94
int SFMPS_GetConcatCnt(SfdHandle *handle) {
    return SFMPS_WORK(handle)->concat_count;
}

int SFMPS_Init();
int func_00169DD8();
int func_00169DF8();
int func_0016B668();
int func_0016B670();
int func_0016B678();
int func_0016B680();
int func_0016B688();
int func_0016B6C8();
int func_0016B6E8();
int SFMPS_Create();
int SFMPS_Destroy();
int SFMPS_AddWrite();
int SFMPS_Seek();

/* the stream splitter's functions, as the playback server calls them */
void *sfmps_handler[14] = {
    SFMPS_Init, func_00169DD8, func_00169DF8, SFMPS_Create, SFMPS_Destroy,
    func_0016B668, func_0016B670, func_0016B678, func_0016B680, func_0016B688,
    SFMPS_AddWrite, func_0016B6C8, func_0016B6E8, SFMPS_Seek,
};
