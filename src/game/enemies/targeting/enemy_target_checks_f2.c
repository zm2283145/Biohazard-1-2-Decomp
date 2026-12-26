// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > enemy_target_checks_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's checks of who an enemy can go for: in reach and view, the NPCs, other enemies, the side of a target that
   is free. */

#include "common.h"
#include "enums/enemy_type.h"
#include "enums/actor_type.h"
#include "enemy_target_checks_f2.h"

/* Whether an enemy sees a player, NPC or enemy that is within the distance and may be attacked. Its callers pass a
   fourth value that it does not use.
   Runs when Enemy_WaitForCharacterInView calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy_CanSeeWithin(ActorF2 *o, ActorF2 *who, u32 view, s32 unused, f32 far) {
    f32 d;
    f32 dx;
    f32 dz;

    if (view == 0) {
        return 0;
    }
    if (who->type == ACTOR_TYPE_PLAYER) {
        if (who->unkBB8 & 0x8DC8) {
            return 0;
        }
        if (o->kind != 0x36 || !(who->unkBB8 & 0x30)) {
            if (Char_IsOutOfGame((DrawObjFull *)who, 0) != 0) {
                return 0;
            }
            if (who->unkBB8 & 8) {
                return 0;
            }
            if (test_actor_category_two_substate_forty_one_candidate(who) != 0) {
                return 0;
            }
            if (!(who->unkCF0 & 0xFF000000)) {
                return 0;
            }
        }
    }
    switch (who->type) {
    case ACTOR_TYPE_PLAYER:
        d = Thing_MeasurePlayerDistance((Thing *)o, who->kind);
        break;
    case ACTOR_TYPE_NPC:
        break;
    case ACTOR_TYPE_ENEMY:
        dx = o->pos[0] - who->pos[0];
        dz = o->pos[2] - who->pos[2];
        d = Math_SafeSqrt(dx * dx + dz * dz);
        break;
    }
    if (!(far < d) && Thing_IsInView(o, who->pos, view) != 0) {
        return 1;
    }
    return 0;
}

/* Works out how much the enemy wants each NPC: by view for one in its room, less and less for one that left.
   Runs when Enemy_ScoreAll calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_ScoreNpcTargets(ActorF2 *o, f32 far, u32 view, f32 near, f32 *bone) {
    Npc *n;
    s8 i;

    for (i = 0; i < 10; i++) {
        n = &gNpcPool[i];
        if (n->active == 0 || (n->status & 0x20)) {
            (o->unkC00 + 10)[i] = 0;
        } else if (n->room != o->room || n->visible == 0) {
            if (o->unkBB2 != 0) {
                Enemy_FadeAwareness(o, (u32)Thing_MeasureNpcDistance((Thing *)o, i), o->unkCA6, 1, (u8)i);
            } else {
                (o->unkC00 + 10)[i] = 0;
            }
        } else {
            if (Char_IsOutOfGame((DrawObjFull *)n, 0) != 0) {
                return;
            }
            Enemy_ScoreTargetInView((Thing *)o, (Thing *)n, far, view, near, (f32 *)&bone, 1, (u8)i);
        }
    }
}

/* Takes an alpha hunter or an enemy of type 41 that it sees, or that is near enough, as its target.
   Runs when Enemy_ScoreAll calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_LookForRival(ActorF2 *o, f32 unused, u32 unused2, f32 near, f32 *unused3) {
    ActorF2 *e = gEnemyList;
    s32 hit;
    f32 d;

    o->unkC28 = 0;
    while (e != NULL) {
        if (e->active != 0 && e->hp > 0 && e->visible == 1 && o->kind != e->kind &&
            (e->kind == ENEMY_ALPHA_HUNTER || e->kind == 0x29)) {
            if (e->unkC4A == 0) {
                e = e->next;
                continue;
            }
            if (Coll_IsBlockedOnGrid0(o->pos, e->pos, 0x4FFFF, 0, &hit) == 1) {
                e = e->next;
                continue;
            }
            D_0024B140 = o->pos[0] - e->pos[0];
            D_0024B138 = o->pos[2] - e->pos[2];
            d = Math_SafeSqrt(D_0024B140 * D_0024B140 + D_0024B138 * D_0024B138);
            if (!(d < gEnemySightRanges[o->unkBC7])) {
                e = e->next;
                continue;
            }
            if (Thing_IsInView(o, e->pos, gEnemySightAngles[*(u8 *)&o->unkBC8]) != 0) {
                o->unkC28 = 0x1FFF;
                o->unkC42 = 2;
                o->targetIndex = e->set;
                return;
            }
            if (d < near) {
                o->unkC28 = 0x1FFF;
                o->unkC42 = 2;
                o->targetIndex = e->set;
                return;
            }
        }
        e = e->next;
    }
}

/* Claims the front or the back of a player for its attack, unless another of its type is there already. Returns 1 when
   it did.
   Runs when Enemy18_StepJumpAtTarget calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy18_ClaimTargetSide(ActorF2 *o) {
    u8 taken = 0;
    ActorF2 *who = o->target;
    ActorF2 *e;
    s16 turn;
    s8 side;

    if (who == NULL) {
        return 0;
    }
    if (who->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (test_actor_and_related_flag176_bit_zero_candidate(o) == 0) {
        return 0;
    }
    if ((u8)test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(who) != 0) {
        return 0;
    }
    if (who->motionKind == 0x1A) {
        return 0;
    }
    for (e = gEnemyList; e != NULL; e = e->next) {
        if (e != o && e->active != 0 && e->visible != 0 && e->kind == 0x12 && o->def == 0 && e->act[0] == 2 &&
            e->act[1] == 1 && e->unkD24 - 1 == who->kind) {
            taken |= (u8)(1 << e->unkD25);
        }
    }
    turn = who->rot[1] - o->rot[1];
    side = 0;
    if (turn >= -0x4000 && turn <= 0x4000) {
        side = 1;
    }
    if (taken & (1 << side)) {
        return 0;
    }
    o->unkD24 = who->kind + 1;
    o->unkD25 = side;
    return 1;
}

/* The player farthest away with nothing in between, 0xFF when there is none. Where the enemy is not run: its target.
   Runs when Enemy_WaitForTarget calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 Enemy_PickFarthestSeenPlayer(ActorF2 *o) {
    f32 best = -1.0f;
    u8 r = 0xFF;
    Vec3 from;
    Vec3 to;
    s32 hit;
    f32 dx;
    f32 dz;
    f32 d;

    from = *(Vec3 *)o->pos;
    if ((u8)Enemy_IsRunByThisMachine(o) == 0) {
        return o->targetIndex;
    }
    for (D_0024B220 = 0; D_0024B220 < 4; D_0024B220++) {
        DrawObjFull *p = &gPlayers[D_0024B220];

        if (gOptionsRoom[0] == p->room && p->active != 0 && ((ActorF2 *)p)->motionKind != 0x1A) {
            to = *(Vec3 *)p->pos;
            to.y += 10.0f;
            if (Coll_IsBlockedOnGrid0(&from.x, &to.x, -1, 0, &hit) == 0) {
                dx = gPlayers[D_0024B220].pos[0] - o->pos[0];
                dz = gPlayers[D_0024B220].pos[2] - o->pos[2];
                d = Math_SafeSqrt(dx * dx + dz * dz);
                if (best < d) {
                    r = D_0024B220;
                    best = d;
                }
            }
        }
    }
    return r;
}
