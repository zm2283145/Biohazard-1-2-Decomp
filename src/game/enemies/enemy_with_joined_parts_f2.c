// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_with_joined_parts_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 44: its update, its scripted death, the hurt it passes on to the two enemies joined to it, and
   the step in which it grabs. */

#include "common.h"
#include "enemy_with_joined_parts_f2.h"

void func_0070B660();
void func_0070B920();
void func_0070C740();
void func_0070D200();
void func_0070D230();

void (*D_007507D0[8])() = {
    func_0070B660, func_0070B920, func_0070C740, func_0070D200, func_0070D230, NULL, NULL, NULL,
};

u8 D_00750840[16] = {
    0xDC, 5, 0xB8, 0x0B, 6, 0, 0xDC, 5, 0xB8, 0x0B, 6, 0, 0, 0, 0, 0,
};

/* Updates an enemy of type 44 for one frame: hits, the step of its action, movement, knockbacks and the message of the
   frame.
   Runs as entry 29 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_Update(ActorF2 *o) {
    u8 r;

    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x2100;
    Thing_UpdateTargetRelation(o, o->target);
    if ((u8)o->hitPending != 0) {
        r = Enemy44_TakeHit(o);
        if (r != 0) {
            if (r == 1) {
                Enemy44_SetStepTimer(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 3);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    if (Enemy44_CheckScriptedDeath(o) == 0) {
        D_007507D0[o->act[0]](o);
    }
    if (o->unkC9E == 0) {
        Char_RotatedDisplacement(o);
    }
    enqueue_work_pointer_with_tags2_7(o);
    Enemy_RunKnockbacks(o, D_00750840, &o->unkCF0);
    Enemy44_UpdateGlow(o);
    Enemy44_SwingSideArms(o);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* Once its event flag is set, the enemy lets go of who it holds, kills the two joined to it and starts to die. Only
   where the room is run. Returns 1 when it did.
   Runs when Enemy44_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy44_CheckScriptedDeath(ActorF2 *o) {
    if (gGame.playerNo != get_first_room_owner(o->room)) {
        return 0;
    }
    if (o->act[0] == 0) {
        return 0;
    }
    if (o->hp <= 0) {
        return 0;
    }
    if ((gEventFlags[2] & 0x200000) && !(gGlobalFlags[2] & 0x200000) && !(gEventFlags[2] & 0x10000000)) {
        EvFlag_PutAsOurs(0x5C, 1);
        o->unkD30 = Enemy44_HurtFirstPart(o, 9999);
        Enemy44_HurtSecondPart(o, 0, 9999);
        if (o->act[0] == 2 && o->act[1] == 2) {
            if (o->held != NULL) {
                ((ActorF2 *)o->held)->unkB36 = 6;
            }
            Net_ReportHit(o);
        }
        o->unkBFC = o->act[0];
        o->unkBFD = o->act[1];
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 1;
        o->timer1 = 600 / gFrameStep;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 3);
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        return 1;
    }
    return 0;
}

/* Takes n off the health of the first enemy joined to it (n below 0: in percent), and tells the others. Where the room
   is not run it keeps 1. Returns how much of its health is gone, 0 to 1.
   Runs when Enemy44_CheckScriptedDeath, Enemy44_Start, Enemy44_StepHurt and 3 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
f32 Enemy44_HurtFirstPart(ActorF2 *a, s16 n) {
    ActorF2 *o = ((ActorLinksF2 *)a)->unkD38;
    s16 old;
    f32 r;

    if (o == NULL) {
        return 0.0f;
    }
    if (n != 0) {
        if (n < 0) {
            n = o->maxHp * n / 100;
        }
        old = o->hp;
        if (old != 0x7FFF) {
            o->damage = n;
            o->hp -= n;
            o->hp = o->hp < 0 ? 0 : (o->maxHp < o->hp ? o->maxHp : o->hp);
            if (gGame.playerNo != get_first_room_owner(o->room) && o->hp <= 0) {
                o->hp = 1;
            }
            if (old != o->hp) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 8);
            }
        }
    }
    r = (f32)(o->maxHp - o->hp) / o->maxHp;
    return r < 0.0f ? 0.0f : (r > 1.0f ? 1.0f : r);
}

/* Takes n off the health of the second enemy joined to it, or, when refill is not 0, gives it n percent (at least 25)
   of its set's health. Returns 1 when it died of it or is dead.
   Runs when Enemy44_CheckScriptedDeath, Enemy44_Start, Enemy44_TakeHit and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy44_HurtSecondPart(ActorF2 *a, s32 all, s16 n) {
    s32 died = 0;
    ActorF2 *o = ((ActorLinksF2 *)a)->unkD3C;
    s16 old;

    if (o == NULL) {
        return 0;
    }
    if (n != 0) {
        if (all == 0) {
            old = o->hp;
            if (old != 0x7FFF) {
                o->damage = n;
                o->hp -= n;
                o->hp = o->hp < 0 ? 0 : (o->maxHp < o->hp ? o->maxHp : o->hp);
                if (gGame.playerNo != get_first_room_owner(o->room) && o->hp <= 0) {
                    o->hp = 1;
                }
                if (old > 0 && o->hp <= 0) {
                    died = 1;
                }
                if (old != o->hp) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 8);
                }
            }
        } else {
            if (n < 25) {
                n = 25;
            }
            o->hp = o->maxHp = n * D_0071A04E[o->set].v / 100;
        }
    } else if (o->hp <= 0) {
        died = 1;
    }
    return died;
}

/* Starts its grab with a sound; at its end it goes on as it likes, and a target it has caught is held. Between frames
   140 and 170 it turns to its target.
   Runs as entry 1 of the table that Enemy44_RunUntouchableAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepGrabMotion(ActorF2 *o) {
    ActorF2 *who = o->target;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 2, 0xC);
        o->unkB36 = 0;
        o->contactFlags &= 0xFE;
        if (func_0070FA20(o) != 0) {
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x4C, 1);
        } else {
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x4D, 1);
        }
        break;
    case 1:
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Enemy44_ChooseStep(o);
        } else if (o->unkB36 == 1 && Enemy_TakeCachedTarget(o) != 0) {
            o->enemyFlags |= 0x2000;
            func_0070DE40(o, 2, 2);
        } else if (who != NULL && o->motionTracks >= 140.0f && o->motionTracks <= 170.0f) {
            o->rot[1] += S16_ClampAbs((s16)Enemy44_GetTurnTo(o, who), o->unkBF8);
        }
        break;
    }
}
