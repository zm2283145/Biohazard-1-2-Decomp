# Files and disc

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **files and disc**

**This folder:** Reading files from the disc and the hard drive.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [archive_files.c](archive_files.c)

| Function | What it does |
|---|---|
| `find_archive_member_index_by_name` | A file's number in a partition, or -1 |
| `service_online_file_load` | While a file loads online, keep the connection serviced |
| `read_whole_file` | Read a whole file into buf; returns its size (sectors \* 2048), 0 if it isn't there |
| `read_partition_file` | Reads file fid of the partition into buf |
| `select_room_archive` | Make `room`'s archive the room partition (0xFFFF: the common room) |
| `empty_room_archive_hook` | Does nothing in the release; return_to_front_end calls it |
| `read_room_file_by_number` | Reads file number n of the current room's archive into buf and returns its length |
| `read_room_file` | Reads the named file of the room's archive into buf and returns its length |
| `read_default_archive_member` | Reads the named file of ROMDATA.AFS (the default archive) into buf and returns its length |
| `gfx_decode_image_dispatch` | Reads a file into buf: with flag 0x10000 from the room archive, else from ROMDATA.AFS (0 if the low flags are 0) |

### [archives.c](archives.c)

| Function | What it does |
|---|---|
| `load_netbio_partitions` | Loads the file partitions 10, 13 and 14 (File 2: 10 and 13) through the audio library, waiting for each, then sets up the two partition records (ids 11 and 12) |
| `find_data_archive_member` | Index of an archive in one of the name tables ("R001.AFS" -> "R001_AFS"), -1 if not there |
| `load_nested_archive_partition` | Make partition `ptid` out of the archive `name` inside NETBIO0x.DAT (`afs` 0, 1 or 2) and wait for it |
| `find_audio_archive_member` | Returns the index of the audio archive member that a path names (its file name in upper case, the dot turned into an underscore); -1 when it is not in the table |
| `find_movie_archive_member` | File 2 has no movie archive: always -1 |
| `load_room_part_partition` | Loads the nested archive partition that holds a room part's data |
| `start_default_room_archive` | Starts the default room's archive (its partition info, room 0 and its file count; hangs when the tables are missing), then loads the sound archives |
| `initialize_adxsnd_archive_descriptor` | Loads the sound effect archive, ADXSND.AFS, as partition 3 |
| `init_bgm_and_voice_archives` | Loads the background music and voice archives, BGM.AFS and PL00_VO.AFS, as partitions 0 and 1 |
| `empty_adjacent_archive_startup_hook` | Does nothing in the release |

### [debug_file_write.c](debug_file_write.c)

| Function | What it does |
|---|---|
| `File_Write` | Creates or truncates cdrom0:NAME;1 (NAME upper-cased) and writes size bytes of buf to it |

### [disc_files.c](disc_files.c)

