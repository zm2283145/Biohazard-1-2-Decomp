#!/usr/bin/env python3
"""Check tools/game_lines.py and tools/name_lines.py, and that the other tools leave their lines out of descriptions.

    python3 -I tools/test_labels.py

Each test writes the line into a small piece of C and reads it back. It needs no disc and no build.
"""
import re
import sys
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import csource  # noqa: E402
import game_lines  # noqa: E402
import name_lines  # noqa: E402
import signs  # noqa: E402
import skipped  # noqa: E402

BOTH, ONE, TWO = {"f1", "f2"}, {"f1"}, {"f2"}


def games_of(text, wanted):
    """Game_lines' marked() with `wanted` ({function name: set of games}) in place of what the build says."""
    parsed = csource.parse("src/x/test.c", text)
    defined = [game_lines.Defined(fn, set(wanted[fn.name]), set(wanted[fn.name])) for fn in parsed.functions]
    return game_lines.marked(text, defined)


def spelt(text):
    return name_lines.marked(text, csource.parse("src/x/test.c", text).functions)


class GameLines(unittest.TestCase):
    def test_a_function_with_no_comment_gets_one_above_its_notes(self):
        text = "void a(void) {\n    f();\n}\n\n// src: MH1 0x0\nvoid b(void) {\n    g();\n}\n"
        out = games_of(text, {"a": BOTH, "b": ONE})
        self.assertIn("/* Both games. */\nvoid a(", out)
        self.assertIn("/* File 1 only. */\n// src: MH1 0x0\nvoid b(", out)

    def test_the_line_ends_every_kind_of_comment(self):
        text = ("/* One line. */\nvoid a(void) {\n}\n\n/* Two\n   lines. */\nvoid b(void) {\n}\n\n"
                "/*\n * Starred.\n */\nvoid c(void) {\n}\n\n// Slashes.\nvoid d(void) {\n}\n")
        out = games_of(text, {"a": TWO, "b": TWO, "c": TWO, "d": TWO})
        self.assertIn("/* One line.\n   File 2 only. */\nvoid a", out)
        self.assertIn("   lines.\n   File 2 only. */\nvoid b", out)
        self.assertIn(" * Starred.\n * File 2 only.\n */\nvoid c", out)
        self.assertIn("// Slashes.\n// File 2 only.\nvoid d", out)

    def test_a_wrong_line_is_corrected_and_a_right_one_is_left(self):
        text = "/* Does it.\n   Both games. */\nvoid a(void) {\n}\n"
        out = games_of(text, {"a": ONE})
        self.assertEqual(out, "/* Does it.\n   File 1 only. */\nvoid a(void) {\n}\n")
        self.assertEqual(games_of(out, {"a": ONE}), out)

    def test_a_note_about_the_other_game_holds_the_line(self):
        text = "/* NOT USED BY FILE 2: its own is in x_f2.c. */\nvoid a(void) {\n}\n"
        out = games_of(text, {"a": ONE})
        self.assertEqual(out, "/* NOT USED BY FILE 2: its own is in x_f2.c.\n   File 1 only. */\nvoid a(void) {\n}\n")

    def test_skip_note_and_game_line_can_be_regenerated_together(self):
        note = "/* NOT USED BY FILE 2: its own is in x_f2.c. */\n"
        tagged = "/* NOT USED BY FILE 2: its own is in x_f2.c.\n   File 1 only. */\n"
        code = "void a(void) {\n}\n"
        description = "/* Does it.\n   File 1 only. */\n"
        match = "/* match: keep this loop. */\n"

        def mark(text):
            return skipped.marked("src/game/test.c", text, [("a", note)])

        for before, expected in ((note + tagged + code, tagged + code),
                                 (description + note + match + code, note + description + match + code)):
            self.assertEqual(mark(before), expected)
            self.assertEqual(games_of(expected, {"a": ONE}), expected)
            self.assertEqual(mark(expected), expected)

    def test_description_before_own_prototype(self):
        text = "/* Takes an item.\n   File 1 only. */\nvoid take(int n);\n"
        self.assertEqual(signs.says(text, len(text), "take"), "Takes an item")
        self.assertEqual(signs.says(text, len(text), "drop"), "")

    def test_the_line_is_not_a_description(self):
        text = "void a(void) {\n}\n\n/* Does it. */\nvoid b(void) {\n}\n"
        out = games_of(text, {"a": BOTH, "b": BOTH})
        functions = csource.parse("src/x/test.c", out).functions
        self.assertEqual([fn.description for fn in functions], ["", "Does it."])
        self.assertEqual(signs.says(out, out.index("void a"), "a"), "")
        self.assertEqual(signs.says(out, out.index("void b"), "b"), "Does it")

    def test_the_games_come_from_what_the_build_lists(self):
        listed = {("f1", "game"): {"a", "b"}, ("f2", "game"): {"a"}}
        skipped = {("f1", "game"): set(), ("f2", "game"): set()}
        text = "/* A. */\nvoid a(void) {\n}\n\n/* B. */\nvoid b(void) {\n}\n"
        found = {d.function.name: d.games for d in game_lines.definitions("src/game/test.c", text, listed, skipped)}
        self.assertEqual(found, {"a": BOTH, "b": ONE})


