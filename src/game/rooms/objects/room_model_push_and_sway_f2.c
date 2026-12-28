// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > room_model_push_and_sway_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's models of the rooms that players push, and one that moves up and down by keys. */

#include "common.h"
#include "room_model_push_and_sway_f2.h"

f32 D_00729410[8] = {
    1.0f, 1.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.7f, 0.7f,
};

/* Updates the model of a thing: starts it moving when a push begins, with its place in the grid and the message for the
   others, and keeps the thing where the model is.
   Runs as entries 0, 1, 2 and 3 of the table that Grid_CreateActor reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void RoomModel_UpdatePushed(PushedModel *t) {
    RoomObjRec *r = &gRoomObjects[t->slot];

    if (t->flags & 8) {
        t->visible = 0;
    } else {
        t->visible = 1;
    }
    if (r->unk25 > 0) {
        if (r->flags & 2) {
            if (r->unk30 != 0) {
                RoomObj_GetAreaCorners(r, r->unk30);
            }
            RoomModel_StepPushed((ActorF2 *)t, r);
        } else if (r->flags & 0x80) {
            switch (r->unk1B) {
            case 1:
                r->unk17++;
                break;
            case 2:
                r->unk16++;
                break;
            case 4:
                r->unk17--;
                break;
            case 8:
                r->unk16--;
                break;
            }
            if (get_session_mode_byte() == 1) {
                if ((r->unk27 & (1 << D_47BD33[gGame.playerNo].v)) && r->index == D_47C9F0[gGame.playerNo].v &&
                    (D_47C8E8[gGame.playerNo].v & 0x20000000)) {
                    Char_SendOwnState(&gPlayers[gGame.playerNo], 9);
                }
            }
            if (r->unk34 != 0 && r->unk38 != 0) {
                build_room_grid_object_pair_of_offset_quads_candidate(r, r->unk34, r->unk38);
            }
            if (r->unk3C != 0) {
                build_grid_object_quad(r, r->unk3C);
            }
            t->dir = r->unk1B;
            t->step = 0;
            r->flags &= ~0x80;
            r->flags |= 2;
            D_0024B1A0 = 1;
        }
        r->at = t->at;
    }
    if (t->flags & 8) {
        t->drawnAt = t->at;
    }
}

/* Moves a thing by 50 units the way it is pushed: faster for a strong character, and faster still for two.
   Runs when RoomModel_UpdatePushed calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void RoomModel_StepPushed(ActorF2 *t, RoomObjRec *s) {
    DrawObjFull *o = (DrawObjFull *)t;
    f32 speed = 0.0f;
    u32 i;

    for (i = 0; i < D_0024AFCC; i++) {
        if (s->unk27 & (1 << i)) {
            if (speed != 0.0f) {
                speed = 2.5f;
            } else {
                speed = 1.25f * D_00729410[gPlayers[i].character];
            }
        }
    }
    if (speed == 0.0f) {
        speed = 1.0f;
    }
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->timer0 = (u32)(50.0f / speed);
        o->motionTracks[1].weight = 0.0f;
        request_bank2_sound_unremapped(&s->at, 0x1B, Grid_GetPushSoundF2(s->index));
    case 1:
        switch (t->unk5) {
        case 1:
            o->motionTracks[1].endFrame += speed;
            break;
        case 2:
            *(f32 *)&o->motionTracks[0].unk1C += speed;
            break;
        case 4:
            o->motionTracks[1].endFrame -= speed;
            break;
        case 8:
            *(f32 *)&o->motionTracks[0].unk1C -= speed;
            break;
        }
        o->motionTracks[1].weight += speed;
        if (--t->timer0 <= 0) {
            t->act[0]++;
        }
        if (o->motionTracks[1].weight > 50.0f + speed) {
            t->act[0] = 0xFF;
        }
        break;
    default:
        publish_room_grid_object_center(s->index);
        break;
    }
}

/* Moves a model of the room up and down by a table of keys, two keys' frames at a time at the half frame rate, with a
   sound at both ends.
   Job_ShowModelsTurnAndMove hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void animate_y_translation_child_second_copy(SwayTask *t) {
    s8 n;
    RoomModelMats *room = &D_00470090;
    SwayKey *k;
    f32 y;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->timer0 = 0;
        t->timer1 = 0;
        t->mtx = room->at[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->mtx);
        request_bank2_sound_remapped(NULL, 0xD);
        break;
    case 1:
        for (n = 0; n < gOptionsHalfRate[0] + 1; n++) {
            k = &D_0024A3B4[t->timer1];
            y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
            y += k[0].y;
            t->timer0++;
            if (k[1].frame <= t->timer0) {
                k++;
                t->timer1++;
            }
            if (k[1].frame < 0) {
                t->act[0]++;
                request_bank2_sound_remapped(NULL, 0xE);
            }
            t->mtx.m[3][0] = room->at[t->slot].m[3][0];
            t->mtx.m[3][1] = room->at[t->slot].m[3][1] + y;
            t->mtx.m[3][2] = room->at[t->slot].m[3][2];
            t->mtx.m[3][3] = room->at[t->slot].m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        room->at[t->slot] = t->mtx;
        Task_Free(t);
        break;
    }
}
#endif
