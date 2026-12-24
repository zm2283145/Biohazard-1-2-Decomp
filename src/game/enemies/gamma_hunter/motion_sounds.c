/* BOTH GAMES | game > enemies > gamma hunter > motion_sounds.c */
/* The Gamma Hunter's sounds: which ones each of its motions plays, and on which frame. */

#include "gamma_hunter_motion_sounds.h"


/* Plays the sounds of the motion the Gamma Hunter is in as their frames pass. Its steps, falls and cries have another
   sound in water; three motions pick at random whether, or when, it calls. In File 2 three of the falls also start an
   effect.
   Both games. */
void GammaHunter_PlayMotionEvents(Thing *t, f32 speed) {
    FloorSounds step = VER_LABEL(D_0023AB78, D_249B68);
    FloorSounds stepB = VER_LABEL(D_0023AB80, D_249B70);
    FloorSounds stepC = VER_LABEL(D_0023AB88, D_249B78);
    FloorSounds fall = VER_LABEL(D_0023AB90, D_249B80);
    FloorSounds cry = VER_LABEL(D_0023AB98, D_249B88);
    s32 inWater = t->underfoot == 0x81;
    s32 sound;
    u16 pick;

    switch (t->motionTracks[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(32, t, 30, 0, speed);
        Enemy_PlaySoundAtFrame(110, t, 30, 0, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(48, t, 30, 0, speed);
        break;
    case 0x96:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(28, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(84, t, sound, 0, speed);
        break;
    case 0x97:
        sound = stepB.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(18, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(42, t, sound, 0, speed);
        break;
    case 0x98:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(18, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(72, t, sound, 0, speed);
        break;
    case 0x99:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(30, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(60, t, sound, 0, speed);
        break;
    case 0x9A:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(24, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(56, t, sound, 0, speed);
        break;
    case 0x9B:
    case 0x9C:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(22, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(42, t, sound, 0, speed);
        break;
    case 0x9E:
        Enemy_PlaySoundAtFrame(0, t, cry.id[(s8)inWater], 0, speed);
        if (inWater != 0) {
            Enemy_PlaySoundAtFrame(8, t, 17, 0, speed);
        }
        break;
    case 0x9F:
        Enemy_PlaySoundAtFrame(2, t, stepC.id[(s8)inWater], 0, speed);
        break;
    case 0xA2:
        Enemy_PlaySoundAtFrame(48, t, 25, 0, speed);
        Enemy_PlaySoundAtFrame(150, t, 25, 0, speed);
        break;
    case 0xA3:
        Enemy_PlaySoundAtFrame(0, t, 17, 0, speed);
        break;
    case 0xA4:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(48, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(122, t, sound, 0, speed);
        break;
    case 0xA5:
    case 0xA6:
        Enemy_PlaySoundAtFrame(20, t, 25, 0, speed);
        Enemy_PlaySoundAtFrame(40, t, 25, 0, speed);
        break;
    case 0xFA:
        if (inWater != 0) {
            Enemy_PlaySoundAtFrame(30, t, 17, 0, speed);
        }
        Enemy_PlaySoundAtFrame(50, t, 10, 0, speed);
        Enemy_PlaySoundAtFrame(54, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(60, t, 10, 0, speed);
        Enemy_PlaySoundAtFrame(94, t, 17, 0, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(14, t, 10, 0, speed);
        break;
    case 0x131:
        sound = fall.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(62, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(84, t, sound, 0, speed);
#ifdef VERSION_F2
        Actor_StartBoneEffectOnFrame(62, (ActorD *)t, speed);
#endif
        break;
    case 0x132:
        sound = fall.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(54, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(82, t, sound, 0, speed);
#ifdef VERSION_F2
        Actor_StartBoneEffectOnFrame(54, (ActorD *)t, speed);
#endif
        break;
    case 0x133:
    case 0x134:
        if (random_number(1) % 3 == 0) {
            Enemy_PlaySoundAtFrame(6, t, 29, 0, speed);
        }
        break;
    case 0x138:
    case 0x139:
        Enemy_PlaySoundAtFrame(32, t, fall.id[(s8)inWater], 0, speed);
        break;
    case 0x13A:
        pick = random_number(1) % 3;
        if (pick == 0) {
            Enemy_PlaySoundAtFrame(50, t, 29, 0, speed);
        }
        if (pick == 1) {
            Enemy_PlaySoundAtFrame(100, t, 29, 0, speed);
        }
        if (pick == 2) {
            Enemy_PlaySoundAtFrame(180, t, 29, 0, speed);
        }
        break;
    case 0x13B:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 25, 0, speed);
        Enemy_PlaySoundAtFrame(16, t, 25, 0, speed);
        Enemy_PlaySoundAtFrame(30, t, 25, 0, speed);
        Enemy_PlaySoundAtFrame(46, t, 25, 0, speed);
        break;
    case 0x13C:
        Enemy_PlaySoundAtFrame(30, t, 17, 0, speed);
        break;
    case 0x13D:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(16, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(30, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(46, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(168, t, 4, 0, speed);
        break;
    case 0x13E:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(102, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(128, t, sound, 0, speed);
        break;
    case 0x13F:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(16, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(30, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(46, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(170, t, 4, 0, speed);
        break;
    case 0x140:
        sound = step.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(92, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(122, t, sound, 0, speed);
        break;
    case 0x143:
        sound = fall.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(4, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(20, t, sound, 0, speed);
#ifdef VERSION_F2
        Actor_StartBoneEffectOnFrame(4, (ActorD *)t, speed);
#endif
        break;
    case 0x15E:
        sound = fall.id[(s8)inWater];
        Enemy_PlaySoundAtFrame(10, t, sound, 0, speed);
        Enemy_PlaySoundAtFrame(46, t, sound, 0, speed);
        break;
    case 0x161:
        Enemy_PlaySoundAtFrame(52, t, fall.id[(s8)inWater], 0, speed);
        break;
    case 0x162:
    case 0x165:
        Enemy_PlaySoundAtFrame(60, t, 27, 0, speed);
        Enemy_PlaySoundAtFrame(74, t, 27, 0, speed);
        Enemy_PlaySoundAtFrame(74, t, 27, 0, speed);
        Enemy_PlaySoundAtFrame(74, t, 27, 0, speed);
        break;
    case 0x163:
    case 0x166:
        Enemy_PlaySoundAtFrame(46, t, 28, 0, speed);
        Enemy_PlaySoundAtFrame(68, t, 28, 0, speed);
        Enemy_PlaySoundAtFrame(104, t, 28, 0, speed);
        Enemy_PlaySoundAtFrame(200, t, 28, 0, speed);
        break;
    case 0x164:
        Enemy_PlaySoundAtFrame(40, t, fall.id[(s8)inWater], 0, speed);
        break;
    }
}
