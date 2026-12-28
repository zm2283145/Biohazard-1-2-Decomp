"""Small synthetic examples. No discs, compilers or generated assembly required."""
import re
import struct
import sys
import unittest
from collections import defaultdict
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import bytematch
import us_gameplay
from region_progress import baseline, digest, game_rows, inventory, gameplay_tools, verified_inventory
from outbreak_report import classify, report, units_for


def function(name, status, size=16):
    return dict(name=name, status=status, size=size, address=0x100000,
                source="src/engine/files_and_disc/archive_files.c")


class SymbolListTests(unittest.TestCase):
    def test_an_address_has_one_name_in_a_list(self):
        """splat stops at a list's second name for an address, so configure.py would fail in a fresh clone."""
        root = Path(__file__).resolve().parents[1]
        for path in sorted((root / "config").glob("*/*symbol_addrs.txt")):
            names = defaultdict(list)
            for line in path.read_text().splitlines():
                if (m := re.match(r"(\w+) = 0x([0-9A-Fa-f]+);(.*)", line)) and not re.search(r"(segment|rom):", m[3]):
                    names[int(m[2], 16)].append(m[1])
            with self.subTest(path=str(path.relative_to(root))):
                self.assertFalse({hex(a): n for a, n in names.items() if len(n) > 1})


