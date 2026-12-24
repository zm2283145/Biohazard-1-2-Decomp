# Dialogs

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **dialogs**

**This folder:** The browser's dialog boxes and its error pages.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [dialog_steps.c](dialog_steps.c)

| Function | What it does |
|---|---|
| `Dialog_PageStep` | No dialog: the page has the pad |
| `Dialog_ChoiceStep` | The message boxes' choices (BDLG_MODE_CHOICE): the kept login's question (dialog kind 4), yes or no (kind 5) and keep or clear the kept login (kind 6) |
| `Dialog_InputStep` | Puts the soft keyboard in state 1 |
| `Dialog_CloseMenu` | Closes the menu of three choices: back to dialog step 0 with the pointer in state 1 |
| `Dialog_ResetBoxState` | Closes the account dialog: back to dialog step 0 with the box and the pointer in state 1 |
| `Dialog_SaveLogin` | Dialog step: saves the changed account |
| `BsCsMove05_CapRegist` | Dialog step with two choices: 1 leaves the browser (a page still loading is stopped first), 2 and cancel close it |
| `Dialog_Ok` | Dialog step with nothing to choose: confirm and cancel both close it |
| `QuitPage_Run` | Quit page: on the quit request, plays the sound, then leaves or waits for the open requests to stop |
| `Dialog_NoStep` | Empty |
| `Browser_ClearKeepAccount` | Clears gBrowserKeepAccount |
| `To_NetErrorDialog` | Puts up the network error dialog (dialog step 7) |
| `Dialog_RunStep` | Runs the current dialog step through its table, indexed by BrowserSub.dlgMode |

### [error_page.c](error_page.c)

| Function | What it does |
|---|---|
| `BsHtmlMemcpy2` | Copies n bytes to \*cursor and moves \*cursor to the copy's last byte (a string's terminator, which the next piece overwrites) |
| `BsMakeErrorHtml` | Builds the error page in buf: the head, the message, the code's label, the error code, and the end, with a link back to the portal's menu when `back` is set |

### [opening_and_running.c](opening_and_running.c)

| Function | What it does |
|---|---|
| `BsCsMain` | Runs the dialogs' step (BrowserSub.dlgStep, DLG_STEP_\*) |
| `Dialog_Close` | Closes the dialog with the sound of its answer (1 yes, 0 no) and gives the pad back to the page |
| `Form_SetLoginId` | Keeps the login id a sign-up page gives in its comment (MH2's Form_SetLoginId, without the second copy) |
| `Browser_OpenDialog` | Opens the dialog box of a kind (BDLG_KIND_\*) with the choice cursor on choice number cursor (MH2's Browser_OpenDialog) |
| `Page_SetKind` | Keeps what the page is to the game and opens the dialog it asks for (MH2's Page_SetKind): on the menu reached from the top page with another login id than the ... |

### [signin_error.c](signin_error.c)

| Function | What it does |
|---|---|
| `Portal_ShowErrorPage` | Turns the sign-in error code into an error page and makes it the next page: returns 1 when it did, 0 when the page is a session or account data page (it leaves ... |

Made by `tools/signs.py`.