class NameLines(unittest.TestCase):
    def test_the_owners_example(self):
        self.assertEqual(name_lines.line("sk_pltchange"), "sk_pltchange: soft keyboard, change palette.")

    def test_a_name_that_reads_as_plain_words_gets_no_line(self):
        for name in ("Moth_LeaveWall", "load_room_collision_files", "func_005C0080", "D_0071A030"):
            self.assertIsNone(name_lines.line(name), name)

    def test_a_part_nobody_explains_is_left_out_and_not_guessed(self):
        self.assertIsNone(name_lines.line("Scr_Frobnicate"))
        self.assertEqual(name_lines.spell("Scr_Frobnicate"), (None, "Frobnicate"))

    def test_a_line_is_never_longer_than_the_limit(self):
        self.assertTrue(all(len(f"{line}") <= name_lines.LONGEST for line in map(name_lines.line, ["sk_pltchange"])))

    def test_the_line_starts_the_comment_and_is_not_added_twice(self):
        text = "/* Moves it.\n   Both games. */\nvoid sk_pltchange(void) {\n}\n"
        out = spelt(text)
        self.assertEqual(out, "/* sk_pltchange: soft keyboard, change palette.\n   Moves it.\n   Both games. */\n"
                              "void sk_pltchange(void) {\n}\n")
        self.assertEqual(spelt(out), out)

    def test_a_comment_that_starts_with_the_name_is_still_a_description(self):
        text = "/* sk_pltchange: moves it. */\nvoid sk_pltchange(void) {\n}\n"
        out = spelt(text)
        self.assertEqual(csource.parse("src/x/test.c", out).functions[0].description, "sk_pltchange: moves it.")

    def test_a_star_comment_and_a_function_without_a_comment(self):
        out = spelt("/*\n * Moves it.\n */\nvoid sk_pltchange(void) {\n}\n\nvoid sk_key_repeat(void) {\n}\n")
        self.assertIn("/*\n * sk_pltchange: soft keyboard, change palette.\n * Moves it.\n */", out)
        self.assertIn("/* sk_key_repeat: soft keyboard, key repeat. */\nvoid sk_key_repeat", out)

    def test_the_two_tools_give_the_same_text_in_either_order(self):
        text = "void sk_pltchange(void) {\n}\n\n/* Moves it. */\nvoid sk_key_repeat(void) {\n}\n"
        wanted = {"sk_pltchange": BOTH, "sk_key_repeat": TWO}
        one = spelt(games_of(text, wanted))
        two = games_of(spelt(text), wanted)
        self.assertEqual(one, two)
        self.assertEqual(csource.parse("src/x/test.c", one).functions[1].description, "Moves it.")

    def test_every_word_it_knows_is_in_the_glossary(self):
        glossary = (TOOLS.parent / "docs" / "GLOSSARY.md").read_text().lower()
        missing = [word for table in (name_lines.TAGS, name_lines.SHORT) for word in table
                   if word.lower() not in glossary]
        self.assertEqual(missing, [], "add these to docs/GLOSSARY.md before the tool uses them")

    def test_no_line_has_a_full_stop_inside(self):
        self.assertIsNone(re.search(r"\.", name_lines.line("sk_pltchange")[:-1]))


if __name__ == "__main__":
    unittest.main()
