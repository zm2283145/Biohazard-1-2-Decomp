// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > player > player_22_f2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"

#define CUR (*(u8 *)0x491291)

extern s32 gScriptIfDepth[];
extern u16 D_003065B2[];
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern DrawObjFull gPlayers[];
extern s8 D_0023BE14;

extern u8 D_00750000[][5];
extern u8 D_007501F0[][5];
extern s16 D_24B2D0;
extern s16 D_24B2F8;
extern s16 D_0071A0A4[][3];
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
    s32 blend, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Op 0x156 (File 2): as File 1's, with one more test: 8 passes when the player is in the game and the room that
   D_003065B2 names is args[3], else it falls into test 4; test 6 reads status bit 0x40 where File 1 reads 0x20.
   File 2 only. */
s32 Scr_IfPlayerTestF2(u32 *args) {
    u32 by = args[0];
    u32 key = args[1];
    u32 test = args[2];
    s32 val = args[3];
    s32 want = args[4];
    u32 i;
    u32 idx = 0xFF;
    DrawObjFull *p;
    s32 hit;

    gScriptIfDepth[CUR]++;
    if (by == 0) {
        idx = key;
        if (key == 4) {
            idx = gGame.playerNo;
        }
    } else if (by == 1) {
        for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
            if (key == gPlayers[i].character) {
                idx = i;
                break;
            }
        }
    }
    hit = 0;
    if (idx < *(u32 *)&D_0023BE14) {
        p = &gPlayers[idx];
        switch (test) {
        case 0:
            if (val & 0x80000000) {
                if ((val & 0xF) & (1 << p->kind)) {
                    hit = 1;
                }
            } else if (p->kind == val) {
                hit = 1;
            }
            break;
        case 1:
            if (val & 0x80000000) {
                if ((val & 0xFF) & (1 << p->character)) {
                    hit = 1;
                }
            } else if (p->character == val) {
                hit = 1;
            }
            break;
        case 2:
            if ((u8)p->motionGroup == val) {
                hit = 1;
            }
            break;
        case 6:
            if (is_session_offline() == 1) {
                if (p->status & 0x40) {
                    hit = 1;
                }
            } else if (p->status & 0x100) {
                hit = 1;
            }
            break;
        case 8:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && D_003065B2[0] == val) {
                hit = 1;
                break;
            }
        case 4:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && p->room == val) {
                hit = 1;
            }
            break;
        case 5:
            if (p->kind + 1 == gEventFlagOwners[val]) {
                hit = 1;
            }
            break;
        case 3:
            if (Char_IsOutOfGame(p, 0) != 0) {
                hit = 1;
            }
            if (val == 1 && hit == 0 && (p->status & 8)) {
                hit = 1;
            }
            break;
        case 7:
            if (is_session_offline() == 1 && p->isNpc != 0) {
                hit = 1;
            }
            break;
        }
    } else {
        hit = want ^ 1;
    }
    if (hit == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Starts the motion on the actor with the given blend, or only advances it if it already plays that motion; same as
   GMutant_SetMotion with the tables D_0071A0A4 and D_00750000.
   File 2 only. */
void func_00701F10(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_0071A0A4[motion][0]) {
        for (D_24B2D0 = 0; D_24B2D0 < t->anims->per; D_24B2D0++) {
            t->layers[D_24B2D0].unk10[0xB] = D_00750000[set][D_24B2D0];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Same as func_00701F10 with the layer table D_007501F0.
   File 2 only. */
void func_00708360(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_0071A0A4[motion][0]) {
        for (D_24B2F8 = 0; D_24B2F8 < t->anims->per; D_24B2F8++) {
            t->layers[D_24B2F8].unk10[0xB] = D_007501F0[set][D_24B2F8];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
