/* FILE 1 ONLY | game > enemies > zombie > zombie_10_f1.c */
/* GAME.BIN (File 1 only): small actor behaviours: route gates, joint oscillators, placement and scripted motion.
   Functions under NON_MATCHING behave like the original but do not rebuild its bytes yet. */

#include "common.h"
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
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

typedef struct {
    u8 pad0[0xBA0];
    u8 unkBA0; /* 0xBA0 */
    u8 padBA1[6];
    u8 home;   /* 0xBA7 */
} HomeView;

static inline f32 IdF32(f32 x) {
    return x;
}

void choose_home_circle_state(Thing *t) {
    HomeView *v = (HomeView *)t;
    u8 k = v->home;
    f32 cx = IdF32(D_006E5380[k].v);
    f32 cz = IdF32(D_006E5384[k].v);
    f32 radius = D_006E5386[k].v;
    f32 dx = cx - t->pos[0];
    f32 dz = cz - t->pos[2];

    if (!(radius < func_00341860(dx * dx + dz * dz))) {
        v->unkBA0 = 0;
    } else {
        v->unkBA0 = 0x14;
    }
    t->act[0] = 1;
    t->act[1] = v->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}
#endif
