# Web pages

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **web pages**

**This folder:** The small web browser that shows the lobby's pages.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [browser_steps/](browser_steps) | The browser's steps: starting, each frame, waiting for a page, leaving | 52 |
| [dialogs/](dialogs) | The browser's dialog boxes and its error pages | 18 |
| [drawing/](drawing) | Drawing the page and what is around it: shapes, the page's items, scroll bars, the menu, the pointer | 100 |
| [html_tags/](html_tags) | What each HTML tag does, one file per kind of tag | 153 |
| [input_and_focus/](input_and_focus) | The pad, the pointer and the keyboard on a page: scrolling, the item with the focus, going back | 14 |
| [loading_and_cache/](loading_and_cache) | Getting pages: addresses, the request queue, the history and the cache, the browser's memory | 80 |
| [page_layout/](page_layout) | Laying out the page: lines of text, inputs, tables and their cells, the page's size | 75 |
| [pictures/](pictures) | Unpacking a page's PNG and BMP pictures and making textures of them | 24 |
| [reading_html/](reading_html) | Reading a page's HTML: the parser, the attributes of a tag, the characters written by name | 23 |

## Files here

### [browser_dialog_steps_f2.c](browser_dialog_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `BsPoster_NextStep` | skip_post_step_four (browser_steps/posting_to_the_server.c): the browser's next step |
| `Browser_AddressAction` | The action of the browser's address dialog: checks the images, or loads the page whose address was typed (end_wait_and_request_url of ... |
| `Browser_OpenAccount` | Opens the account page in the browser when there is an address for it; else shows the account entry window |
| `Browser_LeaveRetry` | Leaves the page as the browser always does, then sets File 2's retry flag and resets the browser |
| `Browser_SetupDialog` | Once the page's address is ready, sets up the browser's dialog |
| `Browser_IsDialogIdle` | Returns 1 while the browser's dialog has nothing to do |
| `Browser_Leave` | Leaves the web browser with result 1 |
| `Browser_ClearMode` | Clears the browser's mode |

### [tag_actions_f2.c](tag_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ignore_tag` | A tag that the page reader reads and ignores |
| `read_image_alt_attribute` | &lt;IMG ALT=...>: keeps the image's alternative text, with its text tokens replaced |
| `read_area_alt_attribute` | &lt;AREA ALT=...>: keeps the area's alternative text |
| `ignore_tag_end` | A closing tag that the page reader reads and ignores |
| `read_font_color_attribute` | &lt;FONT COLOR=...>: keeps the font colour as text |

Made by `tools/signs.py`.
