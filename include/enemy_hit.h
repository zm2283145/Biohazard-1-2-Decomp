#ifndef ENEMY_HIT_H
#define ENEMY_HIT_H

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct Knock Knock;

extern void (*D_006F74F0[])(Thing *t, u8 enemyType);
extern EnemySet D_0071A030[];

u16 Thing_GetPlayerAngle(Thing *t, s8 p);
void *Thing_GetHeldObject(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *p, s16 lim);
void Net_ReportHit(DrawObjFull *o);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *args, Knock *ks);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();

#endif
