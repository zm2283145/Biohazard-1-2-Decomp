/* BOTH GAMES | online > lobby > menus > menu_sounds.c */
/* NETWK.BIN. */
#include "capcom/lbnet_proto.h"

int request_bank_zero_sound_event_two();
int request_bank_zero_sound_event_zero();
int request_bank_zero_sound_event_three();
int request_bank_zero_sound_event_one();

/* Plays sound 2 of bank 0. */
void request_net_menu_sound_2a(void) {
    request_bank_zero_sound_event_two();
}

/* Plays sound 2 of bank 0. */
void request_net_menu_sound_2b(void) {
    request_bank_zero_sound_event_two();
}

/* Plays sound 0 of bank 0. */
void request_net_menu_sound_0a(void) {
    request_bank_zero_sound_event_zero();
}

/* Plays sound 3 of bank 0. */
void request_network_menu_sound_event_three(void) {
    request_bank_zero_sound_event_three();
}

/* Plays sound 1 of bank 0. */
void request_network_menu_sound_event_one(void) {
    request_bank_zero_sound_event_one();
}

/* Plays sound 0 of bank 0. */
void eft26_e(void) {
    request_bank_zero_sound_event_zero();
}

/* Empty. */
void skip_net_frontend_audio_init(void) {
}
