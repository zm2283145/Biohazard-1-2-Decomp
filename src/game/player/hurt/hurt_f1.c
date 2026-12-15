/* FILE 1 ONLY | game > player > hurt > hurt_f1.c */
/* GAME.BIN (File 1): character action states written from their assembly. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "thing.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_KnockDown(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_random_actor_sound_variant(DrawObjFull *o);
void save_actor_height_in_four_slot_bookmark_candidate(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
void request_actor_surface_sound(DrawObjFull *o, s32 a);
void spawn_actor_surface_height_effects_by_mode_candidate(DrawObjFull *o, s32 a);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

/* The model's root part, whose offset the sinking sequence moves. */
typedef struct {
    u8 pad0[0x70];
    f32 offset[3];          /* 0x70 */
} ModelRoot;

extern Vec3 D_006D6F00;
extern u8 D_006DC208[];
extern u8 D_006DC210[];

/* Runs a character's drop onto a surface: it looks at the floor under it to choose a fall, a landing or a sinking
   motion, plays it, and ends with the character knocked down. */
#ifdef NON_MATCHING /* DELAY-SLOT, about 40 words off: the original fills every other delay slot of the case chain with the next case value and loads the vector copies and float constants in a different order; next: find what makes the chain fill (default placement and case order tried) */
void tick_secondary_three_surface_selected_fall_land_or_model_sink_sequence_candidate(DrawObjFull *o) {
    u8 floorKind = 0;
    Vec3 ahead;
    Vec3 below;
    ModelRoot *root;

    o->unk54A |= 0x1E;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->unk188 != 0) {
            ahead = D_006D6F00;
            flvecRotY(&ahead.x, D_00239D30 * (f32)(u16)o->unk92 / 65536.0f);
            ahead.x += o->unk38[0];
            ahead.y += o->unk38[1];
            ahead.z += o->unk38[2];
            Coll_GetFloorHeight(&ahead.x, &floorKind, 0x81);
            o->act[3] = floorKind != 0x81;
            o->act[2] = 0xA;
        } else {
            below.x = o->unk38[0];
            below.y = o->unk38[1];
            below.z = o->unk38[2];
            below.y -= 200.0f;
            Coll_GetFloorHeight(&below.x, &floorKind, 0xFF);
            if (floorKind != 0xFF) {
                o->act[2] = 0x14;
            } else {
                o->act[2] = 0x1E;
            }
        }
        request_random_actor_sound_variant(o);
        save_actor_height_in_four_slot_bookmark_candidate(o);
        or_primary_animation_track_flags_82(o);
        switch (o->act[2]) {
        case 0x1E:
            Char_StartMotionRef(o, D_006DC208, 0.0f, 0.0f);
            request_class0_actor_sound(o, 5);
            break;
        case 0x14:
            Char_StartMotionRef(o, D_006DC210, 0.0f, 0.0f);
            break;
        case 0xA:
            Char_StartMotionRef(o, D_006DC208, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        return;
    case 0xA:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        if (o->act[3] != 0) {
            o->unk4E4[0] = 0;
        }
        return;
    case 0xB:
        o->act[2]++;
        o->unk4E4[0] = 0;
        *(f32 *)&o->unk4E4[1] = -18.0f / (f32)(D_00306590.unkC ? 1 : 2);
        o->unk4E4[2] = 0;
        return;
    case 0xC:
        *(f32 *)&o->unk4E4[1] += -5.0f / (f32)(D_00306590.unkC ? 1 : 2);
        if (o->unk38[1] + *(f32 *)&o->unk4E4[1] <= o->unk184) {
            o->unk4E4[0] = 0;
            *(f32 *)&o->unk4E4[1] = 0.0f;
            o->unk4E4[2] = 0;
            o->unk38[1] = o->unk184;
            o->act[2]++;
            request_actor_surface_sound(o, 2);
        }
        return;
    case 0xD:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        spawn_actor_surface_height_effects_by_mode_candidate(o, 1);
        return;
    case 0xE:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        return;
    case 0xF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        return;
    case 0x14:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        return;
    case 0x15:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        o->unk54A &= ~2;
        return;
    case 0x16:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        o->unk54A &= ~2;
        return;
    case 0x17:
        Char_KnockDown(o);
        o->unk54A &= ~2;
        return;
    case 0x1E:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
            o->unkC = D_00306590.unkC ? 0x3C : 0x78;
            o->unkCC[0] = 0.0f;
            o->unkCC[1] = -8.0f / (f32)(D_00306590.unkC ? 1 : 2);
            o->unkCC[2] = 0.0f;
            root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->unkCC[0];
            root->offset[1] += o->unkCC[1];
            root->offset[2] += o->unkCC[2];
            o->unkCC[1] += -2.0f / (f32)(D_00306590.unkC ? 1 : 2);
        }
        return;
    case 0x1F:
        if (--o->unkC != 0) {
            root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->unkCC[0];
            root->offset[1] += o->unkCC[1];
            root->offset[2] += o->unkCC[2];
            o->unkCC[1] += -2.0f / (f32)(D_00306590.unkC ? 1 : 2);
            return;
        }
        o->unk4E4[0] = 0;
        *(f32 *)&o->unk4E4[1] = 0.0f;
        o->unk4E4[2] = 0;
        o->unkBA0 |= 0x120;
        o->unk544 = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkBA0 |= 0x1000;
        serialize_actor_state_message_candidate(o, 1);
        break;
    default:
        break;
    }
}
#endif
