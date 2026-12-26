#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > contact_basis.h */
#ifndef CONTACT_BASIS_H
#define CONTACT_BASIS_H

/* Shared types and declaration for player contact-hit floor effect spawning. */

#include "common.h"

typedef struct {
    u8 unk0[2];
    u8 kind;
} ContactBasisOwner;

typedef struct {
    u8 unk0[13];
    u8 effectKind;
    u8 unkE[13];
    u8 basisKind;
    Vec3 pos;
    u8 unk28[4];
    ContactBasisOwner *owner;
} ContactBasisHit;

void Eff_SpawnPlayerHitByFloor(ContactBasisHit *h, f32 *pos, f32 *nrm,
        f32 *vel, u8 floorKind);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > contact_basis.h */
#ifndef CONTACT_BASIS_H
#define CONTACT_BASIS_H

/* Shared types and declaration for player contact-hit floor effect spawning. */

#include "common.h"

typedef struct {
    u8 unk0[2];
    u8 kind;
} ContactBasisOwner;

typedef struct {
    u8 unk0[13];
    u8 effectKind;
    u8 unkE[13];
    u8 basisKind;
    Vec3 pos;
    u8 unk28[4];
    ContactBasisOwner *owner;
} ContactBasisHit;

void Eff_SpawnPlayerHitByFloor(ContactBasisHit *h, f32 *pos, f32 *nrm,
        f32 *vel, u8 floorKind);

#endif

#else
#ifndef CONTACT_BASIS_H
#define CONTACT_BASIS_H

/* Shared types and declaration for player contact-hit floor effect spawning. */

#include "common.h"

typedef struct {
    u8 unk0[2];
    u8 kind;
} ContactBasisOwner;

typedef struct {
    u8 unk0[13];
    u8 effectKind;
    u8 unkE[13];
    u8 basisKind;
    Vec3 pos;
    u8 unk28[4];
    ContactBasisOwner *owner;
} ContactBasisHit;

void Eff_SpawnPlayerHitByFloor(ContactBasisHit *h, f32 *pos, f32 *nrm, f32 *vel, u8 floorKind);

#endif

#endif
