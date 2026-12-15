/* BOTH GAMES | engine > sound > camq0.c */
/* Two of the system sounds. The names are Monster Hunter's camera requests, which compile to the same bytes; here
   DemoCameraRequest (sebank.c) plays a sound of a bank.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/cam/camq0.c. */
#include "capcom/types_4.h"

void DemoCameraRequest();

/* Plays the confirm sound (sound 0 of bank 0). */
void request_card_confirm_sound(void) {
    DemoCameraRequest(0, 0);
}

/* Plays the cursor sound (sound 2 of bank 0). */
// src: MH1 0x00225EE0
void PlComebackCameraRequest(void) {
    DemoCameraRequest(2, 0);
}
