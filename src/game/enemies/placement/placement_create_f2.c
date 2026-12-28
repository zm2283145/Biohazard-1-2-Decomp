// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > placement > placement_create_f2.c */
#include "common.h"

#include "enemy_types.h"

extern unsigned char func_00569650[];
extern unsigned char func_00579560[];
extern unsigned char func_0057E750[];
extern unsigned char func_005B5760[];
extern unsigned char func_005D4540[];
extern unsigned char func_005E4B60[];
extern unsigned char func_0060FB40[];
extern unsigned char func_00629A80[];
extern unsigned char func_006541C0[];
extern unsigned char func_006985B0[];
extern unsigned char func_006A58C0[];
extern unsigned char func_006CE5B0[];
extern unsigned char func_006F0950[];
extern unsigned char func_006F2B70[];
extern unsigned char func_00703AB0[];
extern unsigned char func_0070B4E0[];
void AlphaHunter_Update();
void Dog_Update();
void Enemy_RunActionAndRestorePos();
void Enemy_RunActionByParity();
void Enemy_RunActionTableAndTell();
void Enemy_RunFrameByAction();
void Enemy_RunFrameByActionWithMessage();
void Enemy_RunFrameFlagged();
void Enemy_RunFrameSavingPlace();
void Enemy_RunFrameUnhittable();
void GMutant_Update();
void QueenLeech_Update();
void RegisLicker_Update();
void RustedRods_Update();
void SeveredArms_Update();
void StaticProp_InitZoneAndQueue();
void TentacleTip_Update();
void Zombie_Update();
void func_00561940();
void func_0058B640();
void func_005F8070();
void func_0060FFA0();
void func_00653730();
void func_006ACB10();
void run_enemy_action_handler();
void tick_actor_6ffca0_saved_pose_primary();
void update_actor_frame();

/* 104 entries in both games. The types after 65 are unused here and stay zero. */
s16 D_006D7040[104] = {
    [ENEMY_LICKER] = 1,
    [ENEMY_ZOMBIE] = 2,
    [ENEMY_DOG] = 3,
    [ENEMY_RAT] = 4,
    [ENEMY_CROW] = 5,
    [ENEMY_GIANT_BEE] = 6,
    [ENEMY_GIANT_SPIDER] = 7,
    [11] = 8,
    [12] = 9,
    [13] = 10,
    [14] = 11,
    [15] = 12,
    [16] = 13,
    [18] = 14,
    [ENEMY_QUEEN_LEECH] = 15,
    [ENEMY_REGIS_LICKER] = 16,
    [ENEMY_ALPHA_HUNTER] = 17,
    [ENEMY_GAMMA_HUNTER] = 18,
    [ENEMY_G_MUTANT] = 19,
    [30] = 20,
    [32] = 21,
    [33] = 22,
    [34] = 23,
    [35] = 24,
    [ENEMY_SCISSORTAIL] = 25,
    [41] = 26,
    [42] = 27,
    [ENEMY_THANATOS] = 28,
    [44] = 29,
    [45] = 30,
    [46] = 31,
    [48] = 32,
    [49] = 33,
    [51] = 34,
    [54] = 35,
    [ENEMY_TENTACLE_TIP] = 36,
    [ENEMY_RUSTED_RODS] = 37,
    [57] = 38,
    [58] = 39,
    [ENEMY_SEVERED_ARMS] = 40,
    [60] = 41,
    [ENEMY_TYPEWRITER] = 42,
    [62] = 43,
    [63] = 44,
    [64] = 45,
    [65] = 46,
};

