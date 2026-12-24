// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_head_look_f2.c */
/* Where the heads of the characters turn to look. File 1's is in player.c. */

#include "common.h"
#include "enums/actor_type.h"
#include "enums/character.h"
#include "enums/condition.h"
#include "hurt_terminal_step.h"
#include "room_change_decls.h"
#include "movement_2_decls.h"
#include "player_decls.h"
#include "player_head_look_f2.h"

/* A turn in radians, and ANG with it written out: Char_UpdateHeadLook divides by the plain number, not by kTwoPi (the
   linker keeps one copy of both).
   File 2 only. */
#define TWO_PI 6.2831855f
#define ANG_LITERAL(r) ((s16)(0.5f + 65536.0f * (r) / TWO_PI) & 0xFFFF)


/* Turns the head for a frame, by mode: 0 back to the motion's own turn, 1 at the nearest enemy in view within 1000,
   another one after a while, 2 at the room's point, 4 at a place or a character for a number of frames, 5 by the left
   stick, 6 at this machine's player. A hurt or held character's head goes back (mode 0), and motion 0x6B of a player
   puts it straight at once.
   match: the head's three turns are one struct; as three variables they take the registers of o and the bones.
   File 2 only. */
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode) {
    f32 m[4][4];
    s16 ang[3];
    Vec3 from;
    Vec3 tgt;
    Vec3 tmp;
    Vec3 d;
    Vec3 eye;
    Vec3 to;
    s32 dir;
    FlBone **bones;
    DrawObjFull *t;
    DrawObjFull *near;
    DrawObjFull *at;
    DrawObjFull *player;
    f32 dist;
    f32 a;
    struct {
        s16 x, y, z;
    } turn;
    s32 div;
    f32 rate = gOptions.halfRate ? 6 : 12;

    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        return;
    }
    bones = ACTOR_BONES(o);
    if (o->status & 0x40000000) {
        mode = 0;
    }
    if (o->status & 0x48) {
        mode = 0;
    }
    if (o->type == ACTOR_TYPE_PLAYER && o->motionTracks[1].motion == 0x6B) {
        func_00635240(o);
        return;
    }
    if (((s8 *)o->unk204)[0xD] & 0x18) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (o->lookAt == NULL) {
                func_00635240(o);
                return;
            }
            switch (o->character) {
            case CHARACTER_JIM:
            case CHARACTER_ALYSSA:
                switch (o->motionTracks[1].motion) {
                case 0x64:
                    if (o->condition == CONDITION_FINE) {
                        goto turn;
                    }
                    break;
                case 0x6B:
                    if (o->condition == CONDITION_FINE) {
                        return;
                    }
                    break;
                }
                break;
            }
        }
        if (mode != 0) {
            mode = 0;
            o->lookMode = 1;
        }
    }
