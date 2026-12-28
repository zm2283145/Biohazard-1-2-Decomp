/* FILE 2 ONLY | game > player > player_26_f2.c */
/* Player. */

#include "common.h"
#include "enemy_motion.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "enemy.h"
#include "actord.h"
#include "vu0.h"
#include "motionm.h"
#include "ver.h"
#include "rwork.h"
#include "zonerec.h"
#include "sce.h"
extern u8 gRoomCamerasCurrent[];

DrawObjFull *func_0063E0D0(u8 id);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

extern u8 gFrameStep;

extern f32 D_00239D44;

/* One entry of a character kind's motion table (12 bytes): which motion bank, and the start frames of two layers. */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[7];
    s16 frame1;         /* 0x08 */
    s16 frame0;         /* 0x0A */
} MotEntry;

s32 configure_actor_animation_track_candidate(Thing *t, void *ms, s32 frame, u16 layer);

void spawn_surface_effect89(f32 *pos);

extern u32 gWeapons[][0x11];
void Char_SaveStart(DrawObjFull *o);
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 a);

void Enemy_DecayKnockDown(Thing *t);
s32 func_00562710(Thing *t);
void func_00562600(Thing *t);
extern void (*D_00717C20[])(Thing *t);
extern u8 D_00717C58[];
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks();
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern DrawObjFull gPlayers[];
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x8]; u8 v[1]; } f_D_00717958;
} D_006D5950;
#undef D_00717958
#define D_00717958 (D_006D5950.f_D_00717958.v)
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x8]; u8 v[1]; } f_D_00717968;
} D_006D5960;
#undef D_00717968
#define D_00717968 (D_006D5960.f_D_00717968.v)
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x8]; u8 v[1]; } f_D_00717998;
} D_006D5990;
#undef D_00717998
#define D_00717998 (D_006D5990.f_D_00717998.v)
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x8]; u8 v[1]; } f_D_007179A8;
} D_006D59A0;
#undef D_007179A8
#define D_007179A8 (D_006D59A0.f_D_007179A8.v)
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void func_00590380(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);
void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
extern void (*D_0071C400[])(Thing *);
extern u8 D_0071A052[];
extern void (*D_249738[2])(Thing *);
extern u8 D_0071A069[];
extern void (*D_0071F680[])(Thing *);

void func_0057A4D0(Thing *t);

extern EnemySet gEnemySets[];

void route_six_byte_type_six_two_argument(u8 i, s8 v);
void func_0058D640(Thing *t);
extern s8 D_007530B0[][16];

void Actor_SetAction();

extern s16 D_249AC8[4];
typedef struct {
    Vec3 v;
    f32 pad;
} Vec3Pad;
#undef D_007530B4
#define D_007530B4 ((Vec3Pad *)((u8 *)D_007530B0 + 0x4))

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void func_0065C9F0(s32 frame, void *t, s32 base, s32 count, f32 speed);
void func_0065CA90(s32 frame, void *t, f32 scale, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(void *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);
void Enemy_SpawnFloorEffectAtFrame(s32 frame, void *t, s32 kind, s32 unused, s32 part, f32 speed);

s32 func_00638BB0(DrawObjFull *t);

extern f32 D_00726F9C[][17];    /* per attack: [0] the chance of double damage */
s32 get_session_mode_byte(void);
u8 roll_eight_chances(DrawObjFull *o, f32 v);
s32 is_locally_controlled_actor(DrawObjFull *o);

s16 Item_GetCombineKind(u8 first, u8 second);
s8 Item_Combine(u8 first, u8 second);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
s32 Char_GetHeldWeaponKind(DrawObjFull *o);
s32 func_005C72C0(DrawObjFull *o, u8 *first, u8 *second);

extern void (*jtbl_24A580[2])(Thing *t);
extern void (*jtbl_24A5A8[2])(Thing *t);
extern void (*jtbl_24A5B8[2])(Thing *t);
extern void (*jtbl_24A578[2])(Thing *t);
extern void (*jtbl_24A5B0[2])(Thing *t);
s32 func_00702680(Thing *t, f32 range);
s32 func_00708B20(Thing *t, f32 range);
typedef struct {
    u8 pad[0xB54];
    s32 flags;
} FlagView;
extern u32 gEventFlags[];
s32 func_0065AC00(void);
extern NpcRecord D_003614F0[];

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} NetMsg;
typedef struct {
    u8 type;
    u8 len;
    u8 unk2[2];
    s16 id;
    s8 on;
    u8 unk7[0x29];
} FlagMsg;
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 to, NetMsg *m, s32 kind, s32 a3);

extern Npc gNpcPool[10];
extern Npc *D_00386BA0[10];
extern s32 D_0023BE00;
extern s32 gNpcList;
extern s32 D_0023BDF8;

s32 func_00561C30();
s32 func_005620F0();
void f2_func_00561F90();
void func_00561A30();
void func_00561D50();
void func_00561E90();
void func_00562040();
void func_00562250();
void func_005622F0();

void (*D_00717C20[20])(Enemy *t) = {
    (void (*)(Enemy *t))func_00561A30, (void (*)(Enemy *t))func_00561C30, (void (*)(Enemy *t))func_00561D50,
    (void (*)(Enemy *t))func_00561E90, (void (*)(Enemy *t))func_005620F0, NULL, (void (*)(Enemy *t))0x561ee0,
    (void (*)(Enemy *t))f2_func_00561F90, (void (*)(Enemy *t))func_00562040, NULL, (void (*)(Enemy *t))0x562110,
    (void (*)(Enemy *t))func_00562250, (void (*)(Enemy *t))func_005622F0, NULL, (void (*)(Enemy *t))0xea61770,
    (void (*)(Enemy *t))0xe8900006, (void (*)(Enemy *t))0x6f15a, NULL, NULL, NULL,
};

Vec3 D_00718728 = { 0.0f, 0.0f, 100.0f };

