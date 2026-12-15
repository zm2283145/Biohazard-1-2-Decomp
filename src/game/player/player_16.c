/* BOTH GAMES | game > player > player_16.c */
/* The characters' models: D_0070E4D0's slots say which kind (and detail) each slot has. */

#define D_0023AE88_IS_ARRAY
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "thing.h"

typedef struct {
    f32 v[3];
} Vec3w;

#ifdef VERSION_F2
extern f32 D_00728450[];            /* File 2: the health scale by difficulty */
s32 get_session_mode_byte(void);
/* File 2's twins of these two keep their address names */
#define Player_Step func_00640410
#define initialize_custom_actor func_0063D860
#endif

/* A character's setup: model, parts, motions and the per-character tables; when the characters
   are set up already only the start position (unless Options.unk18). */
typedef struct {
    u8 unk0[0x10];
    u32 hidden;         /* 0x10: parts the NPC model doesn't draw */
} NpcModelInfo;

typedef struct {
    u8 unk0[0xA];
    s16 unkA;           /* 0x0A */
    u8 unkC;
    u8 unkD;            /* 0x0D */
    u8 unkE[0x2E - 0xE];
    u8 unk2E;           /* 0x2E */
    u8 unk2F[0x10C - 0x2F];
} SavedChar;
extern Slot1468 D_0047F4D0[];
#ifdef VERSION_F2
extern u8 D_004A8180[][0x1F48];
#else
extern u8 D_004A8180[][0x1F44];
#endif
extern f32 D_00712280[];
extern NpcModelInfo D_006E2490[];
extern s8 D_0023AE78[];
extern u8 D_0023AE80[];
extern s16 D_006E6ED0[];
extern f32 D_006E6D10[];
extern SavedChar D_002FC4D0[];
extern u8 *D_006E7C30[];
extern f32 **D_006E7C50[];
extern s32 *D_006E7C70[];

/* The condition from the health percentage (D_006E6EE0: the two thresholds) and the status. */
extern f32 D_006E6EE0[];
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void reset_single_actor_ai_session_state_candidate(DrawObjFull *obj);
void Player_Step(DrawObjFull *obj);
void func_00341EB0(DrawObjFull *obj);
void initialize_custom_actor(DrawObjFull *obj);
s16 Char_GetHeldWeaponKind(DrawObjFull *obj);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void func_005A5FC0(DrawObjFull *obj);
u8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(DrawObjFull *obj);

/* Resets an active actor's progress and temporary modifiers from its category table and, offline, its AI state. */
void reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate(DrawObjFull *obj) {
    if (obj->active != 0) {
        obj->unkD2C = -1;
        obj->unkD28 = -1;
        obj->unkBB0 = D_00712280[obj->unkB98];
        obj->unkBAC = 0;
        obj->unkBB6 = 0;
        obj->unkBB8 = 0;
        if (is_idle() == 1) {
            reset_single_actor_ai_session_state_candidate(obj);
        }
    }
}

