// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > placement > placement_create_f2.c */
#include "common.h"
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