Vec3 D_00718738 = {
    0.0f, 200.0f, 0.0f,
};

extern unsigned char func_0062AF50[];
extern unsigned char func_0062B160[];
void Scissortail_StepSurfaceTurn();
void Scissortail_WalkRoute();
void func_0062A330();
void func_0062A430();
void func_0062A6D0();
void func_0062AAB0();
void func_0062AC70();
void func_0062B5F0();
void tick_motion_hold_reselect();
void tick_motion_turn_10();
void tick_variant_motion_hold();

/* Movement. */
void (*D_0071F680[13])(Enemy *) = {
    (void (*)(Enemy *))func_0062A330, (void (*)(Enemy *))func_0062A430, (void (*)(Enemy *))Scissortail_WalkRoute,
    (void (*)(Enemy *))func_0062A6D0, (void (*)(Enemy *))tick_motion_hold_reselect,
    (void (*)(Enemy *))tick_variant_motion_hold, (void (*)(Enemy *))func_0062AAB0, (void (*)(Enemy *))func_0062AC70,
    (void (*)(Enemy *))tick_motion_turn_10, (void (*)(Enemy *))func_0062AF50, (void (*)(Enemy *))func_0062B160,
    (void (*)(Enemy *))Scissortail_StepSurfaceTurn, (void (*)(Enemy *))func_0062B5F0,
};

extern ThingMotion6 D_00707E90[];
extern ThingMotion6 D_0071A0A0[];
extern ThingMotion6 D_0073C520[];
extern ThingMotion6 D_0073CB50[];
extern ThingMotion6 f2_D_00720770[];
extern u32 D_0074E9A0[];
extern unsigned char D_00717CB0[];
extern unsigned char D_0071C730[];
extern unsigned char D_0071C7F0[];
extern unsigned char D_0071D690[];
extern unsigned char D_0071D7B0[];
extern unsigned char D_0071DAA0[];
extern unsigned char D_0071DBC0[];
extern unsigned char D_0071E150[];
extern unsigned char D_0071E470[];
extern unsigned char D_0071F930[];
extern unsigned char D_00720A50[];
extern unsigned char D_00720D00[];
extern unsigned char D_0073CE20[];
extern unsigned char D_0073CF70[];
extern unsigned char D_0073E260[];
extern unsigned char D_00740D30[];
extern unsigned char D_0074EA00[];
extern unsigned char D_0074EAC0[];
void Enemy32_StepWalkToSpot();
void func_005D4F40();
void func_005D50A0();
void func_005D5220();
void func_005D52A0();
void func_005D5340();
void func_005D5510();
void func_005D5590();
void func_005D5770();
void func_005D5890();
void func_005D5920();
void func_005D5DC0();
void func_005D6240();
void func_005D6320();
void func_005D6450();
void func_005D6720();
void func_005D67B0();
void func_005D6840();
void func_005D6BB0();

u32 D_00717990[4] = {
    0x00000010U, 0x03980398U, 0x00000010U, 0x037E037EU,
};

Vec3 D_0071C3B0[4] = {
    { 9187.0f, 150.0f, 7700.0f },
    { 8605.0f, 150.0f, 7160.0f },
    { 8010.0f, 150.0f, 7160.0f },
    { 6713.0f, 150.0f, 7750.0f },
};

void (*D_0071C400[20])(Enemy *) = {
    (void (*)(Enemy *))func_005D4F40, (void (*)(Enemy *))func_005D50A0, (void (*)(Enemy *))func_005D5220,
    (void (*)(Enemy *))func_005D52A0, (void (*)(Enemy *))func_005D5340, (void (*)(Enemy *))func_005D5510,
    (void (*)(Enemy *))func_005D5590, (void (*)(Enemy *))func_005D5770, (void (*)(Enemy *))func_005D5890,
    (void (*)(Enemy *))func_005D5920, (void (*)(Enemy *))func_005D5DC0, (void (*)(Enemy *))Enemy32_StepWalkToSpot,
    (void (*)(Enemy *))func_005D6240, (void (*)(Enemy *))func_005D6320, (void (*)(Enemy *))func_005D6450,
    (void (*)(Enemy *))func_005D6720, (void (*)(Enemy *))func_005D67B0, (void (*)(Enemy *))func_005D6840,
    (void (*)(Enemy *))func_005D6BB0, NULL,
};

/* Indexed by enemy type. The caller knows whether the motion records have 6, 8 or 12 bytes. */
typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;

CategoryMot8F2 D_0071F1D0[60] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 204, 204 },
    { 2, { 0, 0, 0 }, 205, 205 },
    { 2, { 0, 0, 0 }, 210, 210 },
    { 2, { 0, 0, 0 }, 209, 209 },
    { 2, { 0, 0, 0 }, 213, 213 },
    { 2, { 0, 0, 0 }, 214, 214 },
    { 2, { 0, 0, 0 }, 215, 215 },
    { 2, { 0, 0, 0 }, 217, 217 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0 }, 415, 415 },
    { 2, { 0, 0, 0 }, 417, 417 },
    { 2, { 0, 0, 0 }, 400, 400 },
    { 2, { 0, 0, 0 }, 401, 401 },
    { 2, { 0, 0, 0 }, 402, 402 },
    { 2, { 0, 0, 0 }, 403, 403 },
    { 2, { 0, 0, 0 }, 404, 404 },
    { 2, { 0, 0, 0 }, 405, 405 },
    { 2, { 0, 0, 0 }, 406, 406 },
    { 2, { 0, 0, 0 }, 413, 413 },
    { 2, { 0, 0, 0 }, 407, 407 },
    { 2, { 0, 0, 0 }, 408, 408 },
    { 2, { 0, 0, 0 }, 409, 409 },
    { 2, { 0, 0, 0 }, 410, 410 },
    { 2, { 0, 0, 0 }, 411, 411 },
    { 2, { 0, 0, 0 }, 410, 410 },
    { 2, { 0, 0, 0 }, 418, 418 },
    { 2, { 0, 0, 0 }, 419, 419 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 1, { 0, 30, 0 }, 2822, 5907 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 16840 },
    { 15, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 160, 65 }, 4, 0 },
    { 0, { 0, 0, 0 }, 0, -15888 },
    { 0, { 0, 0, 0 }, 0, 16880 },
    { 16, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 128, 191 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 16968 },
    { 0, { 0, 32, 65 }, 0, 16968 },
};

