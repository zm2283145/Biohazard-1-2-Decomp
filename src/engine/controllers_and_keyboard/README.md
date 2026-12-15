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
| `repeat_menu_directions` | Menu auto-repeat for the directions (0xF000F): 12 frames, then every 3 |
| `copy_mapped_input_to_actor` | A player's controls for this frame (at 0xF78): online ours from pad 0, offline from the character's pad (partners have none); confirm/cancel/... mapped by the ... |
| `build_menu_input_snapshot` | Builds the shared menu controller state from the pads, keeping three frames of history |

Drafts that do not match the game yet: `ctrl_clear`, `ctrl_update`, `func_001AF820`.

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
| `pad_copy` |  |
| `vec_copy` |  |
| `tarPADInit` | Starts the pad system and sets every pad's data to the neutral state; returns 0 on failure |
| `flPADConfigSetACRtoXX` | Stores three pad configuration values for pad i |
| `flPADInitialize` | Input setup: controllers, then the button-mapping table |
| `flPADWorkClear` | Clears the pad configuration area |
| `flPADConfigSet` | Stores the configuration of pad i and applies its three values |
| `test_port_status_and_device_id` | Pad n is connected (type 0x8000: none) |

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
| `tick_24_saturating_raw_button_hold_bytes` | Counts how many frames each of 24 buttons has been held, up to 255 |
| `copy_port0_pad_state` |  |
| `convert_raw_stick_axis_deadzone` | A stick axis (0-255) to -127..127, with a dead zone from 88 to 167 |
| `compute_stick_angle_and_magnitude` |  |
| `lever_analog_to_digital` | Turns an analog stick position into one of eight directions, or 0 when it is near the centre |
| `read_pad_port0` |  |
| `tarPADFixedAnalogSelectSwitch` | Stores the setting that fixes the analog mode |
| `flPADFixedAnalogSelectSwitch` | Stores the setting that fixes the analog mode (calls tarPADFixedAnalogSelectSwitch) |
| `get_analog_mode` | Returns the stored analog mode setting |
| `wait_for_controller_identify` | Boot: wait while a controller is still being identified; then how many known ones are in |

Drafts that do not match the game yet: `service_input_device_init`, `decode_controller_packet`.

### [ps2PAD.c](ps2PAD.c)

| Function | What it does |
|---|---|
| `flPADShockSet` |  |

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
| `usbkbdm_Init` | Start the library: done (0) if it can't or no keyboard can connect |
| `usbkbdm_getInfo` | Is a keyboard plugged in? |
| `usbkbdm_setting` | Set the keyboard up |
| `usbkbdm_setLEDMD` | Sets the USB keyboard's LED mode and moves to the next step once it takes effect |
| `UsbKb_StepDone` | The last step: marks a keyboard as ready |
| `read_usb_keyboard` | Reads the keyboard once it's set up (running the set-up step until then): returns its keys as {modifiers, LEDs, 7 key codes}, or 0 |
| `usbkbdm_init` | Runs the current step of the USB keyboard start-up |
| `UsbKb_StepNext` | Moves the keyboard start-up to its next step |

### [vibe.c](vibe.c)

| Function | What it does |
|---|---|
| `clear_vibration_state` | Clears the vibration state |
| `refresh_vibration_connection` | Turns vibration on when the pad in this port is connected and off, stopping any pattern, when it is not |
| `submit_vibration_bytes` | Sends the two motor bytes to the pad's vibration actuators, when it has them |
| `stop_vibration_pattern` | Switches both motors off and ends the running pattern |
| `run_vibration_task` | Task: keeps the vibration state current each frame and advances the pattern that is playing |
| `start_vibration_pattern` | Start vibration pattern n (when vibration is on and the pad has a motor) |
| `start_vibration_pattern_ungated` | Starts vibration pattern n (0 to 8) from its first step, when vibration is on |
| `request_port0_vibration_gated` | Starts vibration pattern n on pad port 0 |
| `stop_port_zero_controller_vibration` | Stops the vibration on pad port 0 |

Drafts that do not match the game yet: `advance_vibration_pattern`.

Made by `tools/signs.py`.
