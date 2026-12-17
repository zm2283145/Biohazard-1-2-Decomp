# Title screen

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **title screen**

**This folder:** The title screen, the menus before a game, the demos.

Built into DEMO.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [demo_const_tables_f1.c](demo_const_tables_f1.c)

**File 1 only.**

### [demo_const_tables_f2.c](demo_const_tables_f2.c)

**File 2 only.**

### [demo_param_tables_f1.c](demo_param_tables_f1.c)

**File 1 only.**

### [demo_param_tables_f2.c](demo_param_tables_f2.c)

**File 2 only.**

### [demo_sound_tables_f1.c](demo_sound_tables_f1.c)

**File 1 only.**

### [demo_sound_tables_f2.c](demo_sound_tables_f2.c)

**File 2 only.**

### [objmot_f2.c](objmot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00547B20` | Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over |
| `func_00547300` | As GAME's advance_animation_track_frame_and_boundary_flags: moves a motion layer on by speed frames |
| `func_00547860` | As GAME's func_0055C190: mixes layer's blend in (and, on layer 0, the root's place, from the saved place while 0x10 is set) and counts its frames down |
| `func_005474E0` | As GAME's func_0055BE60; in File 2's demo, a motion running past its end while the demo work's 0xD5 is set also puts the character back at its starting place |
| `func_00547710` | As GAME's tick_actor_animation_tracks_candidate, without its first call: advances o's motion layers by speed (layer 0 last) |
| `func_00547AA0` | As GAME's consume_model_root_translation_delta: the root bone's motion since last frame into R(o)[0-2] |
| `func_00547B60` |  |
| `func_00547C50` | Starts the viewer: all 1 only resets it; else its choices, models (D_0047F4D0), characters (D_0047BD30) and the first file |
| `func_00547E10` | Sets up the Collection viewer's characters (D_0024B074's objs): all of them, or only the first (the rest hidden), standing at their places of row unk3E - 1 ... |
| `func_00547F40` | The picked model file's name (into name) by unkDB |
| `func_005480C0` | Picks unkDB from unkD2 and unkD3 and hands it to func_00547F40 |
| `func_00548210` | Loads the picked model file and gives the first five characters its motions and (by unkDB) its roster; 1 once it is in |
| `func_00548370` | Gives a viewer character the picked model (unkA9: its costume and file, 0xFF the kind's own), its size, slot and render states, then its first motion; -1 for ... |
| `ClampLow` | Raises a value to low when it is below it |
| `ClampHigh` | Lowers a value to high when it is above it |
| `func_005488F0` | The viewer's camera: the stick moves in and out, the held buttons shift it |
| `func_00548AC0` | Resets a viewer's character: its draw flags, status and the camera, then its first step |
| `func_00548BA0` | A viewer character's frame: keeps where it was, then its step and func_00549180 |
| `func_00548C30` | The character's step (act[2]): the first starts motion 0x64, the next (0x63) plays it on unless flag 0x37 is set or unkCC holds it |
| `func_00548CE0` | Draws the viewer's characters (the drawing callback) |
| `func_00548E00` | Draws o's shown model parts (as SUBMAIN's func_003435F0, without its sorted and env parts); a, b and color aren't used |
| `func_00548FF0` | As SUBMAIN's func_00344AB0, with the current pass in the demo work |
| `func_00549040` | As SUBMAIN's func_00346AD0, also keeping the position at 0x80 |
| `func_00549180` | As GAME's Char_UpdateMatrix, without its pose call: the character's world matrix (at 0x50) from its angles and position, with the frame's pushes applied |
| `func_005490B0` | Moves a viewer character's root up while its bone 21 is above it (by its model's height, or unkAA8 alone for type 2) |
| `HasTracks` | A motion set: byte 1 its layers; at 0xFA4 each motion's first track (bit 15 apart) |
| `func_00549480` | Puts the viewer's eye dist away from D_00568730 (level with it) and points the camera (D_00313548, D_00313554) from there |
| `func_00549610` | As SUBMAIN's skeleton scaling, when the model has its first block |
| `func_00546DB0` | Starts motion (in ms) on layer of o from frame start, blending over blend frames |
| `func_00547230` | Starts motion on o's layers from its first motion set (both for kinds 3 and 4: 2) |

