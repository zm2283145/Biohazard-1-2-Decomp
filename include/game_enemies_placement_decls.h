/* BOTH GAMES | include > game_enemies_placement_decls.h */
#ifndef GAME_ENEMIES_PLACEMENT_DECLS_H
#define GAME_ENEMIES_PLACEMENT_DECLS_H
#include "ver.h"

#include "common.h"
#include "actor.h"
#include "enemy.h"
#include "object.h"
#include "thing.h"

void Enemy_SaveRoomToSets(void);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);
void Placement_SetUpRoomEnemies(void);
u8 test_current_session_mode_equals_one_candidate(void);
void Enemy_DrawAll(void);

extern Thing *D_0023BDF0; /* the list's last */
extern s8 D_0023BF80;
extern s16 D_006D7040[]; /* per type: its update table */
extern void *D_006D7110[];
extern s32 D_006D6150[]; /* types whose models are shared */
extern u8 D_0048C030[]; /* per type: its motion buffer */
extern u8 D_0048E620[][0x3EC];
extern EnemyMotions D_0048FDB0[];
extern u8 D_006FB4E0[][8][5]; /* by unkBA4 and the set's unk42: the four numbers for unkBB6 */
extern u8 D_006FB508[][5]; /* its rows for unkBA4 1 */
extern s32 gEnemySightAngles[];
extern s32 gEnemySecondaryAngles[];
extern f32 gEnemySightRanges[];
extern s16 gEnemyTurnSpeeds[][8];
extern s16 gEnemyRouteTurnSpeeds[][8];
extern u8 D_006F7AE0[];
extern u8 gNpcPool[][NPC_SIZE]; /* the enemies */
extern u8 D_0023BD80;
extern s8 D_0023A434;
s32 test_thing_def_flag_nonzero(Thing *t);
s8 read_thing_variant_signed(Thing *t);
void Enemy_HideAndSetResetCode(Thing *t);
void send_type49_record_event_with_ff_payload_candidate(EnemySet*);
void Character_TurnSphereCentre(DrawObjFull *o);
extern s16 D_24AFA4; /* how many things are free */
extern u8 D_0048AEA2[];
extern s16 D_006F5EC0[][4][8];      /* hit points by type, difficulty and index */
extern s16 D_006F4F40[][4][8];
extern u8 D_0023AFD0[];
extern s8 D_0048C01E[];

void set_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);

#endif
