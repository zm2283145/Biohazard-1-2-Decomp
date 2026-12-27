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


if __name__ == "__main__":
    unittest.main()
