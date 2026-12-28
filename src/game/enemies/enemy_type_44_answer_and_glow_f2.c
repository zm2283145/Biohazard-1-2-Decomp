// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_answer_and_glow_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 44: how it answers a player in reach, sends its parts, and glows after a hit. */

#include "common.h"
#include "enemy_type_44_answer_and_glow_f2.h"

Vec3 D_00750860 = {
    0.0f,
    0.0f,
    -700.0f,
};

Vec3 D_00750870 = {
    -30.0f,
    8.0f,
    -54.3f,
};

/* Turns to the nearest player it can go for and starts the step that fits how far it has to turn. Returns 1 when it
   does.
   Runs when Enemy44_ChooseStep and func_0070D990 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 Enemy44_AnswerNearestPlayer(ActorF2 *o) {
    f32 far = 10000;
    s32 i;
    s32 best = -1;
    DrawObjFull *p = gPlayers;
    f32 d;
    s16 turn;

    if (gGame.playerNo != get_first_room_owner(o->room)) {
        return 0;
    }
    for (i = 0; i < D_0024AFCC; i++, p++) {
        if (p->active != 0 && p->visible != 0 && !(((ActorF2 *)p)->unkBB8 & 0x8DC8) && !Char_IsOutOfGame(p, 0)) {
            d = Thing_GetPlayerDistance(o, (s8)i);
            if (d < far) {
                far = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        turn = Enemy44_GetTurnTo(o, &gPlayers[best]);
        if (turn <= -0x6000 || turn >= 0x6000) {
            func_0070DE40(o, 2, 3);
        } else if (turn >= -0x2000 && turn <= 0x2000) {
            func_0070DE40(o, 1, 7);
            o->act[2] = 10;
        } else {
            func_0070DE40(o, 1, 7);
        }
        o->act[3] = best & 3;
        if (o->unkBCA == 0) {
            o->unkBCA = 1;
        }
        return 1;
    }
    if (o->unkBCA > 0) {
        func_0070DE40(o, 2, 3);
        o->act[3] = 4;
        if (o->unkBCA == 0) {
            o->unkBCA = 1;
        }
        return 1;
    }
    return 0;
}

/* Watches a player, wakes the three actors that wait for it, then sends its six parts one by one.
   Runs as entry 3 of the table that Enemy44_RunUntouchableAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepSendParts(ActorF2 *o) {
    Vec3 back;
    Vec3 mouth;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 0x14);
        o->unkC56 = o->act[3];
        if (o->unkC56 < D_0024AFCC) {
            *(Vec3 *)&o->unkD18 = D_00476E08[o->unkC56].v;
        } else {
            back = D_00750860;
            flvecRotY(&back, 6.2831855f * (s32)(u16)o->rot[1] / 65536.0f);
            func_003404F0(&back, &back, o->pos);
            *(Vec3 *)&o->unkD18 = back;
        }
        o->timer1 += (s16)((s16)o->unk1EC / gFrameStep);
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (o->unkBCA > 0) {
                o->unkBCA--;
            }
            if (o->unkBCA <= 0) {
                ((Enemy44Work *)o)->rest = random_number(1) % 180 + 120;
            }
        }
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->act[2]++;
        }
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 40.0f, 1.0f) != 0) {
            func_0070FDC0(o, 0);
        } else if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 50.0f, 1.0f) != 0) {
            func_0070FDC0(o, 1);
        } else if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 60.0f, 1.0f) != 0) {
            func_0070FDC0(o, 2);
        }
        break;
    case 2:
        o->act[2]++;
        o->contactFlags &= ~1;
        Enemy44_PickMotion(o, 0, 0x16);
        o->unkBC5 = 0;
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 12.0f, 1.0f) != 0) {
            mouth = D_00750870;
            flvecApplyMat33(&mouth, &mouth, ((ModelHead *)o->model)->head);
            func_003404F0(&mouth, &mouth, ((ModelHead *)o->model)->head->pos);
            Effect_SpawnSpill(o, &mouth, 0);
            Enemy44_SendPart(o, o->unkBC5);
            o->unkBC5++;
        } else if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 16.0f, 1.0f) != 0) {
            Enemy44_SendPart(o, o->unkBC5);
            o->unkBC5++;
        } else if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 20.0f, 1.0f) != 0) {
            Enemy44_SendPart(o, o->unkBC5);
            o->unkBC5++;
        } else if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 38.0f, 1.0f) != 0) {
            if (o->unkBC5 < 6) {
                Enemy44_PickMotion(o, 3, 0x16);
                break;
            }
            o->act[2]++;
        }
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            Enemy44_ChooseStep(o);
        }
        break;
    case 4:
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            Enemy44_ChooseStep(o);
        }
        break;
    }
}

/* Runs the motions of its body and its mouth; while it stands or walks the next motion follows by itself.
   Runs when Enemy44_CheckScriptedDeath, Enemy44_StepAppear, Enemy44_StepChase and 14 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed) {
    ActorF2 *o = (ActorF2 *)t;
    s32 next = 0;
    s8 done;

    dispatch_actor_category_cleanup_candidate((DrawObjFull *)o, speed);
    advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, 1, speed);
    done = advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, 0, speed);
    if ((s8)advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, 2, 1.0f) > 0) {
        if (((Enemy44Work *)o)->mouthMotion == 0xC9 || ((Enemy44Work *)o)->mouthMotion == 0xCA) {
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x1E, 2, 0.0f);
        }
    }
    if (o->unkC55 == 1) {
        if (o->motion == 0 || o->motion == 1) {
            if (--o->timer3 < 0) {
                next = 1;
            }
        } else if (done > 0) {
            next = 1;
        }
        if (next != 0) {
            Enemy44_PickMotion(o, 1, o->motion);
        }
    }
    return done;
}

/* Runs a step of an action in which nothing touches its body.
   Runs as entry 2 of the table that Enemy44_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_RunUntouchableAction(ActorF2 *o) {
    if (o->act[2] == 0) {
        *(FourFloats *)&o->unkC8C = *D_0024A608[0];
        *(FourFloats *)o->sphere = *(FourFloats *)&o->unkC8C;
        *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    }
    D_00750820[o->act[1]](o);
}

/* Plays the motion with which it appears, then begins to watch.
   Runs as entry 0 of the table that Enemy44_RunUntouchableAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepAppear(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 10);
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x4B, 1);
        break;
    case 1:
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            o->contactFlags |= 1;
            func_0070DE40(o, 1, 2);
        }
        break;
    }
}

/* Has it change to the glow it is to have, in as many frames as that is far.
   Runs when Enemy44_StepHurt, Enemy44_TakeHit, Enemy44_UpdateGlow and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StartGlowChange(ActorF2 *o) {
    Enemy44Work *t = (Enemy44Work *)o;
    f32 d = t->glowTo - t->glow;

    if (d != 0.0f) {
        if (d > 0.0f) {
            t->glowStep = 0.008333334f * gFrameStep;
        } else {
            t->glowStep = -0.008333334f * gFrameStep;
        }
        t->steps = (s16)(d / t->glowStep) + 1;
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x22, 3, 0.0f);
    }
}

/* Changes its glow a step, tells the others when it has gone, and sizes and lights its body by it; dead, it goes dark.
   Runs when Enemy44_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_UpdateGlow(ActorF2 *o) {
    Enemy44Work *w = (Enemy44Work *)o;
    f32 base;
    f32 wave;
    f32 lit;
    f32 dim;
    Material *m;

    advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, 3, 1.0f);
    if (w->steps > 0) {
        w->steps--;
        w->glow += w->glowStep;
        if ((w->glowStep > 0.0f && w->glow > w->glowTo) || (w->glowStep < 0.0f && w->glow < w->glowTo)) {
            w->glow = w->glowTo;
            w->steps = 0;
        }
        if (o->hp > 0 && w->steps == 0) {
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x23, 3, 0.0f);
        }
    }
    if (D_00760670[o->set].v != 0 && o->act[0] != 3 && o->act[0] != 4) {
        if (w->glow == 0.0f) {
            D_00760670[o->set].v = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x39);
            if (gGame.playerNo == get_first_room_owner(o->room)) {
                ((Enemy44Work *)o)->rest = 0;
                if (o->act[0] == 2 && o->act[1] == 3) {
                    o->unkBCA = 2;
                } else {
                    o->unkBCA = 3;
                }
            }
        }
        if (w->glowTo > 0.0f && w->steps <= 0) {
            if (--o->timer0 < 0) {
                w->glowTo = Enemy44_HurtFirstPart(o, -10);
                Enemy44_StartGlowChange(o);
                o->timer0 = 120 / gFrameStep;
            }
        }
    }
    if (!(w->glowTo < 1.0f) || D_00760670[o->set].v != 0) {
        o->unk54D = 0x31;
        o->lookBone = 0x32;
    } else {
        o->unk54D = 0x2E;
        o->lookBone = 0x2E;
    }
    if (w->glow > 0.0f) {
        flmatScale33((*(Enemy44Model **)&o->model)->bone + 1, 0.5f + 4.0f * w->glow);
    }
    if (o->hp > 0) {
        base = 0.05f + 0.25f * w->glow;
        wave = 0.2f * flSin(o->unkC5C);
        if (wave < -0.05f) {
            wave = -0.05f;
        }
        m = &gMaterials[((Enemy44Model *)o->model)->materials[0]];
        m->col1[0] = m->col1[1] = m->col1[2] = base + wave;
        o->unkC5C += 0.10471976f * gFrameStep;
        if (o->unkC5C > 6.2831855f) {
            o->unkC5C = 0.0f;
        }
    } else if (w->fade > 0) {
        lit = 0.3f;
        dim = 0.0f;
        w->fade--;
        if (w->fadeLen > 0) {
            lit = 0.3f + 0.65f * w->fade / w->fadeLen;
            dim = 0.5f / w->fadeLen;
        }
        m = &gMaterials[((Enemy44Model *)o->model)->materials[0]];
        m->col2[0] = m->col2[1] = m->col2[2] = lit;
        lit = m->col1[0] - dim;
        if (lit < 0.0f) {
            lit = 0.0f;
        }
        m->col1[0] = m->col1[1] = m->col1[2] = lit;
    }
    if (gGame.playerNo != get_first_room_owner(o->room)) {
        w->glowTo = Enemy44_HurtFirstPart(o, 0);
        if (o->act[2] != 0 && w->steps <= 0 && w->glowTo != w->glow) {
            Enemy44_StartGlowChange(o);
            o->timer0 = 120 / gFrameStep;
        }
    }
}

#undef D_00750820
extern u8 func_0070C880[];
extern u8 func_0070CA10[];
extern u8 func_0070CD70[];
void (*D_00750820[4])() = { (void (*)())0x70c7d0, (void (*)())func_0070C880, (void (*)())func_0070CA10, (void (*)())func_0070CD70 };
