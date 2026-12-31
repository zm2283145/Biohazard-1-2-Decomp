# US and PAL File 1: handoff

Written 2026-12-27 for whoever continues the three File 1 discs outside Japan:

| Disc | ID in this repository |
| --- | --- |
| US File 1, first pressing | `SLUS_207.65_v1.01` |
| US File 1, second pressing | `SLUS_207.65_v2.00` |
| PAL File 1 | `SLES_515.89` |

The Japanese discs are the main target and both build byte-exact. The work described here makes the Japanese
sources also give the US and PAL bytes, with `#ifdef`s and small macros where a disc differs. Nothing here may
change the Japanese build.

## Where things stand

Figures staged on `main` on 2026-12-31 after merging Wave 2 (`wave2-offline-all`, `wave2-us-f1-netwk` and `wave2-f2-netwk`):

| Disc | Matching | Total | Left | Gameplay matching | Gameplay left |
| --- | --- | --- | --- | --- | --- |
| `SLUS_207.65_v1.01` | 14,416 (98.7%) | 14,613 | 197 | 4,529 (99.3%) | 30 |
| `SLUS_207.65_v2.00` | 14,423 (98.6%) | 14,623 | 200 | 4,529 (99.3%) | 30 |
| `SLES_515.89` | 9,761 (98.8%) | 9,880 | 119 | 4,484 (98.9%) | 48 |

What landed since `f97cf195f`:

- **PAL File 1 (`+72` functions, `191 -> 119` left)**: regional SDK donors (`signal_reg.c`, `mc2_async_reg.c`),
  `_extensionAndUserData` external `.rodata` callback tables, 44 PAL `main` language/font helpers, 9 `GAME.BIN`
  functions, 12 `DEMO.BIN` collection/records functions, 2 `SUBMAIN.BIN` functions (`Character_QueueHeldItemParts`,
  `func_003479E0`) and 2 `SINGLE.BIN` functions (`draw_single_sprites`, `draw_results_note`). All 224 listed
  regional-only entries on `SLES_515.89` verify (`0` unverified).
- **US File 1 v1.01 (`+163` functions, `360 -> 197` left) and v2.00 (`+168` functions, `368 -> 200` left)**:
  regional SDK donors (`signal_reg.c`, `newlib_raise_reg.c`, `mc2_async_reg.c`, `callback_reg.c`, `netifmc2_reg.c`),
  9/10 `GAME.BIN` functions (including `D_00239D7C` dual-address resolution in `not_sorted_yet_12.c`), 2 `SUBMAIN.BIN`
  functions, `func_00552840` in `DEMO.BIN`, 3 `SINGLE.BIN` functions on v2.00 (`draw_results_note` and its corroborated
  neighbours), and 141/142 `NETWK.BIN` shared and US-only lobby/browser/network functions (`lobby_front_us_f1.c`,
  `browser_us_f1.c`, `net_screens_us_f1.c`, `lobby_us_f1.c`, and shared `src/online/lobby/` fits).

## What is left

### US File 1 lobby (`netwk`)

A survey late on 2026-12-27 compiled every File 1 lobby source for `SLUS_207.65_v1.01` and asked where each
function fits on the disc. 392 functions fitted nowhere:

- 235 are in `src/online/lobby/talking_to_the_server/`. US File 1 does not have that library. It has its own lobby
  backend, which is in `regional/online/lobby_us_f1.c` and listed in `config/regional/SLUS_207.65_v1.01.csv`. These
  235 are not expected to exist on the disc.
- 157 are in the other folders and are listed at the end of this file. About fifteen of them were fitted after the
  survey (the joined room screens, the leave steps, `sk_backspace`, the member lookup menu), so the true number is
  near 140. Most of the rest are functions that the US disc changed a lot or dropped: the Japanese text input
  (`japanese_typing/`, the romaji and kana keys), the member lookup by id, the account screens.

### The lobby facts that explain most US differences

