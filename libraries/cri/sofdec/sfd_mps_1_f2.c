// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_1_f2.c */
/* CRI Sofdec stream splitter and video part: ending, running and an unused call.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c. */
#define SFMPS_AddRead func_0016B6E8
#define SFMPS_Finish func_00169DD8
#define SFMPV_ExecServer func_0016BFF0

typedef struct SfdHandle SfdHandle;

void MPS_Finish(void);
int sfmpv_ExecServerSub(SfdHandle *handle);
int sfd_ReportError(SfdHandle *handle, int code);

/* Ends the MPEG stream library of the splitter. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684
int SFMPS_Finish(void) {
    MPS_Finish();
    return 0;
}

/* Runs one step of the video part. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664
int SFMPV_ExecServer(SfdHandle *handle) {
    return sfmpv_ExecServerSub(handle);
}

/* The splitter has no output of its own to read on in: an error. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C
int SFMPS_AddRead(SfdHandle *handle, int parameter, int value) {
    return sfd_ReportError(handle, 0xFF000D0B);
}