| Function | What it does |
|---|---|
| `empty_hook_before_file_open` | Does nothing with the path (the file calls below make it before opening a file) |
| `flFileRead` | Reads size bytes of a disc file into buf: 1, or 0 when it can't be opened |
| `flFileAppend` | Appends a buffer to the end of a named file under the game's folder |
| `flFileLength` | The size of a disc file (0 when it can't be opened) |
| `get_file_length` | Size in bytes of a file on the disc, 0 if it doesn't exist |

### [file_systems.c](file_systems.c)

| Function | What it does |
|---|---|
| `set_up_file_systems` | Sets the file system up: the host file system under the host prefix, the DVD one under the DVD prefix, then the audio library's file thread |
| `reset_host_file_system` | Sets the host file system up again with root host (prefix for the room archive), and the DVD one when it has a root; with no host the DVD is the files' source |
| `unload_host_file_list` | Unloads the host file system's file list (loads none) and forgets its name, so the next request reads it again |
| `unload_dvd_file_list` | Unloads the DVD's file list (loads none) and forgets its name, so the next request reads it again |
| `load_numbered_file_list` | Loads file list rNNN.dir for number n (-1: the default 0flist.dir, -2: the one on the HDD) |
| `adx_error_callback` | Empty function; the ADX error callback is set to this |
| `set_up_files_and_sound` | At boot: starts the file systems, the movie player and ADX sound, then loads the default file list and the sound archives |

### [hdd_install.c](hdd_install.c)

| Function | What it does |
|---|---|
| `check_game_file_sizes` | Notes the size of each of the game's files on the disc and, when the HDD partition mounts, on it: gHddPartitionState becomes 2 when one differs |
| `count_hdd_partitions_by_size` | Counts the HDD's partitions by size (from 128 MB up to the largest allowed) and how many more of each would fit in the free space |
| `get_install_check_result` | Turns the install check's state into a result code: -2 when the HDD is not formatted, -1 when it is unusable or missing, -6 when the game's partition is out of ... |
| `init_hdd_install_job` | Sets up the HDD install job in job: counts the files and the sectors they need, in whole clusters, plus room for four more clusters |
| `get_hdd_install_msg_group` | Returns the group of install messages with this number, in the game's language |
| `run_hdd_check_screen` | The boot task's hard disk screen: notes in the options whether the game can run from the HDD, and shows a message until a button is pressed when the HDD or the ... |
| `run_hdd_install_step` | Runs the install job's current step; gives the percentage done in out and returns the job's result (-1: no job) |
| `latch_hdd_install_error` | Records the install error in the job (-5 is kept, any other error becomes -99), then aborts the install |
| `install_delete_old_partition` | Install step: deletes the partition of an earlier install; -2 (there was none) is no error |
| `pick_hdd_install_layout` | Install step: counts the HDD's partitions, then picks the first layout in gHddLayoutPartitions whose counts of each size (-1 ends the list) fit them; -3 when ... |
| `install_load_two_disc_files` | Install step: loads hddrc.bin and gcres.bin off the disc into the job's buffer, the second on the next 64 bytes |
| `install_create_game_partition` | Install step: creates the game's partition from the largest size chosen, adds the others as sub-partitions and writes hddrc.bin into it |
| `format_and_mount_hdd_partition` | Install step: formats the partition and mounts it, then starts the file copy |
| `install_write_resource_files` | Install step: makes the directory pfs0:/res and writes into it each file packed in gcres.bin |
| `copy_disc_files_to_hdd` | Install step: copies the game's files from the disc, one block a call, keeping the percentage done |
| `complete_hdd_install` | Install step: done |
| `abort_hdd_install` | Marks the install as failed, closes the job's two open files, unmounts the partition and deletes it |

### [hdd_source.c](hdd_source.c)

| Function | What it does |
|---|---|
| `delete_hdd_partition` | Deletes the game's HDD partition and forgets it: 0 done, -4 for sceRemove's -2, -1 for -0x13, else -0x63 |
| `switch_file_source_hdd_or_disc` | Switches the files' source to the HDD (hdd 1) or back to the disc (0), when an HDD with the game's partition is there: mounts or unmounts it and sets the file ... |
| `delete_game_partition` | Deletes the game's HDD partition |
| `mount_hdd_partition_pfs0` | Mounts the game's HDD partition as pfs0: (flag 4 added to mode) |
| `unmount_pfs0` | Unmounts the pfs0 file system |
| `build_disc_path` | "cdrom0:\NAME;1", with NAME upper-cased |
| `build_hdd_file_path` | "pfs0:NAME" (HDD install) |
| `build_partition_name` | "hdd0:&lt;name>," and an 8-character password made from key (digits and letters) |
| `begin_resource_root_switch` | Asks for the files' source to change (hdd 0 disc, 1 HDD); service_resource_root_switch does it |
| `service_resource_root_switch` | Switches the files' source to the one asked for: 0 when there's nothing to switch or it's done, 1 while switching, -1 when it failed |

### [iop_modules.c](iop_modules.c)

| Function | What it does |
|---|---|
| `flPS2IopModuleLoad` | Load an IOP module from disc, retrying `tries` times (0: once, report failure) |
| `set_up_hdd_driver_stack` | HDD setup: load the HDD driver stack and check for the game's data on the HDD |
| `load_and_start_iop_module` | Load and start an IOP module; -1 when the module ends right away (its device isn't there) |

### [log_file.c](log_file.c)

| Function | What it does |
|---|---|
| `flLogOut` | Writes a printf-style line to the log file, ending it with a new line; the first call writes the log's header |

### [nbd_loading.c](nbd_loading.c)

| Function | What it does |
|---|---|
| `load_room_nbd_bundle` | Loads a room's bundle: its textures into the next of the two key ranges, its model, and its object model if it has one |
| `load_actor_nbd_textures_and_model` | A character's model file (the release: \*.NBD in ROMDATA.AFS): its textures (LZ packed, ids 0x1000 + 8 \* kind, 0x1100 for the high detail), model, motion and ... |
| `load_nbd_bundle_by_name` | Loads the NBD bundle NAME.NBD (from the room archive with flag 0x10000, else from COMMON\ in ROMDATA.AFS), or with no name the bundle of entry id, then takes ... |
| `load_nbd_texture_bundle` | The pictures of COMMON\name.NBD as textures from base; ids gets their ids (up to 7, -1 ends) |
| `load_nbd_model_sections` | A model from COMMON\name.NBD (textures from id): its parts unless flags & 0x7F &lt; 2, its motion when asked (and not flags & 0x80) |
| `build_model_from_nbd_header` | Sets up the model of an NBD file already in memory (no motion) |
| `func_001AA1F0` |  |

### [overlay_patch.c](overlay_patch.c)

| Function | What it does |
|---|---|
| `apply_overlay_patch` | Copies the patch data for overlay id into place once the patch set is loaded |

### [overlay_startup.c](overlay_startup.c)

| Function | What it does |
|---|---|
| `MWo3_Init` | Clears the bss after the `size` bytes of an overlay image and runs its static initialisers |

### [overlays.c](overlays.c)

| Function | What it does |
|---|---|
| `load_mwo_image_and_init` | Copy a loaded overlay to where it runs and start it |
| `read_whole_file_polled` | Read a whole file from the disc into buf |
| `load_overlay` | Loads the program overlay with the given number into its slot (task.c lists the numbers) |
| `is_overlay_loaded` | Is overlay `id` loaded in range `slot` (0: 0x540000, 1: 0x820000, 2: the network overlay last loaded)? |
| `load_netdnas_overlay` | Loads overlay 4 (NETDNAS) and records it as the one to come back to |
| `load_overlay_5_and_record` | Loads overlay 5 (NETHTTP) and records it as the one to come back to |

### [power_off.c](power_off.c)

| Function | What it does |
|---|---|
| `ps2HddPowerOffSet` | Starts the thread that waits for the console's power-off (PowerOffThread, woken through the semaphore by the CD/DVD library's power-off callback) |
| `PowerOffThread` | Once woken: closes the files on the HDD and switches the expansion bay off through its driver (with no HDD, directly), then switches the console off through ... |
| `PowerOffHandler` | The CD/DVD library's power-off callback: wakes the thread |
| `end_power_off_thread` | Ends the power-off thread and its semaphore, closes the HDD's file system and switches the expansion bay off |

Made by `tools/signs.py`.
