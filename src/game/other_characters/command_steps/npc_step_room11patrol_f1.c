/* FILE 1 ONLY | game > other characters > command steps > npc_step_room11patrol_f1.c */
/* Steps of the commands of computer-run characters. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
#include "ver.h"
#include "npc_script_f1.h"

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void advance_demo_room_script_phase(Npc *n);

/* Starts an NPC motion way unless held (bit 19 of status), resetting action steps on change. */
#define DEMO_SET_WAY(n, w)                  \
    if (!((n)->status & 0x80000)) {         \
        if ((n)->way != (w)) {              \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->wayStep[0] = 0;            \
        }                                   \
        (n)->way = (w);                     \
        (n)->visible = 1;                   \
    }

s16 gRoom8DemoLineFrames[8] = {
    0, 18, 226, 406, 496, 0, 0, 0,
};

Vec3 gRoom8DemoExitPos = { 5743.0f, 800.0f, 2655.0f };

f32 gRoom11PatrolPoints[4][3] = {
    { 5801.0f, 800.0f, 2829.0f },
    { 5790.0f, 800.0f, 2508.0f },
    { 5931.0f, 800.0f, 2428.0f },
    { 0.0f, 0.0f, 0.0f },
};

/* Plays room 8 demo phase 2 gestures, timed SPK speech lines and notices, then advances the demo phase.
   File 1 only. */
void Npc_StepRoom8DemoTalk(Npc *n) {
    s32 life;

    switch (n->scriptStep[2]) {
    case 0:
        n->scriptRequest = 0x64A;
        n->demoQueued = 1;
        n->scriptKind = 1;
        n->way = 0xFF;
        DEMO_SET_WAY(n, 8);
        n->demoTimer = 0;
        n->demoStep = 0;
        n->demoCount = 0;
        n->scriptStep[2]++;
        /* fall through */
    case 1:
        if (n->scriptKind == 0) {
            n->demoCount++;
            if (n->demoCount > 2) {
                n->scriptStep[2] = 2;
            } else {
                n->rot[1] = 0x271C;
                n->scriptRequest = 0x64C;
                n->demoQueued = 1;
                n->scriptKind = 1;
                n->way = 0xFF;
                DEMO_SET_WAY(n, 8);
            }
        }
        break;
    case 2:
        n->scriptStep[2]++;
        n->scriptRequest = 0x64B;
        n->demoQueued = 1;
        n->scriptKind = 1;
        n->way = 0xFF;
        DEMO_SET_WAY(n, 8);
        break;
    case 3:
        if (n->scriptKind == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_demo_room_script_phase(n);
            return;
        }
        break;
    }
    if (n->scriptStep[3] == 0) {
        if (n->demoTimer == gRoom8DemoLineFrames[n->demoStep]) {
#ifdef VERSION_F1_US
            /* The US discs show no timed text for the spoken lines here. */
            if (n->demoTimer == 0x12) {
                request_sound_default_params(0xC, 0, 0);
            }
#else
            if (n->demoTimer == 0x12) {
                request_sound_default_params(0xC, 0, 0);
                life = 0xCD;
            } else if (n->demoTimer == 0xE2) {
                life = 0xB3;
            } else {
                life = 0x59;
            }
            if (gRoom8DemoSpkIds[n->demoStep] >= 0) {
                TimedText_ShowMode0(gRoom8DemoSpkIds[n->demoStep], (s16)life);
            }
#endif
            publish_selected_notification_ID_duration_and_active_record_candidate(gRoom8DemoNoticeIds[n->demoStep],
                0xFFFF);
            n->demoStep++;
            if (n->demoStep > 5) {
                n->scriptStep[3] = 1;
            }
        }
        n->demoTimer++;
    }
}

/* Turns and walks the room 8 demo NPC out, sets event flag 3, and saves its record in room 11.
   File 1 only. */
void Npc_StepRoom8DemoExit(Npc *n) {
    Vec3 exitPos = gRoom8DemoExitPos;
    SavedRec *rec = &D_003614F0[n->slot];

    switch (n->scriptStep[2]) {
    case 0:
        n->rot[1] += 0x58E4;
        DEMO_SET_WAY(n, 3);
        n->scriptStep[2]++;
        n->scriptKind = 1;
        n->walkHeading = 0x8000;
        RoomCamera_ReleaseForced();
        EvFlag_Set(3);
        /* fall through */
    case 1:
        if (!(gPlayers[gGamePlayerNo[0]].status & 0x10000)) {
            if (n->scriptKind == 0) {
                n->scriptStep[2]++;
                n->visible = 0;
            }
            break;
        }
        /* fall through */
    case 2:
        *(Vec3 *)n->pos = exitPos;
        n->scriptStep[2]++;
        rec->pos = *(Vec3 *)n->pos;
        rec->yaw = n->rot[1];
        rec->room = 11;
        rec->phase = 0;
        n->demoTimer = 60;
        break;
    case 3:
        if (--n->demoTimer < 0) {
            n->scriptStep[2]++;
        }
        break;
    case 4:
        break;
    }
}

/* Walks the room 11 NPC back and forth across three patrol points, pausing 90 frames at flagged stops.
   File 1 only. */
void Npc_StepRoom11Patrol(Npc *n) {
    switch (n->scriptStep[2]) {
    case 0:
        n->demoTimer = 0;
        DEMO_SET_WAY(n, 0);
        n->scriptStep[2]++;
        /* fall through */
    case 1:
        n->scriptGoal[0] = gRoom11PatrolPoints[n->demoTimer][0];
        n->scriptGoal[1] = gRoom11PatrolPoints[n->demoTimer][1];
        n->scriptGoal[2] = gRoom11PatrolPoints[n->demoTimer][2];
        n->scriptStep[2]++;
        break;
    case 2:
        Npc_WalkTo(n, n->scriptGoal);
        DEMO_SET_WAY(n, 1);
        if (30.0f > Char_GetDistance((Character *)n, n->scriptGoal)) {
            if (gRoom11PatrolStops[n->demoTimer] != 0) {
                n->demoStep = 90;
                n->scriptStep[2]++;
                n->walkHeading = gRoom11PatrolHeadings[n->demoTimer];
                n->scriptKind = 1;
                DEMO_SET_WAY(n, 0xD);
            } else {
                if (n->demoCount == 0) {
                    n->demoTimer++;
                    if (n->demoTimer > 2) {
                        n->demoCount ^= 1;
                    }
                } else {
                    n->demoTimer--;
                    if (n->demoTimer < 0) {
                        n->demoCount ^= 1;
                    }
                }
                n->scriptStep[2] = 1;
            }
        }
        break;
    case 3:
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            DEMO_SET_WAY(n, 0);
        }
        break;
    case 4:
        if (--n->demoStep < 0) {
            if (n->demoCount == 0) {
                n->demoTimer++;
                if (n->demoTimer > 2) {
                    n->demoTimer = 2;
                    n->demoCount ^= 1;
                }
            } else {
                n->demoTimer--;
                if (n->demoTimer < 0) {
                    n->demoTimer = 0;
                    n->demoCount ^= 1;
                }
            }
            n->scriptStep[2] = 1;
        }
        break;
    }
}
