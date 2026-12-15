// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_vom_f2.c */
/* CRI Sofdec video output (SFVOM): the calls that have little or nothing to do.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_vom.c. */
#define SFVOM_AddWrite func_00178BF8
#define SFVOM_GetWrite func_00178BD8
#define SFVOM_Pause func_00178BD0
#define SFVOM_Seek func_00178CB0
#define SFVOM_Start func_00178BC0
#define SFVOM_Stop func_00178BC8

typedef struct SfdHandle SfdHandle;

int sfd_ReportError(SfdHandle *handle, int code);

/* Starting: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC78
int SFVOM_Start(SfdHandle *handle) {
    return 0;
}

/* Stopping: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC70
int SFVOM_Stop(SfdHandle *handle) {
    return 0;
}

/* Pausing: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC68
int SFVOM_Pause(SfdHandle *handle, int state) {
    return 0;
}

/* The output cannot be written through this call: an error. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC40
int SFVOM_GetWrite(SfdHandle *handle, void *transfer) {
    return sfd_ReportError(handle, 0xFF000701);
}

/* The output cannot be written through this call: an error. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC18
int SFVOM_AddWrite(SfdHandle *handle, int parameter, int value) {
    return sfd_ReportError(handle, 0xFF000701);
}

/* Seeking: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FB54
int SFVOM_Seek(SfdHandle *handle, int parameter, int value) {
    return 0;
}
