/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_2.c */
/* Gamma hunter (type 23). */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* The gamma hunter's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x188];
    u8 unk188;               /* 0x188: not 0: it moves in another way, with motions of its own */
} GammaHunter;

extern u8 gFrameStep; /* frames per game frame */

void activate_actor_animation_track_banks(Thing *t);
void GammaHunter_ChooseAction(Thing *t);
void GammaHunter_StartMoving(Thing *t);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

#ifdef VERSION_F1
/* Action 1, step 2: turns on the spot to one side, with the motion for that side and way of moving, until its wait ends
   (then it idles) or it finds a target.
   File 1 only. */
void GammaHunter_TurnInPlaceStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (((GammaHunter *)t)->unk188 != 0) {
            if (t->act[3] != 0) {
                t->unk9A = gFrameStep * -0xB6;
                GammaHunter_PlayMotion(t, 9, 0.0f);
            } else {
                t->unk9A = gFrameStep * 0xB6;
                GammaHunter_PlayMotion(t, 0xA, 0.0f);
            }
        } else if (t->act[3] != 0) {
            t->unk9A = gFrameStep * -0xA3;
            GammaHunter_PlayMotion(t, 7, 0.0f);
        } else {
            t->unk9A = gFrameStep * 0xA3;
            GammaHunter_PlayMotion(t, 8, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            GammaHunter_StartMoving(t);
        } else if (Thing_PickTarget(t, 250) != 0) {
            GammaHunter_ChooseAction(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
#endif


/* Its motion's last frame and its fall speed, as the jump step reads them. */
typedef struct {
    u8 pad0[0x1EC];
    f32 endFrame;       /* 0x1EC: its motion's last frame */
    u8 pad1F0[VER(0xD08, 0xD20) - VER(0x1F0, 0x1F0)];
    f32 fallSpeed;      /* 0xD08 (File 2: 0xD20) */
} GammaJumpView;

extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_00239D4C;
/* (0, 100, 78), defined in motion_data.c: the point ahead it tests for water. */
extern Vec3 D_006D6300 __attribute__((aligned(8)));
#ifdef VERSION_F2
#define D_00239E18 kTwoPi /* File 2 names it */
#define Thing_TakeCandidateTarget func_0057E600 /* File 2's own */
#endif
extern f32 D_00239E18;
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void flvecRotY(void *lpvec, f32 y);

/* Action 1, steps 6 and 7 (File 2: one of them): leaps. It crouches (motion 0xB, faster in scenario 0x29 room 8; File 2: scenario 0x1B room 0xB),
   springs (motion 0xC) and falls ever faster once the motion has played, landing on its floor, or 135 below the
   water's surface when it swims (motion 0xE; 0xD on land). On land it goes to step 5 when water lies ahead of where
   it landed, deeper than its floor. Then it picks its next action.
   Both games. */
void GammaHunter_LeapStep(Thing *t) {
    GammaJumpView *v = (GammaJumpView *)t;
    f32 floor;
    u8 kind;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC40 = 1.0f;
        GammaHunter_PlayMotion(t, 0xB, 0.0f);
        if (t->inWater) {
            if (gOptionsScenario[0] == VER(0x29, 0x1B) && gOptionsRoom[0] == VER(8, 0xB)) {
                t->unkC37 = t->act[3] + 4;
                t->unkC40 = D_00239D4C;
            } else {
                t->unkC37 = t->act[3] + 2;
            }
        } else {
            t->unkC37 = t->act[3];
        }
        t->collMask2 = VER(0x848, 0x48);
        t->timer2 = 0;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, t->unkC40) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0xC, 0.0f);
        activate_actor_animation_track_banks(t);
        t->accel[1] = gFrameStep;
        v->fallSpeed = 0.0f;
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, t->unkC40);
        if (t->layers[0].frame == v->endFrame) {
            t->collMask2 = 0;
        }
        if (!(t->layers[0].frame <= v->endFrame)) {
            kind = t->floorKind;
            floor = t->floorY;
            if (t->inWater) {
                f32 w = t->waterY - 135.0f;

                if (kind == 0xFF) {
                    floor = w;
                } else {
                    floor = floor < w ? w : floor;
                }
            }
            v->fallSpeed -= t->accel[1];
            t->pos[1] += v->fallSpeed;
            if (!(floor < t->pos[1] + t->rootMove[1])) {
                t->act[2] = 4;
                t->pos[1] = floor;
                if (t->inWater) {
                    GammaHunter_PlayMotion(t, 0xE, 0.0f);
                } else {
                    GammaHunter_PlayMotion(t, 0xD, 0.0f);
                }
                if (!t->inWater) {
                    Vec3 p = D_006D6300;
                    f32 h;

                    flvecRotY(&p, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
                    func_3404F0(&p.x, &p.x, t->pos);
                    h = Coll_GetFloorHeight(&p.x, &kind, 0x81);
                    if (kind == 0x81 && !(floor <= h)) {
                        t->act[2] = 5;
                    }
                }
            }
        } else if (!t->inWater && t->pos[1] < t->floorY) {
            t->noFloor = 0;
        }
        break;
    case 4:
        if (!t->inWater) {
            t->noFloor = 0;
        }
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    case 5:
        if (!t->inWater) {
            t->noFloor = 0;
        }
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        t->rootMove[2] = 0.0f;
        t->rootMove[0] = 0.0f;
        break;
    }
}


