// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > not sorted yet > item_and_owner_effects_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Effects on items and their owners: the poisoned player's effect, the effects some items carry where they lie, an
   effect that follows an actor, the set-up of a model-tint effect, and three small shot steps (one starts the orange
   light).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "effect_pool.h"
#include "g_mutant_actions.h"
#include "engine_maths_decls.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_weapons_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "item_and_owner_effects_decls.h"
#ifdef VERSION_F2
#include "item_and_owner_effects_f2_names.h"
#endif

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
void func_00341EB0(void *obj);
#define D_00341EB0 func_00341EB0
#endif

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u16 id;             /* the effect */
    u8 unk2[2];
    u32 flags;
} EffectKindF;

extern EffectKindF D_006D5660[];
void clear_pose_work_active_and_render_flags_then_return_pool_record(Obj250L *e);
void create_orange_light_task(void *owner, Vec3 *pos);
Obj250L *Effect_AllocForId(s16 id);
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void Effect_FindDefinition(s32 unused, void **out, s32 n);

u8 D_0071F5A0[192] = {
    0x18, 2, 0x0C, 0, 0, 0, 0, 0, 0, 0xFE, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x0C, 0xFF,
    0xFF, 0, 0x0B, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0x0C, 0xFF,
    2, 0x0C, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFB, 0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x3F, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Starts the effect a poisoned player carries (effect 7, kind 0x15, the poison effect's list number): after a random
   wait of 0 to 15 frames, Effect_SpawnUnderOwnerPeriodically runs it every frame and keeps making small effects under
   the player (what they look like is not known yet). set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate calls it when a player is
   poisoned, and Players_RoomStart when a poisoned player enters a room.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player) {
    Obj250L *p;

    if ((p = Effect_AllocForId(7)) != NULL) {
        Effect_SelectVariant(p, 7, -1);
        p->active = 1;
        p->visible = 0; /* not drawn */
        p->update = Effect_SpawnUnderOwnerPeriodically;
        p->draw = D_00341EB0;
        p->kind = 0x15;
        p->unk4 = 0;
        p->target = player;
        p->timer0 = (s16)random_number(1) & 0xF;
    }
}
#endif

/* Starts the effect that some items carry where they lie, on the item's model, so the player can spot them: each item
   has its own effect and offset. ItemObj_New calls it when an item's model is made.
   Items (the case numbers): 0x72 the Firebomb; 0x3200 a thing that is not in the item list (what it is is not known
   yet); 0x1C the Pesticide Spray; 0x1D the Flame Spray (two effects); 0x135 the First Aid Spray; 0x75 the Stun Rod.
   For 0x3200, `quiet` 0 starts its effect at once: its timer1 moves into timer2 and timer1 becomes 2 frames.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Item_SpawnPickUpEffect(ItemObj *o, s8 quiet) {
    Mat44 m;
    f32 ofs[3];
    s8 kind;
    s16 n;
    Obj250L *e;
    Obj250L *e2;

    e = NULL;
    {   /* the offset starts at 0: cleared a byte at a time, as the original does */
        u8 *q = (u8 *)ofs;
        s32 k = sizeof(ofs);

        if (q != NULL) {
            do {
                *q++ = 0;
            } while (--k != 0);
        }
    }
    n = 0;
    if (o == NULL) {
        return;
    }
    flmatInit(&m);
#ifndef VERSION_F2
    flmatCopy33(&m, (Mat44 *)o->mat);
