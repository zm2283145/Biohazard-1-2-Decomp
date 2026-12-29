"""Where the source is, what each folder is, and what a file's place says about the build.

The games' own code is in src/<subject>/. Other companies' code, which the games were built with, is in
libraries/<company>/<library>/. Both games share one tree:

  - which game: a file that only one game has ends in _f1 or _f2 (zombie_f1.c, File 1's). Every other file is built for
    both games, with #ifdef VERSION_F2 where they differ.
  - which program: the folder says it (SRC_PROGRAMS, LIBRARY_PROGRAMS). A new file joins its folder's program; if it
    belongs to another, give it its own line.

The rest of the project uses the names on the disc: the games' executables (SLPM_654.28 is Biohazard Outbreak, File 1;
SLPM_656.92 is File 2) and their programs (GAME.BIN is `game`).
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "src"
LIBRARIES = ROOT / "libraries"
BOTH = "both"
REGIONAL = "reg"
ONLY = {"SLPM_654.28": "f1", "SLPM_656.92": "f2"}
GAME_SUFFIX = re.compile(r"_(f[12]|reg)(?=\.\w+$)")
SIGNS = {BOTH: "BOTH GAMES", "f1": "FILE 1 ONLY", "f2": "FILE 2 ONLY", REGIONAL: "US AND PAL ONLY"}
PROGRAMS = {                                 # program: what the lists and pages call it
    "game": "game",
    "main": "engine",
    "netwk": "online_lobby",
    "demo": "title_screen",
    "single": "offline_mode",
    "submain": "game_helpers",
    "netaq": "online_game_session",
    "nethttp": "secure_web_library",
    "netdnas": "disc_check_library",
    "insdnas": "disc_check_installer",
}
ON_DISC = {
    "main": "the main executable",
    "game": "GAME.BIN",
    "netwk": "NETWK.BIN",
    "demo": "DEMO.BIN",
    "single": "SINGLE.BIN",
    "submain": "SUBMAIN.BIN",
    "netaq": "NETAQ.BIN",
    "nethttp": "NETHTTP.BIN",
    "netdnas": "NETDNAS.BIN",
    "insdnas": "the disc check installer (File 2)",
}
# Which program a folder or a file of src/ is built into; the longest entry that fits wins. A file is listed without its
# game's suffix, so one line covers both games' versions.
SRC_PROGRAMS = {
    "engine": "main",
    "engine/movies": "submain",
    "engine/sound/enemy_sound_files.c": "submain",
    "engine/drawing/ingame.c": "submain",
    "engine/drawing/effect_draw.c": "submain",
    "engine/maths/geom.c": "submain",
    "engine/models_and_animation/chardata.c": "submain",
    "engine/models_and_animation/skel.c": "submain",
    "engine/not_sorted_yet/helpers_own1.c": "submain",
    "engine/not_sorted_yet/helpers_stubs.c": "submain",
    "game": "game",
    "game/partner_ai": "single",             # part of playing the game, but on the disc it is in SINGLE.BIN
    "game/game_flow/records.c": "submain",
    "game/game_flow/record_log.c": "submain",
    "menus/character_select": "submain",
    "menus/collection": "demo",
    "menus/in_game": "game",
    "menus/inventory_map_and_files": "game",
    "menus/results": "single",
    "menus/title_screen": "demo",
    "offline_mode": "single",
    "online/connection": "main",
    "online/connection/network_wrapper_short.c": "submain",
    "online/disc_check": "netdnas",
    "online/disc_check/inetdnas.c": "insdnas",
    "online/game_session": "netaq",
    "online/game_session/keeping_players_in_step": "game",
    "online/lobby": "netwk",
    "online/secure_web": "nethttp",
}
# A library's files are in its own folder when they are built into its usual program (listed here), and in a folder
# named for the program when they are built into another one: several programs carry their own copy.
LIBRARY_PROGRAMS = {
    "access": "netwk",
    "cri": "main",
    "open_source": "main",
    "open_source/zlib": "netwk",
    "rsa": "nethttp",
    "sony": "main",
    "sony/dnas": "netdnas",
    "sony/libhttp": "nethttp",
    "sony/medius": "netdnas",
    "sony/netgui": "netwk",
    "unidentified": "main",
}
PROGRAM_FOLDERS = {f"copy_in_{program}": program for program in ("main", "netwk", "nethttp", "netdnas", "insdnas")}

ABOUT = {                                    # what a folder is, by its path below src/
    "engine": "The engine: drawing, sound, files, memory, controllers, movies",
    "engine/controllers_and_keyboard": "Controllers, vibration and USB keyboards",
    "engine/drawing": "Setting up the screen and sending things to be drawn, the in-game scene among them",
    "engine/files_and_disc": "Reading files from the disc and the hard drive",
    "engine/maths": "Angles, vectors and matrices",
    "engine/memory": "Handing out memory",
    "engine/memory_cards": "Saving to and loading from memory cards",
    "engine/models_and_animation": "3D models and how they move",
    "engine/movies": "Playing the movies (CRI Sofdec)",
    "engine/pictures_and_textures": "Pictures, textures and video memory",
    "engine/sound": "Sound effects and music",
    "engine/starting_up": "Starting the game, the options and running each frame",
    "engine/text": "Fonts and writing text on the screen",
    "game": "Playing the game: enemies, characters, items, rooms",
    "game/camera": "The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera",
    "game/combat": "Hit shapes and damage",
    "game/effects": "Smoke, sparks, blood and other effects",
    "game/enemies": "One folder or file per enemy, and what they share",
    "game/game_flow": "Starting a game, changing rooms, event flags, record points, the results",
    "game/game_flow/flags_and_messages": "Event flags, door and switch flag words, and the lines of text shown at the bottom of the screen",
    "game/game_flow/game_setup": "Starting a game: clearing everything, loading a scenario and a room, and clearing a room again",
    "game/game_flow/messages": "Messages (the cutscenes that play when players change rooms): loading, playing and their actors",
    "game/items": "Items in the room and in the inventory",
    "game/other_characters": "Characters the computer plays",
    "game/partner_ai": "The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking",
    "game/player": "The players' characters: moving, getting hurt, struggling free, pushing things",
    "game/rooms": "Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks",
    "game/scripts": "The scripts that run a room's events",
    "game/sound": "Sound effects",
    "game/talk": "Spoken lines and when they are said",
    "game/weapons": "Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away",
    "menus": "The screens you see: the title screen, character select, the inventory, map and files, the results",
    "menus/character_select": "Character select: the lookups behind the select screen and the record pages",
    "menus/collection": "The Collection menu, its list screens and unlock flags",
    "menus/in_game": "The map screen's code and File 2's code entry, from GAME.BIN, not yet sorted by screen",
    "menus/inventory_map_and_files": "The inventory screen, the item box, the map, the file reader and item messages",
    "menus/results": "The results and stats screens, and the collected text pages (offline)",
    "menus/title_screen": "The title screen, the menus before a game, the demos",
    "offline_mode": "Playing offline: the game's messages without a network. The partners' AI is in game/partner_ai",
    "online": "Everything for playing online: the lobby, the game session, the connection, the secure web and disc check",
    "online/connection": "Talking to the online servers: the network connection itself",
    "online/disc_check": "Sony's online disc check: the steps that run and set it up. The rest of it is in libraries/",
    "online/game_session": "An online game while it runs: joining it, passing messages, who owns which item",
    "online/game_session/keeping_players_in_step": "Telling the other players of an online game what happens here, and "
                                                   "acting on what they tell",
    "online/lobby": "The online lobby: logging in, rooms, chat, mail",
    "online/lobby/accounts_and_records": "Accounts, players' records and results",
    "online/lobby/chat": "Chat",
    "online/lobby/friends_and_mail": "Friend lists and messages",
    "online/lobby/japanese_typing": "Turning typed letters into Japanese",
    "online/lobby/keyboard": "The on-screen and USB keyboards",
    "online/lobby/menus": "The lobby's menus and options",
    "online/lobby/network_settings": "Setting up the network connection",
    "online/lobby/rooms_and_floors": "Choosing an area and a room, and waiting in it",
    "online/lobby/talking_to_the_server": "The messages to and from the lobby server",
    "online/lobby/web_pages": "The small web browser that shows the lobby's pages",
    "online/lobby/web_pages/browser_steps": "The browser's steps: starting, each frame, waiting for a page, leaving",
    "online/lobby/web_pages/dialogs": "The browser's dialog boxes and its error pages",
    "online/lobby/web_pages/drawing": "Drawing the page and what is around it: shapes, the page's items, scroll bars, the "
                                      "menu, the pointer",
    "online/lobby/web_pages/html_tags": "What each HTML tag does, one file per kind of tag",
    "online/lobby/web_pages/input_and_focus": "The pad, the pointer and the keyboard on a page: scrolling, the item with "
                                              "the focus, going back",
    "online/lobby/web_pages/loading_and_cache": "Getting pages: addresses, the request queue, the history and the cache, "
                                                "the browser's memory",
    "online/lobby/web_pages/page_layout": "Laying out the page: lines of text, inputs, tables and their cells, the page's "
                                          "size",
    "online/lobby/web_pages/pictures": "Unpacking a page's PNG and BMP pictures and making textures of them",
    "online/lobby/web_pages/reading_html": "Reading a page's HTML: the parser, the attributes of a tag, the characters "
                                           "written by name",
    "online/secure_web": "Fetching secure web pages: the game's side of it. The rest of it is in libraries/",
}
ANYWHERE = {                                 # folders several places have
    "not_sorted_yet": "Code whose place nobody has worked out yet",
}
SEE_ALSO = {                                 # folder below src/: [(path from the root, what is there)]
    "menus": [("src/online/lobby/menus", "the online lobby's own menus and options"),
              ("src/online/lobby/keyboard", "the on-screen keyboard")],
    "menus/character_select": [("src/menus/title_screen", "the offline select screen is in title.c"),
                               ("src/online/lobby/rooms_and_floors", "choosing a character online")],
    "online": [("libraries/sony", "Sony's libhttp, DNAS disc check, Medius and network settings screens"),
               ("libraries/rsa", "RSA's secure connections and certificates")],
}
# config/<ELF>/game.parts.tsv sorts GAME.BIN into categories and parts; these are not folders of src/game/
MOVED_PARTS = {
    "menus": "menus/in_game",
    "enemies/moth": "game/enemies/giant_moth",
    "menus/screens": "menus/in_game/screens",
    "menus/files_and_map": "menus/inventory_map_and_files",
    "keeping_players_in_step": "online/game_session/keeping_players_in_step",
}
LIBRARY = {                                  # the folders of libraries/, by their path below it
    "access": "ACCESS: Japanese typing",
    "access/ask_kana_kanji": "ACCESS's ASK: turning typed kana into kanji",
    "cri": "CRI: sound and video playback",
    "cri/adx": "CRI ADX: music and sound streams",
    "cri/files": "CRI's file system, and its disc and host file reading",
    "cri/mpeg_video": "CRI's MPEG video decoder",
    "cri/not_identified": "CRI code whose part of CRI's libraries nobody has worked out",
    "cri/sofdec": "CRI Sofdec: the movie player",
    "cri/stream_joint": "CRI's stream joints: the buffers that pass data between its parts",
    "cri/system": "CRI's shared helpers",
    "open_source": "Free software",
    "open_source/libgcc": "The compiler's own helpers (GNU)",
    "open_source/newlib": "The C library (newlib)",
    "open_source/zlib": "zlib: unpacking compressed data, for the lobby's PNG pictures",
    "rsa": "RSA Security: encryption, certificates and secure connections",
    "rsa/rcom": "RSA's certificates and encryption",
    "rsa/rcom/lent_to_disc_check": "RCOM files listed with the secure web program that the disc check builds from "
                                   "(config/<ELF>/netdnas.lib.txt)",
    "rsa/sslc": "RSA SSL-C: secure connections, derived from SSLeay and OpenSSL",
    "rsa/sslc/crypto": "SSL-C's cryptography: the extra data slots here, and a folder for each other part",
    "rsa/sslc/crypto/asn1": "ASN.1: encoding and decoding certificates and keys",
    "rsa/sslc/crypto/bio": "BIO: SSL-C's input and output streams",
    "rsa/sslc/crypto/bn": "Arithmetic on big numbers",
    "rsa/sslc/crypto/des": "DES encryption",
    "rsa/sslc/crypto/dh": "Diffie-Hellman key exchange",
    "rsa/sslc/crypto/dsa": "DSA signatures",
    "rsa/sslc/crypto/err": "Reporting errors",
    "rsa/sslc/crypto/evp": "EVP: one interface to the ciphers and digests",
    "rsa/sslc/crypto/hmac": "HMAC message authentication",
    "rsa/sslc/crypto/lhash": "Hash tables",
    "rsa/sslc/crypto/md5": "MD5 digests",
    "rsa/sslc/crypto/objects": "Object identifiers and their names",
    "rsa/sslc/crypto/pem": "PEM: keys and certificates as text",
    "rsa/sslc/crypto/rc2": "RC2 encryption",
    "rsa/sslc/crypto/rc4": "RC4 encryption",
    "rsa/sslc/crypto/rsa": "RSA keys and signatures, and the default RSA and Diffie-Hellman methods",
    "rsa/sslc/crypto/sha": "SHA digests",
    "rsa/sslc/crypto/stack": "Stacks: SSL-C's growable lists",
    "rsa/sslc/crypto/x509": "X.509 certificates: finding, reading and checking them",
    "rsa/sslc/ssl": "The SSL and TLS protocol: contexts, connections, handshakes",
    "sony": "Sony: the PlayStation 2 libraries and online services",
    "sony/dnas": "Sony's online disc check (DNAS)",
    "sony/libcdvd": "The disc drive",
    "sony/libdbc": "Controller ports",
    "sony/libdev": "The vector units' debug access",
    "sony/libdma": "Moving data by DMA",
    "sony/libgraph": "The graphics synthesiser",
    "sony/libhttp": "Sony's web pages library (HTTP)",
    "sony/libipu": "The image processing unit",
    "sony/libkernl": "The PlayStation 2 kernel: threads, interrupts, modules, files",
    "sony/libmc": "Memory cards",
    "sony/libmc2": "Memory cards, the second library, with its file system",
    "sony/libmpeg": "Sony's MPEG video",
    "sony/libpad2": "Controllers, the second library",
    "sony/libscf": "The console's own settings: language, clock",
    "sony/libusbkb": "USB keyboards",
    "sony/libvib": "Controller vibration",
    "sony/libvu0": "Vector maths on the vector unit",
    "sony/loadfile": "Loading modules",
    "sony/medius": "Sony's online game library",
    "sony/netgui": "Sony's network settings screens and network configuration library (netcnfif)",
    "sony/not_identified": "Sony code whose library nobody has worked out",
    "unidentified": "Library functions whose maker is not known",
}


def parts_of(path):
    """A path (of the project, or a Path under it) as its folders and file name below the project."""
    if isinstance(path, Path):
        path = path.relative_to(ROOT).as_posix()
    return path.split("/")


def owner(path):
    """Which game a source file is for: BOTH, "f1" or "f2", from the end of its name."""
    m = GAME_SUFFIX.search(parts_of(path)[-1])
    return m[1] if m else BOTH


def games_with(program):
    """The games that have a program: every game has the main executable; the disc check installer is File 2's alone."""
    versions = json.loads((ROOT / "config/versions.json").read_text())
    return [game for game, v in versions.items() if program == "main" or program in v.get("overlays", {})]