void *D_006D7110[47] = {
    /* Default */               (void *)func_0060FFA0,
    /* Licker */                func_005F8070,
    /* Zombie */                Zombie_Update,
    /* Dog */                   Dog_Update,
    /* Rat */                   Enemy_RunActionByParity,
    /* Crow */                  func_005B5760,
    /* Giant bee */             func_006A58C0,
    /* Giant spider */          func_006ACB10,
    /* Type 11 */               func_0060FB40,
    /* Type 12 */               func_00569650,
    /* Type 13 */               func_00561940,
    /* Type 14 */               func_0060FB40,
    /* Type 15 */               Enemy_RunFrameUnhittable,
    /* Type 16 */               func_0058B640,
    /* Type 18 */               func_006541C0,
    /* Queen leech */           QueenLeech_Update,
    /* Regis licker */          RegisLicker_Update,
    /* Alpha hunter */          AlphaHunter_Update,
    /* Gamma hunter */          func_0057E750,
    /* G mutant */              GMutant_Update,
    /* Type 30 */               (void *)update_actor_frame,
    /* Type 32 */               func_005D4540,
    /* Type 33 */               func_006985B0,
    /* Type 34 */               Enemy_RunFrameByAction,
    /* Type 35 */               func_00579560,
    /* Scissortail */           func_00629A80,
    /* Type 41 */               func_00703AB0,
    /* Type 42 */               Enemy_RunFrameUnhittable,
    /* Thanatos */              func_006CE5B0,
    /* Type 44 */               func_0070B4E0,
    /* Type 45 */               func_005E4B60,
    /* Type 46 */               Enemy_RunFrameFlagged,
    /* Type 48 */               func_006F0950,
    /* Type 49 */               func_006F2B70,
    /* Type 51 */               Enemy_RunActionTableAndTell,
    /* Type 54 */               run_enemy_action_handler,
    /* Tentacle tip */          TentacleTip_Update,
    /* Rusted rods */           RustedRods_Update,
    /* Type 57 */               (void *)Enemy_RunFrameByActionWithMessage,
    /* Type 58 */               Enemy_RunActionAndRestorePos,
    /* Severed arms */          SeveredArms_Update,
    /* Type 60 */               tick_actor_6ffca0_saved_pose_primary,
    /* Typewriter */            StaticProp_InitZoneAndQueue,
    /* Type 62 */               (void *)Enemy_RunFrameSavingPlace,
    /* Type 63 */               func_00653730,
    /* Type 64 */               func_006541C0,
    /* Type 65 */               Dog_Update,
};

/* File 2: creating the enemies of the room the players have entered. */

#ifdef VERSION_F2
#include "placement_create_f2.h"

/* File 2 only. */
static inline u32 is_set_wanted(u32 n) {
    u32 w = ((WorldSetFlagsF2 *)&D_0048AC10)->setFlags[n >> 5];    /* match: the word is read into a local first */

    return w & (1 << (n & 0x1F));
}

/* Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds, and
   the enemies of the types that go from room to room, hidden when their set is of another room. As in File 1, but the
   Dogs' looks (type 2) and the leeches' are counted apart, for the sounds.
   File 2 only. */
