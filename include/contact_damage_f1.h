#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > contact_damage_f1.h */
#ifndef CONTACT_DAMAGE_F1_H
#define CONTACT_DAMAGE_F1_H

#include "common.h"

/* An attacker or victim as the contact value code reads it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x002 */
    u8 kind;                /* 0x003 */
    u8 pad4[0x38 - 4];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0xB98 - 0x44];
    u8 character;           /* 0xB98 */
    u8 padB99[0xBC4 - 0xB99];
    f32 damageScale;        /* 0xBC4 */
} ContactActor;

/* One hit record: its kind code (200 and up carry their own D_0023B790) and what class of reaction it asks for. */
typedef struct {
    u8 pad0[2];
    s16 D_0023B790;              /* 0x02 */
    u8 pad4[0x11 - 4];
    u8 reaction;            /* 0x11 */
    u8 pad12;
    u8 code;                /* 0x13 */
} ContactRecord;

s32 Hit_ComputeDamage(ContactActor *attacker, ContactActor *victim, ContactRecord *rec, u8 *reactionOut, f32 scale);
s32 Hit_ComputeDamageFromFlatTable(ContactActor *attacker, ContactActor *victim, ContactRecord *rec, u8 *reactionOut,
                                   f32 scale);

#endif

#else
/* FILE 1 ONLY | include > contact_damage_f1.h */
#ifndef CONTACT_DAMAGE_F1_H
#define CONTACT_DAMAGE_F1_H
/* FILE 1 ONLY | include > contact_damage_f1.h */

#include "common.h"

/* An attacker or victim as the contact value code reads it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x002 */
    u8 kind;                /* 0x003 */
    u8 pad4[0x38 - 4];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0xB98 - 0x44];
    u8 character;           /* 0xB98 */
    u8 padB99[0xBC4 - 0xB99];
    f32 damageScale;        /* 0xBC4 */
} ContactActor;

/* One hit record: its kind code (200 and up carry their own power) and what class of reaction it asks for. */
typedef struct {
    u8 pad0[2];
    s16 power;              /* 0x02 */
    u8 pad4[0x11 - 4];
    u8 reaction;            /* 0x11 */
    u8 pad12;
    u8 code;                /* 0x13 */
} ContactRecord;

s32 Hit_ComputeDamage(ContactActor *attacker, ContactActor *victim, ContactRecord *rec, u8 *reactionOut, f32 scale);
s32 Hit_ComputeDamageFromFlatTable(ContactActor *attacker, ContactActor *victim, ContactRecord *rec, u8 *reactionOut,
                                   f32 scale);


#endif

#endif
