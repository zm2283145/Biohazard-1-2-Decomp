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
| `run_chat_line` | Runs the lobby's chat line each frame |
| `chatlog_spawn_line_objs` | Makes the chat log's line widgets: 10, 5 or 11 by side |

### [chat_window.c](chat_window.c)

| Function | What it does |
|---|---|
| `func_005A80E0` | Reads the scroll-down keys of the chat and message lists: down on the pad or the down arrow key gives 1 and the page down key gives 5; it repeats after 20 ... |
| `clear_chat_log` | Empties the chat log |
| `func_005A8490` | Sets the text colour for one line of the chat log: kind 0 the sender's mark, kind 1 the name (our own stands out), kind 2 the message |
| `func_005A8E20` | Tells whether the text can be sent: 1 once its dictionary terms are masked (mask_dictionary_terms), unless it holds only full-width spaces |
| `update_chat_row_markers` | Shows the row's button beside it, lower for the second kind, while the pad hint is up |
| `text_censor_entry` | Clears a line that starts with a full-width space; keeps any other |

Drafts that do not match the game yet: `mask_dictionary_terms`.

### [chat_window_f1.c](chat_window_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsLead0` | Whether the byte starts a two-byte Japanese (Shift-JIS) character |
| `ChatLog_AddMessage` | Adds a chat message to the window: a line of at most 64 columns counting the sender's name, the rest on the next line |
| `alloc_chat_row_marker_cbs` | Makes the widgets that show the button mark beside the chat rows: 10 of them for kind 0, 5 otherwise |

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
