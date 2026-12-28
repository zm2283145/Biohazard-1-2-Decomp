/* BOTH GAMES | game > scripts > room_model_turn.c */
/* The room script can start the player's model turn on a timer or an event flag. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
#include "options.h"
#include "game.h"
#include "job.h"
#include "room_model_turn.h"

/* File 1 has 24 counters per room and File 2 has 32.
   Both games. */
static inline u16 *RoomCounter(s32 index) {
    return &VER(gRoomCounters, D_004776E0)[gOptions.room][index];
}

/* Whether the room event has already fired.
   Both games. */
static inline s32 RoomEventSet(u32 n) {
    u32 *w = &gEventFlags[n >> 5];

    return *w & (1 << (n & 0x1F));
}

/* Signal the job and start the turn when the counter runs out with the flag clear.
   If the flag arrives early, cancel the rest of the wait and start the turn now.
   Both games. */
s32 Scr_TriggerRoomModelTurn(u32 *args) {
    s32 modelIndex = args[0];
    s32 mode = args[1];
    s32 counterIndex = args[2];
    s32 slot = args[3];
    u32 flag = args[4];
    s32 start = 0;
    s32 player;
    Job *j;
    ProxyCmd *rec;
    s32 modelId;
    u16 *counter = RoomCounter(counterIndex);

    if ((s16)*counter <= 0) {
        if (!RoomEventSet(flag)) {
            start = 1;
        }
    } else if (RoomEventSet(flag)) {
        *counter = 0;
        start = 1;
    }
    if (start != 0) {
        if (is_session_offline() == 1) {
            player = gGame.playerNo;
        } else {
            player = 0;
        }
        j = &gJobs[player][slot];
        if (j->active != 0 && j->fn == gZoneInteractionJob[0]) {
            j->args[3] = 1;
            rec = (ProxyCmd *)j->args[1];
            if (rec->mode2 == 2) {
                PlayerFlag_Put(rec->id2, 0, 0);
            }
        }
        modelId = ((RoomModelScript *)gOptions.script)->models[modelIndex];
        if (mode != 0) {
            mode = 6;
        }
        Player_StartYawModelTask((u8 *)&gPlayers[gGame.playerNo], modelId, mode);
        EvFlag_PutAsOurs(flag, 1);
    }
    return 0;
}

/* script_op_start_actor_callback: room script command, start actor callback.
   Op 0x95: once room counter args[2] is used up and flag args[4] is not set, ends the player's job in slot args[3]
   (when it is the mode 6 callback), starts the actor bound callback task args[0] (mode 6 when args[1] is set) and
   sets the flag.
   Both games. */
s32 script_op_start_actor_callback(u32 *args) {
    s32 table = args[0];
    s32 sel = args[1];
    s32 col = args[2];
    s32 slot = args[3];
    u32 flag = args[4];
    s32 free = 0;
    Job *j;
    ProxyCmd *rec;
    s32 id;

    if ((s16)*RoomCounter(col) <= 0) {
        free = 1;
    }
    if (free != 0 && !RoomEventSet(flag)) {
        j = &gJobs[gGame.playerNo][slot];
        if (j->active != 0 && j->fn == gZoneInteractionJob[0] && j->step == 6) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0x1C);
            rec = (ProxyCmd *)j->args[1];
            if (rec->mode2 == 2) {
                PlayerFlag_Put(rec->id2, 0, gGame.playerNo);
            }
            if (j->interaction.hasClaim != 0) {
                claim_timed_slot(j->args[0], 0, 0, gGame.playerNo);
            }
            Job_Clear(j);
        }
        id = ((RoomModelScript *)gOptions.script)->models[table];
        if (sel != 0) {
            sel = 6;
        }
        Player_StartYawModelTask((u8 *)&gPlayers[gGame.playerNo], id, sel);
        EvFlag_PutAsOurs(flag, 1);
    }
    return 0;
}

#ifdef VERSION_F2
#undef gZoneInteractionJob
extern u8 Job_RunClimb[];
void (*gZoneInteractionJob[1])() = { (void (*)())Job_RunClimb };
#endif
