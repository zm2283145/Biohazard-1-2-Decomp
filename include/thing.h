#ifndef THING_H
#define THING_H

#include "common.h"
#include "model.h"
#include "enemy.h"

typedef struct {
    f32 v[4];
} Vec4f;

/* A push on a thing (0x12 bytes). */
#pragma pack(2)
typedef struct {
    s16 v; /* 0x00 */
    u8 unk2[4];
    f32 unk6; /* 0x06 */
    u8 unkA[7];
    u8 arg; /* 0x11 */
} ThingPush;
#pragma pack()

/* A motion layer of a thing. */
typedef struct {
    f32 unk0; /* 0x00: the frame it started on */
    u8 unk4[0xE - 0x4];
    s16 frame; /* 0x0E: its motion */
    u8 unk10[0x20 - 0x10];
} ThingLayer;

/* The room's things (0xD90 bytes, pool D_003FFCA0): the enemies its enemy sets place. */
typedef struct Thing {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003: the enemy type (D_00357500) */
    u8 unk4; /* 0x004 */
    u8 unk5; /* 0x005 */
    u8 index; /* 0x006: in D_003FFCA0 */
    u8 pad007;
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    u8 unkC[2]; /* 0x00C */
    s16 unkE; /* 0x00E: (a timer) */
    u8 unk10[2];
    s16 unk12; /* 0x012: (a countdown, periodically_recompute_target_heading_and_return_limited_turn_step_candidate) */
    void *update; /* 0x014: (per kind) */
    void *draw; /* 0x018 */
    struct Thing *next; /* 0x01C */
    struct Thing *prev; /* 0x020 */
    void *target; /* 0x024: the player (or enemy) it goes for */
    u8 pad028[0x031 - 0x028];
    u8 slot; /* 0x031: its model (D_0042A2C0) */
    u8 unk32; /* 0x032 */
    u8 variant; /* 0x033 */
    Slot1468 *model; /* 0x034 */
    f32 pos[3]; /* 0x038 */
    f32 prevPos[3]; /* 0x044: pos when the frame began */
    f32 mtx[16]; /* 0x050: rotation (from rot) */
    s16 rot[3]; /* 0x090 */
    s16 unk96; /* 0x096 */
    u8 pad098[0x09A - 0x098];
    s16 unk9A; /* 0x09A: (a turn speed) */
    u8 pad09C[0x0A0 - 0x09C];
    s16 prevRot[4]; /* 0x0A0: rot when the frame began */
    u8 pad0A8[0x0B4 - 0x0A8];
    f32 scale[3]; /* 0x0B4 */
    u8 pad0C0[0x0CC - 0x0C0];
    f32 unkCC; /* 0x0CC: (a speed) */
    f32 unkD0; /* 0x0D0 */
    f32 unkD4; /* 0x0D4 */
    u8 pad0D8[0x0F0 - 0x0D8];
    f32 unkF0; /* 0x0F0 */
    u8 parts[0x4B]; /* 0x0F4: per model part, drawn */
    u8 unk13F; /* 0x13F: set while it has a hit to answer */
    u8 parts2[0x30]; /* 0x140 */
    f32 unk170; /* 0x170: the floor's height */
    u8 unk174; /* 0x174: the floor's kind */
    u8 pad175[0x190 - 0x175];
    u32 unk190; /* 0x190 */
    u32 unk194; /* 0x194 */
    u8 pad198;
    s8 unk199; /* 0x199 */
    u8 pad19A[0x1A8 - 0x19A];
    void *unk1A8; /* 0x1A8 */
    Vec4f unk1AC; /* 0x1AC */
    Vec4f unk1BC; /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    void *unk1D8; /* 0x1D8 */
    void *unk1DC; /* 0x1DC: -> unkAEC */
    u8 pad1E0[0x1E2 - 0x1E0];
    u16 scenario; /* 0x1E2 */
    ThingLayer layers[4]; /* 0x1E4: motion layers */
    u8 pad264[0x4E4 - 0x264];
    f32 unk4E4[3]; /* 0x4E4: (a speed, consume_motion_x_distance_budget_and_set_phase_when_nonpositive) */
    u8 pad4F0[0x514 - 0x4F0];
    void *motions[2]; /* 0x514: (D_0048E620) */
    EnemyMotions *anims; /* 0x51C: (D_0048FDB0) */
    s16 unk520; /* 0x520 */
#ifdef VERSION_F2
    s8 unk524; /* 0x522: File 2's hp ... unk554 sit 4 bytes lower (include/object.h, OBJ_FIELDS_522) */
    u8 pad523[0x540 - 0x523];
#else
    u8 pad522[0x524 - 0x522];
    s8 unk524; /* 0x524 */
    u8 pad525[0x544 - 0x525];
#endif
    s16 hp; /* 0x544 */
    s16 maxHp; /* 0x546 */
    u8 pad548[0x54A - 0x548];
    u16 unk54A; /* 0x54A */
    u8 pad54C;
    u8 unk54D; /* 0x54D */
    u8 unk54E; /* 0x54E */
    u8 pad54F[0x551 - 0x54F];
    u8 unk551; /* 0x551 */
    u8 unk552; /* 0x552: the bone others look at */
    u8 shadow; /* 0x553 */
    u8 unk554; /* 0x554 */
#ifdef VERSION_F2
    u8 pad555[0xAA8 - 0x551];
#else
    u8 pad555[0xAA8 - 0x555];
#endif
    f32 unkAA8; /* 0xAA8: gravity */
    u8 padAAC[0xAB8 - 0xAAC];
    u8 interactionActive; /* 0xAB8 */
    u8 interactionKind; /* 0xAB9 */
    u8 padABA;
    u8 interactionModel; /* 0xABB */
    Vec3 interactionPos; /* 0xABC */
    s32 interactionYaw; /* 0xAC8 */
    u8 padACC[0xAEC - 0xACC];
    u8 unkAEC[4]; /* 0xAEC */
    u8 padAF0[0xB1D - 0xAF0];
/* File 2 lays out the rest of a thing differently (offsets in the comments are File 1's). Its member offsets were measured from
   the two games' same functions (each load and store); members no function has shown yet are shifted like their nearest
   measured neighbour, so one of them may still be off. */
#ifdef VERSION_F2
    u8 f2padB1D[0x18];
    u8 unkB1D; /* 0xB1D: (Thing_TakeCandidateTarget) the candidate's number */
    u8 unkB1E; /* 0xB1E */
    u8 f2padB37[0x5];
    void *unkB24; /* 0xB24: a candidate target */
    f32 unkB28[3]; /* 0xB28: carried along (0x54A bit 5) */
    u8 f2padB4C[0x64];
    u8 set; /* 0xB98: its D_0071A030 entry */
    u8 f2padBB1[0x1];
    u8 unkB9A; /* 0xB9A */
    u8 unkB9B; /* 0xB9B */
    u8 unkB9C; /* 0xB9C */
    u8 unkB9D; /* 0xB9D */
    u8 unkB9E; /* 0xB9E */
    s8 unkB9F; /* 0xB9F */
    u8 unkBA0; /* 0xBA0: (choose_variant_e_state7_or_rotate_followup_candidate) its next step */
    u8 unkBA1; /* 0xBA1 */
    u8 f2padBBA[0x1];
    u8 unkBA3; /* 0xBA3 */
    u8 unkBA4; /* 0xBA4 */
    u8 unkBA5; /* 0xBA5 */
    s8 unkBA6; /* 0xBA6 */
    u8 unkBA7; /* 0xBA7 */
    u8 unkBA8; /* 0xBA8 */
    u8 unkBA9; /* 0xBA9 */
    u8 unkBAA; /* 0xBAA */
    u8 f2padBC3[0x1];
    u8 unkBAC[10]; /* 0xBAC */
    u8 unkBB6[4]; /* 0xBB6 */
    u16 def; /* 0xBBA: its D_00357500[kind].defs entry */
    u8 f2padBD4[0x10];
    f32 unkBCC; /* 0xBCC */
    f32 unkBD0; /* 0xBD0 */
    f32 unkBD4; /* 0xBD4: distance to its target */
    u8 f2padBF0[0x4];
    s16 unkBD8; /* 0xBD8: its target's direction, relative to its heading */
    s16 unkBDA; /* 0xBDA */
    s16 unkBDC; /* 0xBDC */
    u8 f2padBFA[0x2];
    u8 unkBE8[4]; /* 0xBE8 */
    s16 unkBF8[2][10]; /* 0xBF8 */
    u8 f2padC28[0x15];
    s8 unkC20; /* 0xC20 */
    s8 unkC21; /* 0xC21 */
    s8 unkC22; /* 0xC22 */
    s8 unkC23; /* 0xC23 */
    u8 unkC24; /* 0xC24 */
    s8 unkC25; /* 0xC25 */
    u8 unkC26; /* 0xC26 */
    u8 unkC27; /* 0xC27 */
    u8 unkC28; /* 0xC28 */
    u8 unkC29; /* 0xC29 */
    u8 unkC2A; /* 0xC2A */
    u8 f2padC48[0x1];
    u8 unkC2B; /* 0xC2B */
    u8 unkC2C; /* 0xC2C: told the others (send_once_actor_event_from_four_scenario_tables_candidate) */
    u8 f2padC4B[0x1];
    s16 unkC2E; /* 0xC2E */
    s16 unkC30; /* 0xC30 */
    f32 unkC40; /* 0xC40: the start frame of the next motion 0x1A */
    s8 unkC36; /* 0xC36 */
    u8 unkC37; /* 0xC37 */
    u8 unkC38; /* 0xC56 in File 2 (tick_enemy_with_animated_move) */
    u8 unkC39; /* 0xC39: its route point (unkC44) is set */
    f32 unkC3C; /* 0xC3C: unkBD4 last frame */
    u8 f2padC5C[4];
    u8 unkC44[0xC8C - 0xC60]; /* File 2 route at 0xC60 (Nav_GetNodePos) */
    Vec4f unkC70; /* 0xC70 */
    u8 unkC80; /* 0xC80 */
    u8 f2padC9D[0x1];
    u8 unkC82; /* 0xC82 */
    u8 unkC83; /* 0xC83: its target is out of view */
    s8 unkC84; /* 0xC84 */
    u8 unkC85; /* 0xC85 */
    u8 unkC86; /* 0xC86 */
    u8 unkC87; /* 0xC87 */
    u8 unkC88; /* 0xC88 */
    u8 unkC89; /* 0xC89 */
    u8 unkC8A; /* 0xC8A */
    u8 unkC8B; /* 0xC8B */
    s32 unkC8C; /* 0xC8C */
    s32 unkC90; /* 0xC90 */
    s32 unkC94; /* 0xC94 */
    s8 unkC98; /* 0xC98 */
    u8 f2padCB5[0x1];
    u8 unkC9A; /* 0xC9A */
    u8 unkC9B; /* 0xC9B */
    u8 unkC9C; /* 0xC9C */
    s8 unkC9D; /* 0xC9D: frames to the next look at its target */
    u8 f2padCBA[0x2];
    s8 unkCA0; /* 0xCA0 */
    u8 unkCA1; /* 0xCA1 */
    u8 f2padCBE[0x26];
    u8 color[4]; /* 0xCCC */
    u8 f2padCE8[0x16];
    u8 unkCE6; /* 0xCE6 */
    u8 f2padCFF[0x11];
    ThingPush pushA; /* 0xCF8 */
    ThingPush pushB; /* 0xD0A */
    u8 unkD1C[0x10]; /* 0xD1C */
    u8 unkD2C; /* 0xD2C */
    u8 f2padD45[0x13];
    u8 unkD40; /* 0xD40 */
    u8 f2padD59[0x4];
    s8 unkD45; /* 0xD45 */
    u8 f2padD5E[0x2];
    s16 unkD48; /* 0xD48 */
    u8 f2padD62[0x4];
    s16 unkD4E; /* 0xD4E: the hp it staggers at */
    u8 f2padD68[0x5];
    u8 unkD55; /* 0xD55 */
    u8 f2padD6E[0x13];
    u8 unkD65; /* 0xD65 */
    u8 f2padD82[0x2];
    u8 unkD68; /* 0xD68 */
    u8 f2padD85[0xD93 - 0xD85];
    u8 unkD7B; /* 0xD93 in File 2 (lookup_room_relocation, saved in EnemySet.unk39) */
    u8 unkD78; /* 0xD78 */
    u8 f2padD95[0xD99 - 0xD95];
    u8 unkD7D; /* 0xD7D: standing on a kind-0x81 floor */
    u8 f2padD9A[0x12];
#else
    u8 unkB1D; /* 0xB1D: (Thing_TakeCandidateTarget) the candidate's number */
    u8 unkB1E; /* 0xB1E */
    u8 padB1F[0xB24 - 0xB1F];
    void *unkB24; /* 0xB24: a candidate target */
    f32 unkB28[3]; /* 0xB28: carried along (0x54A bit 5) */
    u8 padB34[0xB98 - 0xB34];
    u8 set; /* 0xB98: its D_0071A030 entry */
    u8 padB99[0xB9A - 0xB99];
    u8 unkB9A; /* 0xB9A */
    u8 unkB9B; /* 0xB9B */
    u8 unkB9C; /* 0xB9C */
    u8 unkB9D; /* 0xB9D */
    u8 unkB9E; /* 0xB9E */
    s8 unkB9F; /* 0xB9F */
    u8 unkBA0; /* 0xBA0: (choose_variant_e_state7_or_rotate_followup_candidate) its next step */
    u8 unkBA1; /* 0xBA1 */
    u8 padBA2[0xBA3 - 0xBA2];
    u8 unkBA3; /* 0xBA3 */
    u8 unkBA4; /* 0xBA4 */
    u8 unkBA5; /* 0xBA5 */
    s8 unkBA6; /* 0xBA6 */
    u8 unkBA7; /* 0xBA7 */
    u8 unkBA8; /* 0xBA8 */
    u8 unkBA9; /* 0xBA9 */
    u8 unkBAA; /* 0xBAA */
    u8 padBAB[0xBAC - 0xBAB];
    u8 unkBAC[10]; /* 0xBAC */
    u8 unkBB6[4]; /* 0xBB6 */
    u16 def; /* 0xBBA: its D_00357500[kind].defs entry */
    f32 unkBBC; /* 0xBBC: the distance at which it stops chasing */
    u8 padBC0[0xBCC - 0xBC0];
    f32 unkBCC; /* 0xBCC */
    f32 unkBD0; /* 0xBD0 */
    f32 unkBD4; /* 0xBD4: distance to its target */
    s16 unkBD8; /* 0xBD8: its target's direction, relative to its heading */
    s16 unkBDA; /* 0xBDA */
    s16 unkBDC; /* 0xBDC */
    u8 padBDE[0xBE8 - 0xBDE];
    u8 unkBE8[4]; /* 0xBE8 */
    u8 padBEC[0xBF8 - 0xBEC];
    s16 unkBF8[2][10]; /* 0xBF8 */
    s8 unkC20; /* 0xC20 */
    s8 unkC21; /* 0xC21 */
    s8 unkC22; /* 0xC22 */
    s8 unkC23; /* 0xC23 */
    u8 unkC24; /* 0xC24 */
    s8 unkC25; /* 0xC25 */
    u8 unkC26; /* 0xC26 */
    u8 unkC27; /* 0xC27 */
    u8 unkC28; /* 0xC28 */
    u8 unkC29; /* 0xC29 */
    u8 unkC2A; /* 0xC2A */
    u8 unkC2B; /* 0xC2B */
    u8 unkC2C; /* 0xC2C: told the others (send_once_actor_event_from_four_scenario_tables_candidate) */
    u8 padC2D;
    s16 unkC2E; /* 0xC2E */
    s16 unkC30; /* 0xC30 */
    u8 padC32[0xC36 - 0xC32];
    s8 unkC36; /* 0xC36 */
    u8 unkC37; /* 0xC37 */
    u8 unkC38; /* 0xC38: the pickup it is heading for */
    u8 unkC39; /* 0xC39: its route point (unkC44) is set */
    u8 padC3A[0xC3C - 0xC3A];
    f32 unkC3C; /* 0xC3C: unkBD4 last frame */
    f32 unkC40; /* 0xC40: the start frame of the next motion 0x1A */
    u8 unkC44[0xC70 - 0xC44]; /* 0xC44: (its route, Nav_GetNodePos) */
    Vec4f unkC70; /* 0xC70 */
    u8 unkC80; /* 0xC80 */
    u8 padC81;
    u8 unkC82; /* 0xC82 */
    u8 unkC83; /* 0xC83: its target is out of view */
    s8 unkC84; /* 0xC84 */
    u8 unkC85; /* 0xC85 */
    u8 unkC86; /* 0xC86 */
    u8 unkC87; /* 0xC87 */
    u8 unkC88; /* 0xC88 */
    u8 unkC89; /* 0xC89 */
    u8 unkC8A; /* 0xC8A */
    u8 unkC8B; /* 0xC8B */
    s32 unkC8C; /* 0xC8C */
    s32 unkC90; /* 0xC90 */
    s32 unkC94; /* 0xC94 */
    s8 unkC98; /* 0xC98 */
    u8 padC99;
    u8 unkC9A; /* 0xC9A */
    u8 unkC9B; /* 0xC9B */
    u8 unkC9C; /* 0xC9C */
    s8 unkC9D; /* 0xC9D: frames to the next look at its target */
    u8 padC9E[0xCA0 - 0xC9E];
    s8 unkCA0; /* 0xCA0 */
    u8 unkCA1; /* 0xCA1 */
    u8 padCA2[0xCA4 - 0xCA2];
    f32 unkCA4[3]; /* 0xCA4: pos to restore when the slide ends */
    f32 unkCB0[3]; /* 0xCB0: the slide step per frame */
    s16 unkCBC; /* 0xCBC: slide frames left */
    s16 unkCBE; /* 0xCBE: heading to restore */
    s16 unkCC0; /* 0xCC0: heading step per frame */
    u8 unkCC2[4]; /* 0xCC2: act to restore */
    s16 unkCC6; /* 0xCC6 */
    s16 unkCC8; /* 0xCC8 */
    u8 padCCA[0xCCC - 0xCCA];
    u8 color[4]; /* 0xCCC */
    u8 padCD0[0xCD8 - 0xCD0];
    u8 unkCD8[0xCE6 - 0xCD8]; /* 0xCD8 */
    u8 unkCE6; /* 0xCE6 */
    u8 padCE7[0xCF8 - 0xCE7];
    ThingPush pushA; /* 0xCF8 */
    ThingPush pushB; /* 0xD0A */
    u8 unkD1C[0x10]; /* 0xD1C */
    u8 unkD2C; /* 0xD2C */
    u8 padD2D[0xD40 - 0xD2D];
    u8 unkD40; /* 0xD40 */
    u8 padD41[0xD45 - 0xD41];
    s8 unkD45; /* 0xD45 */
    u8 padD46[0xD48 - 0xD46];
    s16 unkD48; /* 0xD48 */
    u8 padD4A[0xD4E - 0xD4A];
    s16 unkD4E; /* 0xD4E: the hp it staggers at */
    u8 padD50[0xD55 - 0xD50];
    u8 unkD55; /* 0xD55 */
    u8 padD56[0xD58 - 0xD56];
    s8 unkD58; /* 0xD58 */
    u8 padD59[0xD5B - 0xD59];
    s8 unkD5B; /* 0xD5B */
    u8 padD5C[0xD65 - 0xD5C];
    u8 unkD65; /* 0xD65 */
    u8 padD66[0xD68 - 0xD66];
    u8 unkD68; /* 0xD68 */
    u8 padD69[0xD78 - 0xD69];
    u8 unkD78; /* 0xD78 */
    u8 padD79[0xD7B - 0xD79];
    u8 unkD7B; /* 0xD7B: (func_006651B0) tries */
    u8 padD7C;
    u8 unkD7D; /* 0xD7D: standing on a kind-0x81 floor */
    u8 padD7E[0xD90 - 0xD7E];
#endif
} Thing;                /* 0xD90 */

#endif
