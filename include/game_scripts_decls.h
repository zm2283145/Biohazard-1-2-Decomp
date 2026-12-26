/* BOTH GAMES | include > game_scripts_decls.h */
#ifndef GAME_SCRIPTS_DECLS_H
#define GAME_SCRIPTS_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "game_scripts_types.h"
#include "game_types.h"

extern void *D_0023B31C[];
extern s16 D_0023C034;
extern u8 D_0048BF51[];
extern u32 D_0048BFA0[];
extern void *D_00707D74[];
extern s16 D_0070951C[];
extern s16 D_0070958E[];
s32 Script_IsIfInstruction(u32 insn);
void Script_RunRoomStart(void);
void Script_SkipElse(void);
u32 * Script_SkipInstructions(u32 *pc, u32 n);
void Script_StartIdleThreads(void);
void Script_Update(s32 arg);
void Script_ResetRunner(void);
void Script_LoadRoomScript(void);
void func_0065A370(void); /* Script_LoadRoomScript, as main's code names it (main links without the game's list) */
void func_0065A2B0(void); /* Script_ResetRunner, the same */
void func_006CCD20(void);
void func_006CCDE0(s32 room);
void func_006CCEE0(s32 t);
u8 func_006D0950(ActorF2 *a);
s32 func_006D4B20(ActorF2 *a);
extern u8 gRoomNpcIds[];
extern u32 D_006E3510[]; /* the message when our character can't talk */
extern u16 gRoomCounters[0x80][0x18];
extern u16 D_0048BF28[8];
extern s8 D_0048AF30[];
extern u8 D_006E3860[][4]; /* by difficulty: which of four choices, by a random 0-3 */
extern s16 D_006E35F0[];
extern PicRects D_006E3610;
extern s8 D_003967B0[][4];
void RoomLightSet_Select(u8 a);
void RoomLightSet_LightOn(u8 a);
void RoomLightSet_LightOff(u8 a);
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void FlagWord_Set(s32 row, s32 bit, s32 col);
void Char_AddExtraItem(DrawObjFull *p, u8 slot);
s32 func_00652820(s32 who);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
extern u8 D_007092A0[][5]; /* per variation: each layer's motion bank */
void Script_SkipFalseIf();
extern MatrixAdjust D_006E3530[];
/* match: the original caller leaves the table and the index in a1 and a2 for flmatInit, so they are passed on. */
void flmatInit();
void func_005479C0(s32 mode);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s8 id);
void disable_grid_object(s8 id);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
s32 Char_DropHeldItems(DrawObjFull *p, s32 a);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 a);
void copy_single_room_node_xyz(f32 *out, s32 room, s32 place);
extern s32 gScriptPlayerNo; /* the player it runs as, 1-based (0: the scene) */
extern u32 D_007246B0[0x20]; /* the flags before */
extern u32 D_007246F0[0x10];
extern u32 D_00724530[3][0x20]; /* what each player's run set */
extern u32 D_007243B0[3][0x20]; /* and cleared */
extern u8 D_00708478[][4]; /* by character kind: the thread its player runs */
/* The per-player flags: run as the scene (gScriptPlayerNo 0) a flag is all three players' (rows 1-3
of D_0048ABD0, 0x10 words each; the second set from D_0048AC90), else the player's own. */
extern u32 D_0048ABD0[][0x10];
extern u32 D_0048AC50[0x10];
extern u32 D_0048AC90[][0x10];
extern u32 D_0048AD10[0x10];
extern u32 D_0048AD50[0x10];
void select_single_actor_weight_profile_candidate(DrawObjFull *p, s32 mode); /* SINGLE.BIN */
s32 Dist_AtLeast(f32 r, f32 *pos, f32 *to);
void select_single_resource_variant(s32 a, s32 b, s32 c); /* SINGLE.BIN */
extern u8 D_0023B3B0[8];
extern u8 D_0023B3B1[8];
extern s8 D_00709290[];
extern u8 D_0023B3C8[8];
extern u8 D_0023B3C0[8];

#endif
