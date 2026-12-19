# Controllers and keyboard

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **controllers and keyboard**

**This folder:** Controllers, vibration and USB keyboards.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [ctrl.c](ctrl.c)

| Function | What it does |
|---|---|
| `flConvertRtoS` | Radians to the game's angle units (0x10000 a turn) |
| `get_player_dead_zones` | Gives player i's three dead zones (what flPADConfigSetACRtoXX stored) |
| `rescale_axis_past_dead_zone` | An axis past the dead zone, rescaled to reach 127 |
| `apply_stick_dead_zone` | A stick with the player's dead zone applied |
| `repeat_menu_directions` | Menu auto-repeat for the directions (0xF000F): 13 frames after the press, then every 3 |
| `copy_mapped_input_to_actor` | Copies a player's controls for this frame into the player's Ctrl, mapping confirm/cancel/... by the button layout |
| `build_menu_input_snapshot` | Builds the shared menu controller state from player 1's Ctrl, keeping three frames of history, folds the stick direction bits (16 to 19) into the d-pad bits ... |

Drafts that do not match the game yet: `ctrl_clear`, `ctrl_update`, `update_player_ctrls`.

### [flpad01.c](flpad01.c)

| Function | What it does |
|---|---|
| `flPADDestroy` | Shuts the pad system down |

### [input.c](input.c)

| Function | What it does |
|---|---|
| `PADDeviceInit` | Starts the controller libraries; returns 0 when either fails |
| `ps2PADWorkClear` | Clears the pad work areas |
| `PADPortOpen` | Opens a pad socket on the given port and slot |
| `pad_copy` | Returns a copy of the pad data |
| `vec_copy` | Returns a copy of the dead-zone values |
| `tarPADInit` | Starts the pad system and sets every pad's data to the neutral state; returns 0 on failure |
| `flPADConfigSetACRtoXX` | Stores the three dead-zone values of pad i (x, then y for the right stick and z for the left) |
| `flPADInitialize` | Starts the pads and gives the game an empty input record per pad, with the default dead zones |
| `flPADWorkClear` | Clears the game's per-pad input records (flpad_root) |
| `flPADConfigSet` | Stores the configuration of pad i and applies its three dead-zone values |
| `is_pad_connected` | Pad n is connected (type 0x8000: none) |

### [pad_memory.c](pad_memory.c)

| Function | What it does |
|---|---|
| `flpad_ram_clear` | Clears size bytes of memory starting at dst |

### [pad_port.c](pad_port.c)

| Function | What it does |
|---|---|
| `Pad_EndLibs` | Closes the socket, then libpad2 and libdbc |

### [padread.c](padread.c)

| Function | What it does |
|---|---|
| `flupdate_pad_button_data` | Updates a pad's button state: previous, current, newly pressed, newly released and changed |
| `count_button_hold_frames` | Counts how many frames each of 24 buttons has been held, up to 255 |
| `poll_port0_pad` |  |
| `scale_stick_axis` | A stick axis (0-255) to -127..127; the bytes 87 to 168 give 0 (the dead zone) |
| `compute_stick_angle_and_magnitude` |  |
| `lever_analog_to_digital` | Returns the direction bits of a stick pushed past 37, picked from 16 slices of its angle; 0 near the centre |
| `read_pad_port0` |  |
| `tarPADFixedAnalogSelectSwitch` | Stores the switch that locks the pads to analog mode |
| `flPADFixedAnalogSelectSwitch` | Sets the analog lock; the same as tarPADFixedAnalogSelectSwitch |
| `is_known_pad_in_port0` | Returns 1 when a controller of a known type is in port 0, else 0 |
| `poll_pad_identify` | Boot check, called each frame: -1 while the pad in port 1 is still being identified; otherwise turns the analog lock on and returns 1 when a known pad is in, ... |

Drafts that do not match the game yet: `read_pad_socket`, `decode_controller_packet`.

### [ps2PAD.c](ps2PAD.c)

| Function | What it does |
|---|---|
| `flPADShockSet` | Starts or stops the rumble of pad pad_id: level 0 to 7 is the strength, time the number of frames; time 0 stops it |

### [tarpad01_f1.c](tarpad01_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tarPADDestroy` | Clears the pad work and shuts the pad device down |

### [tarpad01_f2.c](tarpad01_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `tarPADDestroy` | Clears the pad work and shuts the pad device down |

### [usb_kbd.c](usb_kbd.c)

| Function | What it does |
|---|---|
| `UsbKb_IsConnected` | 0 when keyboard port is connected (gUsbKbInfo, read again), else -1 |

### [usbkb.c](usbkb.c)

| Function | What it does |
|---|---|
| `UsbKb_StartLibrary` | Start the library: done (0) if it can't or no keyboard can connect |
| `UsbKb_WaitForKeyboard` | Start-up step: waits until the library reports a keyboard plugged in; ends the start-up when there is none |
| `UsbKb_Configure` | Start-up step: turns key repeat off and sets the code type, the key arrangement and the read mode |
| `UsbKb_SetLeds` | Sets the USB keyboard's LED mode and moves to the next step once it takes effect |
| `UsbKb_FinishSetup` | The last step: marks a keyboard as ready |
| `read_usb_keyboard` | Reads the keyboard once it's set up (running the set-up step until then): returns its keys as {modifiers, LEDs, 7 key codes}, or 0 |
| `UsbKb_RunSetupStep` | Runs the current step of the USB keyboard start-up |
| `UsbKb_SkipStep` | Moves the keyboard start-up to its next step |

### [vibe.c](vibe.c)

| Function | What it does |
|---|---|
| `clear_vibration_state` | Clears the vibration state |
| `refresh_vibration_connection` | Turns vibration on when the pad in this port is connected and off, stopping any pattern, when it is not |
| `submit_vibration_bytes` | Sends the two motor bytes to the pad's vibration actuators, when it has them |
| `stop_vibration_pattern` | Switches both motors off and ends the running pattern |
| `run_vibration_task` | Task: keeps the vibration state current each frame and advances the pattern that is playing |
| `start_vibration_pattern` | Starts vibration pattern n when the player's Vibration option is on and the pad has a motor; `port` is not used |
| `start_vibration_pattern_ungated` | Starts vibration pattern n (0 to 8) from its first step even when the player has turned vibration off (it skips the option the other function checks); `port` ... |
| `start_pad0_vibration` | Starts vibration pattern n on pad port 0, respecting the player's Vibration option |
| `stop_pad0_vibration` | Stops the vibration on pad port 0 |

Drafts that do not match the game yet: `advance_vibration_pattern`.

Made by `tools/signs.py`.
