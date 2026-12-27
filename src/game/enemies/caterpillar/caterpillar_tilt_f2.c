// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_tilt_f2.c */
#include "common.h"
/* The caterpillar (enemy type 10): tilting and bending its body to the floor. */

#ifdef VERSION_F2
#include "caterpillar_tilt_f2.h"

/* Tilts and bends the caterpillar's body to match the floor slope ahead and behind it.
   File 2 only. */
void Caterpillar_TiltToFloor(Thing *t, s32 back, s16 most, f32 ahead, f32 behind) {
    BendState *s = (BendState *)t;
    Vec3 near;
    s16 ang[3];
    Vec3 offset;
    f32 reach;
    f32 step;
    s16 floor;
    u8 kindHere;
    u8 kindNear;
    u8 kindFar;

    floor = (s32)t->floorY;
    reach = behind;
    if (back != 0) {
        reach = ahead;
    }
    D_00766768 = *(Vec3 *)t->pos;
    D_00766768.y += 100.0f;
    Char_FindFloor((Actor *)t, (f32 *)&D_00766768, 1);
    kindHere = t->floorKind;
    if (t->motionTracks[0].motion == D_0073C59C[0] || t->motionTracks[0].motion == D_0073C5A2[0]) {
        s->pitch = 0;
        s->bendA = 0;
        s->bendB = 0;
        s->slope = 0;
        return;
    }
    switch (s->slope) {
    case -1:
        if (kindHere == 1) {
            ahead = D_0073C938[0];
        } else {
            ahead = D_0073C93C[0];
        }
        break;
    default:
        ahead = D_0073C940[0];
        break;
    }
    FIND_FLOOR_AT(D_00766788, ahead, kindNear);
    FIND_FLOOR_AT(D_00766778, reach, kindFar);
    if (kindNear != 1 && kindFar != 1 && kindHere != 1) {
        s->slope = 0;
    } else {
        if (D_00766788.y < D_00766778.y) {
            s->slope = -1;
        } else {
            s->slope = 1;
        }
        if (back != 0) {
            if (s->slope == -1) {
                s->slope = 1;
            } else {
                s->slope = -1;
            }
        }
    }
    step = D_00766788.y - D_00766768.y;
    if (step < 0.0f) {
        step *= -1.0f;
    }
    ang[0] = 0;
    if (s->slope == -1) {
        D_00766768 = *(Vec3 *)t->pos;
        near = D_00766788;
        if (kindNear == 1 || kindHere == 1 || step >= 5.0f) {
            Geom_PitchAndHeadingTo(ang, (f32 *)&near, (f32 *)&D_00766768);
        }
    } else {
        D_00766768 = *(Vec3 *)t->pos;
        near = D_00766788;
        if (kindNear == 1 || kindHere == 1 || step >= 5.0f) {
            Geom_PitchAndHeadingTo(ang, (f32 *)&near, (f32 *)&D_00766768);
        }
    }
    s->turnStep += (s16)(most / 15);
    if (s->turnStep > most) {
        s->turnStep = most;
    }
    if (ang[0] < 0) {
        s->pitch -= s->turnStep;
        if (s->pitch < ang[0]) {
            s->pitch = ang[0];
        }
    } else if (ang[0] > 0) {
        s->pitch += s->turnStep;
        if (s->pitch > ang[0]) {
            s->pitch = ang[0];
        }
    } else {
        s->pitch = 0;
    }
    s->unkD56 = 0;
    switch (t->motionTracks[0].motion) {
    case 0x131:
        switch (s->slope) {
        case 1:
            if (*(f32 *)t->motionTracks >= 130.0f) {
                BEND_UP(s->bendA, 0x1000, 30);
                BEND_UP(s->bendB, 0x2000, 30);
            }
            break;
        case -1:
            if (*(f32 *)t->motionTracks >= 130.0f) {
                if (s->bendA > 0xFC00) {
                    s->bendA -= (s16)(0xFC00 / (30 / gFrameStep));
                }
                if (s->bendA < 0xFC00) {
                    s->bendA = -0x400;
                }
                BEND_UP(s->bendB, 0x3000, 30);
            }
            break;
        default:
            s->bendA = 0;
            s->bendB = 0;
            break;
        }
        break;
    case 0x12D:
        switch (s->slope) {
        case 1:
            s->bendA = 0x1000;
            s->bendB = 0x2000;
            break;
        case -1:
            s->bendA = -0x400;
            s->bendB = 0x3000;
            break;
        default:
            s->bendA = 0;
            s->bendB = 0;
            break;
        }
        break;
    case 0x12E:
        switch (s->slope) {
        case 1:
            if (*(f32 *)t->motionTracks >= 46.0f) {
                BEND_BACK(s->bendA, 0x1000, 80);
                BEND_BACK(s->bendB, 0x2000, 80);
            }
            break;
        case -1:
            if (*(f32 *)t->motionTracks >= 46.0f) {
                if (s->bendA < 0) {
                    s->bendA += (s16)(0xFC00 / (80 / gFrameStep));
                }
                if (s->bendA > 0) {
                    s->bendA = 0;
                }
                BEND_BACK(s->bendB, 0x3000, 80);
            }
            break;
        default:
            s->bendA = 0;
            s->bendB = 0;
            break;
        }
        break;
    default:
        s->bendA = 0;
        s->bendB = 0;
        break;
    }
    t->floorY = floor;
}

#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

/* Local Z offsets rotated by Thing_RotateVector when checking the floor. */
f32 D_0073C938[1] = {
    100.0f,
};

f32 D_0073C93C[1] = {
    100.0f,
};

f32 D_0073C940[1] = {
    100.0f,
};
