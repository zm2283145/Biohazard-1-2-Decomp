# Browser steps

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **browser steps**

**This folder:** The browser's steps: starting, each frame, waiting for a page, leaving.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [changing_step.c](changing_step.c)

| Function | What it does |
|---|---|
| `BsRetValOnly` | Empty |
| `Dialog_EmptyStep` | Empty |
| `func_0056C790` | Sends the browser to mode 1, step 0, with no object in use |
| `To_BodyMain_RcvSrc` | Sends the browser to the step that receives a page's source (mode 1, step 1) |
| `To_BodyMain_ActDsp` | Sends the browser to the step that shows the page (mode 1, step 5) |
| `To_QuitMain_Init` | Sends the browser to its end (mode 2), with mode telling why |
| `func_005897E0` | Empty |
| `Net_LoadOverlay` | Leaves the network screens for overlay 5 (mode 0) or 4 (mode 1) once func_0058E1D0 is 0; returns 1 when done |

### [clearing_the_page.c](clearing_the_page.c)

| Function | What it does |
|---|---|
| `Page_New` | Clears the keyboard text, the page's objects, textures and draw commands (an empty title first), the page's view (at 0, 0, 0x248 by 0x17C), its kind and the ... |
| `BsSetRenderState` | Passes the render states 1 and 0x14 on to the graphics library (as its byte) and returns its result; any other state is left alone and answers 1 |

### [frame.c](frame.c)

| Function | What it does |
|---|---|
| `func_00561350` | Closes the browser: frees the cached pictures, ends the web download, and loads the font and text list the lobby uses |
| `Browser_StartLeaving` | On a request to leave the browser, once: cancels the requests and waits for them in a step picked by how far the page has loaded (asked for: 15; images: 12), ... |
| `func_005615F0` | One frame of the browser: reads the pad, runs the downloads and the leave request, runs the current screen's step and draws; returns the browser's result |
| `Page_WaitPostThenLeave` | Waits for the browser's answer, then quits the browser and moves it to its last stage |
| `Browser_Timers` | Counts down the page's style wait, its META refresh delay (while the menu, input and box states allow) and the timer of the last move |
| `Page_CreateFrame` | Loads the browser's pictures and sets up each of its drawing parts |
| `Browser_RunEnd` | The browser's end mode: runs the current step of closing the browser, then sets the render state |

### [leaving.c](leaving.c)

| Function | What it does |
|---|---|
| `BsQuit01_Push1` | Moves and draws every layer once more, so that its objects can close |
| `func_00565E90` | Frees the page's objects |
| `func_00565F10` | Releases the page's textures and all the work objects and ends with result 1 |
| `To_ReqCancelWait` | Cancels all requests and goes to step step, which waits until they are |
| `func_0056CAD0` | Leaves the browser with a result (BROWSER_\*) |

### [page_has_arrived.c](page_has_arrived.c)

Drafts that do not match the game yet: `func_00562880`.

### [page_steps.c](page_steps.c)

| Function | What it does |
|---|---|
| `BsNormalMode` | A frame of the browser in normal mode: empties the draw list, runs the mode's frame, then the dialogs' step |
| `BsInitMain` | Runs the start's current step |
| `Page_FreeObjs` | Gives the page's works back, up to the first empty entry of their list |
| `Browser_TakeStartUrl` | Starts a page: takes its address from D_0068C4A0, notes whether it is one of two addresses in D_0023C098, and empties the draw command buffer |
| `Browser_StartFirstPage` | Resets the browser's login form to the default account and shows picture 7 |
| `Browser_RunLobbyStep` | The lobby's pages' BMODE_RUN: the current step's function (Loading_Request after it is empty) |
| `Page_RequestStep` | Runs the page's receive step: a page Browser_TakeStartUrl marked has the login posted to it (when D_0023BD3C is 1 or 2), any other is asked for by its address |
| `Page_ParseStep` | Parses the received page and notes whether its route is one of the fixed ones whose address pairs are kept |
| `Page_ShownStep` | Runs the shown page (8): cancels the request and goes to page 9 when style bit 0x20 and bit 0x8000 of unk4F8A4 are set, or calls Page_ReloadOrShow when the ... |
| `func_00565CD0` | Sets the state byte of each dialog object and moves to step 1 |

### [posting_to_the_server.c](posting_to_the_server.c)

| Function | What it does |
|---|---|
| `BsPoster01_PostData1` | Steps 1 to 4 only go on to the next |
| `BsPoster02_PostData2` |  |
| `BsPoster03_PostData3` |  |
| `BsPoster04_PostData4` |  |
| `func_00561880` | Waits for the answer, then ends |
| `func_00561950` | Waits for the last answer, then leaves the browser as failed |

### [starting.c](starting.c)

| Function | What it does |
|---|---|
| `func_00560F90` | Clears the browser's work and loads its first pictures |

### [waiting_for_requests_to_end.c](waiting_for_requests_to_end.c)

| Function | What it does |
|---|---|
| `BsBody06_WaitCancel1` | Keeps the browser moving until what was stopped has ended, then shows the page again: the page's request, the reading of its HTML (dropped at once) or the ... |
| `BsBody07_WaitCancel2` | Goes back (histDir 1) or forward (2) in the page history |
| `route_browser_dialog_reset_action` | Sends the browser back to the start of its normal mode |
| `route_browser_dialog_url_request_action` | Asks for the page at the address kept in gBrowserState->url |
| `route_browser_dialog_confirm_to_5940c0` | Loads the page again |
| `BsBody11_WaitCancel6` | Ends the browser, with end type 1 |
| `BsBody12_WaitCancel7` | Ends the browser, with end type 2 |
| `func_005630E0` | Once the request has its answer, puts up the network error dialog over the page |
| `BsBody14_WaitCancel9` | Puts up the network error dialog over the page |

### [waiting_for_requests_to_end_f2.c](waiting_for_requests_to_end_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00562F70` |  |
| `func_00562FD0` |  |

### [waiting_for_the_page.c](waiting_for_the_page.c)

| Function | What it does |
|---|---|
| `func_00562670` | A frame of parsing the page: runs a step of the HTML parser (func_00574890) and moves on by what it reports |

Drafts that do not match the game yet: `func_00562340`.

### [watching_the_connection.c](watching_the_connection.c)

| Function | What it does |
|---|---|
| `Browser_CheckConnection` | Unless the login is being saved: starts leaving the browser when that was asked for; else, the first time the network fails (CpInetGetStatus gives 1 or 2) and ... |

Made by `tools/signs.py`.