turn:
    t = o->lookAt;
    turn.x = ANG_LITERAL(bones[0x15]->cur[1][0]);
    turn.y = ANG_LITERAL(bones[0x15]->cur[1][1]);
    turn.z = ANG_LITERAL(bones[0x15]->cur[1][2]);
    if (t != NULL && (t->active == 0 || t->model == NULL)) {
        o->lookAt = NULL;
    }
    switch (mode) {
    case 0:
        if (o->lookMode != 0) {
            o->lookMode = 0;
            if (D_0048BF88[0] != 0) {
                if (o->lookFrames > 0) {
                    o->lookTime = o->lookFrames;
                    o->lookTime = (gOptions.halfRate ? o->lookTime / 2 : o->lookTime) + 1;
                } else {
                    o->lookTime = 10;
                }
            } else {
                o->lookTime = 10;
            }
        }
        if (o->lookMode == 0 && o->lookTime != 0) {
            ang[0] = turn.x;
            ang[1] = turn.y;
            ang[2] = turn.z;
            func_00634F40(o, ang);
            if (o->lookTime == 0) {
                func_00635240(o);
            }
        }
        break;
    case 1:
        near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
        if (o->lookMode == 0) {
            if (o->lookTime != 0) {
                Char_UpdateHeadLook(o, 0);
                break;
            }
            if (o->lookWait == 0) {
                if (o->lookAt == NULL && near == NULL) {
                    break;
                }
                o->lookAt = near;
                o->lookTime = 1;
                div = gOptions.halfRate ? 2 : 1;
                o->lookWait = ((random_number(1) & 0xFFFF) % 120 + 30) / div;
            } else {
                o->lookWait--;
                break;
            }
        }
        at = o->lookAt;
        if (at != NULL) {
            eye = *(Vec3 *)ACTOR_BONES(o)[0x14]->world[3];
            if (at->model == NULL) {
                to = *(Vec3 *)at->pos;
            } else if (ACTOR_BONES(at)[0] != NULL) {
                to = *(Vec3 *)ACTOR_BONES(at)[at->lookBone]->world[3];
            } else {
                to = *(Vec3 *)at->pos;
            }
            d.x = to.x - eye.x;
            d.y = to.y - eye.y;
            d.z = to.z - eye.z;
            dir = func_00346C50(&eye.x, &to.x);
            dist = flvecCalcLength(&d.x);
            a = flAbs((s16)((s16)dir - o->unk92));
            if (a > flAbs(16384.0f)) {
                o->lookTime = 0;
                o->lookWait = 0;
            }
            if (dist > 1000.0f) {
                o->lookTime = 0;
                o->lookWait = 0;
            }
        }
        if (o->lookTime == 0) {
            if (o->lookWait == 0) {
                near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 1, 1000.0f);
                if (near == o->lookAt) {
                    near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
                } else if (near == NULL) {
                    near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
                }
                o->lookMode = 0;
                o->lookAt = near;
                div = gOptions.halfRate ? 2 : 1;
                o->lookWait = ((random_number(1) & 0xFFFF) % 120 + 30) / div;
            } else {
                o->lookWait--;
            }
        }
        t = o->lookAt;
        if (t == NULL) {
            o->lookMode = 1;
            Char_UpdateHeadLook(o, 0);
            break;
        }
        func_00634EE0(t, t->lookBone, &tgt.x);
        flmatInvert(m[0], bones[0x14]->world[0]);
        from.x = bones[0x15]->cur[2][0];
        from.y = bones[0x15]->cur[2][1];
        from.z = bones[0x15]->cur[2][2];
        flvecApplyMat33_2(&tgt.x, m[0]);
        tgt.x += ((Vec3 *)m[3])->x;
        tgt.y += ((Vec3 *)m[3])->y;
        tgt.z += ((Vec3 *)m[3])->z;
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - turn.y;
        ang[2] = turn.z;
        if (o->lookMode != 1) {
            if (flAbs(ang[0] - o->headAngle[0]) > flAbs(ang[1] - o->headAngle[1])) {
                o->lookTime = 1.0f + flAbs(ang[0] - o->headAngle[0]) / (6144.0f / rate);
            } else {
                o->lookTime = 1.0f + flAbs(ang[1] - o->headAngle[1]) / (8192.0f / rate);
            }
        }
        o->lookMode = 1;
        func_00634F40(o, ang);
        break;
    case 2:
        if (o->lookMode == 2 && o->lookTime != 0) {
            o->lookTime--;
            o->headAngle[0] += o->lookStep[0];
            o->headAngle[1] += o->lookStep[1];
            ang[0] = o->headAngle[0];
            ang[1] = o->headAngle[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
            apply_three_signed_angles_to_selected_model_node_matrix40((Actor *)o, 0x15, ang);
            break;
        }
        tgt = *(Vec3 *)D_00477EE8;
        tgt.y += 170.0f;
        func_00634EE0(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - o->unk92;
        o->lookMode = 2;
        break;
    case 4:
        if (o->lookFrames > 0) {
            o->lookTime = o->lookFrames;
            o->lookTime = (gOptions.halfRate ? o->lookTime / 2 : o->lookTime) + 1;
            o->lookMode = 4;
        }
        if (o->lookFrames != 0) {
            switch (o->lookAtKind) {
            case 0:
                tgt = *(Vec3 *)o->lookAtPos;
                break;
            case 1:
                func_00634EE0(o->lookAtChar, 0, &tmp.x);
                func_00634EE0(o->lookAtChar, 2, &tgt.x);
                tgt.y = tmp.y + o->unkB50;
                break;
            }
            func_00634EE0(o, 0x15, &from.x);
            flmatInvert(m[0], bones[0x14]->world[0]);
            flvecApplyMat33_2(&from.x, m[0]);
            from.x += ((Vec3 *)m[3])->x;
            from.y += ((Vec3 *)m[3])->y;
            from.z += ((Vec3 *)m[3])->z;
            flvecApplyMat33_2(&tgt.x, m[0]);
            tgt.x += ((Vec3 *)m[3])->x;
            tgt.y += ((Vec3 *)m[3])->y;
            tgt.z += ((Vec3 *)m[3])->z;
            Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
            ang[0] = -ang[0];
            ang[1] = ang[1] - ANG_LITERAL(bones[0x15]->cur[1][1]);
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / TWO_PI;
            func_00634F40(o, ang);
            break;
        }
        Char_UpdateHeadLook(o, 0);
        break;
    case 5:
        if (o->lookMode != 5) {
            o->lookMode = 5;
            o->lookTime = 1;
            o->headAngle[0] = turn.x;
            o->headAngle[1] = turn.y;
        }
        ang[0] = turn.x + (s16)((f32)(o->ctrl.ly * 0x1800) / 127.0f);
        ang[1] = turn.y - (s16)((f32)(o->ctrl.lx << 13) / 127.0f);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
        func_00634F40(o, ang);
        break;
    case 6:
        if (o->unkFAB == 0) {
            Char_UpdateHeadLook(o, 0);
            break;
        }
        player = &gPlayers[gGame.playerNo];
        if (player == NULL) {
            o->lookMode = 1;
            Char_UpdateHeadLook(o, 0);
        } else if (player->model == NULL) {
            tgt = *(Vec3 *)player->pos;
        } else if (ACTOR_BONES(player)[0] != NULL) {
            tgt = *(Vec3 *)((HeadModel *)player->model)->bones[0x15]->world[3];
        } else {
            tgt = *(Vec3 *)player->pos;
        }
        func_00634EE0(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - o->unk92;
        if (o->lookMode != 6) {
            o->lookTime = 10;
        }
        o->lookMode = 6;
        func_00634F40(o, ang);
        break;
    }
}

