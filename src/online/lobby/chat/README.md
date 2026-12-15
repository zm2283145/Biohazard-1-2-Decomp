# Chat

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **chat**

**This folder:** Chat.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [chat_data_request_f2.c](chat_data_request_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyReq_ChatData` | Sends n bytes of chat data to the user with the given id (server command 0xF7); done gets the reply |

### [chat_line_f2.c](chat_line_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SendChat` | Sends the typed line as a chat message; the first byte of the lobby's work says where to |
| `func_005A7CE0` | Runs the lobby's chat line each frame |
| `chatlog_spawn_line_objs` | Makes the chat log's line widgets: 10, 5 or 11 by side |

### [lb_mix.c](lb_mix.c)

| Function | What it does |
|---|---|
| `Lb_mix_init_member` | Closes the chat window and clears its lines |

### [pl78.c](pl78.c)

| Function | What it does |
|---|---|
| `clr_move_work` | Clears the work of the sets, effects, shells and items (File 2 also frees its image buffer) |
| `Text_DecodeInverted` | Copies a label the game stores with every byte inverted into dst as readable text |
| `Map_FindLabel` | Finds the map file's record with the given number among its 127 records and returns its label as readable text |

### [rule_choice_requests.c](rule_choice_requests.c)

| Function | What it does |
|---|---|
| `LobbyReq_TownMsgTo` | Asks the server for the name of one choice of a room's rule (server request 0x6608); done gets the reply |
| `func_0055C010` | Asks the server for the values of one choice of a room's rule (server request 0x660E); done gets the reply |

Made by `tools/signs.py`.