/* Sets up actor obj as a character of the given type: its slot's model and parts, health, size, speeds and motions.
   Once the room's actors are set up, only its saved start position is restored.
   match: the head's part mask loop counts unsigned, and three-float and four-float groups are copied as blocks. */
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind) {
    u8 slot = obj->kind;
    f32 *p;
    u32 i;
    u32 k;

    if (D_0048BF60.unk2B == 0 || D_0048BF60.unk28 != 0) {
        obj->active = 1;
        obj->kind = slot;
        obj->unk6 = slot;
        obj->unkB98 = kind;
        obj->type = 0;
        obj->update = Player_Step;
        obj->draw = (void (*)(DrawObjFull *))func_00341EB0;
        obj->model = (ObjModel *)&D_0047F4D0[obj->kind];
        obj->unk30 = obj->unkB98;
        for (i = 0; i < ((Slot1468 *)obj->model)->nparts; i++) {
            obj->unkF4[i] = 1;
        }
        if (obj->unk54D != 1) {
            obj->unkF4[1] = 0;
            if (obj->unkBB4 != 0) {
                for (k = 0; k < 32; k++) {
                    if ((1 << k) & D_006E2490[obj->unkBB4 - 1].hidden) {
                        obj->unkF4[k] = 0;
                    }
                }
            }
        }
        if (obj->unkBB4 != 0) {
            initialize_custom_actor(obj);
        } else {
            obj->unkB99 = D_0023AE78[obj->unkB98];
#ifdef VERSION_F2 /* File 2 has no unkB9A, and its difficulty scales the health */
            obj->unk546 = D_006E6ED0[obj->unkB98];
            if (get_session_mode_byte() == 1) {
                obj->unk546 = obj->unk546 * D_00728450[D_002F88D0[1] & 3];
            }
            obj->unk544 = obj->unk546;
#else
            obj->unkB9A = D_0023AE80[obj->unkB98];
            obj->unk544 = D_006E6ED0[obj->unkB98];
            obj->unk546 = D_006E6ED0[obj->unkB98];
#endif
            *(Vec3w *)obj->unkB4 = *(Vec3w *)D_006E6CB0[obj->unkB98];
            obj->unkAA8 = D_006E6D10[obj->unkB98];
            obj->unkBC4 = 1.0f;
            obj->unkBC0 = 1.0f;
        }
        if (D_002F88D0[0] != 0) {
            obj->unk544 = D_002FC4D0[obj->kind].unkA;
            obj->unkB9B = D_002FC4D0[obj->kind].unkD;
            obj->unkC7C = D_002FC4D0[obj->kind].unk2E;
            obj->unkCA8 = Char_GetHeldWeaponKind(obj);
        }
#ifdef VERSION_F2
        obj->unk550[1] = 0xB;
        obj->unk552 = 0x15;
#endif
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(obj);
        obj->unkB9C = obj->unkB9B;
        obj->unkA8 = 0;
        obj->unkAC = 0;
        obj->unkB0 = 0;
        obj->motions[0] = D_004BBA40;
        obj->motions[1] = (u8)obj->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions[2] = D_004A8180[obj->unkB98];
        obj->motions2[0] = D_004BBA40;
        obj->motions2[1] = (u8)obj->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions2[2] = D_004A8180[obj->unkB98];
        obj->unk524 = 5;
        obj->unkD8[2] = 0;
        obj->unkD8[1] = 0;
        obj->unkD8[0] = 0;
        obj->unkE4[2] = 0;
        obj->unkE4[1] = 0;
        obj->unkE4[0] = 0;
        obj->unkF0 = 1.0f;
        obj->unk1A8 = (s32)D_006E7C30[obj->unkB98];
        p = *D_006E7C50[obj->unkB98];
        *(Vec4f *)obj->unk1AC = *(Vec4f *)p;
        *(Vec4f *)obj->unk1BC = *(Vec4f *)obj->unk1AC;
        obj->unkCB8 = (s32)*D_006E7C50[obj->unkB98];
        obj->unkAB0 = D_0023AE88[0];
        obj->unk1D8 = *D_006E7C70[obj->unkB98];
        obj->unk1DC = obj->unkAEC;
        obj->unkD90 = 0;
#ifdef VERSION_F2
        obj->unkD80[0] = 0.0f;
        obj->unkD80[1] = 0.0f;
        obj->unkD80[2] = 0.0f;
        obj->unkD8E = 0;
#endif
        func_005A5FC0(obj);
        obj->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(obj);
    } else if (D_00306590.unk18 == 0) {
        func_005A5FC0(obj);
        if (obj->unkD94[0] != 0.0f || obj->unkD94[1] != 0.0f || obj->unkD94[2] != 0.0f || obj->unkDA0 != 0) {
            *(Vec3w *)obj->unk38 = *(Vec3w *)obj->unkD94;
            obj->unk92 = obj->unkDA0;
        }
#ifdef VERSION_F2
        obj->unkD90 = 0;
        obj->unkD80[0] = 0.0f;
        obj->unkD80[1] = 0.0f;
        obj->unkD80[2] = 0.0f;
        obj->unkD8E = 0;
#endif
    }
    obj->unkBA4 |= 2;
    obj->unkBA4 &= ~0xC000;
    obj->unkCEC = 0;
    obj->unkCF0 = 0;
    obj->unkCE8 = -1;
}

/* Sets the actor's health class (0 to 3) from its flags and its health percentage; returns 0. */
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj) {
    u8 i;
    f32 r;

    if (obj->type > 1) {
        return 0;
    }
    if (obj->unkBA0 & 8) {
        obj->unkB9B = 3;
        return 0;
    }
    if (obj->unkBA0 & 2) {
        obj->unkB9B = 2;
        return 0;
    }
    r = 100.0f * obj->unk544 / obj->unk546;
    for (i = 0; i < 2; i++) {
        if (!(r < D_006E6EE0[i])) {
            obj->unkB9B = i;
            return 0;
        }
    }
    obj->unkB9B = 2;
    return 0;
}
