// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | menus > inventory map and files > files_sparks_f1.c */
/* File 1's files screen background sparks: steps the 32 drifting sparks and bounces them inside their box. */

#include "common.h"
#include "files_background.h"
#include "object.h"
#include "ver.h"
#include "game.h"

typedef struct {
    u32 flags;
    u8 pad4[0x12 - 4];
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 pad18[sizeof(DrawObjFull) - 0x18];
} SparkGatePlayer;

extern FilesBackground *gFilesBackground;
extern u8 gGamePlayerNo[];
extern SparkGatePlayer D_00477974[];
extern f32 D_00239D30;

f32 flSin(f32 x);
f32 flCos(f32 x);

/* Keeps spark i of the files background inside its box, x 522 to 580 and y 334 to 392: a spark that reaches an edge is
   put back on it and turns round on that axis.
   File 1 only. */
static void bounce_spark_in_box(s32 i) {
    FilesBackground *bg = gFilesBackground;

    if (bg->pos[i].x <= 522.0f) {
        bg->pos[i].x = 522.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (bg->pos[i].y <= 334.0f) {
        bg->pos[i].y = 334.0f;
        bg->vel[i].y *= -1.0f;
    }
    if (!(bg->pos[i].x < 580.0f)) {
        bg->pos[i].x = 580.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (!(bg->pos[i].y < 392.0f)) {
        bg->pos[i].y = 392.0f;
        bg->vel[i].y *= -1.0f;
    }
}

/* Steps the 32 sparks of the files background unless the local player is busy in D_00477974: turns and rescales each
   spark's step every 16 frames, picks a new drift direction every 64 frames, and bounces each spark inside its box.
   File 1 only. */
void update_files_background_sparks(void) {
    s32 i;
    FilesBackground *bg = gFilesBackground;
    f32 s;

    if (bg == NULL) {
        return;
    }
    if (D_00477974[gGamePlayerNo[0]].unk12 != 0 || D_00477974[gGamePlayerNo[0]].unk14 != 0 ||
        D_00477974[gGamePlayerNo[0]].unk16 != 0) {
        return;
    }
    for (i = 0; i < 32; i++) {
        bg->unk42C[i] = (bg->unk42C[i] + 1) & 0x3F;
        bg->unk4AC[i] = (bg->unk4AC[i] + 1) & 0xF;
        if (bg->unk4AC[i] == 0) {
            if ((u8)bg->unk56C[i] != 0) {
                bg->ang[i] = (bg->ang[i] + 0x1000) & 0xFFFF;
            } else {
                bg->ang[i] = (bg->ang[i] - 0x1000) & 0xFFFF;
            }
            s = flSin(D_00239D30 * (f32)(bg->ang[i] & 0xFFFF) / 65536.0f);
            *(f32 *)&bg->unk22C[i][0] = s * bg->vel[i].x;
            *(f32 *)&bg->unk22C[i][1] = s * bg->vel[i].y;
        }
        if (bg->unk42C[i] == 0) {
            bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
            bg->vel[i].x = 0.5f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
            bg->vel[i].y = 0.5f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        }
        bg->pos[i].x += *(f32 *)&bg->unk22C[i][0];
        bg->pos[i].y += *(f32 *)&bg->unk22C[i][1];
        bounce_spark_in_box(i);
    }
}
