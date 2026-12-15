// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* FILE 2 ONLY | engine > drawing > flps2math_f2.c */
/* Capcom's flPS2 maths functions. */
#include "capcom/flps2math.h"
#include "capcom/foundaps2.h"
#include "capcom/structs_3.h"
#include "vu0.h"

/* Builds the matrix that puts a picture in the screen area dwx, dwy, dwWidth, dwHeight with the depth range dvMinz
   to dvMaxz, and sets the viewport globals and the clipping viewport to it. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2math.c flmatMakeViewport
/* match: the matrix is used through the parameter itself, as the other version in projection.c. */
void flmatMakeViewport(void *lpmat, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz) {
    f32 width;
    f32 height;
    f32 cwidth;
    f32 cheight;

    width = dwWidth / 2;
    height = dwHeight / 2;
    flmatInit(&flACRVIEWPORT);
    flACRVIEWPORT.f[0] = width;
    flACRVIEWPORT.f[5] = -height;
    flACRVIEWPORT.f[0xA] = dvMaxz - dvMinz;
    flACRVIEWPORT.f[0xC] = dwx + width;
    flACRVIEWPORT.f[0xD] = dwy + height;
    flACRVIEWPORT.f[0xE] = dvMinz;
    flACRVIEWPORT.f[0xF] = 1.0f;

    if (flPs2State.InterlaceMode == 0) {
        dwy /= 2;
        dwHeight /= 2;
    }

    width = dwWidth / 2;
    height = dwHeight / 2;
    flmatInit(lpmat);
    ((MTX *)lpmat)->f[0] = width;
    ((MTX *)lpmat)->f[5] = -height;
    ((MTX *)lpmat)->f[0xA] = dvMaxz - dvMinz;
    ((MTX *)lpmat)->f[0xC] = dwx + width;
    ((MTX *)lpmat)->f[0xD] = dwy + height;
    ((MTX *)lpmat)->f[0xF] = 1.0f;
    ((MTX *)lpmat)->f[0xA] *= 0.5f * -flPs2State.ZBuffMax;
    ((MTX *)lpmat)->f[0xC] = (0x800 - (flWidth >> 1)) + ((MTX *)lpmat)->f[0xC];
    ((MTX *)lpmat)->f[0xD] = (0x800 - (flHeight >> 1)) + ((MTX *)lpmat)->f[0xD];
    ((MTX *)lpmat)->f[0xE] = 0.5f * flPs2State.ZBuffMax;
    flViewportCX = ((MTX *)lpmat)->f[0xC];
    flViewportCY = ((MTX *)lpmat)->f[0xD];
    flViewportDX = dwx;
    flViewportDY = dwy;
    flViewportDW = dwWidth;
    flViewportDH = dwHeight;
    flViewportLX = 2048.0f - flViewportCX;

    if (flViewportLX < 0.0f) {
        flViewportLX *= -1.0f;
    }

    flViewportLX = 2048.0f - flViewportLX;
    flViewportLY = 2048.0f - flViewportCY;

    if (flViewportLY < 0.0f) {
        flViewportLY *= -1.0f;
    }

    flViewportLY = 2048.0f - flViewportLY;
    cwidth = flViewportLX;
    cheight = flViewportLY;
    flPS2MakeClipViewport(0, 0, cwidth, cheight, dvMinz, dvMaxz);
}