CategoryMot8F2 D_0071F3B0[50] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0 }, 159, 159 },
    { 2, { 0, 0, 0 }, 160, 160 },
    { 2, { 0, 0, 0 }, 161, 161 },
    { 2, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0 }, 253, 252 },
    { 2, { 0, 0, 0 }, 253, 253 },
    { 2, { 0, 0, 0 }, 350, 350 },
    { 2, { 0, 0, 0 }, 351, 351 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0 }, 312, 312 },
    { 2, { 0, 0, 0 }, 313, 313 },
    { 2, { 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0 }, 315, 315 },
    { 0, { 0, 0, 0 }, 0, 0 },
};

void *gEnemyMotionTables[66] = {
    /*  0 */ D_0071F3B0,    D_00720D00,    D_0071F1D0,    NULL,
    /*  4 */ NULL,          D_0071E150,    D_0073CE20,    D_0073E260,
    /*  8 */ NULL,          NULL,          NULL,          NULL,
    /* 12 */ NULL,          NULL,          NULL,          NULL,
    /* 16 */ D_0071DBC0,    NULL,          D_00720A50,    D_0073CB50,
    /* 20 */ D_0071D7B0,    NULL,          D_0071C7F0,    D_0071D0A0,
    /* 24 */ NULL,          NULL,          D_0073CF70,    NULL,
    /* 28 */ NULL,          f2_D_00720770, D_0071DAA0,    NULL,
    /* 32 */ D_0071E470,    D_0073C520,    NULL,          NULL,
    /* 36 */ D_0071F930,    NULL,          NULL,          NULL,
    /* 40 */ NULL,          D_0071A0A0,    NULL,          D_00707E90,
    /* 44 */ D_00750970,    D_0071C730,    D_0074EA00,    NULL,
    /* 48 */ D_0074E9A0,    D_0074EAC0,    NULL,          NULL,
    /* 52 */ NULL,          NULL,          NULL,          D_0071D690,
    /* 56 */ D_00717CB0,    NULL,          NULL,          D_00740D30,
    /* 60 */ NULL,          NULL,          NULL,          NULL,
    /* 64 */ D_00720A50,    D_0071F1D0,
};

/* Starts action 2 of a character: substate 9 with the gun raised or lowered for our own character or an NPC whose
   gWeapons entry has flag 2, otherwise substate 1.
   File 2 only. */