def built_for(path):
    """Which game a file is built for: what its name says, or the only game that has its program."""
    has = games_with(program_of(path))
    return has[0] if owner(path) == BOTH and len(has) == 1 else owner(path)


def without_game(name):
    """A file's name without its game's suffix: zombie_f1.c is File 1's zombie.c."""
    return GAME_SUFFIX.sub("", name)


def program_of(path):
    """The program a source file is built into. A file in a folder no table lists stops the caller: left out quietly, it
    would not be built."""
    top, *parts = parts_of(path)
    if top == LIBRARIES.name:
        for folder in reversed(parts[:-1]):
            if folder in PROGRAM_FOLDERS:
                return PROGRAM_FOLDERS[folder]
        table, parts = LIBRARY_PROGRAMS, parts[:-1]
    else:
        table, parts = SRC_PROGRAMS, [*parts[:-1], without_game(parts[-1])]
    for n in range(len(parts), 0, -1):
        if program := table.get("/".join(parts[:n])):
            return program
    sys.exit(f"tools/folders.py: nothing says which program {'/'.join(parts_of(path))} is built into; add its folder to "
             f"{'LIBRARY_PROGRAMS' if top == LIBRARIES.name else 'SRC_PROGRAMS'}")


def sources(whose, program, pattern="*.c"):
    """A program's source files for one game's own code or for both games': each library's first, then the games' own
    code, because where two files have one function the build links the last. whose: a game's executable, or BOTH."""
    whose = ONLY.get(whose, whose)
    return [path for top in (LIBRARIES, SRC) for path in sorted(top.rglob(pattern))
            if owner(path) == whose and program_of(path) == program]


