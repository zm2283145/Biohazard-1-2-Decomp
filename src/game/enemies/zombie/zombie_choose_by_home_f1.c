/* FILE 1 ONLY | game > enemies > zombie > zombie_choose_by_home_f1.c */
/* Zombie (type 1), File 1 only: Zombie_ChooseStateByHomeDistance chooses between idling and going home by how far
   the zombie is from home. It is a NON_MATCHING draft. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#ifdef NON_MATCHING

/* Chooses the first state of an actor that walks inside a home circle (centre and radius from the room's home table):
   state 0x14 when it starts outside the circle, state 0 when inside. Same length; the order of the integer-to-float
   conversions and subtractions differs (FLOAT-ORDER, 8 words differ). */
typedef struct {
    s16 v;
    u8 pad[6];
} Rec8;
extern Rec8 D_006E5380[];
extern Rec8 D_006E5384[];
extern Rec8 D_006E5386[];
void Zombie_SetWait(WaitThing *t);
void Enemy_SetEventCode(Thing *t, s32 a);

typedef struct {
    u8 pad0[VER(0xBA0, 0xBA0)];
    u8 unkBA0; /* 0xBA0 */
    u8 padBA1[6];
    u8 home;   /* 0xBA7 */
} HomeView;

/* File 1 only. */
static inline f32 IdF32(f32 x) {
    return x;
}

/* Picks its next step by how far it is from home: idling when it is within its circle, going back home when it is
   outside it.
   File 1 only. */
void Zombie_ChooseStateByHomeDistance(Thing *t) {
    HomeView *v = (HomeView *)t;
    u8 k = v->home;
    f32 cx = IdF32(D_006E5380[k].v);
    f32 cz = IdF32(D_006E5384[k].v);
    f32 radius = D_006E5386[k].v;
    f32 dx = cx - t->pos[0];
    f32 dz = cz - t->pos[2];

    if (!(radius < Math_SafeSqrt(dx * dx + dz * dz))) {
        v->unkBA0 = 0;
    } else {
        v->unkBA0 = 0x14;
    }
    t->act[0] = 1;
    t->act[1] = v->unkBA0;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
#endif
