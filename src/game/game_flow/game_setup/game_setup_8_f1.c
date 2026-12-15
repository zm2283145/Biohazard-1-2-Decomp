/* FILE 1 ONLY | game > game flow > game setup > game_setup_8_f1.c */
/* GAME.BIN (File 1): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 padB[0x1E4 - 0xB];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0xBCD - 0x264];
    u8 unkBCD;                  /* 0xBCD */
    u8 padBCE[0xCE2 - 0xBCE];
    u8 unkCE2;                  /* 0xCE2 */
    u8 padCE3[0xF78 - 0xCE3];
    s32 unkF78;                 /* 0xF78 */
    u8 padF7C[0xF80 - 0xF7C];
    s32 unkF80;                 /* 0xF80 */
} MotionActor;
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);

/* Requests the footsteps, sounds and effects of the actor's motions as their listed frames pass. */
void emit_motion212_specific_frame_events_set(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0x65:
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x56, t, 0, speed);
        MotEvent_Footstep(0x7E, t, 0, speed);
        MotEvent_Effect(0x2E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x56, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7E, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x84, t, 0, speed);
        MotEvent_Footstep(0xB4, t, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x84, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB4, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, t, 1, speed);
        MotEvent_Footstep(0x34, t, 1, speed);
        MotEvent_Sound(0x3A, t, 2, 8, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x12C:
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        MotEvent_Footstep(0x34, t, 0, speed);
        break;
    }
}

extern DrawObjFull D_00476DD0[];
#include "room.h"
#include "job.h"
#include "message.h"

extern s8 D_0048BF88[];
extern s8 D_0048C02A[];
extern s8 D_0048BF9E[];
extern u8 D_0048AE90[];
extern u8 D_0048AE91[];
extern u32 D_0023BE14;          /* how many players */
void func_005BC7D0(void);
void start_letterbox_alpha_ramp(s32 a, s32 b);
void release_actor_model_resource_slot_candidate(s32 slot, void *obj);
/* Ends the message scene: releases its characters, hands the room back to the scenario and marks every player's actor. */
void func_005BCBF0(void) {
    s32 i;
    u32 n;

    D_0048BF88[0] = 0;
    D_0048C02A[0] = 0;
    D_0048BF9E[0] = 0;
    func_005BC7D0();
    start_letterbox_alpha_ramp(1, 1);
    for (i = 0; i < 16; i++) {
        if (D_0035FFD0.sets[i].type == 0 && D_0035FFD0.sets[i].loaded != 0) {
            void *o = (void *)D_0035FFD0.sets[i].id;
            release_actor_model_resource_slot_candidate(((u8 *)o)[3], o);
        }
    }
    release_motion_family0();
    D_003065AA[0] = D_0035FFD0.room[0];
    D_003065AA[2] = D_0035FFD0.room[2];
    if (D_0048AE90[D_0048BF7D[0] * 3] != 0) {
        D_003065AA[1] = D_0035FFD0.room[1];
    } else {
        D_003065AA[1] = D_0048AE91[D_0048BF7D[0] * 3];
    }
    for (n = 0; n < D_0023BE14; n++) {
        D_00476DD0[n].unkBA4 |= 0x80;
    }
    D_0035FFD0.objs = 0;
    D_0035FFD0.things = 0;
    clear_text_queue_and_unregister();
    flCompact();
    stop_port_zero_controller_vibration();
    init_cutscene_fullscreen_color(0);
}
