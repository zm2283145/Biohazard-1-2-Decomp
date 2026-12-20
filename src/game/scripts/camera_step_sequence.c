/* BOTH GAMES | game > scripts > camera_step_sequence.c */
/* A scripted actor's camera step sequence: three timed camera tasks in a row. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 gFrameStep;
extern u8 D_0023B3B0[8];
extern u8 D_0023B3B1[8];
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 a, s32 b, s32 c, s8 d);
#ifdef VERSION_F2
void func_00595390(f32 a, s32 b, s32 c, s8 d, s32 e);
#endif

/* The camera sequence's mode and countdown. */
typedef struct {
    u8 pad0[VER(0xD6D, 0xD89)];
    u8 mode;
    s8 timer;
} CamView;

/* Camera step sequence (mode 1 to 3 at +0xD6D, countdown at +0xD6E): when the countdown ends it queues the next
   camera task from the D_0023B3B0 table and advances the mode; mode 4 resets it. File 2 keeps the two at +0xD89
   and +0xD8A and queues the task with its own routine, which takes one more argument (0).
   Both games. */
void Thing_StepCameraSequence(Thing *t) {
    CamView *v = (CamView *)t;

    switch (v->mode) {
    case 0:
        v->timer = 0;
        break;
    case 1:
    case 2:
    case 3:
        if (--v->timer <= 0) {
            v->timer = D_0023B3B1[v->mode * 2];
            v->timer = v->timer / gFrameStep;
#ifdef VERSION_F2
            func_00595390((f32)D_0023B3B0[v->mode * 2], 0, 0, v->timer, 0);
#else
            queue_camera_mode_five_task_parameters_and_clear_phase_candidate((f32)D_0023B3B0[v->mode * 2], 0, 0,
                                                                             v->timer);
#endif
            v->mode++;
        }
        break;
    case 4:
        v->mode = 0;
        break;
    }
}