These are in `include/netwk_ver.h` as macros. Use them instead of writing numbers twice.

- Confirm and back are swapped: `NET_PAD_OK`, `NET_PAD_BACK` (`PAD_OK` and `PAD_BACK` in `include/menu_ver.h`).
- Message numbers from 0x5A up are 4 higher: `NET_MSG(n)`.
- A member id is 0x10 bytes instead of 8: `NET_ID_LEN`. A friend row is 0x38 bytes (`NET_FRIEND_SIZE`) with the key
  at 0x10 (`NET_KEY_OFS`), because US knows a friend by the handle.
- The front end work grew: use `NFU(offset)` for offsets, `NET_FRONT_MINI_DATA` for the mini data (0x1BE8 on US).
- A room record is 0x3B0 bytes instead of 0x3A8, and the room rows are 0x830 apart.
- Text is half width. US types single bytes, so the double-byte guards (`sk_letlenU`, `sk_letlenB`) are gone, the
  cursor moves by 1, and the half or full width key does nothing.
- Callbacks take the server's answer by address: `NET_RES(res)` and `NET_RES_TAKE(res)` in `include/netwk_front.h`.
  Do not change the parameter type of a callback in the Japanese build. `CallBack_Event_Login` in
  `menus/online_front_end_small.c` keeps `CNET_RES` there for that reason.
- `F1_US(jp, us)` picks a value, `US_F1(us, other)` is the same with US first and also true for File 2's western
  discs.
- A US-only data label or main program function needs a row in `config/regional/SLUS_207.65_v1.01.csv`
  (`netwk,0xADDR,name,` for a label).

### Twins

Some Japanese sources hold two functions with the same code (one per front end). On the US disc the two copies
often differ, and each has its own address. Before crediting a fit, check that the other copy does not also claim
that address:

- `RoomMembers_TakeAllRooms` and `RoomMembers_TakeAnswer` of `menus/end_of_netwk_short.c` are at 0x5F0E30 and
  0x5F0F00, where they act only on screen 13. The copies in `accounts_and_records/online_results_and_rankings_short.c`
  are at 0x5D4270 and 0x5D43E0.
- `net_shot_ok_ck` is at 0x5F6AF0 and `net_shot_ng_ck` at 0x5F6B30.
- 0x5DC3A0 is probably `func_005BC370`, because US File 1 has no Japanese server library for
  `_cnet_RecvFromLbs_RequestFirstData` to come from. This is not proved from a caller, so no list row was added.

### Gameplay near misses (PAL and US)

These fit except for which register or stack slot the compiler chose, or a short run of reordered instructions.
None has a known fix. All were tried with reordered locals, split expressions and temporaries.

`Enemy_RunKnockbacks`, `Leechman_ChooseItemOrPlayer` (PAL), `Map_DrawScreen`,
`Placement_CreateRoomEnemies`, `draw_player_item_grid`, `func_006AA210`,
`get_item_name_text`, `TentacleTip_PickAttachNode`, `InteractionJob_QueueMarker`,
`func_005A1680`, `Char_GuardBlockFrontHit`, `set_window_text_jp` (US).
(`script_op_give_partner_item`, `func_0069C4C0`, `draw_file_reader_page`, `InteractionJob_Run`,
`copy_controller_to_menu_input`, `draw_choice_cursor`, `GiantSpider_Init` and `draw_message_subtitle` now match.)

What was learned:

- PAL File 1's sizes come from macros in `include/ver.h`. Where PAL has File 2's later code, the source takes
  File 2's branch for `VERSION_F1_PAL`.
- The order of local declarations decides the registers in this compiler. Several US fits came from declaring one
  local earlier (see `MailList_DrawTexts` in `friends_and_mail/friend_list_screens_f1.c`).
- Reading a struct member where it is used, instead of through a local copied at the top, changes the order of the
  loads (see `PLAZA_SUB` in `menus/end_of_netwk_short.c`).
