/* FILE 1 ONLY | engine > sound > motion_sound_choices_f1.c */
/* The motion sound handlers select an ID before calling Enemy_PlaySoundAtFrame. */
#include "common.h"

/* Each pair gives the sound on normal ground and in water (floor 0x81). */
s32 D_0023AB78[2] = { 0, 15 };
s32 D_0023AB80[2] = { 1, 16 };
s32 D_0023AB88[2] = { 2, 17 };
s32 D_0023AB90[2] = { 4, 17 };
s32 D_0023AB98[2] = { 9, 24 };

/* The second handler selects a pair by motion. */
s32 D_0023AC08[2] = { 0, 16 };
s32 D_0023AC10[2] = { 2, 15 };
s32 D_0023AC18[2] = { 10, 15 };
