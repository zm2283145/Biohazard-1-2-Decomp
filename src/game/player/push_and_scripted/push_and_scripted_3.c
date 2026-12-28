/* BOTH GAMES | game > player > push and scripted > push_and_scripted_3.c */
/* GAME.BIN: character action-state handlers (standing, tilting and door-alignment states). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "thing.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

extern u8 D_006DC480[];
extern u8 D_006DC488[];
extern u8 D_006DC490[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

#ifndef VERSION_F2
u8 D_006DC4E0[16] = {
    0x20, 0, 0, 0, 0x2C, 1, 0x2C, 1, 0x20, 0, 0, 0, 0x2D, 1, 0x2D, 1,
};

u8 D_006DC4F0[16] = {
    0x20, 0, 0, 0, 0x2E, 1, 0x2E, 1, 8, 0, 6, 0, 9, 0, 7, 0,
};
#endif

#ifndef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifndef VERSION_F2
CategoryMot12F1 D_006DC5C0[28] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 253, 253 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 254, 254 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 350, 350 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 351, 351 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 105, 105 },
};
#endif

/* Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up.
   Both games; File 2 moved one status bit and sets unk31[1] only in steps 0 to 2.
   Both games. */
void Char_StepTilt(DrawObjFull *o) {
    o->flags &= ~0x100;
#ifndef VERSION_F2
    o->unk31[1] = 0xFF;   /* File 2 sets it in steps 0 to 2 instead */
#endif
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
#ifdef VERSION_F2
        o->unk31[1] = 0xFF;
#endif
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
#ifdef VERSION_F2
        o->unk31[1] = 0xFF;
#endif
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC480, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        break;
    case 2:
#ifdef VERSION_F2
        if (o->unk1E4 < 30.0f) {
            o->unk31[1] = 0xFF;
        }
#endif
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 32.0f, 1.0f)) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->tilt = 0.0f;
            o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++;
        o->status |= VER(0x20000000, 0x800);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC488, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->status |= VER(0x20000000, 0x800);
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        o->status |= VER(0x20000000, 0x800);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC490, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? 20.0f : 40.0f));
        break;
    case 5:
        o->status |= VER(0x20000000, 0x800);
        o->unk31[1] = 0;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->status |= VER(0x20000000, 0x800);
        o->unk31[1] = 0;
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

extern u8 D_006DC4E0[];
extern u8 D_006DC4E8[];
extern u8 D_006DC4F0[];

typedef struct {
    u8 pad00[0x1E8];
    f32 motionLength; /* 0x1E8: frames of the current motion */
} MotionLengthView;

/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion.
   File 2 can start the turn later in (frame 12 when act[3] is set) and blends the end only for our own player.
   Both games. */
void Char_StepTiltTurn(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
#ifdef VERSION_F2
        Char_StartMotionRef(o, D_006DC4E0, o->act[3] ? 12.0f : 0.0f, 10.0f); /* File 2 can start later in */
#else
        Char_StartMotionRef(o, D_006DC4E0, 0.0f, 10.0f);
#endif
        activate_actor_animation_track_banks(o);
        o->unk548 |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < v->motionLength / 2.0f)) {
            o->unk31[1] = 0xFF;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4E8, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unk31[1] = 0xFF;
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->unk31[1] = 0xFF;
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_animation_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends only for our own player */
        Char_StartMotionRef(o, D_006DC4F0, 0.0f, o->kind == gGamePlayerNo[0] ? 10.0f : 0.0f);
#else
        Char_StartMotionRef(o, D_006DC4F0, 0.0f, 10.0f);
#endif
        activate_actor_animation_track_banks(o);
        o->unk31[1] = gOptions.halfRate ? 0xF : 0x1E;
        o->unk548 |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}
#ifndef VERSION_F2   /* File 2's copy is in SLPM_656.92/game/m_more4.c */
extern u8 D_006DC188[];
s16 Char_GetTurnSpeed(DrawObjFull *o);
/* Steers the character left or right while it plays the turn-in-place motion.
   File 1 only. */
void steer_by_state_75_76(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x75:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x76:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        /* match: the float zero is shared with the motion calls below. */
        *(f32 *)&o->unk4E4[2] = 0.0f;
        if (o->motion != 0x2DE) {
            switch (o->act[1]) {
            case 0x75:
                Char_StartMotionRef(o, D_006DC188, 0.0f, 20.0f);
                break;
            case 0x76:
                Char_StartMotionRef(o, D_006DC188, 0.0f, 20.0f);
                break;
            }
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
#endif
s16 Char_GetTurnSpeed(DrawObjFull *o);

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
u8 D_006DC480[8] = {
    0x20, 0, 0, 0, 0x2C, 1, 0x2C, 1,
};

u8 D_006DC490[16] = {
    0x20, 0, 0, 0x28, 0x2D, 0x21, 0x2D, 0x81, 0x20, 0, 0, 0, 0x2E, 1, 0x2E, 1,
};

u8 D_006DC488[8] = {
    0x10, 0, 0, 0, 0x9B, 0, 0x9B, 0,
};
#else
u8 D_006DC480[16] = {
    0x20, 0, 0, 0, 0x2C, 1, 0x2C, 1, 0x10, 0, 0, 0, 0x9B, 0, 0x9B, 0,
};

u8 D_006DC490[16] = {
    32, 0, 0, 40, 45, 33, 45, 129, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
u8 D_006DC4E8[8] = {
    0x20, 0, 0, 0, 0x2D, 1, 0x2D, 1,
};
#endif

#ifdef VERSION_F2
/* match: this comes after the code. With its size known before it, the compiler reaches it through $gp, which the
   original does not. */
u8 D_006DC4E0[8] = {
    0x20, 0, 0, 0, 0x2C, 1, 0x2C, 1,
};
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
u8 D_006DC4F0[8] = {
    0x20, 0, 0, 0, 0x2E, 1, 0x2E, 1,
};
#endif
