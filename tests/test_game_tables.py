"""Gameplay table placement with synthetic compiler sections, assembly and map entries."""
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build


class GameTables(unittest.TestCase):
    def setUp(self):
        self.obj = build.ROOT / "build/game/c/test.o"
        self.section = ".rodata.action"
        self.live = [(self.obj, self.section, 0x700010)]
        self.tables = [(self.obj, self.section, 0x700010, 12), (self.obj, self.section, 0x700020, 8)]

    def test_duplicate_sections_keep_alignment_without_padding_credit(self):
        sections = [(self.section, 12), (self.section, 8)]
        with patch.object(build.mwo_sections, "sections", return_value=sections):
            self.assertEqual(build.game_tables(self.live), self.tables)
            with self.assertRaises(SystemExit):
                build.game_tables(self.live + self.live)

    def test_only_loaded_sections_count(self):
        lines = (" .rodata.action\n   0x00700010 0xc build/game/c/test.o\n"
                 " .rodata.action\n   0x00700020 0x8 build/game/c/test.o\n")
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "link.map"
            for actual in (lines, lines.replace("0x8", "0x4"), lines.replace("test.o", "other.o"), ""):
                # A duplicate outside .load0 is never evidence.
                path.write_text("\n.load0 0x540040\n" + actual + "\n.load0_bss\n" + lines)
                if actual == lines:
                    build.verify_game_tables(path, self.tables)
                else:
                    with self.assertRaises(SystemExit):
                        build.verify_game_tables(path, self.tables)

    def test_splat_addresses_and_trailing_data(self):
        asm = """nonmatching jtbl_00600010

dlabel jtbl_00600010
    /* 10 00700010 11000000 */ .word 0x00000011
    /* 14 00700014 22000000 */ .word 0x00000022
    /* 18 00700018 33000000 */ .word 0x00000033
    /* 1C 0070001C 00000000 */ .word 0x00000000
enddlabel jtbl_00600010

nonmatching jtbl_00600020

dlabel jtbl_00600020
    /* 20 00700020 44000000 */ .word 0x00000044
    /* 24 00700024 55000000 */ .word 0x00000055
    /* 28 00700028 61626300 */ .word 0x00636261
enddlabel jtbl_00600020
"""
        with TemporaryDirectory() as tmp, patch.object(build, "assemble", return_value=Path("data.o")):
            folder = Path(tmp)
            (folder / "chunks").mkdir()
            src = folder / "data.s"
            src.write_text(asm)
            labels = []
            pieces = build.splice_game_data(src, self.live, self.tables, folder, 0x700000, 0, labels)
            self.assertEqual([offset for _, _, offset in pieces], [0, 0x10, 0x28])
            self.assertEqual(labels, [("jtbl_00600010", 0x700010), ("jtbl_00600020", 0x700020)])
            data = (folder / "chunks/game_data.s").read_text()
            self.assertEqual(data.count(".word"), 1)
            self.assertIn("0x00636261", data)
            src.write_text(asm.replace("0x00000000", "0x00000001"))
            with self.assertRaises(SystemExit):
                build.splice_game_data(src, self.live, self.tables, folder, 0x700000, 0, [])


if __name__ == "__main__":
    unittest.main()
