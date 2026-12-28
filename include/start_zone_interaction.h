#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > start_zone_interaction.h */
#ifndef START_ZONE_INTERACTION_H
#define START_ZONE_INTERACTION_H

#include "object.h"
#include "room.h"
#include "vu0.h"
#include "zone_interaction.h"

/* Where a character stands from a zone, by the zone's kind. */
extern Vec3 gZoneKind2Offsets[2];       /* by motion group */
extern Vec3 gZoneKind13Offset[2];
extern Vec3 gZoneKind14Offset[2];
extern Vec3 gZoneKind26Offsets[4];      /* kinds 26 and 27: two rows by motion group for each */
extern Vec3 gZoneKind31Offset;
extern Vec3 gZoneKind34Offset;
extern Vec3 D_006D7600[];               /* kind 33: by the zone's matrix number */
extern Vec3 gZoneFacingForward;         /* straight ahead, before it is turned */

void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 is_session_offline(void);
#ifdef VERSION_F2
s32 Script_CheckCharacterCondition(DrawObjFull *o, CheckRec *rec);
#endif

#endif

#else
/* BOTH GAMES | include > start_zone_interaction.h */
#ifndef START_ZONE_INTERACTION_H
#define START_ZONE_INTERACTION_H
#ifdef VERSION_F2
/* BOTH GAMES | include > start_zone_interaction.h */

#include "object.h"
#include "room.h"
#include "vu0.h"
#include "zone_interaction.h"

/* Where a character stands from a zone, by the zone's kind. */
extern Vec3 D_00719730[2];       /* by motion group */
extern Vec3 D_00719780[2];
extern Vec3 D_00719760[2];
extern Vec3 D_007197A0[4];      /* kinds 26 and 27: two rows by motion group for each */
extern Vec3 D_007197D0;
extern Vec3 D_007197E0;
extern Vec3 D_006D7600[];               /* kind 33: by the zone's matrix number */
extern Vec3 D_00718E60;         /* straight ahead, before it is turned */

void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 is_session_offline(void);
#ifdef VERSION_F2
s32 Script_CheckCharacterCondition(DrawObjFull *o, CheckRec *rec);
#endif


#else
/* BOTH GAMES | include > start_zone_interaction.h */

#include "object.h"
#include "room.h"
#include "vu0.h"
#include "zone_interaction.h"

/* Where a character stands from a zone, by the zone's kind. */
extern Vec3 D_006D7810[2];       /* by motion group */
extern Vec3 D_006D7860;
extern Vec3 D_006D7840;
extern Vec3 D_006D7880[4];      /* kinds 26 and 27: two rows by motion group for each */
extern Vec3 D_006D78B0;
extern Vec3 D_006D78C0;
extern Vec3 D_006D7600[];               /* kind 33: by the zone's matrix number */
extern Vec3 D_006D6D90;         /* straight ahead, before it is turned */

void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 is_session_offline(void);
#ifdef VERSION_F2
s32 Script_CheckCharacterCondition(DrawObjFull *o, CheckRec *rec);
#endif


#endif
#endif

#endif
