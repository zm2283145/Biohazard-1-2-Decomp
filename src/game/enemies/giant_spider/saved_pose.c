/* BOTH GAMES | game > enemies > giant spider > saved_pose.c */
/* Check the saved pose for the giant spider's slide. */
#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "vu0.h"

/* On the floor, save the distance vector and turn for slides in action 1.
   File 2 also rejects slides of ten units or less.
   Both games. */
s32 GiantSpider_CheckSavedPose(Thing *t) {
    s32 ok = 0;
    f32 len;

    if (t->posture == 0 && t->slideBlock == 0 && t->slideAct[0] == 1) {
        switch (t->slideAct[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            Vec3_Sub(t->slideStep, t->slideEnd, t->pos);
            len = flvecCalcLength(t->slideStep);
            t->slideTurn = t->slideHeading - t->rot[1];
#ifdef VERSION_F2
            if (len <= 10.0f || !(len < 500.0f))
#else
            if (!(len < 500.0f))
#endif
                return 0;
            ok = 1;
            break;
        }
    }
    return ok;
}