Drafts that do not match the game yet: `func_00549290`.

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00544250` | Loads font 6, removes two draw callbacks, ends the profile fade and runs the exit step |
| `func_00544650` | Sends the shop to its state 4, at its first step |
| `func_00544670` | Sends the shop to its state 5, at its first step |
| `func_005447C0` | Sends the shop to its state 2, at step 2 |
| `func_00549B70` | Sets bit n of a row of the second flag table when on is 1, else clears it |
| `func_0054B0A0` | Draws five pictures and the shop's title text, centred at the top |
| `func_0054D970` | Passes the number that belongs to entry n (0 to 10) to the function for its group |
| `func_0054F1C0` | Sends the title screen to sub-state 3 and clears its steps and timers |
| `func_0054F1E0` | Sends the title screen to sub-state 1 and clears its steps, timers and the skip flag |
| `func_0054F210` | Sends the title screen to sub-state 2 and clears its steps and timers |
| `func_0054F3D0` | Draws two sprites of the picture loaded under key 0xB |
| `func_0054FAA0` | Runs func_0034E0C0 unless feature 0xE is on |
| `func_00551690` | Bit `bit` of row `row` of a bit table (0x964 bytes a row) |
| `func_005516E0` | Returns bit n of the second unlock byte |
| `func_00551810` | Returns bit 0 of the first unlock byte |
| `func_00551830` | Returns bit 2 of the first unlock byte |
| `func_00552B50` | Sends the list screen to state 8, at its first step |
| `func_00552BB0` | Sends the list screen to state 0xB, at its first step |
| `func_00552C60` | Sends the list screen to state 0xF, at its first step |
| `func_00552C80` | Removes four draw callbacks, runs three system frames, cancels the profile fade and runs the exit step |
| `func_0055ADA0` | Hides the screen's element 0x59 |
| `func_0055ADB0` | Shows the screen's element 0x59 |
| `func_0055ADC0` | Hides the choice screen's elements 0x39 to 0x5D and 0x6A |
| `func_0055AF40` | Hides the choice screen's element 0x54 |
| `func_0055BAE0` | Clears palette entry 0 and the 0xAD00-byte work area at D_0031381C, and keeps the area's address |
| `func_0055C2F0` | Stops stream channel 0 in the way the music's state asks for, then runs func_00349E20 |
| `func_0055F720` | Drops the title menu's work, stops the three stream channels and loads font 6 |
| `func_00557AF0` | Draws n boxes (the items' places) shaded with four corner colours |
| `func_0054BFF0` | File 2's take on File 1's title menu drawing (collection_f1.c func_0054BFF0): fonts D_0056A160, textures from the demo work's list at 0x20, entry 0x3B left ... |
| `func_0054BDB0` | File 2's draw_collection_layout_sprites: n items of 0xE bytes, pictures from font, plain boxes (kind 1) or boxes drawn by func_0054E4B0 (kind 2), then bilinear ... |
| `func_0054C050` | func_0054BDB0 with the font's texture ids as given (not from 0x2600) |

### [own2_f2.c](own2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005442B0` | Draws two sprites of the picture loaded under key 9 |
| `func_00564340` | The same as func_005442B0, not on page 5 steps 2 and 3 |
| `func_0054E4B0` | A filled rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's width; as func_00548EB0 without a texture |

