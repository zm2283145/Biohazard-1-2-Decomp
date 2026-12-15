// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > ext_1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/ext.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libmpeg.h"
#define USER_DATA_START_CODE 0x1b2
#define EXTENSION_START_CODE 0x1b5

void _quantMatrixExtension(_sceMpegDecoder *dec);

void _pictureDisplayExtension(_sceMpegDecoder *dec);

void _copyrightExtension(_sceMpegDecoder *dec);

void _pictureCodingExtension(_sceMpegDecoder *dec);

void _nextStartCode(_sceMpegDecoder *dec);

// src: DW4 src/sony/libmpeg/ext.c _extensionAndUserData
void _extensionAndUserData(_sceMpegDecoder *dec)  {
    void (*extension[11])(_sceMpegDecoder *dec) = {
        _unknownExtension,
        _sequenceExtension,
        _sequenceDisplayExtension,
        _quantMatrixExtension,
        _copyrightExtension,
        _sequenceScalableExtension,
        _unknownExtension,
        _pictureDisplayExtension,
        _pictureCodingExtension,
        _pictureSpatialScalableExtension,
        _pictureTemporalScalableExtension,
    };
    unsigned int code;
    unsigned int id;

    _nextStartCode(dec);
    while ((code = _ipuShowBits(dec, 32)) == EXTENSION_START_CODE || code == USER_DATA_START_CODE) {
        if (code == EXTENSION_START_CODE) {
            _ipuFlushBits(dec, 32);
            id = _ipuGetBits(dec, 4);
            id = id > 10 ? 0 : id;
            extension[id](dec);
            _nextStartCode(dec);
        } else {
            _ipuFlushBits(dec, 32);
            _nextStartCode(dec);
        }
    }
}

void _pictureCodingExtension(_sceMpegDecoder *dec);

void _quantMatrixExtension(_sceMpegDecoder *dec);

void _pictureDisplayExtension(_sceMpegDecoder *dec);

void _copyrightExtension(_sceMpegDecoder *dec);