void func_00557680(DrawObjFull *o) {
    if (o->kind == gGame.playerNo || o->type == 1) {
        if (!(gWeapons[(u16)o->weaponKind][0] & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            update_local_actor_resource_pose_pitch_candidate(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* Stops a player's movement when it is the local one, not frozen, holding button 1 and within 20 of its target.
   File 2 only. */
void func_00557760(DrawObjFull *o) {
    DrawObjFull *target;
    f32 dx;
    f32 dz;

    if (o->kind == gGame.playerNo && !(o->status & 0x800000) && (o->ctrl.cur & 1) && o->unkCDC != 0xFF) {
        target = func_0063E0D0(o->unkCDC);
        if (target != NULL) {
            dx = target->pos[0] - o->pos[0];
            dz = target->pos[2] - o->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 20.0f) {
                o->unk4E4[2] = 0;
            }
        }
    }
}

/* Decides how a wait in step 2 goes on: to step 3 once a character is in action 1, step 0xC4; no change while one is in
   0xC5, 0xC8 or 0xC9; otherwise step 0xFF. Returns 1, or 0 outside step 2.
   File 2 only. */
s32 func_0055BA70(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

/* A character that mashes free: joins a character waiting in step 0xC3 (as 0xC4) and returns 1; otherwise step 0 sets
   the count unkCDD to 0x14, then the presses take it down, and at 0 the character goes to step 0xC6. Returns 0.
   File 2 only. */
s32 func_0055BB60(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x14;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

/* Plays one motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion
   0x2050; a motion change on the way ends it early.
   File 2 only. */
void f2_func_0055C520(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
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
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717958, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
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

/* Plays another motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and
   motion 0x2050; a motion change on the way ends it early.
   File 2 only. */
void func_0055C870(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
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
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717968, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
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

/* Plays one motion of action 0x30 and ticks its animation.
   File 2 only. */
void func_0055D440(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717998, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays another motion of action 0x30 and ticks its animation.
   File 2 only. */
void func_0055D830(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_007179A8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Runs an enemy's action for the frame: ticks its timer, answers a hit (func_00562600 for answer 1), runs the handler
   for the action, queues its drawing and passes its event on.
   File 2 only. */
void func_00561940(Thing *t) {
    u8 req;

    t->moveFlags = 0x13;
    t->noFloor = 1;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        req = func_00562710(t);
        if (req != 0) {
            if (req == 1) {
                func_00562600(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    D_00717C20[t->act[0]](t);
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_00717C58, &FIELD(t, f32, 0xCF0));
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Updates the enemy's interest in the players and runs the handler for its current substate.
   File 2 only. */
void func_00569950(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x13);
    D_249738[t->act[1]](t);
}

/* Sets up a thing's wait: in action 1 step 0 a random variant (1 to 3) and a long random wait, in step 1 a coin
   toss.
   File 2 only. */
void func_0056A380(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            *(s16 *)t->unkC = random_number(1) % 3 + 1;
            t->timer1 = (random_number(1) % 0x78 + 0x12C) / gFrameStep;
            break;
        case 1:
            t->act[3] = random_number(1) & 1;
            break;
        }
    }
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value to 24.
   File 2 only. */
void f2_func_0057A480(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0057A4D0(t);
    t->tellOthers = 24;
}

/* Steps the count at 0xC57 up to 10 (down 0) or down to 0 (down 1), and turns model bone 3 about Z by it.
   File 2 only. */
void func_0057A790(ActorF2 *t, s32 down) {
    FlBone *bone;

    if (down == 0) {
        if (t->unkC57 < 10) {
            t->unkC57++;
        }
        if (t->unkC57 > 10) {
            t->unkC57 = 10;
        }
    } else {
        if (t->unkC57 > 0) {
            t->unkC57--;
        }
        if (t->unkC57 == 0xFF) {
            t->unkC57 = 0;
        }
    }
    if (t->unkC57 > 0) {
        bone = ((FlBone **)((Slot1468 *)t->model)->blockTable)[3];
        flmatRotZ33(bone->local[0], D_00239D44 * (u32)t->unkC57);
    }
}

/* Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame.
   File 2 only. */
void func_0057CD80(Thing *t, s16 idx, s8 layer) {
    MotEntry *table = gEnemyMotionTables[t->kind];
    MotEntry *entry;
    void *bank;
    s32 frame;

    if (table != NULL) {
        entry = &table[idx];
        bank = t->motions[entry->bank];
        t->motion = idx;
        if (layer == 0) {
            frame = entry->frame0;
        } else {
            frame = entry->frame1;
        }
        configure_actor_animation_track_candidate(t, bank, frame, layer);
        t->layers[layer].motion = frame;
    }
}

/* Sets unk2E of the first enemy set entry of group `group` with number `sub` to v and tells the other players.
   File 2 only. */
void set_first_matching_record2e(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySet *s = gEnemySets;

    for (i = 0; i < gGame.enemySetCount; i++, s++) {
        if (s->flag == group && s->groupNumber == sub) {
            s->released = v;
            route_six_byte_type_six_two_argument(i, v);
            return;
        }
    }
}

/* Saves the enemy's action and sends it to action 1, substate 6 when unkBA3 is set, otherwise 1.
   File 2 only. */
void func_0058D260(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->posture) {
        t->act[1] = 6;
    } else {
        t->act[1] = 1;
    }
    func_0058D640(t);
    t->tellOthers = 1;
}

/* Puts effect 0x89 where the point D_00718728 of model bone 12 is, unless the floor under that point moved on by
   D_00718738 is above the enemy's level (0x184).
   File 2 only. */
void func_0058DBF0(Thing *t) {
    Vec3 a = D_00718728;
    Vec3 b = D_00718738;
    u8 kind;

    flvecApplyMat33_2((f32 *)&a, ((FlBone **)t->model->blockTable)[12]->world[0]);
    func_003404F0((f32 *)&a, (f32 *)&a, ((FlBone **)t->model->blockTable)[12]->world[3]);
    func_003404F0((f32 *)&b, (f32 *)&b, (f32 *)&a);
    if (!(t->waterY < Coll_GetFloorHeight((f32 *)&b, &kind, 0xFF))) {
        spawn_surface_effect89((f32 *)&a);
    }
}

/* Updates the enemy's interest in the players, looks for a target in some phases, shows it on its first frame, runs the
   handler for its current phase and hides it when its scenario changes.
   File 2 only. */
void func_005D4E30(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xE);
    if ((t->act[1] >= 3 && t->act[1] <= 7) || t->act[1] == 9 || t->act[1] == 0xB) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[3] = 0xFF;
        t->parts[33] |= 1;
    }
    D_0071C400[t->act[1]](t);
    if (t->act[1] != 0xA && t->scenario != D_0071A052[t->set * 0x60]) {
        t->visible = 0;
        t->act[0] = 5;
        t->act[1] = 6;
        t->act[3] = 0;
        t->act[2] = 0;
    }
}

/* Keeps the enemy hidden with no motion and no movement while it waits.
   File 2 only. */
void func_005D8BC0(Thing *t) {
    t->visible = 0;
    t->noFloor = 1;
    t->moveFlags |= 0x17;
    t->enemyFlags |= 0x301;
    t->unkC82 = 1;
    t->params[0] = 0;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->motion = -1;
        t->rootMove[2] = 0.0f;
        t->rootMove[1] = 0.0f;
        t->rootMove[0] = 0.0f;
    }
}

/* Picks the enemy's next step by the distance to its target: within 450 units action 1, substate 2, or 3 when it was in
   2; further away substate 9.
   File 2 only. */
void func_005D93C0(Thing *t) {
    if (t->targetDist < 450.0f) {
        if (t->act[0] == 1 && t->act[1] == 2) {
            Actor_SetAction(t, 1, 3);
        } else {
            Actor_SetAction(t, 1, 2);
        }
    } else {
        Actor_SetAction(t, 1, 9);
    }
}

/* Puts the actor at one of four fixed positions and facings.
   File 2 only. */
void func_005DA1D0(Thing *t, s32 i) {
    i &= 3;
    *(Vec3 *)t->pos = D_0071C3B0[i];
    t->rot[1] = D_249AC8[i];
}

/* Copies one of twelve fixed positions into the output; returns 1 when the index is valid.
   File 2 only. */
s32 func_005DA8D0(f32 *out, u8 i) {
    if (i >= 0 && i < 0xC) {
        *(Vec3 *)out = D_007530B4[i].v;
        return 1;
    }
    return 0;
}

/* Returns which of the six entries of D_007530B0 starts with a and b, or -1.
   File 2 only. */
s8 func_005DA960(u8 a, u8 b) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (a == D_007530B0[i][0] && b == D_007530B0[i][1]) {
            return i;
        }
    }
    return -1;
}

/* Motion events of things of kind 0x14: the sounds of each motion as its listed frames pass.
   File 2 only. */
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x32, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(0, t, 5, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        Enemy_PlaySoundAtFrame(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(8, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(0x20, t, 0xC, 0, speed);
        break;
    }
}

/* Updates the enemy's interest in the players, looks for a target in phases 4 to 8, shows it on its first frame and
   runs the handler for its current phase.
   File 2 only. */
void func_0062A270(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x19);
    if (D_0071A069[t->set * 0x60] == 0 && t->act[1] >= 4 && t->act[1] <= 8) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_0071F680[t->act[1]](t);
}

/* Same test as func_005E9B10 for nine modes, only for a visible actor, with the near limit at 10 units.
   File 2 only. */
s32 func_00630ED0(ActorD *a) {
    f32 dist;
    s32 ret = 0;

    if (a->visible == 0) {
        return 0;
    }
    if (a->unkBB8.byte[3] == 0) {
        if (a->unkCE3 == 0) {
            if (a->unkCDA == 1) {
                switch (a->unkCDB) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Vec3_Sub(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
            dist = flvecCalcLength(a->unkCC8);
            a->unkCD8 = a->unkCD6 - a->rot[1];
            if (dist <= 10.0f || dist >= 500.0f) {
                return 0;
            }
            if (dist <= 200.0f) {
                a->unkCE2 = 0;
            } else {
                a->unkCE2 = 1;
            }
            ret = 1;
            break;
        }
            }
        }
    }
    return ret;
}

/* Motion events of things of kind 0x24: the sounds of each motion as its listed frames pass.
   File 2 only. */
void func_00631000(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x65:
        Enemy_PlaySoundAtFrame(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x84, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xCE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xDA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xFC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x4E, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x10, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0x50, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x72, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x10, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(4, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 8, 2, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk540 > 0) {
            Enemy_PlaySoundAtFrame(0x14, t, 8, 2, speed);
            Enemy_PlaySoundAtFrame(0x22, t, 8, 2, speed);
        }
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x32, t, 2, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x20, t, 8, 2, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(1, t, 0xE, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 8, 2, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(4, t, 2, 0, speed);
        break;
    case 0x161:
    case 0x162:
        Enemy_PlaySoundAtFrame(0xA, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 8, 2, speed);
        break;
    case 0x163:
        Enemy_PlaySoundAtFrame(0x14, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xC, 0, speed);
        break;
    case 0x165:
        Enemy_PlaySoundAtFrame(0x18, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 0xE, 0, speed);
        break;
    }
}

/* Knocks a character down (action 1, substate 0x60, status 8 in place of 0x60) and tells the others; returns 0.
   File 2 only. */
s32 func_006333B0(DrawObjFull *t) {
    t->status &= ~0x68;
    t->status |= 8;
    t->act[0] = 1;
    t->act[1] = 0x60;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 1);
    return 0;
}

/* Once every 30 frames, sends our character's state (message 2) to the others when func_00638BB0 asks for it.
   File 2 only. */
void func_00638EE0(DrawObjFull *t) {
    if (gGame.unk28 == 0) {
        if (gGame.timeF % 30 == 0) {
            if (t->kind == gGame.playerNo) {
                if (func_00638BB0(t) != 0) {
                    serialize_actor_state_message_candidate(t, 2);
                }
            }
        }
    }
}

/* A player's frame counter unkD28 (File 2's 0xD2C): counting unless stopped (-1).
   File 2 only. */
void func_0063AB00(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}

/* Returns the factor on an attack's damage, 1 or 2: offline by the attack's own chance, online by the next bit of the
   character's pattern unkBBF, which is turned by one each time. A 2 shakes our controller.
   File 2 only. */
f32 func_0063C390(DrawObjFull *o, u8 *item) {
    f32 f;
    u8 b;
    u32 bit;

    if (get_session_mode_byte() == 1) {
        b = o->unkBBF;
        bit = b & 1;
        if (bit != 0) {
            f = 2.0f;
        } else {
            f = 1.0f;
        }
        o->unkBBF = b >> 1;
        o->unkBBF |= (u8)((bit & 0xFF) << 7);
        if (D_00726F9C[item[0xD]][0] < 1.0f) {
            f = 1.0f;
        }
    } else {
        f32 v;

        if (item[0xD] >= 100) {
            v = 0.0f;
        } else {
            v = D_00726F9C[item[0xD]][0];
        }
        f = (roll_eight_chances(o, v) & 1) ? 2.0f : 1.0f;
    }
    if (is_locally_controlled_actor(o) == 1) {
        if (!(f <= 1.0f)) {
            start_pad0_vibration(8);
        }
    }
    return f;
}

/* Combines two held items (File 1's combine_items): a recipe that applies at once is done on the spot, anything else
   starts the combine action on the actor. Returns 1 when nothing further is waiting, 0 when the action started.
   File 2 only. */
s32 func_0063D070(DrawObjFull *o, u8 first, u8 second) {
    s32 kind;
    u8 pending;

    if (gRoomItems[first].active == 0) {
        return 1;
    }
    if (gRoomItems[second].active == 0) {
        return 1;
    }
    kind = Item_GetCombineKind(first, second) & 0xFF;
    switch (kind) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        switch (Item_Combine(first, second)) {
        case 3:
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, second);
            break;
        }
        o->weaponKind = Char_GetHeldWeaponKind(o);
        return 1;
    }
    pending = func_005C72C0(o, &first, &second);
    switch (pending) {
    case 0:
    case 0xFF:
        return 1;
    }

    o->motionKind = 0x1C;
    o->act[0] = 1;
    o->act[1] = 0x40;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->unkCAA[0] = first;
    o->unkCAA[1] = second;
    o->act[3] = pending;
    return 0;
}

/* Tells whether the item in the character's hand is item 0x13.
   File 2 only. */
s32 func_0063DF50(DrawObjFull *o) {
    return gRoomItems[o->handItem].itemId == 0x13;
}

/* In scene 0x14, case 0 gives a character flag 0x10000000 and 6 minutes of frames (by the frame rate) in unkC62.
   File 2 only. */
void func_0063E070(DrawObjFull *t, s32 a) {
    if (gOptions.scenario == 0x14) {
        switch (a) {
        case 0:
            t->status |= 0x10000000;
            t->turnTime = gOptions.halfRate ? 0x2A30 : 0x5460;
            break;
        }
    }
}

/* Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x.
   File 2 only. */
#if 0
s32 func_0063E590(f32 *p) {
    s32 r = 0;

    if (p[0] > 0.0f) {
        r |= 2;
    } else if (p[0] < 0.0f) {
        r |= 8;
    }
    if (p[2] > 0.0f) {
        r |= 1;
    } else if (p[2] < 0.0f) {
        r |= 4;
    }
    return r;
}
#endif

/* Returns which of the sides in the actor's mask unk2B (bits as in func_0063E590) a direction points to.
   File 2 only. */
#if 0
s32 func_0063E600(ActorD *t, f32 *dir) {
    Vec3 v;

    v = *(Vec3 *)dir;
    flvecNormalize(&v.x);
    return t->unk2B & func_0063E590(&v.x);
}
#endif

/* Holds motion 0x1011, turning the actor one way in substate 0x4E and the other in 0x4F; a motion change sends it to
   substate 0x4A.
   File 2 only. */
void func_0064BDD0(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x4F:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x22;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->motion != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Holds motion 0x1015, turning the actor one way in substate 0x51 and the other in 0x52; a motion change sends it to
   substate 0x4A.
   File 2 only. */
void func_0064BF20(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x52:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x24;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->motion != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Finishes a head-look request: when the flag at 0xB54 bit 2 is set it clears it and re-runs Char_UpdateHeadLook
   (mode 0 while 0xB48 is 2, else mode 4 and the frame counter reset to -1); with no frames left it stores the head
   angles from the 0x34 target's two floats.
   File 2 only. */
void func_0064A530(DrawObjFull *o) {
    FlagView *v = (FlagView *)o;
    s32 flags = v->flags;
    u8 *m;

    if (flags & 4) {
        v->flags = flags & ~4;
        if (o->lookAtKind == 2) {
            Char_UpdateHeadLook(o, 0);
            return;
        }
        if (o->lookFrames == 0) {
            o->lookMode = 0;
            o->lookTime = 0;
            o->lookFrames = -1;
            Char_UpdateHeadLook(o, 4);
            return;
        }
    }
    if (o->lookFrames != 0) {
        if (o->lookFrames == -1) {
            Char_UpdateHeadLook(o, 4);
            return;
        }
        o->lookMode = 0;
        o->lookTime = 0;
        Char_UpdateHeadLook(o, 4);
        o->lookFrames = -1;
        return;
    }
    m = (u8 *)o->model;
    o->headAngle[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / kTwoPi;
    o->headAngle[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / kTwoPi;
}

/* In rooms 0x15 to 0x17, when the event flag numbered by the room variant is up, hides the actor and puts it in action
   1; in room 0xA variant 0x20 it only hides the actor while the byte at 0x3B31D5 is 3.
   File 2 only. */
void func_00653F50(ActorF2 *a) {
    s32 area = gOptions.scenario;
    u32 id;
    u32 word;

    if (area >= 0x15 && area < 0x18) {
        id = gOptions.room;
        word = gEventFlags[(s32)id >> 5];
        if (word & (1 << (id & 0x1F))) {
            a->visible = 0;
            a->contactFlags |= 1;
            a->act[0] = 1;
            a->act[3] = 0;
            a->act[2] = 0;
            a->act[1] = 0;
        }
    } else if (area == 0xA && gOptions.room == 0x20 && *(u8 *)gRoomCamerasCurrent == 3) {
        a->visible = 0;
    }
}

/* Hides the actor and keeps it flagged; its first phase also clears unk4E4.
   File 2 only. */
void func_006586C0(Thing *t) {
    t->moveFlags |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->rootMove[2] = 0;
        t->rootMove[1] = 0;
        t->rootMove[0] = 0;
    }
}

/* Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise.
   File 2 only. */
void func_00658B00(Thing *t) {
    t->act[0] = 1;
    if ((random_number(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

/* Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise.
   File 2 only. */
void func_00658B50(Thing *t) {
    t->act[0] = 1;
    if ((random_number(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

/* Sends the enemy to action 1, substate 0xD while it is more than 50 units short of x 0x2CE0, otherwise to substate 0
   once func_0065AC00 returns 0.
   File 2 only. */
void func_00658BA0(Thing *t) {
    if ((f32)0x2CE0 - t->pos[0] > 50.0f) {
        t->act[0] = 1;
        t->act[1] = 0xD;
    } else {
        if ((s8)func_0065AC00() == 0) {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    }
}

/* Throws the actor up at speed v: sets that speed and the gravity (the frame rate's factor), and the timer to the
   frames until it is h below where it started.
   File 2 only. */
void func_0065A050(Thing *t, f32 h, f32 v) {
    f32 gravity = gFrameStep;

    FIELD(t, f32, 0xD1C) = v;
    t->unkD0 = gravity;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * gravity * h)) / gravity;
}

/* Motion events of things of kind 0x1D: the sounds and attacks of each motion as its listed frames pass.
   File 2 only. */
void func_0065B730(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if ((t->unk92 & 1) != 0) {
            Enemy_PlaySoundAtFrame(0x2C, t, 0x33, 0, speed);
            Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(0x30, t, 0x33, 0, speed);
            Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        }
        break;
    case 0x65:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x32, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        break;
    case 0x6E:
        Enemy_PlayEitherSoundAtFrame(0x18, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x72, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0xB8, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x112, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x170, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x1D2, t, 0, 0xF, 1, speed);
        break;
    case 0x73:
        Enemy_PlayEitherSoundAtFrame(0x5C, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x96, t, 0, 0xF, 1, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x33, 1, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2C, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x56, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 9, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x6A, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x8A, t, 2, 0, speed);
        break;
    case 0xC9:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xA, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0x50, t, 0, 0xF, 1, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 9, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0x94, t, 0, 0xF, 1, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xA, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0xDA, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x116, t, 0, 0xF, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2A, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x68, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x80, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xB2, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x18, t, 4, 0x11, 0, speed);
        break;
    case 0x136:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x50, t, 4, 0x11, 0, speed);
        break;
    case 0x13D:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x52, t, 4, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x3C, t, 4, 0x11, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0xBE, t, 4, 0x11, 0, speed);
        /* falls through: motion 0x137 also plays the sounds of motion 0x13E */
    case 0x13E:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x44, t, 4, 0x11, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0xAA, t, 4, 0x11, 0, speed);
        break;
    }
}

/* Motion events of things of kind 0x12: the sounds, attacks and effects of each motion as its listed frames pass.
   File 2 only. */
void func_0065BE00(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x34, t, 8, 2, speed);
            func_0065C9F0(0x5E, t, 8, 2, speed);
            func_0065C9F0(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x30, t, 8, 2, speed);
            func_0065C9F0(0x54, t, 8, 2, speed);
            func_0065C9F0(0x8C, t, 8, 2, speed);
        }
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x16, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 0, 2, speed);
        break;
    case 0x96:
        func_0065C9F0(0xA, t, 0, 2, speed);
        func_0065C9F0(0x18, t, 0, 2, speed);
        break;
    case 0x97:
        func_0065C9F0(0x14, t, 0, 2, speed);
        func_0065C9F0(0x20, t, 0, 2, speed);
        func_0065C9F0(0x2A, t, 0, 2, speed);
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 0, 2, speed);
        func_0065C9F0(0x50, t, 0, 2, speed);
        func_0065C9F0(0x5C, t, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9E:
        func_0065C9F0(1, t, 2, 0, speed);
        func_0065CA90(1, t, t->unkB8, speed);
        break;
    case 0x9D:
    case 0x9F:
        func_0065C9F0(2, t, 3, 0, speed);
        break;
    case 0xC9:
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x1A, t, 0, 2, speed);
        func_0065C9F0(0x24, t, 0, 2, speed);
        func_0065C9F0(0x2E, t, 0, 2, speed);
        func_0065C9F0(0x3C, t, 0, 2, speed);
        break;
    case 0x101:
        func_0065C9F0(0xE, t, 2, 0, speed);
        break;
    case 0x102:
        func_0065C9F0(0x32, t, 0xC, 0, speed);
        break;
    case 0x103:
        func_0065C9F0(0x2C, t, 0xF, 0, speed);
        break;
    case 0x105:
        func_0065C9F0(0x18, t, 0, 2, speed);
        func_0065C9F0(0x28, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 3, 0, speed);
        func_0065C9F0(0x44, t, 0xA, 0, speed);
        func_0065C9F0(0x56, t, 0, 2, speed);
        func_0065C9F0(0x58, t, 0xA, 0, speed);
        func_0065C9F0(0x66, t, 0, 2, speed);
        func_0065C9F0(0x74, t, 0, 2, speed);
        break;
    case 0x106:
        func_0065C9F0(0x18, t, 0xE, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x22, speed);
        break;
    case 0x109:
        func_0065C9F0(4, t, 2, 0, speed);
        func_0065CA90(4, t, t->unkB8, speed);
        break;
    case 0x136:
        func_0065C9F0(4, t, 4, 0, speed);
        func_0065C9F0(0x38, t, 8, 2, speed);
        break;
    case 0x137:
        func_0065C9F0(0x1A, t, 2, 0, speed);
        break;
    case 0x13A:
        func_0065C9F0(0xC, t, 8, 2, speed);
        func_0065C9F0(0x18, t, 8, 2, speed);
        break;
    case 0x13B:
        func_0065C9F0(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        func_0065C9F0(0xA, t, 7, 0, speed);
        func_0065C9F0(0x40, t, 4, 0, speed);
        func_0065C9F0(0x4C, t, 4, 0, speed);
        func_0065C9F0(0x62, t, 4, 0, speed);
        break;
    }
}

/* Motion events of a thing: the sounds, effects and camera shake of motions 0x64, 0x65, 0xAF to 0xB1, 0x107, 0x108
   and 0x147. Nothing in GAME.BIN calls it.
   File 2 only. */
void func_0065C450(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x34, t, 8, 2, speed);
            func_0065C9F0(0x5E, t, 8, 2, speed);
            func_0065C9F0(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x30, t, 8, 2, speed);
            func_0065C9F0(0x54, t, 8, 2, speed);
            func_0065C9F0(0x8C, t, 8, 2, speed);
        }
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x16, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 0, 2, speed);
        break;
    case 0xAF:
        func_0065C9F0(0x44, t, 0, 2, speed);
        func_0065C9F0(0x5E, t, 0, 2, speed);
        break;
    case 0xB0:
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x46, t, 0, 2, speed);
        func_0065C9F0(0x64, t, 0, 2, speed);
        break;
    case 0xB1:
        func_0065C9F0(0x14, t, 0, 2, speed);
        func_0065C9F0(0x28, t, 0, 2, speed);
        func_0065C9F0(0x38, t, 0, 2, speed);
        func_0065C9F0(0x4A, t, 0, 2, speed);
        break;
    case 0x107:
        func_0065C9F0(0x1C, t, 0, 2, speed);
        func_0065C9F0(0x26, t, 8, 2, speed);
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x48, t, 0, 2, speed);
        func_0065C9F0(0x60, t, 0, 2, speed);
        func_0065C9F0(0x70, t, 0, 2, speed);
        func_0065C9F0(0x78, t, 0, 2, speed);
        break;
    case 0x108:
        func_0065C9F0(0x2C, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 0xA, 0, speed);
        func_0065C9F0(0x42, t, 0, 2, speed);
        func_0065C9F0(0x4A, t, 0, 2, speed);
        func_0065C9F0(0x54, t, 0, 2, speed);
        func_0065C9F0(0x88, t, 0, 2, speed);
        func_0065C9F0(0xA0, t, 0, 2, speed);
        func_0065C9F0(0xA4, t, 0xA, 0, speed);
        func_0065C9F0(0xB2, t, 0, 2, speed);
        func_0065C9F0(0xD2, t, 0, 2, speed);
        func_0065C9F0(0xEA, t, 0, 2, speed);
        break;
    case 0x147:
        func_0065C9F0(2, t, 7, 0, speed);
        func_0065C9F0(0x12, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 2, 0, speed);
        func_0065C9F0(0x38, t, 0, 2, speed);
        func_0065C9F0(0x50, t, 2, 0, speed);
        func_0065C9F0(0x112, t, 4, 0, speed);
        func_0065C9F0(0x12C, t, 4, 0, speed);
        func_0065C9F0(0x148, t, 4, 0, speed);
        if (animation_event_crosses_frame_candidate_00543460(t, 0, 274.0f, speed)) {
            func_00595390(0, 0, 6, 1, 4.0f);
        }
        func_0065C9F0(0x112, t, 7, 0, speed);
        func_0065CA90(0x112, t, t->unkB8, speed);
        func_0065CA90(0x12C, t, t->unkB8, speed);
        func_0065CA90(0x148, t, t->unkB8, speed);
        break;
    }
}

