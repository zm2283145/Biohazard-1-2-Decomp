#!/usr/bin/env python3
"""Check that tools/ratchet.py refuses what it should and lets the rest through.

    python3 -I tools/test_ratchet.py

Each test makes a tiny project in a temporary folder, plants one kind of damage and runs the real tool there.
"""
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
NEEDED = ("ratchet.py", "problems.py", "duplicates.py", "csource.py", "names.py", "folders.py",
          "name_lines.py")
HEADER = """typedef struct {
    s32 health;
    s32 unk54;
} Thing;
void Thing_Hurt(Thing *t, s32 amount);
"""
CROW = """/* BOTH GAMES | game > enemies > crow.c */
/* The crow: it flies at the players and lands when hurt. */
#include "thing.h"

/* Takes damage off a thing's health. */
void Thing_Hurt(Thing *t, s32 amount) {
    t->health -= amount;
    t->unk54 = 1;
}

/* Makes the crow land. */
void Crow_Land(Thing *t) {
    t->health = 0;
}
"""
DOOR = """/* BOTH GAMES | game > doors > door.c */
/* Doors open and shut. */
#include "thing.h"

/* Opens the door. */
void Door_Open(Thing *t) {
    t->health = 1;
}

/* Shuts the door. */
void Door_Shut(Thing *t) {
    t->health = 2;
}
"""
ENEMIES, DOORS = "src/game/enemies", "src/game/doors"
CAW = "/* Caws. */\nvoid Crow_Caw(Thing *t) {\n    t->health = 3;\n}\n"
PAD = "/* From Sony's library. */\nint pad_read(void) {\n    return 0;\n}\n"
LAND = "    t->health = 0;\n"                                # a line of Crow_Land, to plant things after


