// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > obj_00161F10.gcc_f2.c */
/* Sound banks: one function for each of the four front end banks.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00161F10.gcc.c. */

void load_front_end_sound_bank(int bank);

/* Loads front end sound bank 0. */
// src: DMC3 src/lib/sdk/obj_00161F10.gcc.c func_00161FB8
void func_001DAC60(void) {
    load_front_end_sound_bank(0);
}

/* Loads front end sound bank 1. */
// src: DMC3 src/lib/sdk/obj_00161F10.gcc.c func_00161FD0
void func_001DAC70(void) {
    load_front_end_sound_bank(1);
}

/* Loads front end sound bank 2. */
// src: DMC3 src/lib/sdk/obj_00161F10.gcc.c func_00161FE8
void func_001DAC80(void) {
    load_front_end_sound_bank(2);
}

/* Loads front end sound bank 3. */
// src: DMC3 src/lib/sdk/obj_00161F10.gcc.c func_00162000
void func_001DAC90(void) {
    load_front_end_sound_bank(3);
}