/* Clears bit 0 of byte 7 in the non-player character record with the given unk4 and unk3; returns 1 if there is one.
   File 2 only. */
s32 func_00663960(s32 a, s32 b) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (a == D_003614F0[i].unk4 && b == D_003614F0[i].unk3) {
            D_003614F0[i].unk7 &= 0xFE;
            return 1;
        }
    }
    return 0;
}

/* Motion events of things of kind 0x13: the sounds, attacks and hit effects of each motion as its listed frames
   pass.
   File 2 only. */
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x66:
        if (t->unk9 == 6) {
            Enemy_SpawnFloorEffectAtFrame(0x4E, t, 4, 0, 0x10, speed);
        }
        Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 4, 0, speed);
        break;
    case 0x68:
        Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed);
        break;
    case 0x6E:
        Enemy_PlayVariedSoundAtFrame(0x82, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xC2, t, 0, 1, speed);
        break;
    case 0x6F:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x56, t, 0, 1, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(4, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x30, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x40, t, 9, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4C, t, 0, 1, speed);
        Enemy_SpawnFloorEffectAtFrame(0x42, t, 4, 0, 0x10, speed);
        Enemy_SpawnFloorEffectAtFrame(0x48, t, 4, 0, 0x10, speed);
        Enemy_SpawnFloorEffectAtFrame(0x4E, t, 4, 0, 0x10, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0x46, speed);
        Enemy_PlayVariedSoundAtFrame(0x72, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x86, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xAC, t, 0, 1, speed);
        break;
    case 0xC9:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0x8A, speed);
        Enemy_PlayVariedSoundAtFrame(0x14, t, 0, 1, speed);
        Enemy_SpawnFloorEffectAtFrame(0x14, t, 1, 0, 0x11, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 2, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x54, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x4A, t, 0, 0x47, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x32, t, 5, 0, speed);
        break;
    case 0xD2:
        if (t->unk8 == 3) {
            Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        }
        Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed);
        break;
    case 0xD3:
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x3C, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 7, 0, speed);
        break;
    case 0xD4:
        Enemy_PlaySoundAtFrame(0xE, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xDE, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0x10, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x3E, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x78, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x9E, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xEC, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x11C, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x152, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x172, t, 0xF, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0x172, t, 0, 0, 0x11, speed);
        break;
    }
}

