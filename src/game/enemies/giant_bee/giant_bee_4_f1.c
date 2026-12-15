/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_4_f1.c */
/* GAME.BIN (File 1 only): actor ticks from 0x66E160 to 0x6C2B40. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern f32 D_00239E18;
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
s32 test_entity_reference_descriptor_resolves_to_object_candidate(Thing *t);
s32 trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(Thing *t, Vec3 *a, Vec3 *b, s32 c, f32 d);
void ensure_actor_6c_motion_without_blend(Thing *t, s32 m, f32 d);
void select_actor_6c_primary_one_variant_default_four_or_e_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
extern Vec3 D_006FC240;

/* Class 6C ground-strike sequence (act[2] 0 to 4): rises and turns toward its target, launches along its heading, then
   turns around when the last motion ends. */
void func_00695660(Thing *t) {
    Vec3 hit;
    Vec3 normal;
    Vec3 v;
    void *tg = t->target;
    t->unkBA3 = 3;
    t->unkBA5 = 1;
    if (tg != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->unkE = 0xF;
            t->unkD0 = 2.0f;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 8, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            t->pos[1] += t->unkD0;
            t->rot[1] += S16_ClampAbs(t->unkBD8, 0x800);
            if (--t->unkE <= 0) {
                t->act[2]++;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xB, 0.0f);
                activate_actor_animation_track_banks(t);
            }
            break;
        case 2:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            if (!(t->layers[0].unk0 < 24.0f)) {
                t->act[2]++;
                v = D_006FC240;
                flvecRotY(&v.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
                *(Vec3 *)&t->unkCC = v;
                t->unkE = 0xA;
                t->parts[33] &= 0xFE;
                attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6D, 1);
            }
            break;
        case 3:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            func_003404F0((Vec3 *)t->pos, (Vec3 *)t->pos, (Vec3 *)&t->unkCC);
            if (t->unk174 != 0xFF) {
                if (!(t->unk170 < t->pos[1])) {
                    t->pos[1] = t->unk170;
                }
            }
            if (test_entity_reference_descriptor_resolves_to_object_candidate(t)) {
                t->act[2]++;
                t->parts[33] |= 1;
                request_spatial_actor_sound_bank12(t, 8, 0);
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xC, 0.0f);
            } else if (--t->unkE <= 0 ||
                    trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(t, &hit, &normal, 0, 50.0f)) {
                t->act[2]++;
                t->parts[33] |= 1;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xC, 0.0f);
            }
            break;
        case 4:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                t->rot[1] += (s16)0x8000;
                ensure_actor_6c_motion_without_blend(t, 2, 48.0f);
                select_actor_6c_primary_one_variant_default_four_or_e_candidate(t);
            }
            break;
        }
    }
}
