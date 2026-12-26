// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_die_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 41 and the one like it (B): dying. */

#include "common.h"
#include "enemy_type_41_die_f2.h"

/* A splash and a sound where part 19 of the enemy is.
   File 2 only. */
#define SPLASH(o, k)                                                           \
    {                                                                          \
        Mat44 m;                                                               \
                                                                               \
        m = *((PartsModel *)(o)->model)->part[19];                             \
        at.x = m.m[3][0];                                                      \
        at.y = m.m[3][1];                                                      \
        at.z = m.m[3][2];                                                      \
        spawn_scaled_effect_by_table((f32 *)&at, 2, k);                               \
        request_spatial_actor_sound_bank12(o, 10, 0);                          \
    }

/* Whether this is one of scenarios 21 to 23.
   File 2 only. */
static inline s32 Scenario_IsOneOfLast(void) {
    return gOptionsScenario[0] >= 21 && gOptionsScenario[0] < 24;
}

/* Falls down dead with a splash, throws those near it back as it lands, and splashes once more when an event flag asks
   for it.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepDie(ActorF2 *o) {
    Vec3 at;

    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->enemyFlags |= 0x201;
    D_0024B2C0 = (ActorF2 *)o->unk11C;
    switch (o->act[2]) {
    case 0:
        Enemy_RunHitReaction(o, o->kind);
        Player_CountHit(D_0024B2C0);
    case 0xFF:
        if (o->act[2] == 0xFF) {
            o->unkC54 = 70;
            if (o->act[1] == 1) {
                EvFlag_PutAsOurs(91, 1);
            }
        }
        if (o->act[1] == 1) {
            SPLASH(o, D_002492A4)
        }
        o->act[2] = 1;
        D_0071A04C[o->set].v = -1;
        gEnemySetsDead[o->set].v |= 1;
        if (D_0071A0D4[0] == o->unk1F2) {
            o->rot[1] += -0x8000;
            flmatInit33(((PartsModel *)o->model)->part[1] + 1);
        }
        func_00701F10((Thing *)o, 10, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (!(o->motionTracks < 270.0f)) {
            Enemy41_TiltToFloor(o, 1, 100, 80.0f, -85.0f);
        }
        if (o->unk1F1 & 0x40) {
            o->act[2]++;
        }
        break;
    case 2:
        if ((gEventFlags[2] & 0x200000) && !(gEventFlags[18] & 0x200000)) {
            o->act[2]++;
            SPLASH(o, D_002492A4)
            EvFlag_PutAsOurs(91, 1);
        }
    default:
        o->moveFlags |= 1;
        o->unkC55 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        break;
    }
}

/* As Enemy41_StepDie, for the other one, without throwing anyone back.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepDieB(ActorF2 *o) {
    Vec3 at;

    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->enemyFlags |= 0x201;
    D_0024B2E8 = (ActorF2 *)o->unk11C;
    switch (o->act[2]) {
    case 0:
        Enemy_RunHitReaction(o, o->kind);
        Player_CountHit(D_0024B2E8);
    case 0xFF:
        if (o->act[2] == 0xFF) {
            o->unkC54 = 70;
            if (o->act[1] == 1) {
                EvFlag_PutAsOurs(90, 1);
            }
        }
        if (o->act[1] == 1) {
            SPLASH(o, D_00249154)
        }
        o->act[2] = 1;
        D_0071A04C[o->set].v = -1;
        gEnemySetsDead[o->set].v |= 1;
        if (D_0071A0D4[0] == o->unk1F2) {
            o->rot[1] += -0x8000;
            flmatInit33(((PartsModel *)o->model)->part[1] + 1);
        }
        func_00708360((Thing *)o, 10, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->act[2]++;
        }
        break;
    case 2:
        if (!Scenario_IsOneOfLast() && (gEventFlags[2] & 0x200000) && !(gEventFlags[18] & 0x200000)) {
            o->act[2]++;
            SPLASH(o, D_00249154)
            EvFlag_PutAsOurs(90, 1);
        }
    default:
        o->moveFlags |= 1;
        o->unkC55 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        break;
    }
}
