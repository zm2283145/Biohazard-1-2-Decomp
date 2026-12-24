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
| `Page_Navigate` | The page's pad, stick and keys, each frame |
| `historyForward` | Opens the next page of the history, or shows this one again when there is none |
| `Browser_GoBack` | Goes back in the history: shows the page again when there is nowhere to go, else opens the page before |
| `Page_ReloadOrShow` | Asks for the page again when the browser may reload it and no style wait is running; with nothing to ask for, shows the page as it is |
| `Page_ScrollInput` | Scrolls a page that has the right scroll bar (PAGE_STYLE_VSCROLL): by 20 when the pointer, moved by the left stick or by the directions and arrow keys, is at ... |
| `Page_DragScroll` | Drags a scroll bar's thumb with the pointer while confirm is held |

### [choosing_an_item.c](choosing_an_item.c)

| Function | What it does |
|---|---|
| `PageObj_Activate` | Gives page item number item the focus when it can be chosen: 1 when it did |

### [drawing_the_focus.c](drawing_the_focus.c)

| Function | What it does |
|---|---|
| `Page_DrawFocus` | Marks the focused item: a button gets its skin piece (by its shape, in the cursor's colour), anything else a blinking frame cut off at the foot |

### [item_under_the_pointer.c](item_under_the_pointer.c)

| Function | What it does |
|---|---|
| `Page_PointAt` | Puts the focus on the page item under the pointer; over a scroll bar or over no item the focus stays as it was |

### [links_and_forms.c](links_and_forms.c)

| Function | What it does |
|---|---|
| `Select_ListClick` | A click while drop-down list i is open |
| `Link_Follow` | Follows the link of object i (its s1) |
| `Form_Submit` | Sends the form that holds the button, object number button |
| `Portal_HandleData` | Acts on a data page's reply by its kind (BrowserState.pageMode) once its result is "OK". A session reply (1, 2) posts the connection id and the user id to the ... |

### [list_cursor_and_entries.c](list_cursor_and_entries.c)

| Function | What it does |
|---|---|
| `List_MoveCursor` | Moves the dialog's chosen line (BrowserSub.dlgCursor) up or down from the pad, the stick or the arrow keys, keeps it in 1..arg0 and calls play_cursor_sound ... |
| `parse_list_entry_fields` | Reads a list entry's name and text from a comma-separated record, and sets the entry's state from the digit after them |
| `Html_Csv` | Reads the quoted texts of a page's &lt;CSV> block (the parse position is on "&lt;CSV>") into the account form's store, by the block's kind: the session's or the ... |

### [moving_the_focus.c](moving_the_focus.c)

| Function | What it does |
|---|---|
| `Page_ScrollToItem` | Moves the focus to a page item, scrolling the page until the item shows, and returns 1 |

### [pointer_and_keys_f2.c](pointer_and_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `close_open_select_list` | Closes the open select list: puts the pointer 10 below the top of the list's field in view and plays the cancel sound |
| `Select_Down` | Moves the open list's cursor down a row (DROPLIST_ROW_H); at the last row shown, scrolls a list of more than DROPLIST_ROWS options (listTop, its first option ... |
| `Select_Up` | Moves the open list's cursor up a row; at the first row shown, scrolls the list back |
| `check_pointer_move_allowed` | -1 when a key or button has already moved the choice: the Enter key or an arrow key was down last frame, an arrow key is down now, a direction button was held ... |

### [reading_the_pad.c](reading_the_pad.c)

| Function | What it does |
|---|---|
| `Browser_ReadPad` | Copies this frame's buttons from the first pad, and sets each stick's tilt (3 from 126 on, 2 from 90, 1 from 40, else 0) and its direction: 4 less its angle in ... |

### [scrolling_and_pointer.c](scrolling_and_pointer.c)

| Function | What it does |
|---|---|
| `reset_pointer_and_dialog` | Puts the pointer at (150, 100), with no drag and no dialog |
| `Page_PointerScroll` | A click of the pointer on the page's scroll bars (no drop-down list open): an arrow scrolls by 20 and is drawn pressed, the track before or after the thumb ... |
| `Page_Clamp` | Keeps the scroll position within the page (the view is PAGE_VIEW_W by PAGE_VIEW_H) and the pointer within the screen's margins |
| `ScrollXY` | Scrolls the page by (dx, dy), closing an open drop-down list |
| `move_page_by_pad` | A move by the pad (BMOVE_\*): scrolls the page by (dx, dy), or the open drop-down list by dy lines |
| `Page_Click` | A click of the pointer on the page, below the scroll bars: picks from an open drop-down list, or acts on the object under the pointer (a text box opens the ... |
| `Form_Reset` | A form's reset button: finds the form the button belongs to and empties every text and password box of it |

Made by `tools/signs.py`.
