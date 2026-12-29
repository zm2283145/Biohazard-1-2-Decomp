"""Unit tests for @<n> float/double literal corroboration and aligned gap placement in us_gameplay.py."""
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import us_gameplay as ug


def build_minimal_elf_with_literal_and_switch():
    """Construct a minimal ELF32 LE object with .text.fn, a switch .rodata.fn (@2), and a 4-byte float .rodata (@1)."""
    shstr = (
        b"\x00"
        b".shstrtab\x00"
        b".symtab\x00"
        b".strtab\x00"
        b".rodata.fn\x00"
        b".rel.rodata.fn\x00"
        b".text.fn\x00"
        b".rel.text.fn\x00"
        b".rodata\x00"
    )

    def sh_off(name):
        return shstr.index(name.encode() + b"\x00")

    strtab = b"\x00@1\x00@2\x00fn\x00"
    # Symbols: 0 null, 1 @1 (sec 8, 4B lit), 2 @2 (sec 4, 8B switch), 3 fn (GLOBAL FUNC sec 6)
    syms = b"".join([
        struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0),
        struct.pack("<IIIBBH", strtab.index(b"@1\x00"), 0, 4, 0x01, 0, 8),
        struct.pack("<IIIBBH", strtab.index(b"@2\x00"), 0, 8, 0x01, 0, 4),
        struct.pack("<IIIBBH", strtab.index(b"fn\x00"), 0, 32, 0x12, 0, 6),
    ])

    sw_data = struct.pack("<II", 0, 16)
    sw_rel = b"".join([
        struct.pack("<II", 0, (3 << 8) | 2),
        struct.pack("<II", 4, (3 << 8) | 2),
    ])
    # 8 instructions: lui/lwc1 @1, lui/addiu @2, two body ops, jr $ra, nop
    text_data = struct.pack(
        "<8I",
        0x3c010000,
        0xc4200000,
        0x3c020000,
        0x24420000,
        0x00000000,
        0x24030001,
        0x03e00008,
        0x00000000,
    )
    text_rel = b"".join([
        struct.pack("<II", 0, (1 << 8) | 5),   # R_MIPS_HI16 @1
        struct.pack("<II", 4, (1 << 8) | 6),   # R_MIPS_LO16 @1
        struct.pack("<II", 8, (2 << 8) | 5),   # R_MIPS_HI16 @2
        struct.pack("<II", 12, (2 << 8) | 6),  # R_MIPS_LO16 @2
    ])
    lit_data = bytes.fromhex("6f12833a")  # 0.001f

    body = bytearray(52)  # ELF header
    chunks = []
    for chunk in (shstr, syms, strtab, sw_data, sw_rel, text_data, text_rel, lit_data):
        if len(body) % 4:
            body += bytes(4 - len(body) % 4)
        chunks.append((len(body), len(chunk)))
        body += chunk
    if len(body) % 4:
        body += bytes(4 - len(body) % 4)
    e_shoff = len(body)

    SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_REL = 1, 2, 3, 9
    shdrs = [
        (0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (sh_off(".shstrtab"), SHT_STRTAB, 0, 0, *chunks[0], 0, 0, 1, 0),
        (sh_off(".symtab"), SHT_SYMTAB, 0, 0, *chunks[1], 3, 3, 4, 16),
        (sh_off(".strtab"), SHT_STRTAB, 0, 0, *chunks[2], 0, 0, 1, 0),
        (sh_off(".rodata.fn"), SHT_PROGBITS, 2, 0, *chunks[3], 0, 0, 16, 0),
        (sh_off(".rel.rodata.fn"), SHT_REL, 0, 0, *chunks[4], 2, 4, 4, 8),
        (sh_off(".text.fn"), SHT_PROGBITS, 6, 0, *chunks[5], 0, 0, 16, 0),
        (sh_off(".rel.text.fn"), SHT_REL, 0, 0, *chunks[6], 2, 6, 4, 8),
        (sh_off(".rodata"), SHT_PROGBITS, 2, 0, *chunks[7], 0, 0, 4, 0),
    ]
    for s in shdrs:
        body += struct.pack("<10I", *s)

    e_ident = b"\x7fELF\x01\x01\x01" + bytes(9)
    hdr = struct.pack("<16sHHIIIIIHHHHHH", e_ident, 1, 8, 1, 0, 0, e_shoff, 0, 52, 0, 0, 40, len(shdrs), 1)
    body[:52] = hdr
    return bytes(body), text_data, sw_data, lit_data


class UsGameplayLiterals(unittest.TestCase):
    def test_externalize_literals_preserves_switch_and_verifies_bytes(self):
        elf_bytes, code, sw_data, lit_data = build_minimal_elf_with_literal_and_switch()
        with tempfile.TemporaryDirectory() as tmp:
            obj = Path(tmp) / "sample.o"
            obj.write_bytes(elf_bytes)
            lits = ug.externalize_literals(obj)
            self.assertIn("fn", lits)
            (lit_sym, extracted), = lits["fn"]
            self.assertEqual(extracted, lit_data)

            # Build a synthetic overlay: 64B header + 64B text + 32B data
            load = 0x540000
            base = load + 64
            size = 64
            sw_addr = base + size
            lit_addr = sw_addr + 8
            placed_code = struct.pack(
                "<8I",
                0x3c010000 | ((lit_addr + 0x8000) >> 16),
                0xc4200000 | (lit_addr & 0xffff),
                0x3c020000 | ((sw_addr + 0x8000) >> 16),
                0x24420000 | (sw_addr & 0xffff),
                0x00000000,
                0x24030001,
                0x03e00008,
                0x00000000,
            )
            retail_sw = struct.pack("<II", base, base + 16)
            data_sec = retail_sw + lit_data + bytes(20)
            overlay = bytes(64) + placed_code + bytes(32) + data_sec

            f = ug.Function(
                "fn", "src/game/sample.c", obj, code,
                [(0, "R_MIPS_HI16", lit_sym), (4, "R_MIPS_LO16", lit_sym),
                 (8, "R_MIPS_HI16", "@2"), (12, "R_MIPS_LO16", "@2")],
                sw_data, set(), game="f1", jp_address=base, literals=lits["fn"],
            )
            refs = ug.references(f, placed_code)
            self.assertEqual(refs, {lit_sym: lit_addr, "@2": sw_addr})
            self.assertTrue(ug.table_matches(f, base, refs, overlay, base, size))

            # Wrong constant bytes in the overlay must fail both table_matches and corroboration.
            bad_overlay = bytearray(overlay)
            bad_overlay[64 + size + 8] ^= 0xff
            self.assertFalse(ug.table_matches(f, base, refs, bytes(bad_overlay), base, size))

            # Misaligned or out-of-data-range literal addresses must also be rejected.
            self.assertFalse(ug.literals_match(f, {lit_sym: lit_addr + 2}, overlay, base, size))
            self.assertFalse(ug.literals_match(f, {lit_sym: base}, overlay, base, size))

            # Corroboration succeeds only when retail bytes confirm the literal.
            placements = [(base, f, refs)]
            self.assertEqual(list(ug.corroborate(placements)), [])
            confirmed = list(ug.corroborate(
                placements,
                evidence=lambda uses: [(lit_sym, lit_addr)] if overlay[64 + size + 8:64 + size + 12] == lit_data else [],
            ))
            self.assertEqual(len(confirmed), 1)
            self.assertEqual(confirmed[0][3], sw_addr)

    def test_neighbour_placements_tiles_grown_lookalikes(self):
        base = 0x5d0000
        # Two identical-shape functions (36 bytes each, padded to 48 = 0x30 at 16B alignment) that were 32B in JP.
        body_a = struct.pack("<9I", 0x27bdffe0, 0x3c020074, 0x24420010, *range(1, 5), 0x03e00008, 0)
        body_b = struct.pack("<9I", 0x27bdffe0, 0x3c020074, 0x24420020, *range(1, 5), 0x03e00008, 0)
        tpl = struct.pack("<9I", 0x27bdffe0, 0x3c020000, 0x24420000, *range(1, 5), 0x03e00008, 0)
        rels = [(4, "R_MIPS_HI16", "tbl"), (8, "R_MIPS_LO16", "tbl")]

        prev_fn = ug.Function("prev", "", Path(), bytes(32), [], b"", set(), game="f1", jp_address=0x5a0000)
        fa = ug.Function("fa", "", Path(), tpl, rels, b"", set(), game="f1", jp_address=0x5a0020)
        fb = ug.Function("fb", "", Path(), tpl, rels, b"", set(), game="f1", jp_address=0x5a0040)
        next_fn = ug.Function("next", "", Path(), bytes(32), [], b"", set(), game="f1", jp_address=0x5a0060)

        text = bytes(32) + body_a + bytes(12) + body_b + bytes(12) + bytes(32)
        starts = {base, base + 0x20, base + 0x50, base + 0x80}
        placed = [(base, prev_fn, {}), (base + 0x80, next_fn, {})]
        found = list(ug.neighbour_placements(
            [prev_fn, fa, fb, next_fn], placed, text, base, starts, lambda *_: True, "f1", step=16
        ))
        self.assertEqual([(a, f.name) for a, f, _ in found], [(base + 0x20, "fa"), (base + 0x50, "fb")])

        # Non-zero bytes in the alignment padding or an unaccounted start must reject the gap.
        dirty = bytearray(text)
        dirty[0x20 + 36] = 1
        self.assertEqual(list(ug.neighbour_placements(
            [prev_fn, fa, fb, next_fn], placed, bytes(dirty), base, starts, lambda *_: True, "f1", step=16
        )), [])

    def test_neighbour_placements_falls_through_when_both_prev_and_single_candidate_grew(self):
        base = 0x5d0000
        # prev grew from 32B to 48B and fn grew from 32B to 36B (padded to 48B), so neither JP delta matches,
        # yet fn uniquely tiles [prev_end, next_us) with zero padding.
        body = struct.pack("<9I", 0x27bdffe0, 0x3c020074, 0x24420010, *range(1, 5), 0x03e00008, 0)
        tpl = struct.pack("<9I", 0x27bdffe0, 0x3c020000, 0x24420000, *range(1, 5), 0x03e00008, 0)
        rels = [(4, "R_MIPS_HI16", "tbl"), (8, "R_MIPS_LO16", "tbl")]

        prev_fn = ug.Function("prev", "", Path(), bytes(48), [], b"", set(), game="f1", jp_address=0x5a0000)
        fn = ug.Function("fn", "", Path(), tpl, rels, b"", set(), game="f1", jp_address=0x5a0020)
        next_fn = ug.Function("next", "", Path(), bytes(32), [], b"", set(), game="f1", jp_address=0x5a0040)

        text = bytes(48) + body + bytes(12) + bytes(32)
        starts = {base, base + 0x30, base + 0x60}
        placed = [(base, prev_fn, {}), (base + 0x60, next_fn, {})]
        found = list(ug.neighbour_placements(
            [prev_fn, fn, next_fn], placed, text, base, starts, lambda *_: True, "f1", step=16
        ))
        self.assertEqual([(a, f.name) for a, f, _ in found], [(base + 0x30, "fn")])

    def test_split_jump_tables_and_multi_switch_verification(self):
        # Build an ELF object where .rodata.fn appears twice (@1 and @2), both relocating into fn.
        shstr = (
            b"\x00.shstrtab\x00.symtab\x00.strtab\x00"
            b".rodata.fn\x00.rel.rodata.fn\x00.text.fn\x00.rel.text.fn\x00"
        )
        sh_off = lambda nm: shstr.index(nm.encode() + b"\x00")
        strtab = b"\x00@1\x00@2\x00fn\x00"
        syms = b"".join([
            struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0),
            struct.pack("<IIIBBH", strtab.index(b"@1\x00"), 0, 8, 0x01, 0, 4),
            struct.pack("<IIIBBH", strtab.index(b"@2\x00"), 0, 8, 0x01, 0, 6),
            struct.pack("<IIIBBH", strtab.index(b"fn\x00"), 0, 32, 0x12, 0, 8),
        ])
        sw1 = struct.pack("<II", 0, 8)
        sw2 = struct.pack("<II", 16, 24)
        sw_rel = struct.pack("<II", 0, (3 << 8) | 2) + struct.pack("<II", 4, (3 << 8) | 2)
        code = struct.pack("<8I", 0x3c010000, 0x24210000, 0x3c020000, 0x24420000, 0, 0, 0x03e00008, 0)
        trel = b"".join([
            struct.pack("<II", 0, (1 << 8) | 5), struct.pack("<II", 4, (1 << 8) | 6),
            struct.pack("<II", 8, (2 << 8) | 5), struct.pack("<II", 12, (2 << 8) | 6),
        ])
        body = bytearray(52)
        chunks = []
        for chunk in (shstr, syms, strtab, sw1, sw_rel, sw2, sw_rel, code, trel):
            if len(body) % 4:
                body += bytes(4 - len(body) % 4)
            chunks.append((len(body), len(chunk)))
            body += chunk
        e_shoff = len(body)
        SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_REL = 1, 2, 3, 9
        shdrs = [
            (0,) * 10,
            (sh_off(".shstrtab"), SHT_STRTAB, 0, 0, *chunks[0], 0, 0, 1, 0),
            (sh_off(".symtab"), SHT_SYMTAB, 0, 0, *chunks[1], 3, 3, 4, 16),
            (sh_off(".strtab"), SHT_STRTAB, 0, 0, *chunks[2], 0, 0, 1, 0),
            (sh_off(".rodata.fn"), SHT_PROGBITS, 2, 0, *chunks[3], 0, 0, 16, 0),
            (sh_off(".rel.rodata.fn"), SHT_REL, 0, 0, *chunks[4], 2, 4, 4, 8),
            (sh_off(".rodata.fn"), SHT_PROGBITS, 2, 0, *chunks[5], 0, 0, 16, 0),
            (sh_off(".rel.rodata.fn"), SHT_REL, 0, 0, *chunks[6], 2, 6, 4, 8),
            (sh_off(".text.fn"), SHT_PROGBITS, 6, 0, *chunks[7], 0, 0, 16, 0),
            (sh_off(".rel.text.fn"), SHT_REL, 0, 0, *chunks[8], 2, 8, 4, 8),
        ]
        for s in shdrs:
            body += struct.pack("<10I", *s)
        body[:52] = struct.pack("<16sHHIIIIIHHHHHH", b"\x7fELF\x01\x01\x01" + bytes(9),
                                1, 8, 1, 0, 0, e_shoff, 0, 52, 0, 0, 40, len(shdrs), 1)
        with tempfile.TemporaryDirectory() as tmp:
            obj = Path(tmp) / "multi.o"
            obj.write_bytes(body)
            multi = ug.split_jump_tables(obj)
            self.assertEqual(multi, {"fn": (("@1", ".rodata.fn.1", sw1), ("@2", ".rodata.fn.2", sw2))})
            base, size = 0x540040, 64
            t1, t2 = base + size, base + size + 16
            overlay = (bytes(64) + bytes(64)
                       + struct.pack("<II", base, base + 8) + bytes(8)
                       + struct.pack("<II", base + 16, base + 24) + bytes(8))
            f = ug.Function("fn", "src/game/m.c", obj, code, [], b"", set(), tables=multi["fn"])
            self.assertTrue(ug.table_matches(f, base, {"@1": t1, "@2": t2}, overlay, base, size))
            bad = bytearray(overlay)
            struct.pack_into("<I", bad, 64 + size + 16, base + 4)
            self.assertFalse(ug.table_matches(f, base, {"@1": t1, "@2": t2}, bytes(bad), base, size))
            sel = list(ug.corroborate([(base, f, {"@1": t1, "@2": t2})]))
            self.assertEqual(len(sel), 1)
            self.assertEqual(sel[0][3], ((t1, ".rodata.fn.1", sw1), (t2, ".rodata.fn.2", sw2)))

    def test_switch_tables_accepts_named_symbol_and_stops_at_next_symbol(self):
        jload, load = 0x540000, 0x570000
        jdata = jload + 0x1000
        # Caller at JP 0x540100 -> US 0x570100; two callees at 0x540200/0x540220 -> 0x570200/0x570220;
        # followed immediately at +8 by another symbol whose pointer shifted differently!
        jp = bytearray(0x1100)
        us = bytearray(0x1100)
        struct.pack_into("<III", jp, 0x1000, 0x540200, 0x540220, 0x540300)
        struct.pack_into("<III", us, 0x1000, 0x570200, 0x570220, 0x570340)
        rows = {
            "caller": {"address": 0x540100, "size": 32},
            "c1": {"address": 0x540200, "size": 16},
            "c2": {"address": 0x540220, "size": 16},
            "other": {"address": 0x540300, "size": 16},
        }
        uses = {
            "caller": {0x570100: {0x570100}},
            "c1": {0x570200: {0x570200}},
            "c2": {0x570220: {0x570220}},
            "other": {0x570300: {0x570300}},
            "gNamedActions": {0x571000: {0x570100}},
        }
        symbols = {"gNamedActions": 0x541000, "gNextTable": 0x541008}
        found = dict(ug.switch_tables("f1", uses, rows, bytes(jp), jload, jdata, bytes(us), load, symbols))
        self.assertEqual(found, {"gNamedActions": 0x571000})

    def test_retail_evidence_outweighs_single_unconfirmed_conflicting_caller(self):
        good = ug.Function("good", "src/a.c", Path(), bytes(16), [], b"", set())
        bad = ug.Function("bad", "src/b.c", Path(), bytes(16), [], b"", set())
        placements = [
            (0x570000, good, {"strlen": 0x109180}),
            (0x570100, bad, {"strlen": 0x1ae9a0}),
        ]
        selected = list(ug.corroborate(placements, evidence=lambda _: [("strlen", 0x109180)]))
        self.assertEqual([(s, f.name) for s, f, _, _ in selected], [(0x570000, "good")])


    def test_pal_layouts_selects_disambiguated_dual_address_symbol(self):
        fa = ug.Function("fa", "src/a.c", Path(), bytes(32), [], b"", set())
        fb1 = ug.Function("fb1", "src/b.c", Path(), bytes(32), [], b"", set())
        fb2 = ug.Function("fb2", "src/b.c", Path(), bytes(32), [], b"", set())
        early = [
            (0x570000, fa, {"D_00239D7C": 0x710020}),
            (0x570100, fb1, {"D_00239D7C": 0x710000}),
            (0x570200, fb2, {"D_00239D7C": 0x710000}),
        ]
        late = [
            (0x570000, fa, {"gOtherAccel": 0x710020}),
            (0x570100, fb1, {"D_00239D7C": 0x710000}),
        ]
        self.assertEqual(ug.pal_layouts(early, late), {"src/a.c"})


if __name__ == "__main__":
    unittest.main()
