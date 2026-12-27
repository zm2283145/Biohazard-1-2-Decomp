// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libmpeg > error.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/error.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"
#include "cri/stdio_2.h"

char D_0021FDB8[16] = "[MPEG ERROR]%s\n";

// src: DW4 src/sony/libmpeg/error.c _ErrMessage
void _ErrMessage(char *message) {
    scePrintf(D_0021FDB8 /* "[MPEG ERROR]%s\n" */, message);
}


// src: DW4 src/sony/libmpeg/error.c _sceMpegError1
void _sceMpegError1(_sceMpegDecoder *dec, char *format, int value) {
    char message[256];

    sprintf(message, format, value);
    _sceMpegError(dec, message);
}


/* An error goes to the stream's error callback when one is registered, else to the console. */
// src: DW4 src/sony/libmpeg/error.c _sceMpegError
void _sceMpegError(_sceMpegDecoder *dec, char *message) {
    sceMpegCbDataError cbdata;

    if (dec->mp != 0 && dec != 0 && dec->callbacks[sceMpegCbError].func != 0) {
        cbdata.type = sceMpegCbError;
        cbdata.errMessage = message;
        _sceMpegDispatchMpegCallback(dec->mp, (sceMpegCbData *)&cbdata);
    } else {
        _ErrMessage(message);
    }
}
