"""Small synthetic examples. No discs, compilers or generated assembly required."""
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import bytematch
from region_progress import baseline
from outbreak_report import report, units_for


def function(name, status, size=16):
    return dict(name=name, status=status, size=size, address=0x100000,
                source="src/shared/main/enemyload.c")


class ReportTests(unittest.TestCase):
    def test_partial_file(self):
        rows = [function("one", "shared"), function("two", "draft"), function("three", "skipped")]
        doc = report(units_for("main", rows, 64, 32))
        bytematch.validate(doc)
        m = doc["measures"]
        self.assertEqual((m["matched_functions"], m["total_functions"]), (1, 3))
        self.assertEqual((m["matched_code"], m["total_code"]), ("16", "64"))
        self.assertEqual((m["matched_data"], m["total_data"]), ("0", "32"))
        self.assertEqual((m["complete_code"], m["complete_units"]), ("0", 0))

    def test_complete_unit_and_category_membership(self):
        doc = report(units_for("main", [function("one", "shared")], 16, 0))
        bytematch.validate(doc)
        self.assertEqual(doc["measures"]["complete_code"], "16")
        self.assertEqual({c["id"] for c in doc["categories"]}, {"game", "resources", "module_main", "shared"})
        self.assertEqual(doc["measures"]["total_code"], "16")

    def test_handwritten_and_unclassified_bytes(self):
        rows = [function("one", "shared"), function("two", "handwritten")]
        doc = report(units_for("main", rows, 48, 4))
        bytematch.validate(doc)
        self.assertEqual(doc["measures"]["matched_code"], "16")
        self.assertEqual(doc["measures"]["complete_code"], "0")
        self.assertEqual(doc["measures"]["complete_data"], "0")

    def test_report_tampering(self):
        doc = report(units_for("main", [function("test", "original")], 16, 0))
        doc["measures"]["matched_code"] = "16"
        with self.assertRaises(ValueError):
            bytematch.validate(doc)

    def test_explicit_data_between_code_ranges(self):
        seg = dict(type="code", start=64, vram=4096,
                   subsegments=[[64, "asm"], [72, "data"], [76, "asm"], {"start": 96, "type": "bss"}])
        self.assertEqual(list(bytematch.segments({"segments": [seg]})),
                         [(4096, 8, "asm"), (4104, 4, "data"), (4108, 20, "asm")])

    def test_region_without_link(self):
        spec = dict(files={"elf": "", "overlay": ""}, sizes={"main": [64, 16], "english": [12, 80]})
        doc = baseline(spec)
        m = doc["measures"]
        self.assertEqual((m["total_code"], m["total_data"]), ("76", "96"))
        for field in ("matched_code", "matched_data", "complete_code", "complete_data", "total_functions"):
            self.assertEqual(int(m[field]), 0)
        self.assertIn("module_english", {c["id"] for c in doc["categories"]})
        spec["sizes"].pop("english")
        with self.assertRaises(ValueError):
            baseline(spec)

    def test_reject_raw_columns(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "test.csv"
            path.write_text("module,name,bytes\n")
            with self.assertRaises(ValueError):
                bytematch.staged_rows(path, "f1")


if __name__ == "__main__":
    unittest.main()
