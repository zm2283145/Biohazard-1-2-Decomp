// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement.c */
/* Placing the room's enemies, and running them every frame. An enemy is a thing (thing.h) from the pool gEnemyPool; its
   enemy set (gEnemySets) says where it starts and how it behaves.
   the code that spawns a room's enemies creates them when the players enter a room (assets: Enemy_LoadAssets;
   set-up: Enemy_SetUpFromSet);
   the code that updates all enemies runs them each frame. The pool is in placement_pool.c, the scenario's list of
   enemies is read in
   placement_enemy_list.c, and what leaving a room saves is in placement_save_room.c. */
/* Placing the room's enemies, and running them every frame. An enemy is a thing (thing.h) from the pool gEnemyPool; its
   enemy set (gEnemySets) says where it starts and how it behaves. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[ENEMY_SIZE];
} ObjD90;
#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

extern ObjD90 gEnemyPool[0x32];
extern Thing *D_00386AD0[0x32]; /* the free ones */
extern Thing *D_0023BDF0; /* the list's last */
extern Thing *gEnemyList; /* the list */
extern u8 D_00720030[]; /* per scenario: its enemy sets */
extern u8 D_007200B0[]; /* per scenario: the first */
extern EnemySet gEnemySets[];
extern s8 D_0023BF80;
extern s16 D_006D7040[]; /* per type: its update table */
extern void *D_006D7110[];
extern Slot1468 D_0042A2C0[];
extern u32 D_006D6150[]; /* types whose models are shared */
extern u8 D_0048C030[]; /* per type: its motion buffer */
extern u8 D_0048E620[][0x3EC];
extern EnemyMotions D_0048FDB0[];

extern u8 D_006FB4E0[][8][5]; /* by unkBA4 and the set's unk42: the four numbers for unkBB6 */
extern u8 D_006FB508[][5]; /* its rows for unkBA4 1 */
extern u8 gNpcPool[][NPC_SIZE]; /* the enemies */
extern u8 gPlayers[][CHARACTER_SIZE]; /* the players */
extern s8 gFrameStep;
extern u8 D_0023BF84[4];
extern u8 D_0023BD80;
extern s8 D_0023A434;
extern u8 gEnemySetTimer[0x100]; /* per enemy set: a timer (0xFF: off) */

void *memset(void *p, s32 c, u32 n);
/* as in hit_shapes.h, which clashes with gamedecl.h here */
u8 get_actor_weight(void *actor);
void func_001D5100(u8 n, u8 slot, u8 type, u8 def);
void load_thing_slot_model(u8 n, u8 slot, u8 type, u8 def, s32 shared);
void assign_enemy_motion_banks(u8 slot, u8 type, u8 def);
void Enemy_LoadAssets(u8 n, u8 slot, u8 type, u8 def, s32 shared);
s32 test_scene_record_in_active_group(EnemySet *e);
s32 test_thing_def_flag_nonzero(Thing *t);
s8 read_thing_variant_signed(Thing *t);
void Enemy_SetUpFromSet(Thing *t, EnemySet *e);
void Enemy_LoadTargetPriorities(Thing *t);
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t);
s32 Character_LoadDataBlock(DrawObjFull *o, s8 table, s32 index);
void func_00347580(Thing *t, s32 a);
void load_enemy_type_sounds(u8 *types);
void Enemy_UnusedFrameHookOne(void);
void Enemy_UnusedFrameHookTwo(void);
void send_type49_record_event_with_ff_payload_candidate(EnemySet *e);
void Char_UpdateMatrix(Thing *t);
void Character_TurnSphereCentre(DrawObjFull *o);
void Enemy_MarkBeatenSets(void);

s32 gEnemySightAngles[7] = { 16380, 21840, 24570, 27300, 29120, 32768, 40950 };

s32 gEnemySecondaryAngles[7] = { 5460, 8190, 10920, 16380, 29120, 32768, 40950 };

f32 gEnemySightRanges[21] = {
    0.0f, 100.0f, 200.0f, 300.0f, 400.0f, 500.0f, 600.0f, 700.0f, 800.0f, 900.0f,
    1000.0f, 1100.0f, 1200.0f, 1300.0f, 1400.0f, 1500.0f, 1600.0f, 1700.0f, 1800.0f, 1900.0f,
    99999904.0f,
};

