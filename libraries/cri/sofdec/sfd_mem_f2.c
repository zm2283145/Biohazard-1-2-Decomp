// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mem_f2.c */
/* CRI Sofdec input from memory (SFMEM): the calls that have little or nothing to do.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mem.c. */
#define SFMEM_AddRead func_00169C88
#define SFMEM_Destroy func_00169BF8
#define SFMEM_Pause func_00169C18
#define SFMEM_Seek func_00169CA8
#define SFMEM_Standby func_00169C00
#define SFMEM_Start func_00169C08
#define SFMEM_Stop func_00169C10

typedef struct SfdHandle SfdHandle;

int sfd_ReportError(SfdHandle *handle, int code);

/* Freeing the input: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E48
int SFMEM_Destroy(SfdHandle *handle) {
    return 0;
}

/* Getting ready: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E40
int SFMEM_Standby(SfdHandle *handle) {
    return 0;
}

/* Starting: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E38
int SFMEM_Start(SfdHandle *handle) {
    return 0;
}

/* Stopping: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E30
int SFMEM_Stop(SfdHandle *handle) {
    return 0;
}

/* Pausing: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E28
int SFMEM_Pause(SfdHandle *handle, int state) {
    return 0;
}

/* Moving the read position is an error: the input is only written from here. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D80
int SFMEM_AddRead(SfdHandle *handle, int parameter, int value) {
    return sfd_ReportError(handle, 0xFF000501);
}

/* The input cannot seek: nothing to do. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D78
int SFMEM_Seek(SfdHandle *handle, int parameter, int value) {
    return 0;
}