class ReportTests(unittest.TestCase):
    @patch.object(bytematch.build, "ASM_GAME_TABLES",
                  {"f1.game": {"Player_RoomStartOther"}, "f1.netwk": {"TopInfo_StepNotice"}})
    def test_unlinked_switch_prevents_file_completion(self):
        rows = [function("Player_RoomStartOther", "shared")]
        partial = bytematch.partial_sources("f1.game", rows)
        self.assertEqual(partial, {rows[0]["source"]})
        self.assertFalse(bytematch.partial_sources("f2.game", rows))
        net_rows = [function("TopInfo_StepNotice", "version")]
        pairs = bytematch.partial_pairs("f1", {"game": rows, "netwk": net_rows})
        self.assertEqual(pairs, {("game", rows[0]["source"]), ("netwk", net_rows[0]["source"])})
        doc = report(units_for("game", rows, 16, 32, incomplete=pairs))
        bytematch.validate(doc, incomplete=pairs)
        m = doc["measures"]
        self.assertEqual((m["matched_code"], m["matched_data"], m["complete_code"]), ("16", "0", "0"))

    def test_subject_folders_and_libraries(self):
        for source, expected in [
            ("src/game/enemies/type_30/flight.c", ("game", "actors")),
            ("src/game/items/room_items/room_items.c", ("game", "items")),
            ("src/engine/controllers_and_keyboard/pad.c", ("game", "input")),
            ("libraries/sony/libmc/file.c", ("sdk", "")),
            ("libraries/cri/adx/sound.c", ("middleware", "cri")),
            ("libraries/open_source/newlib/io.c", ("runtime", "")),
        ]:
            self.assertEqual(classify("main", source, "func_00100040"), expected)
        rows = [dict(function("one", "version"), source="src/game/enemies/zombie/effect_f2.c")]
        doc = report(units_for("game", rows, 16, 0))
        self.assertNotIn("shared", {c["id"] for c in doc["categories"]})

    def test_live_switch_tables(self):
        for module in ("game", "main"):
            rows = [function("dispatch", "shared")]
            tables = [dict(name="dispatch", address=0x2000, size=12),
                      dict(name="dispatch", address=0x2010, size=17)]
            for complete in (True, False):
                if not complete:
                    rows.append(function("missing", "draft"))
                doc = report(units_for(module, rows, 48, 64, tables=tables, data_start=0x2000))
                bytematch.validate(doc)
                m = doc["measures"]
                self.assertEqual((m["total_data"], m["matched_data"]), ("64", "29"))
                self.assertEqual(m["complete_data"], "29" if complete else "0")
                self.assertEqual(m["matched_code"], "16")
        unit = next(u for u in doc["units"] if u["functions"])
        unit["measures"]["matched_data"] = "32"
        with self.assertRaises(ValueError):
            bytematch.validate(report(doc["units"]))

    def test_a_two_byte_variable_may_start_between_two_words(self):
        rows = [function("one", "shared")]
        small = [dict(name="one", address=0x2000, size=2), dict(name="one", address=0x2002, size=2)]
        m = report(units_for("main", rows, 16, 32, tables=small, data_start=0x2000))["measures"]
        self.assertEqual(m["matched_data"], "4")
        for bad in (dict(small[1], address=0x2003), dict(small[1], size=4), dict(small[1], address=0x2000)):
            with self.assertRaises(ValueError):
                units_for("main", rows, 16, 32, tables=[small[0], bad], data_start=0x2000)

    def test_reject_unsupported_tables(self):
        rows = [function("one", "shared"), function("two", "draft")]
        table = dict(name="one", address=0x2000, size=16)
        for tables in ([table, table], [dict(table, address=0x1ffc)], [dict(table, address=0x2002)],
                       [dict(table, size=36)], [dict(table, size=0)], [dict(table, size=-4)],
                       [dict(table, name="two")], [dict(table, name="unknown")],
                       [dict(table, data="bytes")], {}):
            with self.assertRaises(ValueError):
                units_for("main", rows, 32, 32, tables=tables, data_start=0x2000)
        with self.assertRaises(ValueError):
            units_for("main", rows, 32, 32, tables=[table])
        # Disjoint data ranges must reject a section crossing the gap between them.
        with self.assertRaises(ValueError):
            units_for("netdnas", rows, 32, 32, tables=[dict(name="one", address=0x1ff8, size=16)],
                      data_ranges=[(0x1ff8, 0x1ffc), (0x2000, 0x201c)])

    def test_live_object_data_and_sdata_sections(self):
        src = "src/engine/files_and_disc/archive_files.c"
        rows = [function("dispatch", "shared")]
        tables = [
            dict(source=src, section=".data", address=0x2000, size=32),
            dict(name="dispatch", address=0x2020, size=12),
            dict(source=src, section=".sdata", address=0x2030, size=8),
        ]
        for complete in (True, False):
            cur_rows = list(rows) + ([] if complete else [function("other", "draft")])
            doc = report(units_for("main", cur_rows, 32, 64, tables=tables, data_start=0x2000))
            bytematch.validate(doc)
            m = doc["measures"]
            self.assertEqual((m["total_data"], m["matched_data"]), ("64", "52"))
            self.assertEqual(m["complete_data"], "52" if complete else "0")
            unit = next(u for u in doc["units"] if u["functions"])
            self.assertEqual([(s["name"], s["size"]) for s in unit["sections"]],
                             [(".text", str(len(cur_rows) * 16)), (".rodata", "12"),
                              (".data", "32"), (".sdata", "8")])

        # Reject .bss, uncredited TUs, and overlaps between function .rodata and TU .data
        for bad in (
            [dict(source=src, section=".bss", address=0x2000, size=16)],
            [dict(source="src/engine/starting_up/boot.c", section=".data", address=0x2000, size=16)],
            [dict(source=src, section=".data", address=0x2000, size=24),
             dict(name="dispatch", address=0x2010, size=12)],
        ):
            with self.assertRaises(ValueError):
                units_for("main", rows, 32, 64, tables=bad, data_start=0x2000)

    def test_dedicated_data_only_unit_and_rejections(self):
        rows = [function("dispatch", "shared")]
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            good = root / "src/game/weapons/weapon_tables.c"
            good.parent.mkdir(parents=True)
            good.write_text("/* data only */\n")
            with patch("folders.ROOT", root), patch("bytematch.ROOT", root):
                (root / rows[0]["source"]).parent.mkdir(parents=True, exist_ok=True)
                (root / rows[0]["source"]).write_text("/* code */\n")
                tables = [dict(source="src/game/weapons/weapon_tables.c", section=".data", address=0x2000, size=48)]
                doc = report(units_for("game", rows, 16, 64, tables=tables, data_start=0x2000))
                bytematch.validate(doc)
                m = doc["measures"]
                self.assertEqual((m["matched_data"], m["complete_data"], m["complete_units"]), ("48", "0", 1))
                du = next(u for u in doc["units"] if u["metadata"].get("source_path") == "src/game/weapons/weapon_tables.c")
                self.assertFalse(du["metadata"]["complete"])
                self.assertEqual(du["measures"]["matched_data"], "48")
                self.assertEqual(du["measures"]["complete_data"], "0")
                with self.assertRaises(ValueError):
                    units_for("main", rows, 16, 64, tables=tables, data_start=0x2000)

    def test_microcode_is_fully_linked_and_a_plain_table_file_is_not(self):
        rows = [function("one", "shared")]
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            vu = "src/engine/models_and_animation/vu1/dir3_bones.vu"
            table = "src/engine/models_and_animation/model_tables.c"
            for source in (vu, table, rows[0]["source"]):
                (root / source).parent.mkdir(parents=True, exist_ok=True)
                (root / source).write_text("/* one */\n")
            with patch("folders.ROOT", root), patch("bytematch.ROOT", root):
                tables = [dict(source=vu, section=".data", address=0x2000, size=32),
                          dict(source=table, section=".data", address=0x2020, size=16)]
                doc = report(units_for("main", rows, 16, 48, tables=tables, data_start=0x2000))
                bytematch.validate(doc)
                self.assertEqual((doc["measures"]["matched_data"], doc["measures"]["complete_data"]), ("48", "32"))
                units = {u["metadata"].get("source_path"): u for u in doc["units"]}
                self.assertTrue(units[vu]["metadata"]["complete"])
                self.assertFalse(units[table]["metadata"]["complete"])
                units[table]["metadata"]["complete"] = True
                with self.assertRaises(ValueError):
                    bytematch.validate(doc)

    def test_cross_program_and_unused_data_units(self):
        rows = [function("one", "shared")]
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            pooled = "src/online/lobby/menus/room_search.c"
            exported = "src/game/sound/scenario_sebank_tables_f1.c"
            reader = "src/engine/sound/sebank.c"
            dead = "src/menus/in_game/game_table_data_f1.c"
            for source in (pooled, exported, reader, dead, rows[0]["source"]):
                (root / source).parent.mkdir(parents=True, exist_ok=True)
                (root / source).write_text("/* unit */\n")
            with patch("folders.ROOT", root), patch("bytematch.ROOT", root):
                complete_sources = {("main", rows[0]["source"]), ("netwk", pooled), ("main", reader)}
                main_tables = [dict(source=pooled, section=".sdata", address=0x2000, size=16, cross_module="netwk")]
                game_tables = [
                    dict(source=exported, section=".data", address=0x3000, size=32, cross_module="main", reader=reader),
                    dict(source=dead, section=".data", address=0x3020, size=16, unused=True),
                ]
                units = (units_for("main", rows, 16, 16, tables=main_tables, data_start=0x2000,
                                   complete_sources=complete_sources)
                         + units_for("game", [], 0, 48, tables=game_tables, data_start=0x3000,
                                     complete_sources=complete_sources))
                doc = report(units)
                bytematch.validate(doc)
                m = doc["measures"]
                self.assertEqual((m["total_data"], m["matched_data"], m["complete_data"]), ("64", "64", "64"))
                by_name = {u["name"]: u for u in doc["units"]}
                self.assertIn("cross_program", by_name[f"main/cross_program/{pooled}"]["metadata"]["progress_categories"])
                self.assertIn("cross_program", by_name[f"game/cross_program/{exported}"]["metadata"]["progress_categories"])
                self.assertIn("unused_data", by_name[f"game/unused_data/{dead}"]["metadata"]["progress_categories"])
                # Incomplete pooled owner or incomplete reader must be rejected
                with self.assertRaises(ValueError):
                    units_for("main", rows, 16, 16, tables=main_tables, data_start=0x2000,
                              complete_sources={("main", rows[0]["source"]), ("main", reader)})
                with self.assertRaises(ValueError):
                    units_for("game", [], 0, 48, tables=game_tables, data_start=0x3000,
                              complete_sources={("main", rows[0]["source"]), ("netwk", pooled)})
                # Conflicting flags or code-owning source marked unused must be rejected
                with self.assertRaises(ValueError):
                    units_for("game", [], 0, 16,
                              tables=[dict(source=dead, section=".data", address=0x3000, size=16,
                                           cross_module="main", reader=reader, unused=True)],
                              data_start=0x3000, complete_sources=complete_sources)
                with self.assertRaises(ValueError):
                    units_for("main", rows, 16, 16,
                              tables=[dict(source=rows[0]["source"], section=".data", address=0x2000, size=16,
                                           unused=True)],
                              data_start=0x2000, complete_sources=complete_sources)

    def test_partial_file(self):
        rows = [function("one", "shared"), function("two", "draft"), function("three", "skipped")]
        doc = report(units_for("main", rows, 64, 32))
        bytematch.validate(doc)
        m = doc["measures"]
        self.assertEqual((m["matched_functions"], m["total_functions"]), (1, 3))
        self.assertEqual((m["matched_code"], m["total_code"]), ("16", "48"))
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
        m = doc["measures"]
        self.assertEqual((m["matched_functions"], m["total_functions"]), (1, 1))
        self.assertEqual((m["matched_code"], m["total_code"], m["complete_code"]), ("16", "16", "16"))
        self.assertEqual((m["matched_data"], m["total_data"], m["complete_data"]), ("0", "4", "0"))
        # Scrambled DNAS modules without enumerated functions exclude non-C text while keeping raw data.
        dnas_doc = report(units_for("insdnas", [], 64, 16))
        bytematch.validate(dnas_doc)
        self.assertEqual((dnas_doc["measures"]["total_code"], dnas_doc["measures"]["total_data"]), ("0", "16"))
        # Tampered handwritten or padding units are rejected by validate().
        tampered = dict(doc["units"][0], name="main/padding")
        with self.assertRaises(ValueError):
            bytematch.validate(report([tampered]))

    def test_dnas_is_left_out_of_the_reports(self):
        sizes = {"main": [16, 4], "game": [16, 8], "netdnas": [64, 32], "insdnas": [32, 16]}
        doc = baseline(dict(sizes=sizes, files=dict.fromkeys(sizes)), objects={"netdnas": [function("one", "library")]})
        self.assertEqual({u["metadata"]["module_name"] for u in doc["units"]}, {"main", "game"})
        m = doc["measures"]
        self.assertEqual((m["total_code"], m["total_data"], m["matched_functions"]), ("32", "12", 0))
        # A bad inventory is still refused.
        with self.assertRaises(ValueError):
            baseline(dict(sizes={**sizes, "netdnas": [64, 0]}, files=dict.fromkeys(sizes)))

    def test_linker_alignment_counts_only_what_it_explains(self):
        rows = [function("one", "shared")]
        size = rows[0]["size"]
        first, last = dict(name="one", address=0x2000, size=5), dict(name="one", address=0x2010, size=16)
        pad = dict(padding=16, address=0x2005, size=11)
        doc = report(units_for("main", rows, size, 32, tables=[first, pad, last], data_start=0x2000))
        bytematch.validate(doc)
        self.assertEqual((doc["measures"]["matched_data"], doc["measures"]["total_data"]), ("32", "32"))
        unit = next(u for u in doc["units"] if u["name"] == "main/linker/alignment")
        self.assertEqual((unit["measures"]["matched_data"], unit["measures"]["complete_data"]), ("11", "11"))
        for bad in (dict(pad, padding=8), dict(pad, padding=256), dict(pad, size=3), dict(pad, address=0x2006, size=10),
                    dict(pad, size=27), dict(pad, extra=1)):
            with self.assertRaises(ValueError):
                units_for("main", rows, size, 32, tables=[first, bad, last], data_start=0x2000)
        with self.assertRaises(ValueError):
            units_for("main", rows, size, 32, tables=[pad, last], data_start=0x2000)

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

    def test_us_call_sequence(self):
        def code(*destinations):
            words = [0x0c000000 | (a >> 2) if a else 0 for a in destinations]
            return struct.pack(f"<{len(words)}I", *words)

        anchors = {4: 40, 8: 80, 12: 120, 16: 160}
        jp = code(4, 8, 12, 16, 20, 20)
        us = code(40, 80, 0, 120, 160, 200, 200)
        self.assertTrue(us_gameplay.call_sequence(jp, us, anchors))
        self.assertFalse(us_gameplay.call_sequence(jp, us, {4: 40, 8: 80, 12: 120}))
        for changed in (code(80, 40, 120, 160, 200, 200), code(40, 80, 120, 160, 200),
                        code(40, 80, 120, 160, 200, 204), code(40, 80, 120, 160, 80, 80)):
            self.assertFalse(us_gameplay.call_sequence(jp, changed, anchors))

    def test_us_action_table(self):
        jp = [0x1000, 0x1010, 0x1030, 0x1080, 0x10a0, 0x10b0]
        us = [0x2000, 0x2020, 0x2040, 0x2090, 0x20b0, 0x20c0]
        anchors = {jp[0]: us[0], jp[-1]: us[-1]}
        targets = us_gameplay.action_targets(jp, us, anchors)
        self.assertEqual(targets, dict(zip(jp, us)))
        for changed in (us[:3] + us[4:], us[:2] + [0x2030] + us[3:]):
            self.assertEqual(us_gameplay.action_targets(jp, changed, anchors), anchors)

        text = range(0x1000, 0x1100)
        record = struct.pack("<6I40x", *jp)
        self.assertEqual(us_gameplay.action_data(record, targets, text), struct.pack("<6I", *us))
        del targets[jp[-1]]  # Five valid entries cannot certify a six-entry table.
        self.assertFalse(us_gameplay.action_data(record, targets, text))
        block = bytes(range(64))
        self.assertEqual(us_gameplay.action_data(block, targets, text), block)
        for invalid in (block[:-1], bytes(64), struct.pack("<16I", *(jp[:4] * 4))):
            self.assertFalse(us_gameplay.action_data(invalid, targets, text))

    def test_us_drop_constants(self):
        values = dict(D_00239E58=3.5, D_00239D7C=2.0, D_00239E14=0.5)
        block = struct.pack("<f4xf4xf4x", *values.values())

        def check(data):
            def unique(pattern):
                pos = data.find(pattern)
                return 0x1000 + pos if pos >= 0 and data.rfind(pattern) == pos else None

            def literal(name, n):
                return struct.pack("<f", values[name])[:n] if name in values else b""

            return dict(us_gameplay.drop_constants(literal, unique))

        # A second copy of the last float is allowed outside the group.
        self.assertEqual(check(block + block[-8:]), {
            "D_00239E58": 0x1000, "enemy6d_turn_step": 0x1008, "enemy6d_min_drop": 0x1010})
        for data in (block * 2, block[:-1], b"x" + block, block[:4] + b"x" + block[5:]):
            self.assertEqual(check(data), {})
        del values["D_00239E14"]
        self.assertEqual(check(block), {})

    def test_flight_tables(self):
        slots = bytes(range(160))
        vectors = bytes(range(128, 256))
        for game, start, name in (("f1", 0x6DAC10, "D_006DAC10"), ("f2", 0x71CA50, "D_0071CA50")):
            jp = bytes(128) + slots + bytes(160) + vectors

            def locate(data, source=jp):
                def unique(pattern):
                    pos = data.find(pattern)
                    return 0x1000 + pos if pos >= 0 and pos == data.rfind(pattern) else None

                return dict(us_gameplay.flight_tables(game, source, start - 128, 64, unique))

            self.assertEqual(locate(vectors + slots), {
                name: 0x1080, "D_006DAD50": 0x1000, "D_006DADA0": 0x1050,
                "D_006DADB0": 0x1060, "D_006DADC0": 0x1070})
            self.assertEqual(locate(slots + vectors * 2), {name: 0x1000})
            self.assertEqual(locate(slots + vectors, jp + vectors), {name: 0x1000})
            for invalid in (slots[:-1], vectors[:-1], b"x" + slots + vectors):
                self.assertEqual(locate(invalid), {})

    def test_leechman_offsets_require_a_unique_pair(self):
        load = 0x006D6FE8 - 128
        vector = struct.pack("<3f", 0, 0, -1)
        pair = vector + bytes(4) + vector

        def find(data, addr=0x2000):
            return dict(us_gameplay.leechman_offsets(bytes(128) + data, load, 64,
                                                     lambda key: addr if key == pair else None))

        self.assertEqual(find(pair), {"D_006D6FE8": 0x2000, "D_006D6FF8": 0x2010})
        for bad in (vector, bytes(28), pair + pair, pair[:-1] + bytes(1)):
            self.assertEqual(find(bad), {})
        self.assertEqual(find(pair, None), {})
        self.assertEqual(find(pair, 0x2001), {})

    def test_record_fields_need_independent_references(self):
        base, anchor, field = "gEnemySets", "gEnemySetsDead", "D_0071A044"
        refs = {base: {0x4000: {1, 2}}, anchor: {0x4045: {3, 4}}, field: {0x4014: {5}}}

        def evidence(changes):
            return dict(us_gameplay.field_addresses("f1", refs | changes, {}))

        self.assertEqual(evidence({}), {field: 0x4014})
        for bad in ({base: {}}, {base: {0x4000: {1, 5}}}, {anchor: {0x4045: {3}}},
                    {anchor: {0x4046: {3, 4}}}, {anchor: {0x4045: {3, 4}, 0x4046: {6}}},
                    {field: {0x4018: {5}}}, {field: {0x4014: {5}, 0x4018: {6}}}):
            self.assertEqual(evidence(bad), {})

    def test_mark_queue_needs_two_independent_anchors(self):
        slots, queue, marks = "D_0070F7B0", "D_0070F8B0", "gRoomEntityRegistry"
        refs = {slots: {0x4000: {1, 2}}, queue: {0x4100: {3}}, marks: {0x4248: {4, 5}}}
        symbols = {slots: 0x6000, queue: 0x6100, marks: 0x6248}
        self.assertEqual(dict(us_gameplay.field_addresses("f2", refs, symbols)), {queue: 0x4100})
        for bad in ({slots: {0x4000: {1, 3}}}, {marks: {0x4248: {4}}}, {queue: {0x4104: {3}}},
                    {marks: {0x424C: {4, 5}}}, {queue: {0x4100: {3}, 0x4104: {6}}}):
            self.assertEqual(list(us_gameplay.field_addresses("f2", refs | bad, symbols)), [])

    def test_options_layout_depends_on_game(self):
        base, anchor, field = "gOptions", "gOptionsScenario", "D_003065F8"
        refs = {base: {0x5000: {1, 2}}, anchor: {0x501A: {3, 4}}, field: {0x5078: {5}}}
        symbols = {base: 0x6000, anchor: 0x601A, field: 0x6078}
        self.assertEqual(dict(us_gameplay.field_addresses("f2", refs, symbols)), {field: 0x5078})
        self.assertEqual(list(us_gameplay.field_addresses("f1", refs, symbols)), [])
        for bad in ({}, symbols | {field: 0x6068}, symbols | {anchor: 0x601C}):
            self.assertEqual(list(us_gameplay.field_addresses("f2", refs, bad)), [])

    def test_draft_in_other_game_does_not_hide_verified_source(self):
        with TemporaryDirectory() as d, patch.object(bytematch, "ROOT", Path(d)):
            path = Path(d) / "shared.c"
            path.write_text("#ifdef VERSION_F2\nvoid check(void) {}\n#else\n"
                            "#ifdef NON_MATCHING\nvoid check(void) {}\n#endif\n#endif\n")
            with patch.object(bytematch.build, "sources", return_value=[(path, None)]):
                for game, draft in (("f1", True), ("f2", False)):
                    definitions, _, drafts = bytematch.source_index(game + ".game")
                    self.assertEqual(definitions["check"], ["shared.c"])
                    self.assertEqual(("shared.c", "check") in drafts, draft)

    def test_regional_enemy_turn_constants_have_distinct_symbols(self):
        flags = us_gameplay.regional_flags
        root = "src/game/enemies/"
        self.assertEqual(flags(root + "zombie/zombie_13_f2.c"), flags(root + "zombie/zombie_steps.c"))
        names = {flags(root + file).split("-DkTwoPi=")[1] for file in (
            "zombie/zombie_steps.c", "giant_bee/flight.c", "type_30/type_30_4.c", "type_30/flight.c")}
        self.assertEqual(len(names), 4)

    def test_retail_assembly_uses_project_classification(self):
        cfg = {"segments": [{"type": "code", "start": 0, "vram": 0x100000,
                             "subsegments": [[0, "asm"], [8, "bss"]]}]}
        with TemporaryDirectory() as d, patch.object(bytematch, "source_index", return_value=(
                {"kernel_call": [], "unknown": []}, set(), set())):
            text = Path(d) / "text.s"
            text.write_text("nonmatching kernel_call, 0x4\n/* 0 00100000 00000000 */ syscall\n"
                            "nonmatching unknown, 0x4\n/* 4 00100004 03E00008 */ jr $ra\n")
            rows, _, _ = bytematch.inventory("f2.main", [text], {}, cfg, [])
        self.assertEqual([r["status"] for r in rows], ["handwritten", "original"])

    def test_nop_padding_is_no_function(self):
        cfg = {"segments": [{"type": "code", "start": 0, "vram": 0x100000,
                             "subsegments": [[0, "asm"], [16, "bss"]]}]}
        with TemporaryDirectory() as d, patch.object(bytematch, "source_index", return_value=(
                {"func_00100000": [], "unknown": []}, set(), set())):
            text = Path(d) / "text.s"
            text.write_text("nonmatching func_00100000, 0x8\n/* 0 00100000 00000000 */ nop\n"
                            "/* 4 00100004 00000000 */ nop\n"
                            "nonmatching unknown, 0x8\n/* 8 00100008 03E00008 */ jr $ra\n"
                            "/* C 0010000C 00000000 */ nop\n")
            rows, units, _ = bytematch.inventory("f2.main", [text], {}, cfg, [])
        self.assertEqual([r["status"] for r in rows], ["padding", "original"])
        doc = report(units)
        bytematch.validate(doc)
        self.assertEqual(doc["measures"]["total_functions"], 1)
        self.assertEqual(doc["measures"]["total_code"], "8")
        self.assertNotIn("func_00100000", [f["name"] for u in doc["units"] for f in u["functions"]])

    def test_file1_pal_keeps_a_single_layout_per_source(self):
        def entry(source, name, start, target):
            fn = us_gameplay.Function(name, source, Path(), bytes(32), [], b"", set())
            return start, fn, {"field": target}

        one = entry("enemy.c", "one", 0x1000, 0x4000)
        two = entry("enemy.c", "two", 0x1020, 0x4004)
        room = entry("room.c", "check", 0x1040, 0x5000)
        self.assertEqual(us_gameplay.pal_layouts([one], [one]), set())
        self.assertEqual(us_gameplay.pal_layouts([one], [one, two]), {"enemy.c"})
        self.assertEqual(us_gameplay.pal_layouts([one], [two, room]), {"room.c"})
        for change in (entry("enemy.c", "one", 0x1100, 0x4000), entry("enemy.c", "one", 0x1000, 0x4008)):
            self.assertEqual(us_gameplay.pal_layouts([one], [change, two]), set())

    def test_file1_pal_character_variant(self):
        def variant(name, obj):
            return us_gameplay.Function(name, "src/game/scripts/room.c", Path(obj), bytes(32), [], b"", set())

        early = variant("room", "early.o")
        pal = variant("room", "pal.o")
        extra = variant("unverified", "pal.o")

        def placed(functions, *args):
            return [(0x1000, f, {}) for f in functions if f.obj.name == "pal.o"]

        with patch.object(us_gameplay, "find_placements", placed):
            selected = us_gameplay.file1_pal([early], [], [pal, extra], b"", 0, 0)
        self.assertEqual(selected, [pal])
        with self.assertRaises(ValueError):
            list(us_gameplay.compile_gameplay("f2", {}, pal_actors=True))

    def test_file2_pal_uses_one_object_per_source(self):
        def variant(name, src, obj):
            return us_gameplay.Function(name, src, Path(obj), bytes(32), [], b"", set())

        src = "src/game/player/player_4.c"
        us = variant("update", src, "us.o")
        other = variant("other", "src/game/player/player.c", "other.o")
        caller = variant("caller", src, "us.o")
        pal = variant("update", src, "pal.o")
        with patch.object(us_gameplay, "compile_gameplay", return_value=[pal]) as compile_pal:
            chosen = us_gameplay.file2_pal([us, caller, other], {})
        compile_pal.assert_called_once_with("f2", {}, pal_sources={src})
        self.assertEqual(chosen, [other, pal])
        with self.assertRaises(ValueError):
            list(us_gameplay.compile_gameplay("f1", {}, pal_sources={src}))

    def test_regional_gameplay_donors(self):
        row = dict(source="src/game/player/player.c", status="shared", draft="False")
        self.assertTrue(us_gameplay.verified_source(row))
        self.assertTrue(us_gameplay.verified_source(dict(row, source="src/game/enemies/zombie/effect_f2.c",
                                                         status="version")))
        for change in (dict(source="src/engine/drawing/other.c"), dict(source="src/game/enemies/a.s"),
                       dict(status="skipped"), dict(status="original"), dict(status="handwritten"),
                       dict(draft="True")):
            self.assertFalse(us_gameplay.verified_source(row | change))

    def test_regional_switch_targets(self):
        table = struct.pack("<II", 0, 16)
        f = us_gameplay.Function("action", "", Path(), bytes(32), [], table, set())
        overlay = bytes(96) + struct.pack("<II", 0x1000, 0x1010)

        def matches(data, ref=0x1020):
            return us_gameplay.table_matches(f, 0x1000, {"@cases": ref}, data, 0x1000, 32)

        self.assertTrue(matches(overlay))
        self.assertFalse(matches(overlay[:-4]))
        self.assertFalse(matches(overlay[:-4] + struct.pack("<I", 0x100c)))
        self.assertFalse(matches(overlay, 0x1010))
        self.assertFalse(matches(overlay, 0x1024))

    def test_called_small_function(self):
        base = 0x100000
        body = struct.pack("<II", 0x03e00008, 0x24020005)
        leaf = us_gameplay.Function("leaf", "", Path(), body, [], b"", set())

        def call(start, target, name="leaf", instruction=0x0c000000):
            code = struct.pack("<I", instruction) + bytes(28)
            f = us_gameplay.Function(str(start), "", Path(), code, [(0, "R_MIPS_26", name)], b"", set())
            return start, f, {name: target}

        def find(calls, text, starts=()):
            return list(us_gameplay.called_placements([leaf], calls, base, text, starts, 4))

        first = call(base, base + 64)
        second = call(base + 32, base + 64)
        unique = bytes(64) + body
        repeated = unique + body
        match = [(base + 64, leaf, {})]
        self.assertEqual(find([first], unique), match)
        self.assertEqual(find([first, second], repeated), match)
        self.assertFalse(find([first], repeated))
        self.assertFalse(find([first, first], repeated))
        self.assertFalse(find([first, call(base + 32, base + 72)], repeated))
        self.assertFalse(find([first, call(base + 32, base + 64, "alias")], unique))
        self.assertFalse(find([call(base, base + 64, instruction=0x0c000001)], unique))
        self.assertFalse(find([first], unique, {base + 68}))
        self.assertFalse(find([first], unique[:-1]))
        self.assertFalse(find([first], unique[:-1] + b"x"))
        self.assertFalse(find([call(base, base + 24)], bytes(24) + body))

    def test_us_external_symbols_require_independent_evidence(self):
        first, second = (us_gameplay.Function(n, "", Path(), b"", [], b"", set()) for n in ("a", "b"))
        call = (0x1000, first, {"b": 0x2000})
        target = (0x2000, second, {})
        self.assertEqual(list(us_gameplay.corroborate([call])), [])
        self.assertEqual(len(list(us_gameplay.corroborate([call, target]))), 2)
        conflict = (0x1000, first, {"b": 0x3000})
        self.assertEqual(list(us_gameplay.corroborate([conflict, target])), [(*target, None)])

    def test_lone_reference_needs_code_that_fits_one_place(self):
        first, second, third = (us_gameplay.Function(n, "", Path(), b"", [], b"", set()) for n in ("a", "b", "c"))
        call = (0x1000, first, {"b": 0x2000})
        # Code that fits several places keeps the stricter check.
        lone = set()
        self.assertEqual(list(us_gameplay.corroborate([call], lone_out=lone)), [])
        self.assertEqual(list(us_gameplay.corroborate([call], unique={"c"}, lone_out=lone)), [])
        self.assertEqual(lone, set())
        # Code that fits one place only is credited and recorded apart. The address confirms nothing.
        confirmed = {}
        self.assertEqual(list(us_gameplay.corroborate([call], None, confirmed, {"a"}, lone)), [(*call, None)])
        self.assertEqual((lone, confirmed), ({"a"}, {}))
        # A second use moves the function to the normal count.
        lone = set()
        target = (0x2000, second, {})
        self.assertEqual(len(list(us_gameplay.corroborate([call, target], unique={"a", "b"}, lone_out=lone))), 2)
        self.assertEqual(lone, set())
        # A label seen at two addresses still earns nothing, lone or not.
        other = (0x4000, third, {"b": 0x3000})
        self.assertEqual(list(us_gameplay.corroborate([call, other], unique={"a", "c"}, lone_out=lone)), [])
        self.assertEqual(list(us_gameplay.corroborate([(0x1000, first, {"b": 0x3000}), target], unique={"a", "b"},
                                                      lone_out=lone)), [(*target, None)])
        self.assertEqual(lone, set())
        # One confirmed address and one lone address in the same function.
        both = (0x1000, first, {"b": 0x2000, "d": 0x5000})
        self.assertEqual(len(list(us_gameplay.corroborate([both, target], unique={"a"}, lone_out=lone))), 2)
        self.assertEqual(lone, {"a"})

    def test_us_relocation_does_not_mask_instruction_changes(self):
        code = struct.pack("<II", 0x0C000000, 0x24020002)
        call = us_gameplay.Function("a", "", Path(), code, [(0, "R_MIPS_26", "b")], b"", set())
        self.assertEqual(us_gameplay.references(call, struct.pack("<II", 0x0C040000, 0x24020002)),
                         {"b": 0x100000})
        for words in ((0x08040000, 0x24020002), (0x0C040000, 0x24020003)):
            self.assertIsNone(us_gameplay.references(call, struct.pack("<II", *words)))

    def test_us_reference_evidence(self):
        first = us_gameplay.Function("a", "", Path(), b"", [], b"", set())
        call = (0x1000, first, {"b": 0x2000})
        self.assertEqual(list(us_gameplay.corroborate([call], lambda uses: [("b", 0x2000)])), [(*call, None)])
        self.assertEqual(list(us_gameplay.corroborate([call], lambda uses: [("b", 0x3000)])), [])

    def test_us_quantity_load_and_branches(self):
        jp = bytearray(0x100)
        struct.pack_into("<II", jp, 0x10, 0x1000FFFE, 0x14000036)
        struct.pack_into("<I", jp, 0xec, 0x8f820010)
        us = jp[:0xe8] + struct.pack("<I", 0x3c010000) + jp[0xe8:]
        struct.pack_into("<I", us, 0xf0, 0x8c220000)
        self.assertFalse(us_gameplay.quantity_handler(jp, us))
        us[0x14] += 1
        self.assertTrue(us_gameplay.quantity_handler(jp, us))
        for offset in (0x10, 0x14, 0xe8, 0xf0, 0xfc):
            damaged = us.copy()
            damaged[offset] ^= 1
            self.assertFalse(us_gameplay.quantity_handler(jp, damaged))

    def test_us_partial_source_and_padding(self):
        # A return, its delay slot and two padding words before the next function.
        text = struct.pack("<8I", 0x03E00008, 0, 0, 0, 0x03E00008, 0, 0, 0)
        first = dict(name="one", source="src/game/enemies/queen_leech/queen_leech.c", address=0x1000,
                     size=8, status="shared")
        second = dict(first, name="two", address=0x1010)
        spec = dict(files={"elf": "", "overlay": ""}, sizes={"main": [64, 16], "game": [32, 16]})
        for matches, expected, tot_code in [([first], ("8", "0"), "88"), ([first, second], ("16", "16"), "80")]:
            payload = inventory(0x1000, text, matches)
            rows, partial = game_rows(payload, 0x1000, len(text), [first, second])
            m = baseline(spec, rows, partial)["measures"]
            self.assertEqual((m["matched_code"], m["complete_code"]), expected)
            self.assertEqual((m["total_code"], m["matched_data"], m["total_functions"]), (tot_code, "0", 2))

    def test_reject_cross_revision_credit(self):
        text = bytes(32)
        evidence = dict(version="SLUS_207.65_v1.01", module="game", inputs="build", tools=gameplay_tools(),
                        address=0x1000,
                        overlay_sha256="overlay", text_sha256=digest(text), tables=[], matches=[])
        self.assertIn(b"address,size,name,source", verified_inventory(
            "SLUS_207.65_v1.01", "build", 0x1000, text, "overlay", evidence))
        for change in (dict(version="SLUS_207.65_v2.00"), dict(inputs="old"), dict(tools={}),
                       dict(overlay_sha256="different"), dict(text_sha256="different"),
                       dict(lone=["not_a_match"]), dict(lone="one"), dict(extra=1)):
            with self.assertRaises(ValueError):
                verified_inventory("SLUS_207.65_v1.01", "build", 0x1000, text, "overlay", evidence | change)

    def test_pal_links_are_release_specific(self):
        text = struct.pack("<8I", 0x03E00008, 0, 0, 0, 0x03E00008, 0, 0, 0)
        donor = dict(name="one", source="src/game/enemies/giant_spider/surface.c", address=0x1000,
                     size=8, status="shared")
        evidence = dict(version="SLES_515.89", module="game", inputs="build", tools=gameplay_tools(),
                        address=0x1000, overlay_sha256="overlay", text_sha256=digest(text), tables=[], matches=[{k: v for k, v in donor.items() if k != "status"}])
        for other in ("SLES_533.19", "SLUS_207.65_v1.01"):
            with self.assertRaises(ValueError):
                verified_inventory(other, "build", 0x1000, text, "overlay", evidence)
        payload = verified_inventory("SLES_515.89", "build", 0x1000, text, "overlay", evidence)
        self.assertEqual(payload, verified_inventory("SLES_515.89", "build", 0x1000, text, "overlay",
                                                     evidence | dict(lone=["one"])))
        rows, _ = game_rows(payload, 0x1000, len(text), [donor], "PAL")
        self.assertEqual([r["status"] for r in rows], ["shared", "original"])
        self.assertEqual(rows[1]["name"], "pal_func_00001010")

    def test_reject_invalid_us_link(self):
        match = dict(name="one", source="src/game/enemies/queen_leech/queen_leech.c", address=0x1000,
                     size=24, status="shared")
        for matches in ([match, match], [dict(match, address=0x1004)], [dict(match, size=36)],
                        [match, dict(match, address=0x1010, size=12)]):
            with self.assertRaises(ValueError):
                inventory(0x1000, bytes(32), matches)
        payload = inventory(0x1000, bytes(32), [match])
        for donor in (dict(match, status="draft"), dict(match, name="other"), dict(match, source="")):
            with self.assertRaises(ValueError):
                game_rows(payload, 0x1000, 32, [donor])

    def test_function_starts(self):
        from region_functions import function_starts, unmatched
        ret, nop, base = 0x03E00008, 0, 0x1000

        def starts(words, table=()):
            return function_starts(base, struct.pack(f"<{len(words)}I", *words), struct.pack(f"<{len(table)}I", *table))

        body = 0x24020001
        # An early return that a branch passes does not end a function.
        self.assertEqual(starts([0x10800003, nop, ret, nop, body, ret, nop, nop, body, ret, nop, nop]), [base, base + 0x20])
        # A called function can start in the delay slot of a return.
        self.assertEqual(starts([0x0C000000 | (base + 12) // 4, nop, ret, body, ret, nop]), [base, base + 12])
        # Padding at the start of a program counts once, as in the Japanese lists.
        self.assertEqual(starts([nop] * 4 + [body, ret, nop, nop]), [base, base + 0x10])
        # sltiu, lui, addiu, addu, lw, jr: a two-case switch whose first case returns.
        end = base + 4 * 14
        switch = [0x2C810002, 0x3C020000 | end >> 16, 0x24420000 | end & 0xFFFF, 0x00441021, 0x8C420000, 0x00400008, nop,
                  body, ret, nop, body, ret, nop, nop]
        cases = [base + 28, base + 40]
        self.assertEqual(starts(switch, cases + [base + 0x30]), [base])
        # A verified match wins over a start found inside it.
        text = struct.pack("<8I", body, ret, nop, nop, body, ret, nop, nop)
        self.assertEqual(unmatched("game", base, text, b"", [dict(address=base, size=32)]), [])
        self.assertEqual(unmatched("game", base, text, b"", [dict(address=base, size=12)]), [(base + 16, 16, "original")])

    def test_text_pointers(self):
        from region_objects import text_pointers

        def image(base, line, copies=1):
            """One pointer to `line`, after 16 bytes of code."""
            start = base + 16
            data = struct.pack("<II", start + 12, 7) + bytes(4) + line + b"\0"
            data += bytes(-len(data) % 4) + (line + b"\0") * (copies - 1)
            return {"main": (base, bytes(16), data + bytes(-len(data) % 4))}

        def found(jp, us, callers=(0x2000,)):
            return list(text_pointers("f1", jp, us, {"build": {0x2010: set(callers)}}, {"build": 0x1010}))

        line = b"ADXF/PS2EE Ver.7.10 Build"
        self.assertEqual(found(image(0x1000, line), image(0x2000, line)), [("build", 0x2010)])
        self.assertEqual(found(image(0x1000, line), image(0x2000, line[:-1] + b"t")), [])      # another text
        self.assertEqual(found(image(0x1000, line), image(0x2000, line, 2)), [])               # not the only one
        self.assertEqual(found(image(0x1000, b"short"), image(0x2000, b"short")), [])

    def test_routines_handwritten_in_japan_are_handwritten_on_other_discs(self):
        import region_functions
        body, ret, load = 0x24020001, 0x03E00008, 0x8C820000
        code = [load | 0x10] + [body] * 7 + [ret, 0]
        text = struct.pack(f"<{len(code) + 2}I", *code, 0, 0)
        known = region_functions.trimmed([load] + [body & 0xFFFF0000] * 7 + [ret])
        with patch.object(region_functions, "japanese_handwritten", lambda: {known}), \
                patch.object(region_functions, "handwritten", lambda a, c: False):
            self.assertEqual([r[2] for r in region_functions.unmatched("main", 0x1000, text, b"", [])], ["handwritten"])
            self.assertEqual([r[2] for r in region_functions.unmatched("netwk", 0x1000, text, b"", [])], ["original"])

    def test_regional_function_list(self):
        from region_progress import function_rows
        spec = dict(sizes={"main": [64, 0], "game": [32, 0], "netdnas": [32, 0]})
        evidence = dict(modules={"main": dict(address=0x1000)})
        match = dict(name="one", source="src/a.c", address=0x1000, size=16, status="shared")
        head = "module,address,size,status\n"
        groups = function_rows((head + "main,0x1010,48,original\n").encode(), spec, {"main": [match]}, evidence, "US")
        self.assertEqual([r["name"] for r in groups["main"]], ["one", "us_func_00001010"])
        self.assertEqual(groups["netdnas"], [])
        for row in ("main,0x100c,16,original", "main,0x1010,52,original", "main,0x1010,16,shared",
                    "netdnas,0x1010,16,original", "game,0x1010,16,original", "main,0x1010,0,original"):
            with self.assertRaises(ValueError):
                function_rows((head + row + "\n").encode(), spec, {"main": [match]}, evidence, "US")

    def test_regional_only_functions(self):
        import region_only
        rows = [dict(address=0x1000, size=16, name="one", source="src/a.c", status="shared"),
                dict(address=0x1010, size=48, name="us_func_00001010", source="", status="original")]
        own = dict(module="main", address=0x1010, size=48, name="UsOnly", source="regional/a.c")
        region_only.apply(rows, [own], "main")
        self.assertEqual((rows[1]["name"], rows[1]["source"], rows[1]["status"]), ("UsOnly", "regional/a.c", "version"))
        self.assertEqual(len(rows), 2)
        # Not a function of the list, already matched, or of another size: no credit.
        for bad in (dict(own, address=0x1020), dict(own, address=0x1000, size=16), dict(own, size=44), own):
            with self.assertRaises(ValueError):
                region_only.apply(rows, [bad], "main")
        version = "SLUS_207.65_v1.01"
        doc = region_only.empty(version, "x")
        self.assertEqual(region_only.validated(version, doc, "x"), {})
        for change in (dict(inputs="y"), dict(list="0"), dict(tools={}), dict(functions=[own]),
                       dict(sources={"regional/none.c": "0"})):
            with self.assertRaises(ValueError):
                region_only.validated(version, {**doc, **change}, "x")

    def test_regional_gcc_objects(self):
        import region_only
        # A global symbol, two common ones (plain and small), then a local one, as the old assembler writes them.
        # The common ones become references, the local one moves to the front, and the relocations follow.
        symbols = [(0, 0, 4, 0x11, 1), (1, 8, 4, 0x11, 0xFFF2), (2, 4, 4, 0x11, 0xFF03), (3, 12, 4, 0x02, 1)]
        table = b"".join(struct.pack("<IIIBBH", name, value, size, info, 0, where)
                         for name, value, size, info, where in symbols)
        relocations = b"".join(struct.pack("<II", 4 * k, k << 8 | 4) for k in range(4))
        header = bytearray(52)
        struct.pack_into("<I", header, 32, 52 + len(table) + len(relocations))
        struct.pack_into("<HH", header, 46, 40, 2)
        data = (bytes(header) + table + relocations + struct.pack("<10I", 0, 2, 0, 0, 52, len(table), 0, 3, 4, 16)
                + struct.pack("<10I", 0, 9, 0, 0, 52 + len(table), len(relocations), 0, 0, 4, 8))
        out = region_only.prepare_symbols(data)
        self.assertEqual([struct.unpack_from("<IIIBBH", out, 52 + 16 * i) for i in range(4)],
                         [(3, 12, 4, 0x02, 0, 1), (0, 0, 4, 0x11, 0, 1), (1, 0, 0, 0x11, 0, 0), (2, 0, 0, 0x11, 0, 0)])
        self.assertEqual([struct.unpack_from("<II", out, 52 + len(table) + 8 * k) for k in range(4)],
                         [(0, 1 << 8 | 4), (4, 2 << 8 | 4), (8, 3 << 8 | 4), (12, 4)])
        self.assertEqual(struct.unpack_from("<I", out, 52 + len(table) + len(relocations) + 28)[0], 1)

    def test_regional_source_hash_covers_its_headers(self):
        import region_only
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "regional").mkdir()
            (root / "regional/a.c").write_text('#include "regional/a.h"\n')
            (root / "regional/a.h").write_text('#include "regional/b.h"\n#include "regional/a.h"\n')
            (root / "regional/b.h").write_text("int b;\n")
            (root / "regional/c.c").write_text("int c;\n")
            with patch.object(region_only, "ROOT", root):
                before = region_only.source_digest("regional/a.c")
                self.assertEqual(region_only.source_digest("regional/c.c"), region_only.digest(b"int c;\n"))
                (root / "regional/b.h").write_text("int b2;\n")
                self.assertNotEqual(region_only.source_digest("regional/a.c"), before)

    def test_reject_raw_columns(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "test.csv"
            path.write_text("module,name,bytes\n")
            with self.assertRaises(ValueError):
                bytematch.staged_rows(path, "f1")


if __name__ == "__main__":
    unittest.main()
