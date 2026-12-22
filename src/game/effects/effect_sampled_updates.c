/* BOTH GAMES | game > effects > effect_sampled_updates.c */
/* Effects that wait out a delay and then sample their parts every frame, the spinning effect, and the one that drops
   effects on the floor under a character. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "effect_pool.h"

/* The member of a sampled effect that effect.h does not name yet: the scale of its parts. */
typedef struct {
    u8 pad0[0xCC];
    f32 childScale;         /* 0xCC */
} SampleView;

/* The members of an effect's part used to place it: position, angles and scale. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];             /* 0x24 */
    s16 rot[3];             /* 0x30 */
    u8 pad36[2];
    f32 scale[3];           /* 0x38 */
} ChildPlace;

/* An effect's partIds and parts as one table. */
typedef struct {
    s16 ids[16];
    ChildPlace *parts[16];
} EffectPartTab;

/* The member of a fading effect that effect.h does not name yet: the fade level at 0x214. */
typedef struct {
    u8 pad0[0x214];
    f32 fade;
} FadeEffectView;

/* The members of a spinning effect that effect.h does not name yet: its angles and spins, its velocity and
   acceleration, and its fade level. */
typedef struct {
    u8 pad0[0x90];
    s16 rot[3];
    u8 pad96[0x98 - 0x96];
    s16 spin[3];
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];
    f32 acc[3];
    u8 padD8[0x214 - 0xD8];
    f32 fade;
} SpinView;

void Effect_AdjustPartFade(Obj250L *e, f32 delta);
void Effect_PushPartTowardCamera(f32 range, Obj250L *e, void *part);
void build_render_work_matrix_from_short_angles_and_position_candidate(Obj250L *e);
u16 random_number(s32 n);
s32 Effect_Free(Obj250L *p);
f32 func_3400C0(s32 angle);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
void Effect_ReleaseParts(Obj250L *e);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
s32 Eff_SampleChildTrack(Obj250L *e, void *part, s32 id, s32 flags);

extern f32 D_00239CCC;
s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

#ifdef VERSION_F1
/* A delayed effect that samples the transform of each of its child parts every frame: waits out its delay, then runs
   until its timer ends, when it restarts, holds or releases itself by its completion mode.
   File 1 only. */
