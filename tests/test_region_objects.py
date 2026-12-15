"""Regional C object links. These tests run without discs or a PS2 compiler."""
import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import region_objects as objects
from us_gameplay import Function, corroborate


class RegionalObjects(unittest.TestCase):
    def setUp(self):
        self.base = base = 0x100000
        self.spec = dict(region="US", files={"disc": "hash"}, sizes={"main": [128, 32]})
        self.link = dict(name="first", address=base + 8, source="src/engine/maths/math.c", size=32)
        self.rows = [dict(self.link, name=name, status="shared", draft="False", shared_skip="False")
                     for name in ("first", "second")]
        self.module = dict(address=base, text_sha256=objects.digest(bytes(128)), matches=[self.link])
        self.doc = dict(version="test", inputs="source", tools=objects.object_tools(), retail={"disc": "hash"},
                        modules={"main": self.module})

    def validate(self, doc=None, retail=None):
        with patch.dict(objects.VERSIONS, test=self.spec):
            return objects.validated_rows("test", self.doc if doc is None else doc, "source",
                                          {"main": self.rows}, retail)

    def test_offline_donor_checks(self):
        rows, incomplete = self.validate()
        self.assertEqual(rows["main"], [dict(self.link, status="shared")])
        self.assertEqual(incomplete, {self.link["source"]})
        self.assertEqual((rows, incomplete), self.validate(retail={"main": (self.base, bytes(128), 32)}))
        with self.assertRaises(ValueError):
            self.validate(retail={"main": (self.base, bytes(127) + b"x", 32)})
        with patch.dict(self.module, address=self.base + 4), self.assertRaises(ValueError):
            self.validate()
        for changed in (dict(inputs="stale"), dict(version="other"), dict(tools={}), dict(retail={}),
                        dict(modules={"game": self.module}), dict(modules={})):
            with self.assertRaises(ValueError):
                self.validate(dict(self.doc, **changed))
        for key, value in (("status", "original"), ("status", "handwritten"),
                           ("draft", "True"), ("shared_skip", "True")):
            with patch.dict(self.rows[0], {key: value}), self.assertRaises(ValueError):
                self.validate()

    def test_unproven_range(self):
        for changed in (dict(name="missing"), dict(source="other.c"), dict(size=36),
                        dict(address=self.base - 4), dict(address=self.base + 1), dict(address=self.base + 100)):
            with patch.dict(self.link, changed), self.assertRaises(ValueError):
                self.validate()
        for second in (dict(self.link, address=self.base + 40),
                       dict(self.link, name="second", address=self.base + 36)):
            with patch.dict(self.module, matches=[self.link, second]), self.assertRaises(ValueError):
                self.validate()
        second = dict(self.link, name="second", address=self.base + 40)
        with patch.dict(self.module, matches=[self.link, second]):
            self.assertFalse(self.validate()[1])

    def test_unique_whole_body(self):
        code = struct.pack("<8I", *range(1, 7), 0x03e00008, 0)
        f = Function("first", "", Path(), code, [], b"", set())

        def find(text, functions=(f,)):
            return list(objects.placements(functions, self.base, text))

        boundary = struct.pack("<II", 0x03e00008, 0)
        self.assertEqual(find(boundary + code), [(self.base + 8, f, {})])
        self.assertFalse(find(code + code))
        self.assertFalse(find(code, [f, f]))
        self.assertFalse(find(bytes(8) + code))
        self.assertFalse(find(code[:-4] + b"xxxx"))
        internal_call = struct.pack("<I", 0x0c000000 | (self.base + 4) >> 2)
        self.assertFalse(find(code + internal_call))

    def test_relocated_call_needs_corroboration(self):
        code = struct.pack("<8I", 0x0c000000, *range(1, 6), 0x03e00008, 0)
        f = Function("first", "", Path(), code, [(0, "R_MIPS_26", "second")], b"", set())
        target = self.base + 32
        text = struct.pack("<I", 0x0c000000 | target >> 2) + code[4:]
        placed = list(objects.placements([f], self.base, text))
        self.assertEqual(placed, [(self.base, f, {"second": target})])
        self.assertFalse(list(corroborate(placed)))


if __name__ == "__main__":
    unittest.main()