u8 D_006F7AE0[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

#ifndef VERSION_F2
/* Indexed by target choice and enemy set row. For choice 1, a leading 4
   switches to choice 2 and the four priorities follow that marker. */
u8 D_006FB4E0[3][8][5] = {
    {
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
    },
    {
        { 0, 1, 2, 3, 4 },
        { 3, 2, 1, 0, 4 },
        { 1, 3, 0, 2, 4 },
        { 2, 1, 3, 0, 4 },
        { 4, 0, 1, 2, 3 },
        { 4, 3, 2, 1, 0 },
        { 4, 1, 3, 0, 2 },
        { 4, 2, 1, 3, 0 },
    },
    {
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
    },
};
#endif

#ifndef VERSION_F2
#include "enemy_types.h"
#endif

#define TURN_ROW(n) { n, n, n, n, n, n, n, n }

#ifndef VERSION_F2
void AlphaHunter_Update();
void Caterpillar_Update();
void Crowd_Update();
void Dog_Update();
void Enemy_RunActionByParity();
void GMutant_Update();
void GammaHunter_Update();
void GiantBee_Update();
void Leechman_Update();
void LowZombie_UpdateCrowd();
void Moth_Update();
void Neptune_Update();
void QueenLeech_Update();
void RegisLicker_Update();
void Room_StepVariantEActor();
void RustedRods_Update();
void SeveredArms_Update();
void SlidingModel_Run();
void StaticProp_InitZoneAndQueue();
void TentacleTip_Update();
void Thanatos_Update();
void Zombie_Update();
void dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate();
void dispatch_five_linked_actor_visibility_sequence_states();
void initialize_model_work_bank_motion64_then_advance_unit_step_candidate();
void tick_actor_6ffca0_saved_pose_primary();
void tick_enemy_updated_by_action();
void update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate();
void update_actor_6d75d0_response_state();
void update_aligned_actor();
#endif

#ifndef VERSION_F2
/* 104 entries in both games. The types after 61 are unused here and stay zero. */
s16 D_006D7040[104] = {
    [ENEMY_LICKER] = 1,
    [ENEMY_ZOMBIE] = 2,
    [ENEMY_DOG] = 3,
    [ENEMY_RAT] = 4,
    [ENEMY_CROW] = 5,
    [ENEMY_GIANT_BEE] = 6,
    [ENEMY_GIANT_SPIDER] = 7,
    [ENEMY_GIANT_MOTH] = 8,
    [ENEMY_CATERPILLAR] = 9,
    [ENEMY_CROWD] = 10,
    [ENEMY_QUEEN_LEECH] = 11,
    [ENEMY_REGIS_LICKER] = 12,
    [ENEMY_ALPHA_HUNTER] = 13,
    [ENEMY_GAMMA_HUNTER] = 14,
    [ENEMY_NEPTUNE] = 15,
    [ENEMY_LEECHMAN] = 16,
    [ENEMY_G_MUTANT] = 17,
    [30] = 18,
    [ENEMY_SCISSORTAIL] = 19,
    [ENEMY_LOW_DETAIL_ZOMBIE] = 20,
    [ENEMY_COCOON] = 21,
    [ENEMY_THANATOS] = 22,
    [52] = 23,
    [ENEMY_TENTACLE_TIP] = 24,
    [ENEMY_RUSTED_RODS] = 25,
    [58] = 26,
    [ENEMY_SEVERED_ARMS] = 27,
    [60] = 28,
    [ENEMY_TYPEWRITER] = 29,
};

void *D_006D7110[30] = {
    (void *)initialize_model_work_bank_motion64_then_advance_unit_step_candidate,
    (void *)dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate, (void *)Zombie_Update,
    (void *)Dog_Update, (void *)Enemy_RunActionByParity, (void *)Room_StepVariantEActor, (void *)GiantBee_Update,
    (void *)update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate, (void *)Moth_Update,
    (void *)Caterpillar_Update, (void *)Crowd_Update, (void *)QueenLeech_Update, (void *)RegisLicker_Update,
    (void *)AlphaHunter_Update, (void *)GammaHunter_Update, (void *)Neptune_Update, (void *)Leechman_Update,
    (void *)GMutant_Update, (void *)tick_enemy_updated_by_action, (void *)update_aligned_actor,
    (void *)LowZombie_UpdateCrowd, (void *)dispatch_five_linked_actor_visibility_sequence_states,
    (void *)Thanatos_Update, (void *)SlidingModel_Run, (void *)TentacleTip_Update, (void *)RustedRods_Update,
    (void *)update_actor_6d75d0_response_state, (void *)SeveredArms_Update,
    (void *)tick_actor_6ffca0_saved_pose_primary, (void *)StaticProp_InitZoneAndQueue,
};
#endif

s16 gEnemyTurnSpeeds[8][8] = {
    TURN_ROW(728), TURN_ROW(637), TURN_ROW(546), TURN_ROW(455),
    TURN_ROW(364), TURN_ROW(273), TURN_ROW(182), TURN_ROW(91),
};

s16 gEnemyRouteTurnSpeeds[8][8] = {
    TURN_ROW(728), TURN_ROW(637), TURN_ROW(546), TURN_ROW(455),
    TURN_ROW(364), TURN_ROW(273), TURN_ROW(182), TURN_ROW(91),
};

/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_alloc_f2.c. */
/* Takes a free enemy from the pool, clears it and links it first in the list (last with back). Returns NULL when
   the pool is empty.
   File 1 only. */
Thing *Enemy_Alloc(s32 back) {
    Thing *t;

    if (D_0023BDEC == 0) {
        return NULL;
    }
    D_0023BDEC--;
    t = D_00386AD0[D_0023BDEC];
    memset(t, 0, sizeof(ObjD90));
    t->index = (u32)((u8 *)t - (u8 *)gEnemyPool) / sizeof(ObjD90);
    if (gEnemyList == NULL) {
        D_0023BDF0 = t;
        gEnemyList = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (back == 0) {
        t->next = gEnemyList;
        t->prev = NULL;
        gEnemyList->prev = t;
        gEnemyList = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDF0;
        D_0023BDF0->next = t;
        D_0023BDF0 = t;
    }
    return t;
}

/* Loads the textures, model and motions of an enemy's type for its model slot.
   Both games. */
void Enemy_LoadAssets(u8 n, u8 slot, u8 type, u8 def,
                                                                                s32 shared) {
    ThingDef *defs = gThingKinds[type].defs;

    if (defs[n].tex != 0xFF) {
        func_001D5100(n, slot, type, def);
    }
    if (defs[n].model != 0xFF) {
        load_thing_slot_model(n, slot, type, def, shared);
    }
    if (defs[n].unk2 != 0xFF) {
        assign_enemy_motion_banks(slot, type, def);
    }
}

/* Tells whether this is an offline game (a one-line wrapper of is_session_offline).
   Both games. */
u8 test_current_session_mode_equals_one_candidate(void) {
    return is_session_offline() == 1;
}

/* Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds,
   and the enemies other players' consoles have admitted.
   File 1 only. */
#ifdef VERSION_F1
void Placement_CreateRoomEnemies(void) {
    Thing *t;
    u8 seen[0x100];
    u8 types[8];
    s32 j;
    EnemySet *e;
    s8 slot = 0;
    u8 group;
    s8 i;
    s32 n;
    s32 has;
    s8 k;
    s8 count;

    if (gGame.unk28 != 0) {
        return;
    }
    D_0023BF80 = 0;
    e = &gEnemySets[D_007200B0[gOptions.room]];
    n = D_00720030[gOptions.room];
    memset(seen, 0, sizeof(seen));
    group = 0;
    for (i = 0; i < n; i++, e++) {
        e->obj = 0xFF;
        if (!BIT(D_0048AC10.flags, (u32)e->flag)) {
            continue;
        }
        if (e->type == 0x3D && (gGame.unkC6 & 1)) {
            continue;
        }
        if (disabled_feature_query_zero(0x46) == 0) {
            if (e->type == 0xA && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x1D && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x13 && e->params[0] == 0xFF) {
                continue;
            }
        }
        if (e->always != 0) {
            continue;
        }
        if ((t = Enemy_Alloc(1)) == NULL) {
            return;
        }
        t->active = 1;
        t->type = 2;
        t->kind = e->type;
        e->obj = t->index;
        t->update = D_006D7110[D_006D7040[e->type]];
        t->draw = (void (*)(Thing *))D_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unkCA0 = -1;
        t->unkCA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        Enemy_LoadTargetPriorities(t);
        t->scenario = gOptions.room;
        if (t->kind == 1 || t->kind == 0x11 || t->kind == 0x25) {
            if (test_thing_def_flag_nonzero(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_thing_variant_signed(t);
            if (t->kind == 1) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def,
                                                                                   BIT(D_006D6150, (u32)t->kind) != 0);
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((DrawObjFull *)t, 2, t->kind) != 0) {
            func_00347580(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        t->anims = &D_0048FDB0[D_0048C030[t->kind]];
        t->motions[0] = D_0048E620[D_0048C030[t->kind]];
        t->layerCount = t->anims->per;
    }
    for (j = 0, e = gEnemySets; j < gGame.enemySetCount; j++, e++) {
        if (disabled_feature_query_zero(0x46) == 0) {
            if (e->type == 0xA && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x1D && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x13 && e->params[0] == 0xFF) {
                continue;
            }
        }
        if (e->always == 0) {
            continue;
        }
        if (e->type != D_0048AC10.type[0] && e->type != D_0048AC10.type[1]) {
            continue;
        }
        e->obj = 0xFF;
        if (!BIT(D_0048AC10.flags, (u32)e->flag)) {
            continue;
        }
        if (test_scene_record_in_active_group(e) == 0) {
            continue;
        }
        if ((t = Enemy_Alloc(1)) == NULL) {
            return;
        }
        t->active = 1;
        t->type = 2;
        t->kind = e->type;
        e->obj = t->index;
        t->update = D_006D7110[D_006D7040[e->type]];
        t->draw = (void (*)(Thing *))D_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unkCA0 = -1;
        t->unkCA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        Enemy_LoadTargetPriorities(t);
        t->scenario = gOptions.room;
        if (t->kind == 1 || t->kind == 0x11 || t->kind == 0x25) {
            if (test_thing_def_flag_nonzero(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_thing_variant_signed(t);
            if (t->kind == 1) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        if (gOptions.room == e->room) {
            e->unk6 = 1;
        } else {
            clear_entity_control_and_assign_category_reset_code_candidate(t);
        }
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def,
                                                                                   BIT(D_006D6150, (u32)t->kind) != 0);
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((DrawObjFull *)t, 2, t->kind) != 0) {
            func_00347580(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        t->anims = &D_0048FDB0[D_0048C030[t->kind]];
        t->motions[0] = D_0048E620[D_0048C030[t->kind]];
        t->layerCount = t->anims->per;
    }
    /* Which types' code to load: type 1 by the others with it (2 with 0x59, 3 with other types,
       4 with only 2 or 3). */
    has = 0;
    memset(types, 0, sizeof(types));
    for (j = 0; j < 256; j++) {
        switch (seen[j]) {
        case 0:
            break;
        case 2:
        case 3:
            has |= 4;
            break;
        case 0x59:
            has |= 2;
            break;
        default:
            has |= 1;
            break;
        }
    }
    for (j = 0, count = 0; j < 256; j++) {
        if (seen[j] != 0) {
            if (j == 1) {
                if (has & 2) {
                    types[count] = 2;
                } else if (has & 1) {
                    types[count] = 3;
                } else {
                    types[count] = 4;
                }
            } else {
                types[count] = seen[j];
            }
            count++;
        }
    }
    load_enemy_type_sounds(types);
}
#endif

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/player_choice_f2.c. */
/* Copies the four numbers that say which players an enemy prefers to target from the table, by its enemy set's row
   and its choice.
   File 1 only. */
void Enemy_LoadTargetPriorities(Thing *t) {
    u8 row = gEnemySets[t->set].unk42;
    s16 i;
    s16 j;

    switch (t->targetChoice) {
    case 0:
        for (i = 0; i < 4; i++) {
            t->unkBB6[i] = D_006FB4E0[0][row][i];
        }
        break;
    case 1:
        if (D_006FB508[row][0] == 4) {
            t->targetChoice = 2;
            for (i = 1, j = 0; i < 5; i++, j++) {
                t->unkBB6[j] = D_006FB4E0[1][row][i];
            }
        } else {
            for (i = 0; i < 4; i++) {
                t->unkBB6[i] = D_006FB4E0[1][row][i];
            }
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            t->unkBB6[i] = D_006FB4E0[2][row][i];
        }
        break;
    }
}

/* Sets an enemy up from its enemy set: health, place and direction, size, target and the numbers that say how it
   behaves.
   Both games; File 2 also starts a few more fields.
   Both games. */
void Enemy_SetUpFromSet(Thing *t, EnemySet *e) {
    s16 i;

    t->set = e->index;
    t->hp = e->hp;
    t->maxHp = e->maxHp;
    t->posture = e->posture;
    t->unkB9E = e->unk21;
    t->pos[0] = e->pos[0];
    t->pos[1] = e->pos[1];
    t->pos[2] = e->pos[2];
    t->rot[0] = e->rot[0];
    t->rot[1] = e->rot[1];
    t->rot[2] = 0;
    t->shadow = 1;
    t->gravity = 0;
    t->def = e->variant;
    t->sceneFlag = e->flag;
    t->unk1DC = t->unkAEC;
    t->form = 0;
    t->unkBA7 = e->unk29;
    t->unkC2B = e->hiddenStep;
    t->scripted = e->scripted;
    t->unkB9D = e->unk3A;
    t->always = e->always;
    t->unkBAA = e->groupNumber;
    for (i = 0; i < 10; i++) {
        t->params[i] = e->params[i];
    }
    t->targetIndex = e->target & 0xF;
    if (e->target & 0x80) {
        t->unkC25 = 1;
        t->target = gNpcPool[t->targetIndex % 10];
    } else {
        t->unkC25 = 0;
        t->target = gPlayers[t->targetIndex & 3];
    }
    t->unkBA6 = 0;
    t->knockDown = 0;
#ifdef VERSION_F2
    *(s16 *)((u8 *)t + 0xC52) = 0;   /* File 2 also clears the half-word at 0xC52 */
    t->f2_unkBF0 = 1.0f;
#endif
    t->weight = get_actor_weight(t);
    t->scale[0] = t->scale[1] = t->scale[2] = gThingKinds[t->kind].defs[t->def].scale;
    if (e->scale[0] != 0) {
        t->scale[0] = e->scale[0] / 100.0f;
    }
    if (e->scale[1] != 0) {
        t->scale[1] = e->scale[1] / 100.0f;
    }
    if (e->scale[2] != 0) {
        t->scale[2] = e->scale[2] / 100.0f;
    }
    t->unk4 = e->unk46;
    t->unk5 = e->unk47;
    t->unkB9F = 0;
    t->speedRow = e->speedRow;
    t->waitRow = e->waitRow;
    t->unkC87 = e->unk51;
    t->unkC88 = e->unk52;
    t->sightAngle = gEnemySightAngles[e->sightAngleRow];
    t->unkC90 = gEnemySecondaryAngles[e->unk4D];
    t->sightRange = gEnemySightRanges[e->sightRangeRow];
    t->unkBD0 = gEnemySightRanges[e->unk4B];
    t->unkC89 = e->unk48;
    t->unkC8A = e->unk49;
    t->turnSpeed = gEnemyTurnSpeeds[e->turnRow][random_number(0) & 7];
    t->turnSpeed2 = gEnemyRouteTurnSpeeds[e->turnRow][random_number(0) & 7];
#ifdef VERSION_F2
    t->f2_unkC28[0x14] = 1;   /* File 2 sets the byte at 0xC3C here instead of clearing unkC21 */
    t->unkC20 = 1;
#else
    t->unkC20 = 1;
    t->unkC21 = 0;
#endif
    t->unkC22 = 0;
    t->unkC23 = 0;
    t->unkC24 = D_006F7AE0[t->kind];
    t->unkC27 = e->unk55;
    t->unkC28 = e->unk56;
    t->unkC2A = e->unk4E;
    t->unkC85 = e->unk4F;
    t->unkC84 = 3;
    t->targetChoice = e->targetChoice;
    t->target = gPlayers[gGame.playerNo];
}

/* Runs every enemy of the room for one frame: its step function, its move and its hit, in list order.
   Both games. */
/* match: opt_dead_assignments off keeps the unused pool step in s2 across the timer loop, as in the original. */
#pragma push
#pragma opt_dead_assignments off
void func_006897A0(void) {
    ObjD90 *pool;
    Thing *t;
    u8 tick = 0;
    s16 i;

#ifndef VERSION_F2
    Enemy_UnusedFrameHookOne();
    Enemy_UnusedFrameHookTwo();
#endif
    if (gOptions.halfRate != 0) {
        gFrameStep = 2;
    } else {
        gFrameStep = 1;
    }
    for (i = 0; i < 4; i++) {
        D_0023BF84[i] = 0;
    }
    pool = gEnemyPool;
    if (gGame.timeS != D_0023BD80) {
        D_0023BD80 = gGame.timeS;
        if (--D_0023A434 <= 0) {
            tick = 1;
            D_0023A434 = 5;
        }
    }
    if (pool != NULL) {
        for (i = 0; i < 256; i++, pool++) {
            u8 *c = &gEnemySetTimer[i];

#ifdef VERSION_F2
            if (*c != 0xFF && gEnemySets[i].staysDead != 2 && tick) {
#else
            if (*c != 0xFF && tick) {
#endif
                if (--(*c) <= 0) {
                    *c = 0xFF;
                    send_type49_record_event_with_ff_payload_candidate(&gEnemySets[i]);
                }
            }
        }
    }
    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->active != 0) {
            gEnemySets[t->set].dead &= ~0x10;
#ifdef VERSION_F2
            t->enemyFlags &= ~0x4000;
#endif
            ((void (*)(Thing *))t->update)(t);
            if (!(t->enemyFlags & 4)) {
                Char_UpdateMatrix(t);
            }
            if (t->unkC8B == 0) {
                t->unkC8B = 1;
                Character_TurnSphereCentre((DrawObjFull *)t);
            }
        }
        t->unkC98 = 0;
    }
#ifdef VERSION_F2
    Enemy_MarkBeatenSets();
#endif
}
#pragma pop

extern u16 gOptionsRoom[];
#ifdef VERSION_F2
#define clear_entity_control_and_assign_category_reset_code_candidate Enemy_HideByType
#endif
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t);
/* Loads an enemy set entry's state into its enemy when the entry is in the current room (health, posture and the
   action its type starts in); otherwise hides the enemy and sets its reset code.
   Both games; File 2 gives type 32 code 6, drops type 33 and starts type 45 in action 7 instead.
   Both games. */
void EnemySet_ApplyToEnemy(Thing *t, EnemySet *rec) {
    if (t != NULL) {
        if (rec->room == gOptionsRoom[0]) {
            t->visible = 0;
            t->hp = rec->hp;
            t->posture = rec->posture;
            memset(&t->act[0], 0, 4);
            memset(&t->unkC[0], 0, 8);
            switch (t->kind) {
            case 1:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 5;
                } else {
                    t->act[1] = 4;
                }
                break;
            case 22:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 1;
                } else {
                    t->act[1] = 0;
                }
                break;
            case 27:
                t->unkC2B = 2;
                break;
            case 32:
                t->unkC2B = VER(5, 6);
                break;
#ifndef VERSION_F2
            case 33:
                t->unkC2B = 1;
                break;
#endif
            case 41:
                t->unkC2B = 1;
                break;
            case 43:
                t->unkC2B = 2;
                break;
            case 45:
#ifdef VERSION_F2
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 3;
                } else {
                    t->act[1] = 2;
                }
#else
                if (rec->unk23[1] >= 0x10) {
                    t->unkC2B = 3;
                } else {
                    t->unkC2B = 2;
                }
#endif
                break;
            }
        } else {
            clear_entity_control_and_assign_category_reset_code_candidate(t);
        }
    }
}

#ifndef VERSION_F2
u32 D_006D6150[2] = {
    0x8400002, 2560,
};
#endif