class Ratchet(unittest.TestCase):
    def setUp(self):
        self.root = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.root)
        (self.root / "tools").mkdir()
        (self.root / "config").mkdir()
        for name in NEEDED:
            shutil.copy(TOOLS / name, self.root / "tools" / name)
        self.write("include/thing.h", HEADER)
        self.write(f"{ENEMIES}/crow.c", CROW)
        self.write(f"{DOORS}/door.c", DOOR)
        self.git("init", "-q")
        self.commit()
        self.assertEqual(self.run_tool("--update")[0], 0)
        self.commit()

    def write(self, path, text):
        (self.root / path).parent.mkdir(parents=True, exist_ok=True)
        (self.root / path).write_text(text)

    def git(self, *args):
        subprocess.run(["git", "-c", "user.name=test", "-c", "user.email=test@test", "-c", "core.hooksPath=/dev/null", *args],
                       cwd=self.root, check=True, capture_output=True)

    def commit(self):
        self.git("add", "-A")
        self.git("commit", "-q", "-m", "test")

    def allow_all(self):
        """Start the numbers again from the tree as it is, as the project did once, and commit them."""
        subprocess.run([sys.executable, "-I", "-c", "import sys; sys.path.insert(0, 'tools'); import csource, problems, "
                        "ratchet; ratchet.write_numbers(ratchet.counted(problems.find(csource.project_files())))"],
                       cwd=self.root, check=True)
        self.commit()

    def run_tool(self, *args):
        r = subprocess.run([sys.executable, "-I", "tools/ratchet.py", *args], cwd=self.root, capture_output=True, text=True)
        return r.returncode, r.stdout + r.stderr

    def refuses(self, *words):
        code, said = self.run_tool()
        self.assertEqual(code, 1, said)
        for word in words:
            self.assertIn(word, said)
        self.assertEqual(self.run_tool("--update")[0], 1, "--update must not accept it either")
        self.commit()                                        # and committing it must not hide it
        self.assertEqual(self.run_tool()[0], 1)

    def passes(self):
        code, said = self.run_tool()
        self.assertEqual(code, 0, said)
        self.assertEqual(said.count("\n"), 1, "one line when all is well")

    def plant(self, line):
        self.write(f"{ENEMIES}/crow.c", CROW.replace(LAND, LAND + line))

    def test_nothing_changed(self):
        self.passes()

    LONG = "Crow_TellEveryOtherCrowInTheRoomToTakeOff"         # 41 letters

    def long_name(self, listed):
        """Plant a function with a long name, with `listed` as its entry in a symbol list."""
        self.write("config/SLPM_654.28/game.symbol_addrs.txt", listed)
        self.write(f"{ENEMIES}/crow.c", CROW + f"\n/* Calls. */\nvoid {self.LONG}(Thing *t) {{\n    t->health = 4;\n}}\n")

    def test_long_invented_name_in_a_symbol_list(self):
        self.long_name(f"{self.LONG} = 0x005C0080; // type:func\n")
        self.refuses("name over 40 letters", self.LONG)

    def test_long_name_from_a_capcom_symbol_table(self):
        self.long_name(f"// src: MH1-SYM same code and place as MH1\n{self.LONG} = 0x005C0080; // type:func\n")
        self.passes()

    def test_long_name_only_guessed_from_a_symbol_table(self):
        self.long_name(f"// src: MH1-SYM looks alike\n{self.LONG} = 0x005C0080; // type:func guess\n")
        self.refuses("name over 40 letters", self.LONG)

    def test_long_name_from_another_source(self):
        self.long_name(f"// src: BEHAVIOUR what it does\n{self.LONG} = 0x005C0080; // type:func\n")
        self.refuses("name over 40 letters", self.LONG)

    def test_raw_offset(self):
        self.plant("    *(s32 *)((u8 *)t + 0x54) = 1;\n")
        self.refuses("raw offset", "crow.c:14: *(s32 *)((u8 *)t + 0x54) = 1;")

    def test_offset_macro(self):
        self.plant("    FIELD(t, s32, 0x54) = 1;\n")
        self.refuses("raw offset", "crow.c:14")

    def test_unnamed_field(self):
        self.plant("    t->unk54 = 2;\n")
        self.refuses("unnamed field", "crow.c:14: t->unk54 = 2;")

    def test_data_known_by_address(self):
        self.plant("    D_0071A030 = 2;\n")
        self.refuses("known only by address", "crow.c:14")

    def test_call_known_by_address(self):
        self.plant("    func_005CB470(t);\n")
        self.refuses("known only by address", "crow.c:14")

    def test_extern_in_a_c_file(self):
        self.write(f"{DOORS}/door.c", DOOR.replace("/* Opens", "extern s32 gDoors;\n\n/* Opens"))
        self.refuses("declaration inside a .c file", "door.c:5: extern s32 gDoors;")

    def test_prototype_in_a_c_file(self):
        self.write(f"{DOORS}/door.c", DOOR.replace("/* Opens", "void Crow_Land(Thing *t);\n\n/* Opens"))
        self.refuses("declaration inside a .c file", "door.c:5")

    def test_second_definition_of_a_type(self):
        self.write(f"{DOORS}/door.c", DOOR.replace("/* Opens", "typedef struct {\n    s32 health;\n} Thing;\n\n/* Opens"))
        self.refuses("second definition of a type", "door.c:5: Thing")

    def test_declaration_that_disagrees(self):
        self.write("include/door.h", "void Door_Open(s32 door, s32 speed);\n")
        self.refuses("disagrees with its function", "include/door.h:1: Door_Open")

    def test_long_name(self):
        name = "Crow_LandOnTheNearestLedgeThatIsHighEnoughForIt"
        self.write(f"{ENEMIES}/crow.c", CROW.replace("Crow_Land", name))
        self.refuses("name over 40 letters", name)

    def test_numbered_file(self):
        self.git("mv", f"{ENEMIES}/crow.c", f"{ENEMIES}/crow_2.c")
        self.refuses("numbered file", "crow_2.c")

    def test_tiny_file(self):
        self.write(f"{ENEMIES}/crow_caw.c", "/* The crow's caw. */\n\n" + CAW)
        self.refuses("one tiny function", "crow_caw.c:4: void Crow_Caw")

    def test_no_description(self):
        self.write(f"{ENEMIES}/crow.c", CROW.replace("/* Makes the crow land. */\n", "// src: MH1 0x00100A20\n"))
        self.refuses("no description", "crow.c:12: void Crow_Land(Thing *t) {")

    def test_better_elsewhere_does_not_hide_it(self):
        self.write(f"{ENEMIES}/crow.c", CROW.replace("    t->unk54 = 1;\n", ""))
        self.write(f"{DOORS}/door.c", DOOR.replace("    t->health = 2;\n", "    t->unk54 = 2;\n"))
        self.refuses("unnamed field", "door.c:12")

    def test_moving_a_file(self):
        (self.root / "src/game/birds").mkdir(parents=True)
        self.git("mv", f"{ENEMIES}/crow.c", "src/game/birds/crow.c")
        self.passes()
        self.commit()
        self.passes()
        self.assertEqual(self.run_tool("--update")[0], 0)
        self.assertIn("game/birds\t" + "0\t" * 4 + "1", (self.root / "config/ratchet.tsv").read_text())
        self.passes()

    def test_moving_and_making_worse(self):
        (self.root / "src/game/birds").mkdir(parents=True)
        self.git("mv", f"{ENEMIES}/crow.c", "src/game/birds/crow.c")
        self.write("src/game/birds/crow.c", CROW.replace(LAND, LAND + "    t->unk54 = 2;\n"))
        self.refuses("game/birds: unnamed field", "birds/crow.c:14: t->unk54 = 2;")

    def test_a_fix_in_shared_code_does_not_pay_for_one_games_code(self):
        self.write(f"{ENEMIES}/owl_f1.c", DOOR.replace("Door", "Owl"))
        self.allow_all()
        self.write(f"{ENEMIES}/crow.c", CROW.replace("    t->unk54 = 1;\n", ""))
        self.write(f"{ENEMIES}/owl_f1.c", DOOR.replace("Door", "Owl").replace("    t->health = 2;\n", "    t->unk54 = 2;\n"))
        self.refuses("game/enemies:f1: unnamed field", "owl_f1.c:12")

    def test_a_folder_no_table_lists_stops_the_tools(self):
        self.write("src/nowhere/thing.c", DOOR.replace("Door", "Nowhere"))
        code, said = self.run_tool()
        self.assertEqual(code, 1, said)
        self.assertIn("nothing says which program", said)

    def test_splitting_a_file_keeps_its_lines_problems(self):
        long_line = "/* " + "a long note " * 11 + "*/\n"
        half = "#ifdef VERSION_F2\nvoid Crow_Fly(Thing *t) {\n    t->health = 4;\n#else\nvoid Crow_Fly(Thing *t) {\n#endif\n}\n"
        self.write(f"{ENEMIES}/crow.c", CROW.replace("/* Makes", long_line + "/* Makes") + half)
        self.allow_all()
        birds = "src/game/birds"
        cut = CROW.index("/* Makes")
        self.write(f"{birds}/crow_landing.c", CROW[:cut] + long_line + CROW[cut:])
        self.write(f"{birds}/crow_flying.c",
                   '/* BOTH GAMES | game > birds > crow_flying.c */\n/* How the crow flies. */\n#include "thing.h"\n\n' + half)
        (self.root / f"{ENEMIES}/crow.c").unlink()
        self.passes()

    def test_moving_and_renaming_a_function(self):
        names = "config/SLPM_654.28/game.symbol_addrs.txt"
        self.write(names, "Thing_Hurt = 0x005C0000; // type:func\nCrow_Land = 0x005C0040; // type:func\n")
        self.write(f"{DOORS}/door.c", DOOR.replace("t->health = 2", "t->unk58 = 2"))   # so the numbers change with it
        self.allow_all()
        (self.root / f"{ENEMIES}/crow.c").unlink()
        self.write("src/game/birds/crow.c", CROW.replace("Thing_Hurt", "Thing_TakeDamage"))
        self.write("include/thing.h", HEADER.replace("Thing_Hurt", "Thing_TakeDamage"))
        self.write(names, (self.root / names).read_text().replace("Thing_Hurt", "Thing_TakeDamage"))
        self.passes()

    UNNAMED = "func_005C0080"
    PECK = "\n/* Pecks. */\nvoid {}(Thing *t) {{\n    t->unk58 = 1;\n{}}}\n"

    def name_the_peck(self, extra="", before=None, keeps=CROW):
        """A function that only its address named, then named in a symbol list and moved from crow.c, which keeps `keeps`,
        to door.c, with `extra` lines added to it."""
        names = "config/SLPM_654.28/game.symbol_addrs.txt"
        self.write(names, "Thing_Hurt = 0x005C0000; // type:func\n")
        self.write(f"{ENEMIES}/crow.c", CROW + self.PECK.format(self.UNNAMED, "") if before is None else before)
        self.allow_all()
        self.write(f"{ENEMIES}/crow.c", keeps)
        self.write(f"{DOORS}/door.c", DOOR + self.PECK.format("Crow_Peck", extra))
        self.write(names, "Thing_Hurt = 0x005C0000; // type:func\nCrow_Peck = 0x005C0080; // type:func\n")

    def test_naming_a_function_that_had_only_its_address(self):
        self.name_the_peck()
        self.passes()

    def test_naming_it_and_adding_a_problem(self):
        self.name_the_peck(extra="    t->unk5C = 2;\n")
        self.refuses("unnamed field", "t->unk5C = 2;")

    def test_a_new_function_is_not_a_renamed_one(self):
        self.name_the_peck(before=CROW)
        self.refuses("unnamed field", "t->unk58 = 1;")

    def test_a_namesake_that_is_still_there_lends_nothing(self):
        namesake = CROW + self.PECK.format(self.UNNAMED, "")
        self.name_the_peck(before=namesake, keeps=namesake)
        self.refuses("unnamed field", "t->unk58 = 1;")

    def test_one_games_list_names_nothing_of_the_other_games(self):
        theirs = "src/game/enemies/owl_f2.c"
        self.write(theirs, '#include "thing.h"\n' + self.PECK.format(self.UNNAMED, ""))
        self.name_the_peck(before=CROW)
        (self.root / theirs).unlink()
        self.refuses("unnamed field", "t->unk58 = 1;")

    def test_naming_a_function_renames_its_declarations(self):
        names = "config/SLPM_654.28/game.symbol_addrs.txt"
        self.write(names, "Thing_Hurt = 0x005C0000; // type:func\n")
        self.write(f"{ENEMIES}/crow.c", CROW + "\nvoid func_005C0080(Thing *t);\n")
        self.allow_all()
        self.write(f"{ENEMIES}/crow.c", CROW)
        self.write(f"{DOORS}/door.c", DOOR + "\nvoid Crow_Peck(Thing *t);\n")
        self.write(names, "Thing_Hurt = 0x005C0000; // type:func\nCrow_Peck = 0x005C0080; // type:func\n")
        self.passes()

    def test_a_new_name_with_a_word_the_glossary_replaces(self):
        self.write("docs/GLOSSARY.md", "| Word | Means | Old words it replaces |\n|---|---|---|\n"
                   "| action | what an actor is doing | state, mode |\n| item | a thing to carry | object (for items) |\n")
        self.allow_all()
        self.write(f"{ENEMIES}/crow.c", CROW + "\n/* Picks the crow's next action. */\nvoid Crow_SetState(Thing *t) {\n"
                   "    t->health = 5;\n}\n")
        self.refuses("name with a word the glossary replaces", "Crow_SetState")

    def test_a_glossary_word_with_a_note_is_left_to_a_reader(self):
        self.write("docs/GLOSSARY.md", "| Word | Means | Old words it replaces |\n|---|---|---|\n"
                   "| item | a thing to carry | object (for items) |\n")
        self.allow_all()
        self.write(f"{ENEMIES}/crow.c", CROW + "\n/* Drops an object. */\nvoid Crow_DropObject(Thing *t) {\n"
                   "    t->health = 5;\n}\n")
        self.passes()

    def test_moving_does_not_leave_room_behind(self):
        (self.root / "src/game/birds").mkdir(parents=True)
        self.git("mv", f"{ENEMIES}/crow.c", "src/game/birds/crow.c")
        self.write(f"{ENEMIES}/dog.c", DOOR.replace("Door", "Dog").replace("    t->health = 2;\n", "    t->unk54 = 2;\n"))
        self.refuses("game/enemies: unnamed field", "dog.c:12")

    def test_update_keeps_what_got_better(self):
        self.write(f"{ENEMIES}/crow.c", CROW.replace("    t->unk54 = 1;\n", ""))
        self.passes()
        self.assertEqual(self.run_tool("--update")[0], 0)
        self.commit()
        self.write(f"{ENEMIES}/crow.c", CROW)
        self.refuses("unnamed field", "crow.c:8")

    def test_a_new_function_may_bring_unnamed_fields(self):
        caw = "\n/* Caws. */\nvoid Crow_Caw(Thing *t) {\n    t->unk54 = 3;\n}\n"
        self.write(f"{ENEMIES}/crow.c", CROW + caw)
        self.assertEqual(self.run_tool()[0], 1)
        self.assertEqual(self.run_tool("--add", "Crow_Caw")[0], 0)
        self.passes()
        self.commit()
        self.passes()
        self.assertEqual(self.run_tool("--add", "Crow_Land")[0], 1, "Crow_Land is not new")

    def test_a_new_function_may_not_bring_raw_offsets(self):
        self.write(f"{ENEMIES}/crow.c", CROW + "\n/* Caws. */\nvoid Crow_Caw(Thing *t) {\n    *(s32 *)((u8 *)t + 0x54) = 3;\n}\n")
        self.assertEqual(self.run_tool("--add", "Crow_Caw")[0], 1)

    def test_stale_comment(self):
        self.write(f"{ENEMIES}/crow.c", CROW.replace("land. */", "land, as Crow_Perch does. */"))
        self.refuses("no longer exists", "crow.c:11: /* Makes the crow land, as Crow_Perch does. */")

    def test_compiler_trick(self):
        self.plant('    asm("nop");\n')
        self.refuses("no `match:` note", 'crow.c:14: asm("nop");')

    def test_compiler_trick_with_its_reason(self):
        self.plant('    asm("nop"); /* match: the original waits a cycle here */\n')
        self.passes()

    def test_hex_count(self):
        self.plant("    for (t->health = 0; t->health < 0x10; t->health++) {}\n")
        self.refuses("hex for a loop", "crow.c:14")

    def test_decompiler_name(self):
        self.plant("    s32 temp_v0 = 1;\n")
        self.refuses("decompiler made up", "crow.c:14")

    def test_file_without_an_opening(self):
        self.write(f"{ENEMIES}/bat.c", DOOR.replace("/* Doors open and shut. */\n", "").replace("Door", "Bat"))
        self.refuses("does not open with what it holds", "bat.c")

    def test_style(self):
        self.plant("\tt->health = 1;   \n")
        self.refuses("tab, trailing space", "crow.c:14")

    def test_unused_declaration(self):
        self.write("include/thing.h", HEADER + "#define THING_SIZE 0x60\n")
        self.write(f"{DOORS}/door.c", DOOR.replace("/* Opens", "#define DOOR_SPEED 3\n\n/* Opens"))
        self.refuses("nothing in the file uses", "door.c:5: #define DOOR_SPEED 3")

    def test_if_that_cuts_a_block_in_half(self):
        self.plant("#ifdef VERSION_F2\n    if (t->health) {\n#else\n    {\n#endif\n        t->health = 1;\n    }\n")
        self.refuses("cuts a block in half", "crow.c:14")

    def test_if_around_whole_statements(self):
        self.plant("#ifdef VERSION_F2\n    t->health = 1;\n#endif\n")
        self.passes()

    def test_library_without_its_source(self):
        self.write("libraries/sony/libpad/pad.c", "int pad_read(void) {\n    return 0;\n}\n")
        self.refuses("does not say where it comes from", "pad.c")

    def test_libraries_are_left_out(self):
        damaged = "/* From Sony's library. */\n" + CROW.replace(LAND, LAND + "    t->unk54 = 2;\n")
        self.write("libraries/sony/libpad/pad.c", damaged)
        self.write("src/engine/libraries/sdk/pad.c", damaged)
        self.passes()

    def test_moving_into_libraries(self):
        self.write("src/engine/libraries/sdk/pad.c", PAD)
        self.passes()
        self.commit()
        self.git("mv", "src/engine/libraries", "libraries")
        self.passes()

    def test_moving_out_of_libraries(self):
        code = "/* From Sony's library. */\nint pad_read(void) {\n    return func_00100000();\n}\n"
        self.write("libraries/sony/libpad/pad.c", code)
        self.commit()
        self.git("mv", "libraries/sony/libpad/pad.c", f"{ENEMIES}/pad.c")
        self.refuses("known only by address", "pad.c:3")