- Lobby near misses that were looked at and left: `get_center_data` (US lacks one `nop` before the return; fifteen
  source forms tried), `on_logout_answer` (three US candidates), `yn_center_x`, `to_half_width`, `ms_network_sub`,
  `go_to_lobby`, `Lobby_RunFrame`, `FrontEnd_GoToScreen2`, `read_match_info`, `reread_match_info`.

## Who owns what

Other threads were working in parallel when this was written. Ask before editing their files.

- Data thread: everything under `src/engine/`, `include/options.h`, `include/drawlist.h`, `tools/region_objects.py`,
  `regional/memory_cards/`, `regional/network/`, PAL File 1's main program, and the demo, submain, single, netaq and
  nethttp programs on every disc. It runs the regenerations.
- File 2 thread: every `_f2` source, the File 2 lobby, and a list of shared lobby files it had open
  (`usb_keys.c`, `f_sk.c`, `chat_window.c`, `friend_list_screens.c`, `online_results_and_rankings_short.c`,
  `ported_front_end_small.c`, the web page step files, among others).
- Data-linking thread: moves data tables into the sources that own them, including lobby table files.
- `regional/online/lobby_us_f1.c`: functions may be added, but do not restructure it or touch the paddings, and
  leave the `JUNK` line in `tools/region_only.py` alone.

## How to run the checks

Everything runs in the repository root with the Python environment active. The disc files go in `orig/` (see
`docs/GUIDE.md`); they are never committed.

1. Tool tests and the name check:

   ```
   for t in tests/test_*.py; do python -I $t | tail -1; done
   python -I tools/name_lines.py --check
   ```

2. Both Japanese games, from an empty split. Always empty `asm/` first, or a stale split can hide a mismatch:

   ```
   rm -rf asm
   python configure.py f1 f2
   python -I tools/build.py f1 f2
   ```

   All 19 programs must print `OK`.

3. The US and PAL side needs Japan's results staged first. These steps rewrite files under `config/progress/`;
   this thread discarded those changes afterwards and left the committed copies to the data thread:

   ```
   python -I tools/functions.py --from-disc
   python -I tools/bytematch.py build
   python -I tools/bytematch.py stage
   python -I tools/region_objects.py
   python -I tools/us_gameplay.py --all-regions
   python -I tools/region_only.py SLUS_207.65_v1.01
   python -I tools/region_only.py SLUS_207.65_v2.00
   python -I tools/region_only.py SLES_515.89
   ```

   `region_objects.py` stops with "stale JP progress metadata" when the staging steps were skipped.
   `region_only.py VERSION --diff` shows where a listed function differs from the disc.

Results of the 2026-12-31 full 7-disc stage on `main`:

- `us_gameplay.py`: `SLES_515.89` 4,467 functions (148 resting on a lone reference), `SLUS_207.65_v1.01` 4,529 (147),
  `SLUS_207.65_v2.00` 4,529 (148).
- `region_only.py`: v1.01 580 verified and 2 not (`SnapOptions_Size`, `UsLobby_OnGameList`), v2.00 619 verified and
  2 not (`SnapOptions_Size`, `UsLobby_OnGameList`), PAL 224 verified and 0 not (`measure_tagged_text_width`,
  `UsLobby_GetLobbyStatus`, `UsLobby_OnRoomEntry`, `UsLobby_OnLobbyList` and `UsLobby_OnPlayerLeft` are resolved).

## How a lobby function was fitted

1. Compile the Japanese source with the US defines (`-DVERSION_F1 -DVERSION_F1_US`, as `tools/region_objects.py`
   does) and compare the function with the disc's code at the best-fitting address.
2. Read the differences as changes to the program: another offset, a dropped call, a new test.
3. Write the change under `#ifdef VERSION_F1_US` or with one of the macros above, with a comment that says what the
   US disc does, not how the compiler was persuaded.
