#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > reloc_record.h */
#ifndef RELOC_RECORD_H
#define RELOC_RECORD_H

#include "common.h"

/* A record of the room's enemy respawn file (.epp): where an enemy comes back, and in what state. The lookup that
   finds it (Epp_LookUpRespawnPoint) gives it as bytes. */
typedef struct {
    u8 state;           /* 0x00: the state it comes back in */
    u8 unk1;            /* 0x01 */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} RelocRecord;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > reloc_record.h */
#ifndef RELOC_RECORD_H
#define RELOC_RECORD_H

#include "common.h"

/* A record of the room's enemy respawn file (.epp): where an enemy comes back, and in what state. The lookup that
   finds it (lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate) gives it as bytes. */
typedef struct {
    u8 state;           /* 0x00: the state it comes back in */
    u8 unk1;            /* 0x01 */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} RelocRecord;

#endif

#else
#ifndef RELOC_RECORD_H
#define RELOC_RECORD_H

#include "common.h"

/* A record of the room's enemy respawn file (.epp): where an enemy comes back, and in what state. The lookup that
   finds it (lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate) gives it as bytes. */
typedef struct {
    u8 state;           /* 0x00: the state it comes back in */
    u8 unk1;            /* 0x01 */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} RelocRecord;

#endif

#endif
