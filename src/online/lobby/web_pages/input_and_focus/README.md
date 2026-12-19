# Input and focus

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **input and focus**

**This folder:** The pad, the pointer and the keyboard on a page: scrolling, the item with the focus, going back.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [account_form_texts.c](account_form_texts.c)

| Function | What it does |
|---|---|
| `AccountForm_SetText` | Stores one text of the account form; a text longer than a short field is cut to it |

### [back_forward_and_reload.c](back_forward_and_reload.c)

| Function | What it does |
|---|---|
| `historyForward` | Opens the next page of the history, or shows this one again when there is none |
| `Browser_GoBack` | Goes back in the history: shows the page again when there is nowhere to go, else opens the page before |
| `Page_ReloadOrShow` | Asks for the page again when the browser may reload it and no style wait is running; with nothing to ask for, shows the page as it is |

### [choosing_an_item.c](choosing_an_item.c)

| Function | What it does |
|---|---|
| `PageObj_Activate` | Gives page item number item the focus when it can be chosen: 1 when it did |

### [drawing_the_focus.c](drawing_the_focus.c)

Drafts that do not match the game yet: `FocusPiece`, `Page_DrawFocus`.

### [item_under_the_pointer.c](item_under_the_pointer.c)

Drafts that do not match the game yet: `Page_PointAt`.

### [list_cursor_and_entries_f1.c](list_cursor_and_entries_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `List_MoveCursor` | Moves the dialog's chosen line (BrowserSub.dlgCursor) up or down from the pad, the stick or the arrow keys, keeps it in 1..arg0 and calls play_cursor_sound ... |
| `parse_list_entry_fields` | Reads a list entry's name and text from a comma-separated record, and sets the entry's state from the digit after them |

### [moving_the_focus.c](moving_the_focus.c)

Drafts that do not match the game yet: `Page_ScrollToItem`.

### [pointer_and_keys_f2.c](pointer_and_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `close_open_select_list` | Closes the open select list: puts the pointer 10 below the top of the list's field in view and plays the cancel sound |
| `check_pointer_move_allowed` | -1 when a key or button has already moved the choice: the Enter key or an arrow key was down last frame, an arrow key is down now, a direction button was held ... |

### [scrolling_and_pointer.c](scrolling_and_pointer.c)

| Function | What it does |
|---|---|
| `reset_pointer_and_dialog` | Puts the pointer at (150, 100), with no drag and no dialog |
| `Page_PointerScroll` | A click of the pointer on the page's scroll bars (no drop-down list open): an arrow scrolls by 20 and is drawn pressed, the track before or after the thumb ... |
| `Page_Clamp` | Keeps the scroll position within the page (the view is PAGE_VIEW_W by PAGE_VIEW_H) and the pointer within the screen's margins |
| `ScrollXY` | Scrolls the page by (dx, dy), closing an open drop-down list |
| `move_page_by_pad` | A move by the pad (BMOVE_\*): scrolls the page by (dx, dy), or the open drop-down list by dy lines |

Made by `tools/signs.py`.
