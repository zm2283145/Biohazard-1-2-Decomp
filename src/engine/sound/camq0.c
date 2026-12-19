/* BOTH GAMES | engine > sound > camq0.c */
/* Two small sound calls. Their names are Monster Hunter's camera requests, which compile to the same bytes, but
   here neither touches a camera: play_bank_sound_default (sebank.c) plays sound id of a bank, and
   PlComebackCameraRequest plays the cursor sound.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/cam/camq0.c. */
#include "capcom/types_4.h"

void play_bank_sound_default();

/* Plays the confirm sound (sound 0 of bank 0).
   Both games. */
void request_card_confirm_sound(void) {
    play_bank_sound_default(0, 0);
}

/* Plays the cursor sound (sound 2 of bank 0).
   Both games. */
// src: MH1 0x00225EE0
void PlComebackCameraRequest(void) {
    play_bank_sound_default(2, 0);
}
