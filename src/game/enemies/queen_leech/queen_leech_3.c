/* BOTH GAMES | game > enemies > queen leech > queen_leech_3.c */
/* Queen leech (type 19). */

#include "common.h"
#include "thing.h"
#include "ver.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_0068DF20(Thing *t, s32 motion, s32 set, s32 c, f32 d);
void func_0068DF90(Thing *t, s32 mode);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;

extern Speed12 D_006F4DC0[];

/* The slide of an actor to a saved pose: where it ends, the step of each of its 20 frames and what to go back to. */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    Vec3 savedPos;  /* 0xCA4 */
    f32 step[3];    /* 0xCB0 */
    s16 count;      /* 0xCBC */
    s16 savedYaw;   /* 0xCBE */
    s16 yawStep;    /* 0xCC0 */
    u8 savedAct[4]; /* 0xCC2 */
    s16 savedC;     /* 0xCC6 */
    s16 savedE;     /* 0xCC8 */
    u8 alt;         /* 0xCCA */
} SlideView;

void activate_actor_animation_track_banks(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);

/* Reacts to a hit with motion 0xD, followed by motion 2 when its value at 0xC2E has reached 1000. */
void func_0068D900(Thing *t) {
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        func_0068DF20(t, 0xD, 0xA, 0, 0.0f);
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->unkC2E >= 0x3E8) {
                t->act[2]++;
                func_0068DF20(t, 2, 0xA, 0, 0.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            } else {
                func_0068DF90(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_0068DF90(t, 0);
        }
        break;
    }
}

/* Slides the actor to its saved position and heading in 20 frames while it plays motion 5 or 6 (by byte 0xCCA), then
   goes back to its saved action. */
void interpolate_twenty_actor_steps(Thing *t) {
    SlideView *p = (SlideView *)t;

    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        p->count = 0x14;
        p->step[0] /= (f32)p->count;
        p->step[1] /= (f32)p->count;
        p->step[2] /= (f32)p->count;
        p->yawStep /= p->count;
        if (p->alt != 0) {
            func_0068DF20(t, 6, 0xA, 0, 0.0f);
            activate_actor_animation_track_banks(t);
        } else {
            func_0068DF20(t, 5, 0xA, 0, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, p->step, t->pos);
        t->rot[1] += p->yawStep;
        if (--p->count <= 0) {
            *(Vec3 *)t->pos = p->savedPos;
            t->rot[1] = p->savedYaw;
            t->act[0] = p->savedAct[0];
            t->act[1] = p->savedAct[1];
            t->act[2] = p->savedAct[2];
            t->act[3] = p->savedAct[3];
            FIELD(t, s16, 0xC) = p->savedC;
            t->unkE = p->savedE;
        }
        break;
    }
}
