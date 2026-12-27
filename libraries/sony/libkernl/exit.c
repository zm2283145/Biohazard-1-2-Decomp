// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > exit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/exit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define Copy Copy_kernel_wrapper_candidate_0011D820
#define kCopy copy_bytes_forward_for_original_exec_argument_service
#define setup SetSyscall_kernel_wrapper_candidate_0011D860

#include "sdk/libkernl.h"
#include "cri/string_2.h"

#define EXEC_ARG_SLOTS 16
#define EXEC_ARGC_MAX (EXEC_ARG_SLOTS - 1)

int _ExecPS2(void *entry, void *gp, int argc, char **argv);
void _LoadExecPS2(const char *filename, int argc, char **argv);
void _Exit(int status);
void _ExecOSD(int argc, char **argv);


int Copy(void *dst, const void *src, int size);

int copy_bytes_forward_for_original_exec_argument_service(unsigned char *dst, unsigned char *src, unsigned int size);

SyscallEntry SysEntry_exit = {
    90, (void *)copy_bytes_forward_for_original_exec_argument_service,
};

char D_0021A8D0[56] = {
    0, 0, 0, 0, 0, 0, 0, 0, 88, -13, -8, -62, 31, 110, -91, 1, 0, 0, 0, 0, 0, 0, 0, 0, 24, 45, 68, 84, -5,
    33, -23, 63, 24, 45, 68, 84, -5, 33, -7, 63, 24, 45, 68, 84, -5, 33, 9, 64, 6, 92, 20, 51, 38, -90, -95,
    60,
};

// src: DW4 src/sony/libkernl/exit.c kCopy
int kCopy(unsigned char *dst, unsigned char *src, unsigned int size) {
    unsigned int i;
    for (i = 0; i < size; i++) {
        *dst++ = *src++;
    }
    return 0;
}

void setup(int number, void *handler);


/* Writes argv[0] = filename and argv[1..argc] into the kernel's argument area; returns the copied
 * filename. */
// src: DW4 src/sony/libkernl/exit.c SetArg
char *SetArg(const char *filename, int argc, char **argv) {
    char **slot = (char **)_kExecArg;
    char *data = (char *)(slot + EXEC_ARG_SLOTS);
    char *strings = data;
    int length;
    int i;
    setup(SysEntry_exit.number, SysEntry_exit.handler);
    if (argc > EXEC_ARGC_MAX) argc = EXEC_ARGC_MAX;
    Copy(slot, &data, 4);
    slot++;
    length = strlen(filename) + 1;
    Copy(data, filename, length);
    data += length;
    for (i = 0; i < argc; i++) {
        Copy(slot, &data, 4);
        slot++;
        length = strlen(argv[i]) + 1;
        Copy(data, argv[i], length);
        data += length;
    }
    return strings;
}


// src: DW4 src/sony/libkernl/exit.c TerminateLibrary
void TerminateLibrary(void) {
    InitTLB();
}


extern char D_0021A8D0[];
// src: DW4 src/sony/libkernl/exit.c ExecPS2
int ExecPS2(void *entry, void *gp, int argc, char **argv) {
    int result;
    SetArg(D_0021A8D0 /* "" */, argc, argv);
    TerminateLibrary();
    result = _ExecPS2(entry, gp, argc, (char **)(_kExecArg + 4));
    return result;
}


// src: DW4 src/sony/libkernl/exit.c LoadExecPS2
void LoadExecPS2(const char *filename, int argc, char **argv) {
    char *name = SetArg(filename, argc, argv);
    TerminateLibrary();
    _LoadExecPS2(name, argc, (char **)(_kExecArg + 4));
}


// src: DW4 src/sony/libkernl/exit.c Exit
void Exit(int status) {
    TerminateLibrary();
    _Exit(status);
}


extern char D_0021A8D0[];
// src: DW4 src/sony/libkernl/exit.c ExecOSD
void ExecOSD(int argc, char **argv) {
    SetArg(D_0021A8D0 /* "" */, argc, argv);
    TerminateLibrary();
    _ExecOSD(argc, (char **)(_kExecArg + 4));
}