/* Clears the actor's "told the others" byte and runs the handler for its current substate.
   File 2 only. */
void func_006FE5E0(Thing *t) {
    t->toldOthers = 0;
    jtbl_24A580[t->act[1]](t);
}

/* Sets flag 1 on the actor and runs the handler for its current substate.
   File 2 only. */
void func_00701BC0(Thing *t) {
    t->enemyFlags |= 1;
    jtbl_24A578[t->act[1]](t);
}

/* Tells whether the check of the way 40 units ahead of the actor succeeds.
   File 2 only. */
s32 func_00702650(Thing *t) {
    return func_00702680(t, 40.0f) != 0;
}

/* Gives an NPC flag 0x4000 and puts it into state 0.
   File 2 only. */
void func_00703A00(ActorF2 *n) {
    n->unkBB8 |= 0x4000;
    ActorF2_EnterState(n, 0);
}

/* Clears the actor's "told the others" byte and runs the handler for its current substate.
   File 2 only. */
void func_00703ED0(Thing *t) {
    t->toldOthers = 0;
    jtbl_24A5A8[t->act[1]](t);
}

/* Clears the actor's "told the others" byte and runs the handler for its current substate.
   File 2 only. */
void func_007043D0(Thing *t) {
    t->toldOthers = 0;
    jtbl_24A5B8[t->act[1]](t);
}

/* Sets flags 0x201 on the actor and runs the handler for its current substate.
   File 2 only. */
void func_00708010(Thing *t) {
    t->enemyFlags |= 0x201;
    jtbl_24A5B0[t->act[1]](t);
}

/* Tells whether the check of the way 40 units ahead of the actor succeeds.
   File 2 only. */
s32 func_00708AF0(Thing *t) {
    return func_00708B20(t, 40.0f) != 0;
}