void Placement_CreateRoomEnemies(void) {
    Thing *t;
    u8 types[8];
    u8 variants[8];
    u8 seen[256];
    s32 j;
    EnemySet *e;
    s32 n;
    s16 isNew;
    s8 i;
    s8 slot = 0;
    s16 twos;
    s32 has;
    s8 k;
    s8 count;
    u8 group;
    u8 *motions;

    if (gGame.unk28 != 0) {
        return;
    }
    D_24B1D4 = 0;
    e = &gEnemySets[D_007200B0[gOptions.room]];
    n = D_00766630[gOptions.room];
    memset(seen, 0, sizeof(seen));
    group = 0;
    memset(variants, 0, sizeof(variants));
    twos = 0;
    for (i = 0; i < n; i++, e++) {
        e->obj = 0xFF;
        if (!is_set_wanted(e->flag)) {
            continue;
        }
        if (disabled_feature_query_zero(0x46) == 0) {
            if (e->type == 10 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 19 && e->params[0] == 0xFF) {
                continue;
            }
        }
        if (disabled_feature_query_zero(0x23) && e->type == 22) {
            continue;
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
        t->update = D_00719220[D_00719150[e->type]];
        t->draw = (void (*)(Thing *))func_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        func_00697200(t);
        t->room = gOptions.room;
        if (t->kind == 1 || t->kind == 17 || t->kind == 37) {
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
            if (t->kind == 0xB || t->kind == 0xC || t->kind == 0xE) {
                if (seen[0xB] == 0) {
                    t->variant = read_thing_variant_signed(t);
                    seen[0xB] = t->variant;
                } else {
                    t->variant = seen[0xB];
                }
            } else if (t->kind == 2) {
                isNew = 1;
                seen[2] = 1;
                t->variant = read_thing_variant_signed(t);
                for (k = 0; k < twos; k++) {
                    if (t->variant == variants[k]) {
                        t->variant = variants[k];
                        isNew = 0;
                    }
                }
                if (isNew) {
                    variants[twos] = t->variant;
                    twos++;
                }
            } else if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def, (u8)Enemy_IsTypeAllowed(t->kind));
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((Character *)t, 2, t->kind) != 0) {
            func_00347580(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        if (D_0048C030[t->kind] != 0xFF) {
            t->anims = &D_0048FDB0[D_0048C030[t->kind]];
            t->layerCount = t->anims->per;
            motions = D_0048E620[D_0048C030[t->kind]];
            if (motions[1] != 0) {
                t->motions[0] = motions;
            } else {
                t->motions[0] = NULL;
            }
        } else {
            t->anims = NULL;
            t->motions[0] = NULL;
        }
    }
    for (j = 0, e = gEnemySets; j < gGame.enemySetCount; j++, e++) {
        if (disabled_feature_query_zero(0x46) == 0) {
            if (e->type == 10 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 19 && e->params[0] == 0xFF) {
                continue;
            }
        }
        if (e->always == 0) {
            continue;
        }
        if (e->type != D_490C10[0] && e->type != D_490C10[1] && e->type != D_490C10[2]) {
            continue;
        }
        e->obj = 0xFF;
        if (!is_set_wanted(e->flag)) {
            continue;
        }
        if (func_1B2E80((u8 *)e) == 0) {
            continue;
        }
        if ((t = Enemy_Alloc(1)) == NULL) {
            return;
        }
        t->active = 1;
        t->type = 2;
        t->kind = e->type;
        e->obj = t->index;
        t->update = D_00719220[D_00719150[e->type]];
        t->draw = (void (*)(Thing *))func_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        func_00697200(t);
        t->room = gOptions.room;
        if (t->kind == 1 || t->kind == 17 || t->kind == 37) {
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
            if (t->kind == 0xB || t->kind == 0xC || t->kind == 0xE) {
                if (seen[0xB] == 0) {
                    t->variant = read_thing_variant_signed(t);
                    seen[0xB] = t->variant;
                } else {
                    t->variant = seen[0xB];
                }
            } else if (t->kind == 2) {
                isNew = 1;
                seen[2] = 1;
                t->variant = read_thing_variant_signed(t);
                for (k = 0; k < twos; k++) {
                    if (t->variant == variants[k]) {
                        t->variant = variants[k];
                        isNew = 0;
                    }
                }
                if (isNew) {
                    variants[twos] = t->variant;
                    twos++;
                }
            } else if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        if (gOptions.room == e->room) {
            e->unk6 = 1;
        } else {
            Enemy_HideByType(t);
        }
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def, (u8)Enemy_IsTypeAllowed(t->kind));
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((Character *)t, 2, t->kind) != 0) {
            func_00347580(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        if (D_0048C030[t->kind] != 0xFF) {
            t->anims = &D_0048FDB0[D_0048C030[t->kind]];
            t->layerCount = t->anims->per;
            motions = D_0048E620[D_0048C030[t->kind]];
            if (motions[1] != 0) {
                t->motions[0] = motions;
            } else {
                t->motions[0] = NULL;
            }
        } else {
            t->anims = NULL;
            t->motions[0] = NULL;
        }
    }
    /* Which types' code to load: type 1 by the others with it (2 with 0x59, 3 with other types,
       4 with only 2 or 3), type 2 by its variants. */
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
            } else if (j == 2) {
                for (k = 0; k < 8; k++) {
                    if (variants[k] != 0) {
                        types[count] = variants[k];
                        count++;
                    }
                }
                continue;
            } else {
                types[count] = seen[j];
            }
            count++;
        }
    }
    load_enemy_type_sounds(types);
}

#endif
