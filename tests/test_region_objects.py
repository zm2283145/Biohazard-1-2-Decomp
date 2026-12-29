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
        for changed in (dict(name="missing"), dict(source="other.c"), dict(size=0), dict(size=34), dict(size=124),
                        dict(address=self.base - 4), dict(address=self.base + 1), dict(address=self.base + 100)):
            with patch.dict(self.link, changed), self.assertRaises(ValueError):
                self.validate()
        # A regional rebuild without small-data addressing can be longer than its Japanese twin (the rows say 32),
        # as long as it stays word-sized and inside the module; the exact link proves its bytes.
        with patch.dict(self.link, size=36):
            self.assertEqual(self.validate()[0]["main"], [dict(self.link, size=36, status="shared")])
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
        # Its code fits one place only, so the lone reference is accepted and the function recorded apart.
        unique, lone = set(), set()
        self.assertEqual(list(objects.placements([f], self.base, text, unique_out=unique)), placed)
        self.assertEqual(unique, {"first"})
        self.assertFalse(list(objects.corroborate_objects(placed, lone_out=lone)))
        self.assertEqual([p[:3] for p in objects.corroborate_objects(placed, unique=unique, lone_out=lone)], placed)
        self.assertEqual(lone, {"first"})
        # Another placement that puts the label elsewhere is a conflict.
        g = Function("third", "", Path(), code, [], b"", set())
        clash = placed + [(self.base + 64, g, {"second": target + 8})]
        self.assertFalse(list(objects.corroborate_objects(clash, unique={"first", "third"})))

    def test_lone_reference_list_is_checked(self):
        with patch.dict(self.module, lone=[self.link["name"]]):
            rows, _ = self.validate()
            self.assertEqual(rows["main"], [dict(self.link, status="shared")])
        for bad in ([], ["missing"], [self.link["name"]] * 2, self.link["name"]):
            with patch.dict(self.module, lone=bad), self.assertRaises(ValueError):
                self.validate()


    def test_live_rodata_validation_and_bounds(self):
        from region_progress import baseline

        source = "src/engine/maths/geom.c"
        data_bytes = bytes(range(32))
        table = dict(name="first", address=self.base + 128, size=12)
        mod = dict(self.module, matches=[dict(self.link, source=source)], data_sha256=objects.digest(data_bytes), tables=[table])
        doc = dict(self.doc, modules={"main": mod})
        with patch.dict(self.rows[0], source=source), patch.dict(self.rows[1], source=source):
            rows, incomplete = self.validate(doc, retail={"main": (self.base, bytes(128), data_bytes)})
        report_doc = baseline(self.spec, incomplete=incomplete, objects=rows,
                              object_tables={"main": (self.base, mod["tables"])})
        self.assertEqual((report_doc["measures"]["matched_data"], report_doc["measures"]["complete_data"]), ("12", "0"))

        with patch.dict(self.rows[0], source=source), self.assertRaises(ValueError):
            self.validate(doc, retail={"main": (self.base, bytes(128), bytes(32))})
        for bad_table in (dict(name="second", address=self.base + 128, size=8),
                          dict(name="first", address=self.base + 124, size=8),
                          dict(name="first", address=self.base + 130, size=8),
                          dict(name="first", address=self.base + 156, size=8),
                          dict(name="first", address=self.base + 128, size=0)):
            with patch.dict(self.rows[0], source=source), self.assertRaises(ValueError):
                self.validate(dict(self.doc, modules={"main": dict(mod, tables=[bad_table])}))
        with patch.dict(self.rows[0], source=source), self.assertRaises(ValueError):
            self.validate(dict(self.doc, modules={"main": dict(mod, tables=[table, table])}))

    def test_rodata_matches_and_overlap_exclusion(self):
        code = bytes(32)
        raw_table = struct.pack("<II", 0, 16) + b"ok\x00\x00"
        f_gcc = Function("fn", "", Path(), code, [], raw_table, set(),
                         ((0, "R_MIPS_32", ".text.fn"), (4, "R_MIPS_32", ".text.fn")))
        data = bytes(8) + struct.pack("<II", self.base + 0x40, self.base + 0x50) + b"ok\x00\x00"
        self.assertTrue(objects.rodata_matches(f_gcc, self.base + 0x40, {".rodata.fn": 0x200008}, data, 0x200000))
        self.assertFalse(objects.rodata_matches(f_gcc, self.base + 0x44, {".rodata.fn": 0x200008}, data, 0x200000))
        self.assertFalse(objects.rodata_matches(f_gcc, self.base + 0x40, {".rodata.fn": 0x200004}, data, 0x200000))

        f2 = Function("other", "", Path(), code, [], b"ok\x00\x00", set())
        selected = [(self.base, f_gcc, {}, 0x200008), (self.base + 32, f2, {}, 0x200010)]
        self.assertEqual(objects.exclude_overlapping_tables(selected), [])
        disjoint = [(self.base, f_gcc, {}, 0x200008), (self.base + 32, f2, {}, 0x200014)]
        self.assertEqual(objects.exclude_overlapping_tables(disjoint), disjoint)



    def test_live_rodata_object_symbol_corroborates_external_caller(self):
        from us_gameplay import Function, corroborate

        owner = Function("set_parity", "src/a.c", Path("a.o"), b"\0" * 32, [], b"\x01" * 16,
                         set(), (), ((0, "odd_parity"),))
        caller = Function("check_parity", "src/b.c", Path("b.o"), b"\0" * 32, [], b"", set())
        placed = [
            (0x100000, owner, {".rodata.set_parity": 0x200000}),
            (0x100040, caller, {"odd_parity": 0x200000}),
        ]
        got = {f.name: (ext, tbl) for _, f, ext, tbl in corroborate(placed)}
        self.assertEqual(got["set_parity"], ({}, 0x200000))
        self.assertEqual(got["check_parity"], ({"odd_parity": 0x200000}, None))

    def test_multi_rodata_slices_and_corroboration(self):
        code = bytes(32)
        s0 = objects.RoSlice("@10", ".rodata.fn", struct.pack("<II", 0, 8),
                             ((0, "R_MIPS_32", "fn"), (4, "R_MIPS_32", "fn")))
        s1 = objects.RoSlice("@11", ".rodata.fn.1", b"hello\x00\x00\x00", (), ((0, "kHello"),))
        fn = Function("fn", "src/a.c", Path("a.o"), code, [], b"", set())
        fn.ro_slices = (s0, s1)
        peer = Function("peer", "src/b.c", Path("b.o"), code, [], b"", set())

        data = struct.pack("<II", self.base + 0x20, self.base + 0x28) + b"hello\x00\x00\x00"
        syms = {"@10": 0x200000, "@11": 0x200008}
        self.assertTrue(objects.rodata_matches(fn, self.base + 0x20, syms, data, 0x200000))
        # Missing one slice, unaligned slice, or overlapping slices must fail.
        self.assertFalse(objects.rodata_matches(fn, self.base + 0x20, {"@10": 0x200000}, data, 0x200000))
        self.assertFalse(objects.rodata_matches(fn, self.base + 0x20, {"@10": 0x200000, "@11": 0x200004}, data, 0x200000))

        placed = [(self.base + 0x20, fn, syms), (self.base + 0x40, peer, {"kHello": 0x200008})]
        selected = list(objects.corroborate_objects(placed))
        self.assertEqual(len(selected), 2)
        self.assertEqual(objects.exclude_overlapping_tables(selected), selected)
        clash = Function("clash", "src/c.c", Path("c.o"), code, [], b"xxxx", set())
        clash_sel = selected + [(self.base + 0x60, clash, {}, ((0x20000c, objects.RoSlice("@1", ".rodata.clash", b"xxxx")),))]
        self.assertEqual([f.name for _, f, _, _ in objects.exclude_overlapping_tables(clash_sel)], ["peer"])

    def test_shift_clusters_and_pooled_constants(self):
        jp_imgs = {"main": (0x100000, bytes(0x100), struct.pack("<IIII", 0, 0x3f800000, 0x11223344, 0x55667788)),
                   "submain": (0x340000, bytes(0x100), bytes(0x20))}
        us_imgs = {"main": (0x100000, bytes(0x200), struct.pack("<IIII", 0, 0x3f800000, 0x11223344, 0x99999999)),
                   "submain": (0x380000, bytes(0x100), bytes(8) + struct.pack("<I", 0x3f800000) + bytes(20))}
        symbols = {"bss_a": 0x240000, "bss_b": 0x240140, "bss_bad": 0x240080,
                   "dat_a": 0x100108, "dat_b": 0x10010c, "kOne": 0x100104, "kZero": 0x100100}
        uses = {
            "bss_a": {0x260000: {0x100010}},
            "bss_b": {0x260140: {0x100040}},
            "dat_a": {0x100208: {0x100010}},
            "dat_b": {0x10020c: {0x100040}},
        }
        got = dict(objects.shift_clusters("f1", jp_imgs, us_imgs, uses, symbols))
        # bss_a and bss_b agree on +0x20000 across two callers; dat_b differs in bytes so dat_b fails.
        self.assertEqual(got, {"bss_a": 0x260000, "bss_b": 0x260140, "dat_a": 0x100208})
        # An intervening symbol with a conflicting shift blocks the cluster across it.
        uses["bss_bad"] = {0x260090: {0x100080}}
        self.assertEqual(dict(objects.shift_clusters("f1", jp_imgs, us_imgs, uses, symbols)), {"dat_a": 0x100208})

        pool_uses = {"kOne__sub": {0x380108: {0x380000}}, "kZero": {0x380100: {0x380000}}}
        self.assertEqual(dict(objects.main_pooled_constants("f1", "submain", jp_imgs, us_imgs, pool_uses, symbols)),
                         {"kOne__sub": 0x380108})

    def test_another_functions_code_is_not_a_twin(self):
        def fn(name, code):
            return Function(name, name + ".c", Path(name + ".o"), code, [(0, "R_MIPS_26", "send")], b"", set())

        leave, leave_us, members_us = fn("leave", b"\xda" * 16), fn("leave", b"\xd5" * 16), fn("members", b"\xda" * 16)
        kept = objects.drop_other_builds([leave, members_us], [leave], [leave_us, members_us])
        self.assertEqual([f.name for f in kept], ["members"])
        twin_us = fn("leave", b"\xda" * 16)
        for regional in ([twin_us, members_us], [members_us]):
            kept = objects.drop_other_builds([leave, members_us], [leave], regional)
            self.assertEqual([f.name for f in kept], ["leave", "members"])

    def test_elf_local_externalization_and_global_weakening(self):
        import tempfile

        # Minimal ELF32 LE with .text.kept, .text.helper, .text.other, .rel.text.kept, .symtab, .strtab, .shstrtab
        shstr = b"\0.text.kept\0.text.helper\0.text.other\0.rel.text.kept\0.symtab\0.strtab\0.shstrtab\0"
        strtab = b"\0local_fn\0kept\0other\0"
        code = struct.pack("<II", 0x0c000000, 0)
        # Reloc 0 calls FUNC LOCAL `local_fn` (sym 1); reloc 1 calls GCC STT_SECTION `.text.helper` (sym 2)
        rels = struct.pack("<IIII", 0, (1 << 8) | 4, 4, (2 << 8) | 4)
        syms = b"".join([
            struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0),
            struct.pack("<IIIBBH", 1, 0, 8, 2, 0, 2),               # 1: LOCAL FUNC local_fn in .text.helper
            struct.pack("<IIIBBH", 0, 0, 0, 3, 0, 2),               # 2: LOCAL SECTION .text.helper
            struct.pack("<IIIBBH", 10, 0, 8, (1 << 4) | 2, 0, 1),   # 3: GLOBAL FUNC kept in .text.kept
            struct.pack("<IIIBBH", 15, 0, 8, (1 << 4) | 2, 0, 3),   # 4: GLOBAL FUNC other in .text.other
        ])
        blobs = [code, code, code, rels, syms, strtab, shstr]
        off = 52
        offs = []
        payload = bytearray()
        for b in blobs:
            if len(payload) % 4:
                pad = 4 - len(payload) % 4
                payload.extend(b"\0" * pad)
            offs.append(52 + len(payload))
            payload.extend(b)
        if len(payload) % 4:
            payload.extend(b"\0" * (4 - len(payload) % 4))
        shoff = 52 + len(payload)
        hdr = bytearray(52)
        hdr[:6] = b"\x7fELF\x01\x01"
        struct.pack_into("<I", hdr, 0x20, shoff)
        struct.pack_into("<HHH", hdr, 0x2E, 40, 8, 7)
        name_offs = [shstr.index(s) for s in (b".text.kept\0", b".text.helper\0", b".text.other\0",
                                              b".rel.text.kept\0", b".symtab\0", b".strtab\0", b".shstrtab\0")]
        shdrs = [
            (0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
            (name_offs[0], 1, 6, 0, offs[0], len(code), 0, 0, 4, 0),
            (name_offs[1], 1, 6, 0, offs[1], len(code), 0, 0, 4, 0),
            (name_offs[2], 1, 6, 0, offs[2], len(code), 0, 0, 4, 0),
            (name_offs[3], 9, 0, 0, offs[3], len(rels), 5, 1, 4, 8),
            (name_offs[4], 2, 0, 0, offs[4], len(syms), 6, 3, 4, 16),
            (name_offs[5], 3, 0, 0, offs[5], len(strtab), 0, 0, 1, 0),
            (name_offs[6], 3, 0, 0, offs[6], len(shstr), 0, 0, 1, 0),
        ]
        elf_bytes = bytes(hdr) + bytes(payload) + b"".join(struct.pack("<10I", *s) for s in shdrs)

        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "in.o"
            dst = Path(tmp) / "out.o"
            src.write_bytes(elf_bytes)
            objects.rewrite_elf_for_selection(src, dst, {"kept"}, {"local_fn": "__ext_local", "helper": "__ext_sec"})
            out = dst.read_bytes()
            e_shoff, = struct.unpack_from("<I", out, 0x20)
            rel_sh = struct.unpack_from("<10I", out, e_shoff + 4 * 40)
            sym_sh = struct.unpack_from("<10I", out, e_shoff + 5 * 40)
            str_sh = struct.unpack_from("<10I", out, e_shoff + 6 * 40)
            new_str = out[str_sh[4]:str_sh[4] + str_sh[5]]
            # `kept` stays defined in section 1; `other` becomes SHN_UNDEF (0) STB_GLOBAL (1).
            _, _, _, kept_info, _, kept_shndx = struct.unpack_from("<IIIBBH", out, sym_sh[4] + 3 * 16)
            _, _, _, other_info, _, other_shndx = struct.unpack_from("<IIIBBH", out, sym_sh[4] + 4 * 16)
            self.assertEqual((kept_info >> 4, kept_shndx, other_info >> 4, other_shndx), (1, 1, 1, 0))
            # Both relocations now target the two appended SHN_UNDEF STB_GLOBAL symbols.
            _, r0, _, r1 = struct.unpack_from("<IIII", out, rel_sh[4])
            for idx, expected in ((r0 >> 8, "__ext_local"), (r1 >> 8, "__ext_sec")):
                st_name, _, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", out, sym_sh[4] + idx * 16)
                nm = new_str[st_name:new_str.index(b"\0", st_name)].decode()
                self.assertEqual((nm, st_info >> 4, st_shndx), (expected, 1, 0))

    def test_cross_game_donor_validation_and_syscall_thunks(self):
        cross = {
            "main": [
                dict(name="sdk_open", address=self.base + 48, source="libraries/sony/libkernl/filestub.c",
                     size=32, status="version", draft="False", shared_skip="False"),
                dict(name="sdk_close", address=self.base + 80, source="libraries/sony/libkernl/filestub.c",
                     size=32, status="version", draft="False", shared_skip="False"),
            ]
        }
        cross_match = dict(name="sdk_open", address=self.base + 48,
                           source="libraries/sony/libkernl/filestub.c", size=32)
        mod = dict(self.module, matches=[self.link, cross_match])
        doc = dict(self.doc, modules={"main": mod})
        with patch.dict(objects.VERSIONS, test=self.spec):
            rows, incomplete = objects.validated_rows("test", doc, "source", {"main": self.rows}, cross_donors=cross)
        self.assertEqual([r["name"] for r in rows["main"]], ["first", "sdk_open"])
        self.assertIn("libraries/sony/libkernl/filestub.c", incomplete)
        # A complete primary source stays complete even when cross_donors has an extra #ifdef function in that file.
        both_primary = [self.link, dict(self.link, name="second", address=self.base + 40)]
        extra_other_game = {"main": [dict(self.rows[0], name="f2_only_fn", address=self.base + 80)]}
        full_doc = dict(self.doc, modules={"main": dict(self.module, matches=both_primary)})
        with patch.dict(objects.VERSIONS, test=self.spec):
            _, inc_full = objects.validated_rows("test", full_doc, "source", {"main": self.rows}, cross_donors=extra_other_game)
        self.assertEqual(inc_full, set())
        # Without cross_donors, or when marked draft, cross_match must be rejected.
        with self.assertRaises(ValueError):
            self.validate(doc)
        cross["main"][0]["draft"] = "True"
        with patch.dict(objects.VERSIONS, test=self.spec), self.assertRaises(ValueError):
            objects.validated_rows("test", doc, "source", {"main": self.rows}, cross_donors=cross)

        # exact_syscall_thunks requires the syscall opcode (0x0000000c) and uniqueness on both discs.
        stub = struct.pack("<II", 0x2403003c, 0x0000000c)
        ret_nop = struct.pack("<II", 0x03e00008, 0)
        jp_main = (0x100000, stub + ret_nop, b"")
        us_main = (0x100000, bytes(8) + stub + ret_nop, b"")
        uses = {"ExitStub": {0x100008: {0x100040}}, "PlainRet": {0x100010: {0x100040}}}
        syms = {"ExitStub": 0x100000, "PlainRet": 0x100008}
        self.assertEqual(dict(objects.exact_syscall_thunks(jp_main, us_main, uses, syms)), {"ExitStub": 0x100008})

    def test_choose_layouts_accepts_disjoint_cross_game_only(self):
        boundary = struct.pack("<II", 0x03e00008, 0)
        c1 = struct.pack("<8I", *range(10, 16), 0x03e00008, 0)
        c2 = struct.pack("<8I", 0x0c000000, *range(21, 26), 0x03e00008, 0)
        c3 = struct.pack("<8I", 0x0c000000, *range(31, 36), 0x03e00008, 0)
        # Place c1 at +8 (calling target 0x100200? keep c1 calling callee at 0x100200), c2 at +40 (same callee), c3 at +72 (conflicting callee)
        c1 = struct.pack("<8I", 0x0c000000, *range(11, 16), 0x03e00008, 0)
        t1 = struct.pack("<I", 0x0c000000 | (0x100200 >> 2)) + c1[4:]
        t2 = struct.pack("<I", 0x0c000000 | (0x100200 >> 2)) + c2[4:]
        t3 = struct.pack("<I", 0x0c000000 | (0x100240 >> 2)) + c3[4:]
        text = boundary + t1 + t2 + t3
        f1 = Function("own_fn", "src/a.c", Path("a.o"), c1, [(0, "R_MIPS_26", "shared_sym")], b"", set())
        f_ok = Function("cross_ok", "src/b_f1.c", Path("b.o"), c2, [(0, "R_MIPS_26", "shared_sym")], b"", set())
        f_bad = Function("cross_bad", "src/c_f1.c", Path("c.o"), c3, [(0, "R_MIPS_26", "shared_sym")], b"", set())
        chosen = objects.choose_layouts([f1], [], self.base, text, b"", cross_game=[[f_ok, f_bad]])
        self.assertEqual({f.name for f in chosen}, {"own_fn", "cross_ok"})

    def test_placements_breaks_twin_tie_by_caller(self):
        boundary = struct.pack("<II", 0x03e00008, 0)
        # Three settled callers agree on `shared_sym` = 0x100400 (putting `shared_sym` in `unique`),
        # and two of them also call `twin_a` at +0x68 and `twin_b` at +0x88 respectively.
        def caller_code(tag, extra_rel=False):
            words = [0x0c000000, 0x0c000000 if extra_rel else tag, tag + 1, tag + 2, tag + 3, tag + 4, 0x03e00008, 0]
            return struct.pack("<8I", *words)

        def patch_jal(blob, off, target):
            b = bytearray(blob)
            struct.pack_into("<I", b, off, 0x0c000000 | (target >> 2))
            return bytes(b)

        twin_tmpl = struct.pack("<8I", 0x0c000000, 91, 92, 93, 94, 95, 0x03e00008, 0)
        twin_inst = patch_jal(twin_tmpl, 0, 0x100400)
        twin_a_va = self.base + 8 + 32 * 3
        twin_b_va = twin_a_va + 32

        c1_tmpl = caller_code(10, extra_rel=True)
        c2_tmpl = caller_code(20, extra_rel=True)
        c3_tmpl = caller_code(30, extra_rel=False)
        c1_inst = patch_jal(patch_jal(c1_tmpl, 0, 0x100400), 4, twin_a_va)
        c2_inst = patch_jal(patch_jal(c2_tmpl, 0, 0x100400), 4, twin_b_va)
        c3_inst = patch_jal(c3_tmpl, 0, 0x100400)

        text = boundary + c1_inst + c2_inst + c3_inst + twin_inst + twin_inst
        fns = [
            Function("caller_a", "src/a.c", Path("a.o"), c1_tmpl,
                     [(0, "R_MIPS_26", "shared_sym"), (4, "R_MIPS_26", "twin_a")], b"", set()),
            Function("caller_b", "src/b.c", Path("b.o"), c2_tmpl,
                     [(0, "R_MIPS_26", "shared_sym"), (4, "R_MIPS_26", "twin_b")], b"", set()),
            Function("caller_c", "src/c.c", Path("c.o"), c3_tmpl,
                     [(0, "R_MIPS_26", "shared_sym")], b"", set()),
            Function("twin_a", "src/ta.c", Path("ta.o"), twin_tmpl,
                     [(0, "R_MIPS_26", "shared_sym")], b"", set()),
            Function("twin_b", "src/tb.c", Path("tb.o"), twin_tmpl,
                     [(0, "R_MIPS_26", "shared_sym")], b"", set()),
        ]
        got = {f.name: addr for addr, f, _ in objects.placements(fns, self.base, text)}
        self.assertEqual((got.get("twin_a"), got.get("twin_b")), (twin_a_va, twin_b_va))


    def test_regional_only_donor_validation_and_external_rodata(self):
        import folders

        self.assertEqual(folders.owner("libraries/open_source/newlib/signal_reg.c"), folders.REGIONAL)
        self.assertEqual(folders.built_for("libraries/open_source/newlib/signal_reg.c"), folders.REGIONAL)
        reg = {
            "main": [
                dict(name="_init_signal_r", address=0, source="libraries/open_source/newlib/signal_reg.c",
                     size=24, status="library", draft="False", shared_skip="False"),
                dict(name="_signal_r", address=0, source="libraries/open_source/newlib/signal_reg.c",
                     size=24, status="library", draft="False", shared_skip="False"),
            ]
        }
        one_match = dict(name="_init_signal_r", address=self.base + 48,
                         source="libraries/open_source/newlib/signal_reg.c", size=32)
        both_matches = [
            one_match,
            dict(name="_signal_r", address=self.base + 80,
                 source="libraries/open_source/newlib/signal_reg.c", size=32),
        ]
        doc_partial = dict(self.doc, modules={"main": dict(self.module, matches=[self.link, one_match])})
        doc_complete = dict(self.doc, modules={"main": dict(self.module, matches=[self.link, *both_matches])})
        with patch.dict(objects.VERSIONS, test=self.spec):
            rows_p, inc_p = objects.validated_rows("test", doc_partial, "source", {"main": self.rows},
                                                   cross_donors={}, regional_donors=reg)
            rows_c, inc_c = objects.validated_rows("test", doc_complete, "source", {"main": self.rows},
                                                   cross_donors={}, regional_donors=reg)
        self.assertEqual([r["status"] for r in rows_p["main"]], ["shared", "library"])
        self.assertIn("libraries/open_source/newlib/signal_reg.c", inc_p)
        self.assertNotIn("libraries/open_source/newlib/signal_reg.c", inc_c)

        # External R_MIPS_32 relocations in .rodata.<fn> bind callback targets cleanly.
        sl = objects.RoSlice(".rodata.fn", ".rodata.fn", bytes(8),
                             ((0, "R_MIPS_32", "cb_a"), (4, "R_MIPS_32", "cb_b")))
        fn = Function("fn", "src/fn.c", Path("fn.o"), bytes(32), [], b"", set())
        fn.ro_slices = (sl,)
        data_blob = struct.pack("<II", 0x140100, 0x140200)
        syms = {".rodata.fn": 0x200000}
        self.assertTrue(objects.rodata_matches(fn, 0x100100, syms, data_blob, 0x200000))
        self.assertEqual((syms["cb_a"], syms["cb_b"]), (0x140100, 0x140200))


if __name__ == "__main__":
    unittest.main()
