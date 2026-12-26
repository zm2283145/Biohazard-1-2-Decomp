// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_long_crawl_f2.c */
#include "common.h"
/* The caterpillar (enemy type 10): crawling far along route nodes while healing. */

#ifdef VERSION_F2
#include "caterpillar_long_crawl_f2.h"

/* Plays a turn or crawl motion from the frame that fits the one it is in.
   File 2 only. */
#define SET_MOTION_FROM(motion, kind)                 \
    Caterpillar_SetMotion((ActorF2 *)t, motion, 0,    \
                          (u32)func_0069F940((ActorF2 *)t, kind), 20.0f)

/* Goes back to crawling after a turn.
   File 2 only. */
#define CRAWL_ON()                                    \
    t->act[2] = 1;                                    \
    if (t->motionTracks[0].motion == 0x78) {          \
        SET_MOTION_FROM(2, 5);                        \
    } else {                                          \
        SET_MOTION_FROM(2, 6);                        \
    }

/* Starts the crawl motion, or goes on with it.
   File 2 only. */
#define KEEP_CRAWLING()                               \
    if (D_0073C530[0] != t->motionTracks[0].motion) { \
        Caterpillar_SetMotion((ActorF2 *)t, 2, 0, 0.0f, 10.0f);  \
    } else {                                          \
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);           \
    }                                                 \
    t->timer1 = 0;                                    \
    t->timer2 = 0

/* Crawls along its route, from node to node, and turns on the spot when the next one is not before it. It goes back to
   the nearest node after a while, turns to its target once that has been before it for 30 frames, and gets some health
   back every three seconds.
   File 2 only. */
/* match: turnStep is unsigned, as the constant for the other way shows, and is read as signed; `side` is narrowed again
   for the second test. */
void Caterpillar_CrawlFarAlongRoute(Thing *t) {
    CrawlState *s = (CrawlState *)t;
    s16 yaw;
    s16 turn;
    s32 side;

    if (Caterpillar_IsRoomOwner(t) && t->act[2] > 0 && t->timer1 >= 600 / gFrameStep &&
        D_0024B1F4->pos[2] >= 1280.0f) {
        yaw = t->rot[1];
        t->rot[1] = 0;
        if (Thing_IsInView(t, D_0024B1F4->pos, 0x1554)) {
            if (++s->framesInView >= 30) {
                t->act[0] = 1;
                t->act[1] = 5;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->rot[1] = yaw;
                t->goalPosVec = *(Vec3 *)D_0024B1F4->pos;
                return;
            }
        }
        t->rot[1] = yaw;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, D_24B1DC, t->rot[1]);
        side = (s8)Thing_IsInView(t, t->goalPos, 0xAAA0);
        if (side != 0) {
            t->act[2] = 2;
            t->act[3] = 0;
            if ((s8)side == -1) {
                s->turnStep = 0xFE2C;
                SET_MOTION_FROM(5, 5);
            } else {
                s->turnStep = 0x1D4;
                SET_MOTION_FROM(6, 6);
            }
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        KEEP_CRAWLING();
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
        KEEP_CRAWLING();
        return;
    case 1:
        D_24B1EC = t->goalPos[0] - t->pos[0];
        D_24B1E8 = t->goalPos[2] - t->pos[2];
        D_0024B1E4 = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (D_0024B1E4 <= 50.0f) {
                s->unkD83 = 0;
                t->node = t->nextNode;
                t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, D_24B1DC, t->rot[1]);
                if (t->nextNode == 0xFF) {
                    func_0069E9E0((ActorF2 *)t, 0);
                    return;
                }
                t->tellOthers = 0x44;
                t->act[2] = 1;
                t->timer1 = D_00249FD0[random_number(1) & 3];
                t->timer1 /= gFrameStep;
            }
        }
        turn = Enemy_TurnTowardPosF2(t, t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
        switch ((s8)t->targetHidden) {
        case 0:
            t->rot[1] += turn;
            break;
        case 1:
        case -1:
            t->act[2] = 2;
            if (t->nextNode == 15) {
                s->turnStep = 0x1D4;
                SET_MOTION_FROM(6, 5);
            } else {
                s->turnStep = 0xFE2C;
                SET_MOTION_FROM(5, 6);
            }
            return;
        }
        break;
    case 2:
        t->rot[1] += (s16)s->turnStep;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f)) {
            CRAWL_ON();
        }
        if (Thing_IsInView(t, t->goalPos, 0x1554)) {
            CRAWL_ON();
        }
        return;
    }
    t->timer1++;
    t->timer2++;
    if (s->unkD8A != 0 || t->timer1 >= 1200 / gFrameStep) {
        if (Caterpillar_SetGoalToNearestNode((ActorF2 *)t, 0x7F)) {
            t->act[0] = 1;
            t->act[1] = 5;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            t->goalPosVec = s->nearNodePos;
        }
    }
    if (t->timer2 >= 180 / gFrameStep) {
        t->timer2 = 0;
        if (t->hp < 32000) {
            t->hp += 100;
            s->healed += 100;
        }
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
}

#endif