def subject(path):
    """The folder of src/ that names what a file is about: engine/drawing, online/lobby/chat, offline_mode."""
    folders = parts_of(path)[1:-1]
    return "/".join(folders[:3 if folders[:1] == ["online"] else 2])


def part_folder(category, part="-"):
    """Where a category, or a part of one, of config/<ELF>/game.parts.tsv is below src/."""
    if moved := MOVED_PARTS.get(f"{category}/{part}"):
        return moved
    folder = MOVED_PARTS.get(category, f"game/{category}")
    return folder if part == "-" else f"{folder}/{part}"


def about(path):
    """What a folder is: its path below src/, or libraries/... for a library's; "" when no table says."""
    if path.startswith(f"{LIBRARIES.name}/"):
        below = path.removeprefix(f"{LIBRARIES.name}/")
        name = below.rsplit("/", 1)[-1]
        if below not in LIBRARY and name in PROGRAM_FOLDERS:
            return f"The copy of this library that is built into {ON_DISC[PROGRAM_FOLDERS[name]]}"
        return LIBRARY.get(below, "")
    return ABOUT.get(path) or ANYWHERE.get(path.rsplit("/", 1)[-1], "")


def spoken(name):
    """A folder's name as it reads in a sentence."""
    return name.replace("_", " ")