#endif
    switch (o->id) {
    case 0x72: /* the Firebomb */
        ofs[1] = D_00239CE8;
        e = Effect_Spawn(
            &m, ofs, 0, 0x27, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 0;
        n = 1;
        break;
    case VER(0x3200, 0x2B01): /* not in the item list (not known yet) */
        ofs[1] = -1.0f;
        e = Effect_Spawn(
            &m, ofs, 0xFFFF, 0x7F, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 6;
        n = 1;
        if (quiet == 0) { /* start it at once: its wait becomes 2 frames */
            e->timer2 = e->timer1;
            e->timer1 = 2;
        }
        break;
    case 0x1C: /* the Pesticide Spray */
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(
            &m, ofs, 0, 0x44, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 3;
        n = 0xE;
        break;
    case 0x1D: /* the Flame Spray: two effects */
        ofs[1] = D_00239D08;
        ofs[2] = 3.5f;
        e2 = Effect_Spawn(
            &m, ofs, 0, 0x40, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        if (e2 != NULL) {
            e2->target = o;
            e2->unk1FF = 4;
            e2->unk234 = o->id;
            e2->unk23C = 0x15;
        }
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(
            &m, ofs, 0x20, 0x3F, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 3;
        n = 0x4E;
        break;
    case 0x135: /* the First Aid Spray */
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(
            &m, ofs, 0, 0x43, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 3;
        n = 0xE;
        break;
    case 0x75: /* the Stun Rod */
        ofs[0] = D_00239D0C;
        ofs[1] = D_00239D10;
        e = Effect_Spawn(
            &m, ofs, 0, 0x91, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 5;
        if (e != NULL) {
            e->unkEC = 10.0f;
        }
        n = 0xA5;
        break;
#ifdef VERSION_F2
    case 0x1E:
        ofs[0] = -8.0f;
        e = Effect_Spawn(
            &m, ofs, 0, 0x91, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 7;
        if (e != NULL) {
            e->unkEC = 10.0f;
        }
        n = 0xED;
        break;
    case 0xA1:
        e = Effect_Spawn(
            &m, ofs, D_0071F599[0], 0x59, 0, 0x1A193,
            VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 1;
        n = 1;
        break;
    case 0x2CF7:
        if (quiet == 1) {
            e = Effect_Spawn(
                &m, ofs, D_0071F5A0[0], 0x60, 0, 0x1A193,
                VER_LABEL(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                    func_00628FB0));
            if (e != NULL) {
                e->pos.y = 5.0f;
            }
            kind = 1;
            n = 1;
        }
        break;
#endif
    }
    /* the main effect follows the item */
    if (e != NULL) {
        e->kind = 0x1C;
        e->target = o;
        e->unk1FF = kind;
        e->unk234 = o->id;
        e->unk23C = n;
    }
}

/* Starts effect `n` that follows an enemy around (kind 0x32 in the effect list; func_005B99B0 runs it
   every frame and makes splashes at the enemy, by its name; what they look like is not known yet). Zombie variants
   marked in the zombie's variant table (byte 5 is 1) get none. The start steps of zombies, the queen leech, the gamma
   hunter and Neptune call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n) {
    Obj250L *p;

    if (t->kind == 1 && gThingKinds[1].defs[t->def].unk5 == 1) {
        return;
    }
    p = Effect_Alloc(NULL, 0, 1);
    if (p != NULL) {
        p->active = 1;
        p->visible = 0; /* not drawn */
        p->update = func_005B99B0;
        p->draw = D_00341EB0;
        p->kind = 0x32;
        p->unk4 = n;
        p->target = t;
    }
}
#endif

/* Sets an effect up as one of a character's model-tint effects (effect list kind 0xF): row `k` of D_006D5660 (the
   table of these effects) gives the effect and its marks, `b` its variant, and func_00554810 runs it every frame
   on the character's bones. create_three_model_works and Effect_UpdateModelWork call it; the player sees the
   character's model glow or change colour (which effects these are is not known yet).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner) {
    void *def[2];

    p->kind = 0xF;
    p->unk4 = k;
    p->unk5 = b;
    p->update = func_00554810;
    p->draw = NULL;
    p->unk32[0] = 0;
    p->unk32[1] = owner->character;
    p->flags = D_006D5660[k].flags;
    p->target = owner;
    Effect_SelectVariant(p, D_006D5660[k].id, 0);
    Effect_FindDefinition((s32)p, def, (u16)p->unk206);
    /* its parts: none of them on when the row has mark 0x800, all of them otherwise */
    Effect_InitParts(p, def[0], def[1], (p->flags & 0x800) ? 0 : -1);
    FIELD(p, void *, 0x98) = owner; /* the character again, at 0x98 (what reads it there is not known yet) */
}
#endif

/* A shot step (Shot_Update runs it every frame for shots of its kind; which attack uses it is not known yet): on its
   first frame it takes its owner's position as its own, then after 10 frames (a third of a second at 30 a second) it
   ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00553300(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->timer0 = 10;
        *(Vec3 *)e->ofs = *(Vec3 *)FIELD(e, DrawObjFull *, 0x28)->pos;
        break;
    case 1:
        if (--e->timer0 <= 0) {
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}
#endif

/* A shot step (Shot_Update runs it every frame for shots of its kind; which attack uses it is not known yet): on its
   first frame it moves the shot 400 game units back (along the room's z direction, one of the two floor directions);
   after that its timer goes down by one each frame (30 a second) while its byte 0x116 is 0 (what sets that byte is
   not known yet). Shot_Update ends the shot when its time is up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00553990(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->pos.z -= 400.0f;
        break;
    case 1:
        if (FIELD(e, u8, 0x116) == 0) {
            e->timer0--;
        }
        break;
    }
}
#endif

/* A shot step (Shot_Update runs it every frame): on its first frame it hides itself, starts effect 0x55 at its place
   (what it looks like is not known yet) and the orange light task there for its owner (create_orange_light_task);
   75 frames later (2.5 seconds at 30 a second) it marks itself done (bit 1 of its byte 0x115) and ends. The player sees
   an orange glow for two and a half seconds.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Obj250L *e) {
    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 0; /* not drawn */
        Effect_SpawnStandard(NULL, &e->pos.x, gEffectMasks[0x55],
                0x55, 0, 0x1A193);
        e->timer3 = 0x4B;
        e->timer0 = 0x4B;
        create_orange_light_task(FIELD(e, void *, 0x28), &e->pos);
    }
    if (e->timer0-- < 0) {
        e->act[0]++;
        FIELD(e, u8, 0x115) |= 1; /* done */
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}
#endif