void Effect_UpdateStandard(Obj250L *e) {
    EffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                return;
            }
            e->visible = 1;
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
        case 1:
            e->timer1 -= 2;
            tab = (EffectPartTab *)e->partIds;
            if (e->timer1 < 0) {
                if (e->unk1FF == 2) {
                    e->act[1]++;
                } else {
                    e->act[0] = 0;
                    e->act[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            Effect_ReleaseParts(e);
                        }
                        Effect_Free(e);
                    } else {
                        e->timer1 = e->unk240;
                        e->timer2 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Effect_SamplePartPose(e, tab->parts[i], tab->ids[i]);
            }
            e->timer2 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that gives its second part a random roll (its third angle, in sixteenths of a turn) while it samples
   the parts every frame; at the end of its timer it restarts, holds or releases itself by its completion mode.
   File 1 only. */
void Effect_UpdateWithRandomPartRoll(Obj250L *e) {
    ChildPlace *part;
    EffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                return;
            }
            e->visible = 1;
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            e->unk9C = (random_number(1) & 0xF) << 12;
        case 1:
            e->timer1 -= 2;
            tab = (EffectPartTab *)e->partIds;
            if (e->timer1 < 0) {
                if (e->unk1FF == 2) {
                    e->act[1]++;
                } else {
                    e->act[0] = 0;
                    e->act[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            Effect_ReleaseParts(e);
                        }
                        Effect_Free(e);
                    } else {
                        e->timer1 = e->unk240;
                        e->timer2 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = tab->parts[i];
                if (Effect_SamplePartPose(e, part, tab->ids[i]) != 0) {
                    if (i == 1) {
                        part->rot[2] = e->unk9C;
                    }
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->timer2 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that scales all its parts by one random value and moves them 45 toward the camera while it samples
   them every frame; releases itself when its timer ends.
   File 1 only. */
void Effect_UpdateWithRandomScale(Obj250L *e) {
    SampleView *v = (SampleView *)e;
    ChildPlace *part;
    EffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                return;
            }
            e->visible = 1;
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            e->unk9C = (random_number(1) & 0xF) << 12;
            v->childScale = func_3400C0((s16)((random_number(1) & 0xF) << 12)) / 2.0f;
        case 1:
            e->timer1 -= 2;
            tab = (EffectPartTab *)e->partIds;
            if (e->timer1 < 0) {
                if (e->flags & 0x2000) {
                    Effect_ReleaseParts(e);
                }
                Effect_Free(e);
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = tab->parts[i];
                if (Effect_SamplePartPose(e, part, tab->ids[i]) != 0) {
                    part->scale[0] = part->scale[1] = part->scale[2] = v->childScale;
                    Effect_PushPartTowardCamera(45.0f, e, part);
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->timer2 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

#endif

/* A delayed effect that samples its child parts while it holds, then waits and fades the child scalars down before it
   releases itself.
   File 2 sets no flag when it starts and always lets its parts go at the end.
   Both games. */
void Effect_UpdateThenFadeOut(Obj250L *e) {
    FadeEffectView *v = (FadeEffectView *)e;
    EffectPartTab *tab;
    s32 i;

    switch (e->act[0]) {
    case 0:
        if (--e->timer0 >= 0) {
            break;
        }
        e->act[0]++;
        e->visible = 1;
#ifndef VERSION_F2
        e->flags |= 0x8000; /* File 2 sets no flag here */
#endif
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
#ifdef VERSION_F2
        e->pos = *(Vec3 *)e->ofs; /* File 2 copies it whole */
#else
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
#endif
        if (e->unk23E & 0x80) {
            e->unk92 = random_number(1);
            e->unk23E |= 2;
        }
    case 1:
        tab = (EffectPartTab *)e->partIds;
        if (e->timer1 < 0) {
            e->act[0] = 2;
            break;
        }
        for (i = 0; i < e->nparts; i++) {
            e->unkF4[i] = Eff_SampleChildTrack(e, tab->parts[i], tab->ids[i],
                e->unk23E);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
        break;
    case 2:
        if (--e->timer3 < 0) {
            e->act[0] = 3;
        }
        break;
    case 3:
        v->fade -= e->unkF0;
        if (v->fade < 0.0f) {
#ifdef VERSION_F2
            Effect_ReleaseParts(e); /* File 2 always lets its parts go */
#else
            if (e->flags & 0x2000) {
                Effect_ReleaseParts(e);
            }
#endif
            Effect_Free(e);
            break;
        }
        Effect_AdjustPartFade(e, -e->unkF0);
        break;
    }
}

/* A delayed effect that starts spinning in a random direction once its delay is over and moves under its acceleration,
   until it has faded out or run for too long.
   Both games. */
void Effect_UpdateTumblingFragment(Obj250L *e) {
    SpinView *v = (SpinView *)e;
    f32 m[16];

    if (e->act[0] == 0) {
        if (--e->timer0 < 0) {
            e->visible = 1;
            e->act[0] = 1;
            func_340310(0, random_number(1) & 0xFFFF, 0, m);
            flvecApplyMat33_2(v->vel, m);
            flvecApplyMat33_2(v->acc, m);
            v->rot[0] = v->spin[1] = random_number(1);
            v->rot[1] = v->spin[2] = random_number(1);
            v->rot[2] = v->spin[0] = random_number(1);
            build_render_work_matrix_from_short_angles_and_position_candidate(e);
            return;
        }
        e->visible = 0;
        return;
    }
    v->rot[0] += v->spin[0];
    v->rot[1] += v->spin[1];
    v->rot[2] += v->spin[2];
    e->pos.x += v->vel[0];
    e->pos.y += v->vel[1];
    e->pos.z += v->vel[2];
    v->vel[0] += v->acc[0];
    v->vel[1] += v->acc[1];
    v->vel[2] += v->acc[2];
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    if (--e->timer3 < 0) {
        v->fade -= e->unkF0;
        if (v->fade < 0.0f || e->timer3 < -1000) {
#ifndef VERSION_F2
            Effect_ReleaseParts(e);
#endif
            Effect_Free(e);
        }
    }
}

#ifdef VERSION_F1
/* While its owner has status bit 2 set, drops a short-lived effect on the floor under the owner every 30 to 37
   frames and plays a sound, if the owner is in the current room and its action allows it; releases itself when the
   owner or the status is gone.
   File 1 only. */
void Effect_SpawnUnderOwnerPeriodically(Obj250L *e) {
    DrawObjFull *owner = e->target;
    Obj250L *child;
    f32 pos[3];
    s32 frames;

    if (owner != NULL && (owner->status & 2)) {
        if ((admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(owner) & 0xFF) &&
            owner->room == gOptions.room) {
            frames = e->timer0 - 1;
            e->timer0 = frames;
            if ((s16)frames < 0) {
                pos[0] = owner->pos[0];
                pos[2] = owner->pos[2];
                pos[1] = 5.0f + owner->floorY;
                child = Effect_Spawn(
                    NULL, pos, 0xFFFF, 7, -1, 0x1A193, Effect_UpdateThenFadeOut);
                if (child != NULL) {
                    child->timer3 = 0x5A;
                    child->unkF0 = D_00239CCC;
                }
                e->timer0 = (random_number(1) & 7) + 0x1E;
                request_class0_actor_sound(owner, 0x16);
            }
        }
    } else {
        Effect_ReleaseParts(e);
        Effect_Free(e);
    }
}
#endif
