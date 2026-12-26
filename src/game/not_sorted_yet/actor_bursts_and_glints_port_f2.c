/* FILE 2 ONLY | game > not sorted yet > actor_bursts_and_glints_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Effects an actor or a zone makes: sparkles, effect 0x41 under an actor, a burst from an enemy's bone, a following
   trail, and a zone's sparkle that repeats until its flag is set.
   Effect numbers (0x24, 0x41 and so on) are rows of the game's effect table, each a picture or particle set; most have
   no name yet, and which picture each is has not been checked in the game. A "task" is a small job the game runs
   once a frame until it ends itself.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "low_detail_zombie.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "room_model_task.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_common_update_decls.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_decls.h"
#include "game_not_sorted_yet_types.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "character_steps_and_update_lists_decls.h"
#include "world_state.h"
#ifdef VERSION_F2
#include "actor_bursts_and_glints_f2_names.h"
#endif

typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[5];
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    /* 0x0E: (Effect_SpawnGlint's) the next wait, low 12 bits */
    s16 unkE;
    u8 unk10[4];
    void (*update)(void *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    void *owner;        /* 0x28 */
    u8 unk2C[0x70 - 0x2C];
    f32 pos[3];         /* 0x70 */
} ZoneTask;
typedef struct {
    f32 v[3];
} F3;
typedef struct {
    f32 v[3];
} GlintVec;
void Zone_RunPeriodicEffect(ZoneTask *t);
#ifdef VERSION_F2
extern Vec4f D_00719910;
void Effect_SpawnTintedGlintInTurn();
#endif
void Effect_UpdateDelayed(Obj250L *e);
#ifdef VERSION_F2
void Effect_Spawn41AtBone(Actor *o, s32 b, f32 a);
#endif
#ifdef VERSION_F1
extern f32 D_00239CBC;
extern f32 D_00239CCC;
void func_00547F30(Thing *t);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused);
#endif

/* Starts the task that makes a zone's repeating sparkle (Zone_RunPeriodicEffect) at the zone's point. Room script
   commands call it when they switch a zone's sparkle on (Scr_ArmZoneEffect in File 1; script_op_random_filtered_type_five and
   Script_StartRandomContactZone in File 2); the player sees a spot in the room that glints.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z) {
    ZoneTask *t = create_callback_task(z, Zone_RunPeriodicEffect);

    if (t != NULL) {
        *(F3 *)t->pos = *(F3 *)&z->unk44;
    }
}
#endif

/* A task, run every frame, that makes a sparkle at a zone's point again and again (spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate), waiting the
   frames the last sparkle asked for plus 4 between them (frames at 30 a second). It ends once the zone's flag is set.
   The zone keeps one flag number; its top marks say what kind of flag it is: with 0x8000 added it names a level of
   the map that must be shown; in File 2, with 0x4000 added, a file the players must have found; with neither, a story
   flag of the flag banks.
   Name: worked out from what it does.
   How the games differ: File 2 also stops on a file found (the 0x4000 mark; so its map level numbers use one mark
   fewer: 0x1FFF at most, against File 1's 0x3FFF) and makes such a zone's sparkle in a tint
   (Effect_SpawnTintedGlintInTurn).
   Games: Both games.
   Versions: Japanese. */