/* Its move each frame while it springs back into the water (0xD04), as the ambush step reads it. */
typedef struct {
    u8 pad0[0x115];
    u8 bits;            /* 0x115: bit 0 */
    u8 pad116[VER(0xB1E, 0xB36) - VER(0x116, 0x116)];
    u8 canGrab;         /* 0xB1E (File 2: 0xB36) */
    u8 padB1F[0xD04 - 0xB1F];
    f32 step[3];        /* 0xD04 */
} GammaAmbushView;

typedef struct {
    f32 v[2];
} GammaReach __attribute__((aligned(8)));

/* How many frames past 16 its lunge hits, at full and half rate. */
extern GammaReach D_0023A838;
extern u8 gOptionsHalfRate[];
/* Where it springs back to, ahead of it (defined in motion_data.c). */
extern Vec3 D_006D6310 __attribute__((aligned(8)));
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);
s16 func_346C50(f32 *from, f32 *to);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
s32 Thing_TakeCandidateTarget(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);


/* Action 2, step 1: lunges out of the water at its target. When something lies between them it comes up 50 units
   off that surface, 170 below the floor above the target, facing that surface, and lunges (motion 0x11), hitting with
   bank 0x4E from frame 16 for a few frames more (D_0023A838, by gOptionsHalfRate) and grabbing a target it can take
   (action 2, step 2). Then it springs back down under the water over 16 game frames (motion 0x12) and goes back to
   action 1, step 3; with nothing in the way it goes straight back.
   File 2 hits with bank 0x4F and also sets status bit 0x2000 when it grabs.
   Both games. */
void GammaHunter_LungeFromWaterStep(Thing *t) {
    GammaAmbushView *v = (GammaAmbushView *)t;
    GammaReach reach = D_0023A838;
    Thing *target;
    s32 type;
    u8 kind;
    Vec3 hit;
    Vec3 normal;

    target = t->target;
    if (target == NULL) {
        return;
    }
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                t->pos, target->pos, &hit.x, &normal.x, -1, 0, &type)) {
            Vec3 zero = {0};
            Vec3 at;
            f32 h;

            at = *(Vec3 *)target->pos;
            at.y += 200.0f;
            h = Coll_GetFloorHeight(&at.x, &kind, 0xFF);
            t->pos[0] = hit.x + 50.0f * normal.x;
            t->pos[2] = hit.z + 50.0f * normal.z;
            t->pos[1] = h - 170.0f;
            t->rot[1] = func_346C50(&normal.x, &zero.x);
        } else {
            GammaHunter_StartAction(t, 1, 3);
        }
        v->canGrab = 0;
        GammaHunter_PlayMotion(t, 0x11, 0.0f);
        break;
    case 1:
        t->moveFlags |= 5;
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            break;
        }
        if (!(t->layers[0].frame < 16.0f) && t->layers[0].frame < 16.0f + reach.v[gOptionsHalfRate[0]]) {
            v->bits &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, VER(0x4E, 0x4F), 1);
            break;
        }
        if (v->canGrab == 1 && Thing_TakeCandidateTarget(t)) {
#ifdef VERSION_F2
            t->unkC94 |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
            GammaHunter_StartAction(t, 2, 2);
        }
        break;
    case 2: {
        Vec3 d;

        t->act[2]++;
        t->timer1 = 16 / gFrameStep;
        d = D_006D6310;
        flvecRotY(&d, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        v->step[0] = d.x / t->timer1;
        v->step[2] = d.z / t->timer1;
        v->step[1] = (t->waterY - 135.0f - t->pos[1]) / t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    }
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        if (--t->timer1 > 0) {
            func_3404F0(t->pos, t->pos, v->step);
        }
        break;
    }
}

