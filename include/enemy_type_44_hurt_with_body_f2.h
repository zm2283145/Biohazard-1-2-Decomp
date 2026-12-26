#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy_type_44_hurt_with_body_f2.h */
#ifndef ENEMY_TYPE_44_HURT_WITH_BODY_F2_H
#define ENEMY_TYPE_44_HURT_WITH_BODY_F2_H

#include "enemy_type_44_spot_and_turn_f2.h"
#include "game.h"
#include "enemy_type_44_work_f2.h"
#include "options.h"
#include "model.h"

/* A part of enemy type 44. */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[2];
    u8 kind;            /* 0x03 */
    u8 unk4[8];
    s16 timer0;         /* 0x0C */
    u8 unkE[0x540 - 0xE];
    s16 hp;             /* 0x540 */
    s16 maxHp;          /* 0x542 */
    u8 unk544[0xD30 - 0x544];
    f32 to;             /* 0xD30 */
    u8 unkD34[4];
    ActorF2 *body;      /* 0xD38 */
} Enemy44Part;



u16 random_number(s32 n);
f32 Enemy44_HurtFirstPart();

void Enemy44_HurtWithBody(ActorF2 *a);

#endif
#endif
