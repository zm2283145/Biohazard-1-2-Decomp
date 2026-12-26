# Keyboard

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **keyboard**

**This folder:** The on-screen and USB keyboards.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [f_hk.c](f_hk.c)

| Function | What it does |
|---|---|
| `cmd_delete` | The Delete key: removes the character at the cursor from the letters typed, or, when none are waiting, from the text |
| `hk_yn_hardkeyboard_check` | Whether a character typed on the USB keyboard may go into a name (hk_kbd_input_sub asks): a one-byte character (its second byte a space) if it is printable ... |
| `cmd_kakutei_all` | Enters the letters typed: makes them full width and puts them into the text at the cursor, as far as the text's length allows |
| `kbd_insert` | Inserts s into d at pos and returns the length inserted |

### [f_sk.c](f_sk.c)

| Function | What it does |
|---|---|
| `sk_init_mode` | Sets the input mode (SK_INPUT_\*; modes 0 to 3, 5 and 14 are known only by the board they start on): the boards it bars, the board it starts on and what the ... |
| `dakuten_ck` | Adds a voicing mark to the kana before the cursor: finds it in a table of pairs (the kana, then the marked kana) and swaps it |
| `disp_keybase` | Draws the box of the key under the cursor, scaled by the keyboard's scale, its size by the key's kind |
| `sk_set_etc_data` | Picks the layout for the board, then the key under the cursor |
| `dakuten_ck_sub` | Whether a key types a voicing mark: KBD_MARK_DAKUTEN for ゛, KBD_MARK_HANDAKUTEN for ゜, 0 for any other |
| `dakuten_ck_ten` | Adds the dakuten (゛) to the kana before the cursor; 1 when it did |
| `dakuten_ck_han` | Adds the handakuten (゜) to the kana before the cursor; 1 when it did |
| `SoftKeyboard_alive_check` | True while the keyboard is open |
| `SoftKeyboard_exit` | Closes the keyboard, cancelling the entry, and keeps the lobby's system menu from taking the same button press (Lb_eat_to_eat) |
| `SoftKeyboard_pos_set` | Places the keyboard on the screen |
| `sk_skb_exec` | Gives the keyboard to the pad (Capcom's name; the on-screen keyboard takes the input again): SoftKeyboard_move calls it on the first pad press after the USB ... |
| `sk_skb_kill` | Gives the keyboard to the USB keyboard (Capcom's name; the on-screen keyboard stops taking the input): hk_kbd_input calls it on a USB key press, and the key ... |
| `sk_kbd_act_exec` | Marks the keyboard open |
| `sk_kbd_act_kill` | Marks the keyboard closed |
| `sk_disp_palette_set` | Sets the palette to the one the board belongs to |
| `sk_palette_cursor_set` | On the free-key and fixed-phrase palettes, puts the key cursor where the palette starts |
| `sk_daisyo_chg` | Switches the board to its twin (daisyo: big and small): small and big kana, or small letters and capitals (sk_daisyo_check, KBD_SET_SHIFTED), keeping the key ... |
| `SoftKeyboard_set` | Opens the keyboard for a kind of entry and an input mode, with the longest text allowed and the text to start with; resets everything else |
| `sk_cursor_mv` | The pad's direction buttons (keys, with key repeat): on the key grid, move the key cursor (off the grid past the top or bottom row); while converting, Up and ... |
| `sk_moji_input` | Types a character key: a half-width board types one byte into the text; a full-width board types the character into the letters typed, or joins a voicing mark ... |
| `SoftKeyboard_move` | Runs the keyboard for one frame: the USB keyboard, then the pad (held: the buttons held; pressed: those newly pressed) |
| `kbd_Disp_KouhoGun` | Draws the kanji candidate box while converting: three candidates, the chosen one in colour, and "n/total". File 1 JP/US + File 2 only |

### [f_sk_d.c](f_sk_d.c)

| Function | What it does |
|---|---|
| `disp_keybase2` | Draws a box round the key that stands for the palette shown, unless the key cursor is on that key already |
| `key_mask_check` |  |
| `DispSoftkeyboard` | DispSoftkeyboard: display the soft keyboard (Capcom's name, from Monster Hunter; ported from mh1-xbox src/main/sk/sk_nm.c, MIT licence: ... |

### [f_sk_p.c](f_sk_p.c)

| Function | What it does |
|---|---|
| `setup_rw_sub` | Gives the free-key and fixed-phrase boards of a group (board_tbl[n + 4] and [n + 5]) the cursor positions, grid and texts of the kind of entry the keyboard is ... |
| `setup_rw_moji` | Gives the palette keys of every board (key 4 opens the free keys, key 5 the fixed phrases) the label and action of the kind of entry's sets |

### [kbd.c](kbd.c)

| Function | What it does |
|---|---|
| `sk_get_key_code` | Finds the key under the cursor: reads its number from the layout's grid, at column \* 4 + row, and keeps the key, where it is drawn and its extra entry |
| `comkan_init` | Opens the kana-to-kanji converter's dictionary for a new entry |
| `sk_letlenB` | Returns the size of the character that ends at byte pos of str |
| `sk_letlenU` | Returns the size of the character at byte pos of str: 0 for an empty str, -1 when pos is inside a character |
| `Han2zen` | Copies the two-byte characters of src to dst; a pair that starts with an ASCII letter becomes the full-width letter |
| `cmd_dakuten` | The dakuten key (゛): on the hiragana, katakana and half-width katakana boards, joins the mark to the kana before the cursor; elsewhere, or when that kana takes ... |
| `cmd_handakuten` | The handakuten key (゜): the same as cmd_dakuten, with the p-sound mark |

### [other_keys_and_romaji.c](other_keys_and_romaji.c)

| Function | What it does |
|---|---|
| `IsSjisLead` | True for the first byte of a two-byte (Shift JIS) character |
| `hk_key_eisuu` | The Caps Lock key (英数, alphanumeric): from a kana board, goes to the first alphabet board the input mode allows; with Shift, on an alphabet board, switches ... |
| `ConvertHira` | Converts the clause to hiragana when it has more than one candidate; else steps to the next candidate |
| `hk_key_f6` | The F6 key: converts what is typed to hiragana |
| `hk_key_f7` | The F7 key: converts what is typed to katakana |
| `delete_all` | Ctrl+Delete: cuts the text off at the cursor, and shows the cursor at once |
| `hk_key_end` | The End key: puts the cursor at the end of the letters typed, or of the text when none are typed |
| `hk_cursor_mv` | Moves the on-screen key cursor one step in a direction (KBD_DIR_\*) until it is on a different key |
| `hk_cursor_check` | True when the USB arrow keys and Enter act on the on-screen key grid: only while the USB keyboard has the keyboard (skbActive clear) and nothing is being ... |
| `CursorBefore` | True while the cursor is before the end of the typed letters |
| `hk_key_r_cursor` | The Right arrow: on the key grid, moves the key cursor; else moves the cursor along the letters typed, or along the text when none are (with Ctrl, to the end) |
| `hk_key_l_cursor` | The Left arrow: on the key grid, moves the key cursor; else moves the cursor back along the letters typed, or along the text when none are (with Ctrl, to the ... |
| `hk_key_u_cursor` | The Up arrow: on the key grid, moves the key cursor up; while converting, goes to the previous candidate |
| `hk_key_d_cursor` | The Down arrow: on the key grid, moves the key cursor down; while converting, goes to the next candidate |
| `hk_key_kata_hira` | The Katakana/Hiragana key: with Alt, switches between typing kana and typing romaji |
| `hk_key_henkan` | The conversion key (変換): starts converting what is typed to kanji; while converting, goes to the next candidate, or with Shift to the previous one |
| `hk_key_muhenkan` | The no-conversion key (無変換): enters the letters typed as they are; while converting, takes the clause back to its kana (cmd_muhenkan) |
| `hk_key_han_zen` | The half/full-width key: switches the board between full and half width |
| `backspace_all` | Ctrl+Backspace: removes everything before the cursor (pos), shows the cursor at once and returns how many bytes went |
| `StrLen` | Returns the length of the string |
| `roma_ck_sub` | Takes the romaji typed just before the cursor and, when it spells a syllable in roma_tbl, replaces it in the letters typed with that syllable's kana in the ... |
| `hk_roma_ck` | Turns the romaji just typed into kana in the form asked for (mode: KBD_KANA_HIRA, _KATA or _HALF): tries the last three, two and one letters against roma_tbl, ... |
| `sk_yn_check` | True in the name input modes, where each character is checked |
| `sk_set_yn_kigou_f` | In a name, the symbol boards (full-width and half-width) offer their symbols as candidates: sets the mark that says so, or clears it on any other board |
| `sk_yn_kigou_func` | Enter on a name's symbol board: shows the symbol candidates, or while choosing, enters the symbol chosen |
| `kbd_disp_input` | Draws the line being typed at (x, y): scrolls it so the cursor stays in view (44 characters wide), masks a password with '\*', then draws the letters not yet ... |
| `hk_kbd_input` | A newly pressed key of the USB keyboard: takes the keyboard over from the pad, then runs the function for that key |
| `IsAsciiLetter` | IsAsciiLetter: is the byte an ASCII letter (A to Z or a to z) |
| `hk_kbd_input_sub` | hk_kbd_input_sub: hard keyboard, keyboard input, sub |

### [palettes_and_boards.c](palettes_and_boards.c)

| Function | What it does |
|---|---|
| `kbd_reibun_input_sub` | Enter on the fixed-phrase palette (reibun, Capcom's word for example phrases): types the phrase under the cursor, unless the cursor is on the palette's own row ... |
| `sk_zen_han_check` | The full-width or half-width twin of a board, or -1 when it has none or the input mode bars it |
| `sk_speaking` | Enter: enters the letters typed, or, with none, enters the text and closes the keyboard; not while the keyboard holds Enter back (submitWait) |
| `sk_zen_han_chg` | Switches the board to its full-width or half-width twin, keeping the cursor where it is, and enters the letters typed (cmd_kakutei_all); the refusal sound when ... |
| `sk_backspace` | Backspace: while converting, stops converting; else removes the character before the cursor, of the letters typed or of the text |
| `sk_pltchange` | Steps to the next palette (back: the one before) of the four the pad cycles through that the input mode allows; sound 5 when none is |
| `sk_daisyo_check` | The twin of a board in big and small (daisyo, Capcom's word for big and small): small or big kana, or small letters or capitals (KBD_SET_SHIFTED); -1 when it ... |
| `sk_board_ptr_replace` | Picks the layout shown for the board: names (SK_INPUT_NAME_\*) and input modes SK_INPUT_CAPITALS and SK_INPUT_DIAL have layouts of their own; in a name the ... |
| `kbd_free_set` | Going to the free-key palette: enters the letters typed, then asks Softkey_free_0 for the free keys |
| `kbdExecServer_flag_clear` | Lets kbdExecServer read the USB keyboard again: the front end clears the flag once a frame |
| `yn_mask_char_check` | True for a key a name may not use (sk_moji_input asks while a name is typed): on the hiragana and katakana boards, the keys drawn with eleven glyphs ... |
| `SoftKeyboard_IsKeyRefused` | File 2 only: whether a key may not be used in the current input mode: no key at all; a palette key whose palette the mode bars (palette_ng_sub2); in a name, ... |

### [romaji_tables_f1.c](romaji_tables_f1.c)

**File 1 only.**

### [romaji_tables_f2.c](romaji_tables_f2.c)

**File 2 only.**

### [soft_keyboard_steps_f2.c](soft_keyboard_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `softkbd_char_refused` | Returns 1 for a character the keyboard must not take: some are refused in the first two modes, and a full width space in every mode |
| `softkbd_stub_check_zero` | Returns 0: the check for item names refuses nothing in this mode |
| `softkbd_stub_minus_one` | Returns -1 |
| `softkbd_key_space` | The space bar: types a space, starts conversion, or steps to the next candidate (the previous one with Shift) |
| `clear_if_set` | Sets \*p to zero if it is not zero already |
| `softkbd_key_home` | The Home key: puts the cursor of the letters typed at the start, or the text's cursor when none are typed; while converting, neither moves |
| `softkbd_switch_width` | Switches between the half width and full width key sets |
| `softkbd_try_open` | Claims the software keyboard when it is free and the text entry allows it |
| `unused_return_zero` | Returns 0 |
| `Softkey_free_1` | Always returns 0: a stand-in the game keeps |
| `UsbKbd_Poll` | Reads the USB keyboard's keys |

### [usb_keys.c](usb_keys.c)

| Function | What it does |
|---|---|
| `kbdExecServer` | Reads the USB keyboard once a frame: the key and the modifier keys down, and which of them are new |
| `hk_get_key_state` | Copies the USB keyboard's state for the lobby's menus: the key down, last frame's and the new one, then the same for the modifier keys |
| `HardKeyboard_move` | The on-screen keyboard's step for the USB keyboard: when a key other than last step's is down, runs what that key does (hk_kbd_input) |
| `hk_alt_key_ck` | True while an Alt key is down |
| `hk_shift_key_ck` | True while a Shift key is down |
| `hk_ctrl_key_ck` | True while a Ctrl key is down |
| `hk_kanainp_ck` | True when the keys type kana, not romaji |
| `hk_kanainp_chg` | Switches between typing kana and typing romaji |
| `hk_kanainp_clr` | Goes back to typing romaji |
| `hk_key_esc` | The Esc key: stops converting to kanji (and, for a symbol, drops what was typed), else drops the letters typed, else cancels the text entry |
| `hk_key_space` | The space bar: with nothing typed, types a space (only from the USB keyboard, not from the pad: sk_cmd_input types the USB key while the USB keyboard has the ... |
| `hk_key_backspace` | The Backspace key: removes the character before the cursor; with Ctrl, everything before it |
| `hk_key_dakuten` | The dakuten key (゛, the voicing mark): when the keys type kana, joins the mark to the kana before the cursor (cmd_dakuten); else types the key's own character ... |
| `hk_key_handakuten` | The handakuten key (゜, the p-sound mark): when the keys type kana, joins the mark to the kana before the cursor (cmd_handakuten); else types the key's own ... |
| `hk_key_f1` | The F1 key: the next palette of the on-screen keyboard, unless converting |
| `hk_key_f2` | The F2 key: the palette before, unless converting |
| `hk_key_f3` | The F3 key: goes to the free-key palette when this kind of entry has one and the input mode allows it |
| `hk_key_f4` | The F4 key: goes to the fixed-phrase palette in the same way, first entering what is typed |
| `hk_key_home` | The Home key, while letters are typed: puts the cursor at the start |
| `hk_key_delete` | The Delete key: removes the character at the cursor; with Ctrl, everything from there on |

Made by `tools/signs.py`.
