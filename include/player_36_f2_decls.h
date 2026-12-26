/* BOTH GAMES | include > player_36_f2_decls.h */
#ifndef PLAYER_36_F2_DECLS_H
#define PLAYER_36_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "actord.h"
#include "enemy.h"
#include "npc.h"
#include "thing.h"

extern EnemySet gEnemySets[];
s32 get_first_room_owner(s32 room);
void Scissortail_SetAction();
void Scissortail_PickNextStep(ActorD *a);
s32 func_0063E650(RoomObjRec *rec, f32 *pos, f32 *out);
extern Npc gNpcPool[];
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Enemy_ChangeShape(ActorF2 *o, u8 shape);
extern NpcRecord D_003614F0[];
extern ActorFlagsF2 *gNpcList;
void Thanatos_PickAttackSecondCopy(ActorF2 *a);
void func_0070DE40(ActorF2 *a, u8 x, u8 y);
s32 Enemy44_HurtSecondPart();
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);
extern ActorF2 *gEnemyList;
void Npc_StartConversation(ActorF2 *t);
void func_007038F0(ActorF2 *t);
void func_00703A00(ActorF2 *t);
s32 Enemy_NoticeBrainTargetB(ActorF2 *a, s32 x, f32 y);
void func_007086A0(ActorF2 *a);
/* match: func_006F6F10 reads the answer as an int (as the crow's Crow_ChooseActionF2 does). */
s32 Thing_Notices(Thing *t, void *p, s32 range, s32 b, f32 far);
void Enemy_InitStepTimer(Thing *t);
/* match: func_00705AA0 uses the result unmasked, as Caterpillar_ShouldDropTarget does in File 2. */
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
typedef struct {
    u8 pad[0xDB0];
} ThingSlot;
extern ThingSlot gEnemyPool[];

/* The two copies of Thanatos_PickSpottedAction (func_00702220, func_007086A0): their tables and waits. */
extern u8 D_24B2C8;
extern s16 D_24B2D0;
extern u8 D_24B2F0;
extern s16 D_24B2F8;
extern u8 D_00750050[][4];
extern u8 D_00750053[];
extern s16 D_24A598[4];
extern u8 D_00750240[][4];
extern u8 D_00750243[];
extern s16 D_24A5D0[4];

u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);

#endif