#if 0
void Zone_RunPeriodicEffect(ZoneTask *t) {
    Zone *z = t->owner;
#ifdef VERSION_F2
    Vec4f tint = D_00719910;
#endif
    u16 f = z->unk52;

    /* the zone's flag (a map level, a File 2 file, or a flag bank): once set, the task ends (state 3) */
    if (f & 0x8000) {
        if (Map_IsLevelShown(f & VER(0x3FFF, 0x1FFF))) {
            t->state = 3;
        }
#ifdef VERSION_F2
    } else if (f & 0x4000) {
        s32 i;

        /* Code note: kept this way to rebuild the original exactly: the loop reads the count of files found from
           memory again each time round, as the original does. */
        for (i = 0; i < D_0048AC10.fileCount; i++) {
            if (D_0048AC10.files[i] == (z->unk52 & 0x1FFF)) {
                t->state = 3;
            }
        }
#endif
    } else {
        if (FlagBank_Test(f)) {
            t->state = 3;
        }
    }
    switch (t->state) {
    case 0:
        t->state++;
        t->timer = 0;
        t->unkE = 0;
    /* wait, then make a sparkle */
    case 1:
        if (--t->timer < 0) {
#ifdef VERSION_F2
            if (z->unk52 & 0x4000) {
                Effect_SpawnTintedGlintInTurn(t->pos, &t->unkE, tint.v);
            } else
#endif
            {
                spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(t->pos, &t->unkE);
            }
            t->state++;
            t->timer = 0;
        }
        break;
    /* 4 more frames, then wait as long as the sparkle asked */
    case 2:
        t->timer++;
        if (t->timer >= 4) {
            t->timer = t->unkE & 0xFFF;
            t->state = 1;
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}
#endif

/* Starts one of the three sparkle pictures (effects 0x24, 0x25 and 0x26, picked at random) at pos and sets the
   caller's wait for the next one. The wait number holds two things: its top four bits a round counter that goes 1,
   2, 0, 1, 2, 0 ..., and its low 12 bits the frames to wait (frames at 30 a second). The wait is half the sparkle's
   life, plus 0 frames when the counter is 0, 60 frames (2 seconds) at 1 and 90 frames (3 seconds) at 2, less 4; never
   below 0. Zone sparkles, item glints (ItemObj_UpdateGlint)
   and Eff_StepBonePeriodicD0 call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait) {
    Obj250L *e;
    s16 n;
    s16 t;

    e = Effect_Spawn(NULL, pos, 0, (random_number(1) & 0xFFFF) % 3 + 0x24, 0, 0x1A193, Effect_UpdateDelayed);
    if (e == NULL) {
        return;
    }
    *(GlintVec *)&e->pos = *(GlintVec *)pos;
    e->timer0 = 0;
    e->unkF0 = 30.0f;
    n = *wait >> 12;
    t = (n == 2) ? 0 : n + 1;
    *wait = t << 12;
    if (t == 0) {
        n = e->timer1 / 2 + t * 30 - 4;
    } else {
        n = e->timer1 / 2 + (t + 1) * 30 - 4;
    }
    if (n < 0) {
        n = 0;
    }
    *wait |= n;
}
#endif

#ifdef VERSION_F2
/* Starts effect 0x41 under bone 10 of an actor (one of its model's movable parts), at the actor's own height
   (Effect_Spawn41AtBone). The fall, knock-down and grab steps call it (Char_StepFallAndKnockDown, Char_StepBlownAway,
   Char_HeldInJaws and others); which picture effect 0x41 is has not been checked in the game.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1's copy is below.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o) {
    Effect_Spawn41AtBone(&o->actor, 10, 1.0f);
}
#endif
#else
/* File 1's copy of Effect_Spawn41AtActor (File 2's is above): effect 0x41 under the model's bone 10 (its bone list
   starts at byte 0x820 of the model, four bytes an entry, so entry 10 is at 0x848), at the actor's own height, drawn
   at the size kept in the program's data (D_00239DCC).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(u8 *t) {
    f32 v[3];
    Obj250L *e;
    u8 *m = FIELD(t, u8 *, 0x34);

    v[0] = FIELD(FIELD(m, u8 *, 0x848), f32, 0x30);
    v[1] = FIELD(t, f32, 0x3C);
    v[2] = FIELD(FIELD(m, u8 *, 0x848), f32, 0x38);
    e = Effect_Spawn(NULL, v, -1, 0x41, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        e->unk23E = 0x100;
        e->scale = D_00239DCC;
    }
}
#endif
#endif

/* Bursts effects from a bone of an enemy (for a zombie, thing kind 1: bone 14 or 20 by its body form; other enemies
   bone 2): effects 0x72 and 0x73 on the bone, effect 0x74 lying flat on the floor 3 game units above its feet, turned
   a random way, which stays 300 frames (10 seconds) and fades, then 8 to 11 pieces of effect 0x75 flying from the
   bone, and sound 10 of sound bank 12, played at the enemy.
   When it runs: when a hit on an enemy makes this kind of contact effect (Effect_SpawnContactByKind); the player sees
   a burst at the hit and a mark left on the floor for 10 seconds. Which pictures the four effects are has not been
   checked in the game.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Effect_SpawnBurst72To75(DrawObjFull *t) {
    f32 at[3] = {0};
    Mat44 m;
    Obj250L *e;
    ThingDef *defs;
    s32 n;
    FlBone **bones;
    s32 idx;
    FlBone **bone;
#ifdef VERSION_F2
    u8 floorKind;
#endif

    bones = (FlBone **)(FIELD(t, u8 *, 0x34) + 0x820);
    defs = gThingKinds[t->kind].defs;
    if (t->kind == 1) {
        idx = (defs[((Thing *)t)->def].unk5 != 1) ? 20 : 14;
    } else {
        idx = 2;
    }
    bone = &bones[idx];
    if ((e = Effect_SpawnStandard((Mat44 *)*bone, at, 0, 0x72, 0, 0x1A193)) != NULL) {
        e->unk4 = 0;
        Effect_SetTint(e, D_00239CF0, 0.0f, 0.0f);
    }
    if ((e = Effect_SpawnStandard((Mat44 *)*bone, at, 0, 0x73, 0, 0x1A193)) != NULL) {
        e->unk4 = 1;
        Effect_SetTint(e, D_00239CF0, 0.0f, 0.0f);
    }
#ifdef VERSION_F2
    *(Vec3 *)at = *(Vec3 *)t->pos;
    at[1] += 200.0f;
    at[1] = Coll_GetFloorHeight(at, &floorKind, 0x81);
    if (floorKind != 0x81 || !(t->pos[1] < at[1])) {
        flmatInit(m.m[0]);
        func_00340310(0x4000, random_number(1), 0, &m);
        at[1] = 3.0f + t->pos[1];
        if ((e = Effect_Spawn(&m, at, -1, 0x74, 0, 0x1A193, Effect_UpdateThenFadeOut)) != NULL) {
            e->unk4 = 2;
            e->timer3 = 150;
            e->unkF0 = D_00239CCC;
            Effect_SetTint(e, D_00239D7C, 0.0f, 0.0f);
        }
    }
#else
    flmatInit(m.m[0]);
    func_00340310(0x4000, random_number(1), 0, &m);
    *(Vec3 *)at = *(Vec3 *)t->pos;
    at[1] += 3.0f;
    if ((e = Effect_Spawn(&m, at, 0xFFFF, 0x74, 0, 0x1A193, Effect_UpdateThenFadeOut)) != NULL) {
        e->unk4 = 2;
        e->timer3 = 300;
        e->unkF0 = D_00239CCC;
        Effect_SetTint(e, D_00239CBC, 0.0f, 0.0f);
    }
#endif
    n = (random_number(1) & 3) + 8;
    do {
        if ((e = Effect_AllocForId(0x75)) != NULL) {
            Effect_SelectVariant(e, 0x75, 0);
            e->active = 1;
            e->visible = 0; /* not drawn */
            e->update = func_00547F30;
            e->draw = VER_LABEL(D_00341EB0, func_00341EB0);
            e->kind = 0x13;
            *(Vec3 *)e->ofs = *(Vec3 *)(*bone)->world[3];
            e->timer0 = random_number(1) & 3;
            e->mtx = NULL;
            e->flags = 0x8193;
            e->unk1F4 = D_00363950;
            e->unk30 = random_number(1) & 3;
        }
    } while (--n != 0 && e != NULL);
    request_spatial_actor_sound_bank12(t, 10, 0);
}

/* Starts effect 0x12 (an effect of kind 0x1A, not drawn itself) that begins at an actor's position and turn and
   follows it, leaving a trail behind it (Effect_UpdateTrailAfterParent). Shot_FlyStraightThenReplace calls it for a
   flying shot, so the player sees a streak behind the shot; which picture the trail uses has not been checked in the
   game.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void construct_type1a_effect_copying_parent_matrix_candidate(DrawObjFull *o) {
    Obj250L *p;

    if ((p = Effect_AllocForId(0x12)) != NULL) {
        p->active = 1;
        p->unk2 = 6;
        p->visible = 0; /* not drawn */
        p->unk30 = 0;
        p->id = 0x12;
        p->unk1F4 = D_00363950;
        p->kind = 0x1A;
        p->update = Effect_UpdateTrailAfterParent;
        p->unk4 = 0;
        p->draw = VER_LABEL(D_00341EB0, func_00341EB0);
        p->target = o;
        p->mtxCopy = *(Mat44 *)o->unk50;
        p->mtx = &p->mtxCopy;
        p->flags = 0x8193;
    }
}
#endif
