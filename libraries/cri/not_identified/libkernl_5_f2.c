// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > cri > not identified > libkernl_5_f2.c */
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define Exit func_001643C0
#define TerminateLibrary ADXSTM_Stop
#define libc_2DBAC0 ADXSTM_ReleaseFile
#include "sdk/sif_rpc.h"

void TerminateLibrary(s32 status);

extern void libc_2DBAC0(s32 status);

/* func_001643C0 in Outbreak: stops an ADX stream and releases its file. The donor's Exit has the same code for
   other calls. */
// src: DDS src/dds1/sdk/libkernl.c Exit
void Exit(s32 status)  {
    TerminateLibrary(status);
    libc_2DBAC0(status);
}