### [scene_f2.c](scene_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `clamp_color` | Adds a value to a colour component and clamps the result to 0 to 255 |
| `func_00548690` | As GAME's publish_scene_secondary_color_adjusted (mode 2), with all three lights always handed over unmoved |

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00544B40` | Empty function |
| `func_00546170` | Empty function |
| `func_00546180` | Calls func_005446C0 and returns its result |
| `func_00546190` | Empty function |
| `func_005461A0` | Calls func_005446C0 and returns its result |
| `func_005461B0` | Empty function |
| `func_005461C0` | Calls func_005446C0 and returns its result |
| `func_00550C10` | Empty function |
| `f2_func_00552C10` | Leaves the mode list: takes its drawing off, runs three system frames, ends the profile fade, runs the exit step and sets unk70 |
| `func_00551820` | Returns bit 3 of the first unlock byte |
| `func_0055AF50` | Shows the choice screen's element 0x54 |
| `query_disabled_feature_52` |  |

### [title.c](title.c)

| Function | What it does |
|---|---|
| `func_005403B0` | Resets the title screen's counters and moves it to its first state |
| `func_00540BB0` | Moves the title screen to state 2, substate 5 and clears its menu data |
| `func_00540C10` | When the title's task ends |
| `func_005400D0` |  |
| `func_00540080` | Runs the title task's current step |
| `func_00540220` | Reads the first pad's buttons into the title screen's work area and runs the handler for its current state |
| `func_00540340` | Runs the handler for the title screen's current substate |
| `func_00540C40` | Sets the title screen to its first sub-mode and clears its step and counters |
| `func_00540C60` | Resets the title screen's step, counters and substate (File 2 returns to the first screen) |
| `func_00540CB0` | Start pressed? |
| `func_005415E0` | A picture with texture handle tex |
| `DrawPicAt` | Draws picture tex with sprite src (copied into s) in the given colour |
| `func_00541680` | The title pictures: the logo (0), or the three title parts (1) |
| `func_00540E30` | Sub 0: the splash, 160 frames (start skips to the last 20) |
| `func_00540C90` | Sets the title screen to its second sub-mode and clears its step and counters |
| `func_00540CD0` | To the main menu |
| `func_00540D00` | "PRESS START", pulsing |
| `func_005411F0` | Stops the movie: wait 10 frames for it, 1 if none is running |
| `func_00541240` | Runs a step unless the feature is disabled |
| `func_00541FA0` | Empty function |
| `func_00550AD0` | File 2: from 0xC3501 on D_00311D34, watches the buttons for the code D_00568C10; 1 when entered |
| `func_00540F30` |  |
| `func_005412A0` | File 2: 5 instructions differ (the registers after unregister_render_callback in step 3), so File 2 still links its assembly |
| `func_0054FE60` | File 2's sub 0: its first movie and sound; start skips it |
| `func_00540450` |  |
| `func_00541270` | Runs a second step unless the feature is disabled |
| `func_005403E0` | Highlight the chosen entry (blinks it) |
| `func_00541800` | The menu pictures: the frame opens, flashes, the entries appear; then the highlight |
| `func_00540940` | The menu's labels, centred, the chosen one in another colour |
| `func_00540A50` | Runs the handler for the selection screen's current state, then its extra step |
| `func_00542020` |  |
| `func_00541FB0` | On its first step loads the selection screen, afterwards runs it |
| `func_00541CB0` | The sub-menu's pictures: its frame and two entries (the second one depends on D_00301D7F) |
| `func_00551070` | File 2's menu like func_00541CB0's with 16 pictures, its two entries from their own sprites |
| `func_005507B0` | File 2's two-entry menu, the entries centred |
| `func_00551330` | File 2: draws its two-entry menus while the state's sub is 1 or 2 |
| `func_00550D00` | Draws the title screen's parts while it is in sub-modes 1 and 2 |
| `func_005423C0` | Loads the 0x44 prize pictures (resource ids 0x2600 on) |
| `func_00542490` |  |
| `func_00542560` | Clears the selection screen's work area and loads its textures, including the save picture |
| `func_00542F70` | Leaving the select screen: stop the music, free select.tex |
| `func_00542FA0` | Draws the save picture sprite of the selection screen, when it is loaded |
| `func_00542640` | Sets the select screen up: its pictures, and the save files with their items |
| `func_00543A40` | Puts the files on the wheel, the current one in front |
| `func_00543B40` | Starts a turn of the wheel (dir 1: backwards) |
| `func_00544620` | Select step 8: choose a save file (a wheel of files; the items list on request) |
| `func_00544310` | Puts the title menu in state 9 with no selection |
| `func_00544370` | Hides the wheel's arrows |
| `func_00544390` | Back from the item list to the wheel |
| `func_00544430` | The current file's item list |
| `func_00543DA0` | One frame of the wheel's turn |
| `func_005440C0` | The wheel's arrows (pictures 0x24, 0x25): fade in, hold, fade out |
| `func_00544B80` | Draws the file wheel, or the item list |
| `func_00548EB0` | A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), as main's emit_textured_sprite_from_desc with its depth passed in |
| `func_0054C240` | Draws a 7 by 8 grid of the colours D_0055B210 and a red line across it at y 0xC0-0xC1 |
| `func_00548A00` | Draws n of the select screen's pictures: blend mode by kind, mirrored (c) or flipped (d) |
| `func_00545A70` | Hides the arrows and the characters' highlights |
| `func_005442F0` | Puts the title menu in state 8 with no selection |
| `func_00544330` | Puts the title menu in state 10 with no selection |
| `func_00544540` | The character's item list off, and on |
| `func_00544570` | Shows the selection screen's elements and highlights the entry of the current file |
| `func_00544FA0` | The character screen's pictures: which are shown at first, and where |
| `func_00545290` | Puts the characters' portraits on the wheel, the chosen one in the middle |
| `func_00545840` | The character wheel's arrows (pictures 0x17, 0x18): fade in, hold, fade out |
| `func_00545530` | One frame of the character wheel's turn |
| `func_00545AB0` |  |
| `func_00545780` |  |
| `func_00544350` | Puts the title menu in state 11 with no selection |
| `func_005482F0` |  |
| `SelectOpen` | Moves n of the pictures in or out |
| `func_00540B10` | The title is done: free its textures and start what was chosen |
| `func_0054A0C0` | Copies the demo work's 16 bytes at 0xC (File 2: 0x14) to D_00306390, then apply_saved_options |
| `func_005423B0` | Sets a title screen flag |
| `func_00542550` | Runs the title screen's next step for its work area |
| `func_00542460` | Releases the assets under keys 0x2600 and up (0x44 of them) and compacts memory |
| `func_00549640` | Stops the demo's music (by how it was started) and the movie |
| `func_0054A610` | Moves a list's cursor by `step` for the pad bits 1 (back) and 2 (on), staying within 0..n-1; plays sound 2 when it moved |
| `func_0054A680` | The same for the pad bits 4 and 8, wrapping around at the ends |
| `func_00549130` | Starts the music file "E3-Bio_Mix.adx" on the second ADX player; -1 when the file isn't there |
| `func_005491A0` | The same for "demo/s414000a.adx", after func_0034A480(1) |
| `func_00549210` | Starts the demo's cut scene n (0 and 0x46: the title's music files): its room, movie, and the voices and music queued after it |
| `func_00549470` | Moves the demo's music on while func_0034A2F0 is 0: 1 once it is done with |
| `func_00549550` | The same as func_00549470 once the movie has finished (func_0034A290 is 2); for the second kind, the movie first starts when query_stream_channel_start_ready ... |
| `func_00542540` | Runs func_00549690 |
| `func_00547290` | Changes the debug number picked by w->unkD with the repeating buttons: by 1, 10 (0x100) or 100 (0x200), wrapping at 1000 |
| `func_005498E0` | Saves the options for the demo's screen, keeping them in range, then puts them back (func_00549A50) |
| `func_00549A50` | Puts the options the demo saved back |
| `func_0054D800` | The demo screen's task step: sets its work up after the title's, then runs func_00551F80 (File 2: func_005627B0, with its background scrolling meanwhile) |
| `func_005525D0` | Prints text at (x, y) a word at a time: spaces advance half a line height per character, a new line starts lineH lower, and &lt;c0> to &lt;c3> change the colour |
| `DrawChoice` | The choice's two answers, the picked one lit, with a mark between them |
| `func_0054D050` | The sliding puzzle drawn: n by n tiles from the picture (-1: the hole), 32 or 40 pixels, and while frame is set the corner frame |
| `func_0054D2A0` | Slides the tile next to the hole into it, from the side dir names (0 below, 1 above, 2 right, 3 left), with the sound when asked |
| `func_0054D4A0` | The sliding puzzle's step: (0) starts at picture 0 on a 4 by 4 grid, (1) sets up the picture's corner and size and shuffles it, (2) slides by the pad until ... |

Drafts that do not match the game yet: `func_00543050`, `func_00545350`, `func_00546500`, `func_00547340`, `func_00546D40`, `func_00547CF0`.

### [title_f2.c](title_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0054FAD0` | As func_00541240 |
| `func_00550C20` | A screen task step (as func_00541FB0) |
| `func_00550C90` | The same for another screen |
| `func_0055A1B0` | Lays the wheel out from the picked entry (those off screen hidden, the picked one in its own colour), and shows the entry before it when it reaches onto the ... |
| `func_0055A8A0` | Fades element 0x24 or 0x25 in and out (as func_005440C0) |
| `func_0055AAF0` | Lays the wheel out, then shows entries 0x24 on for as many as there are, 0x23-0x3D, and hides 0x3E-0x63 and the two fading ones (0x24, 0x25) |
| `func_0055B870` | The same for element 0x18 or 0x19 |
| `func_0055D3C0` | Moves a cursor by step with buttons 1 and 2, within 0 to n - 1 |
| `func_0055D4B0` | The same with buttons 4 and 8 |

### [title_tables_f1.c](title_tables_f1.c)

**File 1 only.**

### [title_tables_f2.c](title_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