4. Check that the function now fits exactly one address, and that both Japanese games still build.

The helper scripts used for steps 1 and 4 were scratch tools on one PC and are not in this repository.

## Open lobby functions at the survey

By file under `src/online/lobby/`. Entries marked in the text above as fitted later are still listed here.

- `accounts_and_records/lobby_server_connect.c`: LobbyConnect_StepStart
- `accounts_and_records/mail_account_screens.c`: AccountScreens_Restart, AccountPage_StartSecondMode, AccountScreens_OpenPage, AccountScreens_Leave, AccountFolder_RunMenu, AccountPage_Draw, AccountPage_Run, run_account_screens_frame
- `accounts_and_records/online_results_and_rankings_short.c`: run_chat_line, handle_leave_lobby_answer, RoomSlot_FindNextListed, handle_room_member_slots_answer, handle_room_member_names_answer, handle_lobby_list_answer
- `accounts_and_records/ported_results_short.c`: RoomEntry_ReadRules
- `chat/chat_window.c`: ChatLog_SetLineColour, Chat_CanSend
- `chat/chat_window_draw_f1.c`: ChatWindow_DrawRows
- `chat/chat_window_f1.c`: ChatLog_AddMessage
- `chat/pl78.c`: clr_move_work
- `friends_and_mail/friend_list_screens.c`: update_unread_marker, FriendList_IsNewName, classify_pending_names, animate_friend_cursor, draw_friend_list_heading
- `friends_and_mail/member_lookup_screens_f1.c`: func_005B7590, func_005B7680, func_005B7720, func_005B7970, func_005B7D30, func_005B7EC0, func_005B80E0, func_005B8150, func_005B81C0, UserSearch_IsIdLengthValid, func_005B7880, func_005B7750
- `japanese_typing/kana_conversion.c`: cmd_henkan, cmd_muhenkan, kata_kouho_set, get_kouho_suu
- `japanese_typing/kanji_candidates.c`: load_page_of_choices, cmd_prev_bun, cmd_next_bun, sk_zenkaku_ck
- `keyboard/f_hk.c`: hk_yn_hardkeyboard_check
- `keyboard/f_sk.c`: sk_init_mode, dakuten_ck, dakuten_ck_sub, sk_cursor_mv, sk_moji_input, SoftKeyboard_move
- `keyboard/f_sk_d.c`: DispSoftkeyboard
- `keyboard/f_sk_p.c`: setup_rw_moji
- `keyboard/kbd.c`: sk_letlenB, sk_letlenU, cmd_dakuten, cmd_handakuten
- `keyboard/other_keys_and_romaji.c`: hk_key_f6, hk_key_f7, hk_key_kata_hira, hk_key_muhenkan, roma_ck_sub, hk_roma_ck, hk_kbd_input_sub
- `keyboard/usb_keys.c`: hk_alt_key_ck, hk_kanainp_chg, hk_key_dakuten, hk_key_handakuten
- `menus/config_name_entry.c`: run_configuration_name_editor_then_two_update_finish_delay
- `menus/countdown_and_sprites.c`: SaveNetFileBr
- `menus/end_of_netwk_short.c`: func_005D1AE0, func_005D2D10, RoomMembers_TakeAllRooms, BsMcSetupIDPW, Account_SaveChanged, func_005D5B30, func_005D29E0
- `menus/front_end_menu_widgets_f1.c`: FrontMenu_NextState, func_005C0490, func_005C0E70, func_005C1060, FrontEnd_GoToScreen10, Screen_MakeKindWidgets
- `menus/lobby_lights_and_grid_f1.c`: AvatarGrid_SlideStep
- `menus/online_front_end_short.c`: Lobby_RunFrame
- `menus/online_front_end_small.c`: func_00542E90
- `menus/ported_end_of_netwk.c`: MatchStart_Run
- `menus/ported_front_end_small.c`: LobbyLogin_RunStep, LoginWarning_RunStep, LobbyPatch_RunStep
- `menus/ranking_line_f1.c`: Lobby_RunRankingLine, func_005C04F0
- `menus/scroll_bar_f1.c`: Lobby_RunScrollBar
- `network_settings/net_name_display.c`: Net_disp_net_name
- `network_settings/network_front_end.c`: ms_network_sub, go_to_lobby
- `network_settings/network_save_dialog.c`: mc_bs_chg
- `network_settings/network_screens.c`: ms_net_patch_set_init, ms_net_patch_set, Ncm_spr_CON_AN_set, disp_spr_sub
- `network_settings/network_text.c`: draw_short_help_page
- `network_settings/saved_settings_block.c`: check_option_flags
- `network_settings/settings_drawing.c`: yn_center_x, to_half_width
- `network_settings/settings_files.c`: check_sum_set_cn_file, yn_hard_status_check
- `rooms_and_floors/connection_lost_steps.c`: ConnEnded_RunSteps, func_005A9280, ConnectionEnded_RunLeaveSteps
- `rooms_and_floors/connection_lost_steps_f1.c`: FrontEnd_SetMode3
- `rooms_and_floors/game_start.c`: read_match_info, reread_match_info, on_logout_answer
- `rooms_and_floors/hit_geometry_f1.c`: Avatar_UpdateHangingBones
- `rooms_and_floors/joined_room_screens.c`: Room_RequestTiming, complete_handoff_exit
- `rooms_and_floors/list_line.c`: UserList_DrawLine
- `rooms_and_floors/list_scroll_f1.c`: PagedList_Scroll
- `rooms_and_floors/member_leave_f1.c`: Room_TakeJoiner, Room_RemoveLeaver
- `rooms_and_floors/player_slot_details.c`: PlayerSlot_DrawDetails
- `rooms_and_floors/ported_joined_room.c`: PlayRecord_FillPage, MemberList_DrawTexts, RoomDetail_DrawText
- `rooms_and_floors/room_join_and_create_steps.c`: FrontEnd_GoToScreen2
- `rooms_and_floors/room_list_and_entry_widgets.c`: MemberIcon_Show, RoomSummary_DrawTexts
- `rooms_and_floors/room_list_and_entry_widgets_f1.c`: func_005AB360, func_005AB3B0, func_005ABAB0
- `rooms_and_floors/room_steps_f1.c`: Room_RequestLists, SavedMembers_StepDelete
- `web_pages/browser_steps/frame.c`: close_browser_and_restore_font
- `web_pages/browser_steps/page_steps.c`: Browser_StartFirstPage, Browser_RunLobbyStep
- `web_pages/dialogs/dialog_steps.c`: Dialog_PageStep, Dialog_ChoiceStep, QuitPage_Run
- `web_pages/dialogs/opening_and_running.c`: Form_SetLoginId
- `web_pages/drawing/border_and_fade.c`: draw_page_frame_and_fade
- `web_pages/drawing/one_line_of_text.c`: Prim_Sprite
- `web_pages/drawing/rectangles_and_sprites.c`: Prim_DrawRect
- `web_pages/drawing/shapes.c`: Page_DrawDropList
- `web_pages/input_and_focus/back_forward_and_reload.c`: Page_Navigate
- `web_pages/input_and_focus/links_and_forms.c`: Select_ListClick, Link_Follow
- `web_pages/input_and_focus/scrolling_and_pointer.c`: Page_Click
- `web_pages/loading_and_cache/browser_memory.c`: Browser_SetWorkArea, BsStrtblGet
- `web_pages/loading_and_cache/request_queue.c`: BsRequestCheck
- `web_pages/page_layout/centring_and_page_height.c`: set_MAX_Y_SIZE, get_center_data
- `web_pages/pictures/png_and_bmp.c`: NetAutoLoad
- `web_pages/reading_html/parser.c`: Html_Comment
