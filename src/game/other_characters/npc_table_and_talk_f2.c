// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_table_and_talk_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's computer-run characters: what an extra character is set up with, whether it talks or dies, and what it
   answers. */

#include "common.h"
#include "enums/actor_type.h"
#include "npc_table_and_talk_f2.h"

f32 D_00728450[4] = {
    1.0f,
    0.800000012f,
    0.5f,
    0.300000012f,
};

f32 D_00728460[8] = {
    0.6f, 0.7f, 0.9f, 1.0f, 1.1f, 1.1f, 1.1f, 1.1f,
};

HealthRange D_007284A0[8] = {
    {500, 800}, {900, 1200}, {1300, 1600}, {2000, 2500}, {2600, 3000}, {3100, 3500}, {3600, 4000}, {2000, 2999},
};

/* Gives the character a way to go, from its first step, unless it is being moved by a script.
   File 2 only. */
static inline void set_way(ActorF2 *o, u8 way) {
    if (!(o->unkBB8 & 0x8000000)) {
        if (o->unkFD3 != way) {
            o->act[0] = 0;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            o->unkFD4 = 0;
        }
        o->unkFD3 = way;
        o->visible = 1;
    }
}

/* Sets up an extra character from its row: health, virus, speed, damage and size.
   Runs when initialize_or_restore_actor_slot_models calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Npc_SetUpFromTable(ActorF2 *o) {
    NpcIdRow *r = D_00358F00;
    s32 id;
    s32 k;
    s16 low;
    s32 n;

    n = o->unkBC8;
    if (n == 0) {
        return;
    }
    id = (u16)n - 1;
    while (r->id != 999) {
        if (r->id == id) {
            break;
        }
        r++;
    }
    k = r->health & 7;
    low = D_007284A0[k].low;
    o->maxHp = low + random_number(0) % (D_007284A0[k].high - low + 1);
    if (get_session_mode_byte() == 1) {
        o->maxHp = o->maxHp * D_00728450[D_308093[0] & 3];
    }
    o->hp = o->maxHp * D_249E20[r->start & 7];
    ((DrawObjFull *)o)->virusRate = r->virus;
    ((DrawObjFull *)o)->walkScale = D_00728460[r->speed & 7];
    ((DrawObjFull *)o)->damageScale = r->damage;
    o->unkBB1 = gNpcModelTable[id].group;
    ((DrawObjFull *)o)->gravity = gNpcModelTable[id].gravity;
    o->scaleX = o->scaleY = o->scaleZ = gNpcModelTable[id].scale;
}

/* Runs a character's conversation turn while it lives, starting the line its record gives it; when it is dying or dead,
   notes that and tells the others.
   Runs when Npc_DispatchCommandStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Command_RouteResult(ActorF2 *o) {
    NpcTalkRow *r = &D_003614F0[o->unkFD1];
    s32 life = Npc_GetLifeState(o);

    if (life == 0) {
        switch (o->unkFEE) {
        case 0:
            if (r->line != 0) {
                o->unkFF0 = r->line;
                o->unkFF2 = r->unk56;
                o->unk1167 = 1;
                o->unkFE8 = 1;
                o->unkFD3 = 0xFF;
                set_way(o, 8);
                o->unkFEE++;
            } else {
                set_way(o, 0);
            }
            break;
        case 1:
            if (o->unkFE8 == 0) {
                o->unkFF0 = r->line;
                o->unkFF2 = r->unk56;
                o->unk1167 = 1;
                o->unkFE8 = 1;
                o->unkFD3 = 0xFF;
                set_way(o, 8);
            }
            break;
        }
        tick_actor_related_record_retry_sequence_candidate(o, (u8 *)o + 0x10C0);
    } else {
        if (life == 1) {
            o->unkFEB = 3;
        } else {
            o->unkFEB = 4;
            o->hp = 0;
            publish_zero_actor_transition_payload_candidate(o->unkFD1);
        }
        Npc_SendActionToOthers(o, 0);
    }
}
#endif

/* Answers who spoke to the character, or for a player starts the first line whose conditions are met. Returns 1 when it
   has something to say.
   Runs when Talk_UpdateChar calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Talk_AnswerOrStart(DrawObjFull *o) {
    TalkLine *reply;
    TalkLine *line;
    s32 i;
    s32 r = 0;

    if ((o->talkCmd & 0x80) && (s16)o->others[o->talkCmd & 0x7F] != 0xFF) {
        D_0075FB9C[0] = 0;
        o->talkPicked = 1;
        o->unkDBE = 0;
        o->talk = 1;
        o->unkDD4 = 1;
        o->talkEntry = (s16)o->others[o->talkCmd & 0x7F];
        o->unkDC1 = (s16)o->othersModel[o->talkCmd & 0x7F];
        return 1;
    }
    for (i = 0; i < 3000; i++) {
        if (o->type != ACTOR_TYPE_PLAYER) {
            continue;
        }
        line = (TalkLine *)Talk_GetEntryF2(o->kind, i, 0);
        if (line == NULL || line->id < 0 || line->kind != 6) {
            continue;
        }
        if (o->type == ACTOR_TYPE_PLAYER) {
            reply = (TalkLine *)Talk_GetEntryF2(o->kind, line->id, 1);
        } else {
            reply = (TalkLine *)Talk_GetEntryF2(8, line->id, 1);
        }
        if (reply != NULL && read_selected_active_spk_metadata(o) <= reply->answers) {
            continue;
        }
        Talk_CheckEntryConditions(o, line);
        if (D_0075FB9C[0] != 0) {
            o->talkEntry = D_0075FB9C[0];
            D_0075FB9C[0] = 0;
            o->talkPicked = 1;
            o->unkDBE = 0;
            o->talk = 1;
            break;
        }
    }
    if (o->talkCmd != 0) {
        r = 1;
    }
    return r;
}