class Duplicates(unittest.TestCase):
    def disagreeing(self, files):
        sys.path.insert(0, str(TOOLS))
        import csource
        import duplicates
        return duplicates.Index([csource.CFile(p, t) for p, t in files.items()]).disagreeing()

    def test_an_asm_definition_agrees_with_its_prototype(self):
        found = self.disagreeing({"include/vec.h": "void Vec_Normalize(f32 *v);\n",
                                  "src/engine/maths/vec.c": "asm void Vec_Normalize(f32 *v) {\n    jr ra\n}\n",
                                  "src/engine/maths/vec2.c": "static inline void Vec_Clear(f32 *v) {\n}\n"
                                                                        "void Vec_Clear(f32 *v);\n"})
        self.assertEqual(found, {})

    def test_the_form_most_files_use_is_right(self):
        old, new = "void Tag_Get(char *a, char *b);\n", "void Tag_Get(u8 **a, char *b);\n"
        files = {"src/online/lobby/web_pages/a_area.c": old}
        files.update({f"src/online/lobby/web_pages/page{i}.c": new for i in range(3)})
        found = self.disagreeing(files)
        self.assertEqual([p.path for p in found["Tag_Get"]], ["src/online/lobby/web_pages/a_area.c"])

    def test_a_tie_blames_nobody(self):
        found = self.disagreeing({"src/online/lobby/a.c": "void Tag_Get(char *a);\n",
                                  "src/online/lobby/b.c": "void Tag_Get(u8 **a);\n"})
        self.assertEqual(found, {})

    def test_a_different_return_type_disagrees(self):
        found = self.disagreeing({"include/vec.h": "s32 Vec_Normalize(f32 *v);\n",
                                  "src/engine/maths/vec.c": "asm void Vec_Normalize(f32 *v) {\n    jr ra\n}\n"})
        self.assertIn("Vec_Normalize", found)

class FreshCheckout(unittest.TestCase):
    def test_a_fresh_checkout_passes(self):
        """The counts in config/ratchet.tsv are of what git keeps, not of files someone made on their own computer."""
        root = TOOLS.parent
        head = subprocess.run(["git", "rev-parse", "HEAD"], cwd=root, capture_output=True, text=True)
        if head.returncode:
            self.skipTest("not a git checkout")
        copy = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, copy)
        subprocess.run(["git", "clone", "-q", "--no-checkout", str(root), str(copy)], check=True)
        subprocess.run(["git", "checkout", "-q", head.stdout.strip()], cwd=copy, check=True)
        r = subprocess.run([sys.executable, "-I", "tools/ratchet.py"], cwd=copy, capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

if __name__ == "__main__":
    unittest.main()
