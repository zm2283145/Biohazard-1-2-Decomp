// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > model_component_parameters.c */
/* GAME.BIN: model component parameters. Its own unit because it matches only with -O4,s. */
#include "common.h"

typedef struct {
    u8 pad0[0xC6];
    u16 id;
    u8 padC8[0xD4 - 0xC8];
    s32 paramD4;
    s32 paramD8;
    u8 padDC[0x15C - 0xDC];
    s16 table[10];
} CompBank;
typedef struct {
    CompBank **models;
    CompBank **bank;
    u8 pad8[0x816 - 8];
    u16 count;
} CompSet;
typedef struct {
    u8 pad0[0x34];
    CompSet *set;
} CompOwner;

/* Copies the parameters of the model part with the given id into the matching slot of the instance's part bank.
   Both games. */
void copy_matching_model_component_parameters_into_instance_component_bank_candidate(CompOwner *o, u16 id) {
    CompSet *s = o->set;
    CompBank **models = s->models;
    CompBank **bank = s->bank;
    u8 i;
    u8 j;

    if (*bank != 0) {
        for (i = 0; i < s->count; i++) {
            if (id == models[i]->id) {
                bank[i]->paramD4 = models[i]->paramD4;
                bank[i]->paramD8 = models[i]->paramD8;
                for (j = 0; j < 10; j++) {
                    bank[i]->table[j] = models[i]->table[j];
                }
            }
        }
    }
}
