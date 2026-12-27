"""Live data section placement with compiler sections, assembled objects and map entries."""
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build
import vu1asm
import mwo_sections


class GameTables(unittest.TestCase):
    def setUp(self):
        self.obj = build.ROOT / "build/main/c/test.o"
        self.section = ".rodata.action"
        self.live = [(self.obj, self.section, 0x200010)]
        self.tables = [
            (self.obj, self.section, 0x200010, 12),
            (self.obj, self.section + ".1", 0x200020, 8),
        ]

    def test_duplicate_sections_keep_alignment_without_padding_credit(self):
        sections = [(self.section, 12), (self.section + ".1", 8)]
        with (patch.object(build.mwo_sections, "sections", return_value=sections),
              patch.object(build.mwo_sections, "section_alignments", return_value={})):
            self.assertEqual(build.game_tables(self.live), self.tables)
            with self.assertRaises(SystemExit):
                build.game_tables(self.live + self.live)
        with (patch.object(build.mwo_sections, "sections", return_value=[(".rodata.msg", 33)]),
              patch.object(build.mwo_sections, "section_alignments", return_value={".rodata.msg": 8})):
            self.assertEqual(build.game_tables([(self.obj, ".rodata.msg", 0x200008)]),
                             [(self.obj, ".rodata.msg", 0x200008, 33)])
            with self.assertRaises(SystemExit):
                build.game_tables([(self.obj, ".rodata.msg", 0x200004)])

    def test_only_loaded_sections_count(self):
        lines = (" .rodata.action\n   0x00200010 0xc build/main/c/test.o\n"
                 " .rodata.action.1\n   0x00200020 0x8 build/main/c/test.o\n")
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "link.map"
            for actual in (lines, lines.replace("0x8", "0x4"), lines.replace("test.o", "other.o"), ""):
                # A duplicate outside .load0 is never evidence.
                path.write_text("\n.load0 0x100000\n" + actual + "\n.load0_bss\n" + lines)
                if actual == lines:
                    build.verify_game_tables(path, self.tables)
                else:
                    with self.assertRaises(SystemExit):
                        build.verify_game_tables(path, self.tables)

    def test_elf_data_splicing_preserves_gaps_relocations_and_padding_checks(self):
        asm = """.section .data, "aw"
.global D_00200000
D_00200000:
    .word ext_func
    .word 0x00000000, 0x00000000, 0x00000000
.global jtbl_00200010
jtbl_00200010:
    .word 0x00100010, 0x00100020, 0x00100030, 0x00000000
.global jtbl_00200020
jtbl_00200020:
    .word 0x00100040, 0x00100050
.global D_00200028
D_00200028:
    .asciz "abc"
    .word D_00200000
"""
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            src = folder / "vu_data.data.s"
            src.write_text(asm)
            labels = []
            pieces = build.splice_game_data(src, self.live, self.tables, folder, 0x200000, 0, labels)
            self.assertEqual([(sec, off) for _, sec, off in pieces],
                             [(".gap_200000", 0), (".rodata.action", 0x10), (".gap_20001c", 0x1c),
                              (".rodata.action.1", 0x20), (".gap_200028", 0x28)])
            self.assertEqual(labels, [("jtbl_00200010", 0x200010), ("jtbl_00200020", 0x200020)])
            spliced = folder / "chunks/vu_data.data_spliced.o"
            secs = dict(mwo_sections.sections(spliced))
            self.assertEqual((secs[".gap_200000"], secs[".gap_200028"]), (16, 8))
            self.assertTrue(mwo_sections.has_relocations(spliced, ".gap_200000"))
            self.assertTrue(mwo_sections.has_relocations(spliced, ".gap_200028"))

            bad = folder / "bad.data.s"
            bad.write_text(asm.replace("0x00100030, 0x00000000", "0x00100030, 0x00000001"))
            with self.assertRaises(SystemExit):
                build.splice_game_data(bad, self.live, self.tables, folder, 0x200000, 0, [])


    def test_read_only_objects_are_linked_on_8_bytes(self):
        with TemporaryDirectory() as tmp:
            game, library = Path(tmp) / "game.o", Path(tmp) / "library.o"
            game.write_bytes(b"MW MIPS C Compiler (3.0.0)")
            library.write_bytes(b"GCC: (GNU) 2.96")
            aligns = {".rodata.f": 4, ".rodata.g": 16, ".data.f": 4}
            with patch.object(mwo_sections, "section_alignments", return_value=aligns):
                self.assertEqual([mwo_sections.linked_alignment(game, s) for s in aligns], [8, 16, 4])
                self.assertEqual(mwo_sections.linked_alignment(game, ".data.f", overlay=True), 8)
                self.assertEqual(mwo_sections.linked_alignment(library, ".rodata.f"), 4)

    def test_linker_makes_only_the_zeros_alignment_explains(self):
        def found(words, address=0x200010, align=16, label=""):
            asm = f""".section .data, "aw"
.global D_00200000
D_00200000:
    .word 1
{label}    .word {words}
.global D_00200010
D_00200010:
    .word 2, 3
"""
            tables = [(self.obj, ".data.a", 0x200000, 4), (self.obj, ".data.b", address, 8)]
            with (TemporaryDirectory() as tmp,
                  patch.object(mwo_sections, "section_alignments", return_value={".data.b": align})):
                src = Path(tmp) / "x.data.s"
                src.write_text(asm)
                pads = []
                pieces = build.splice_game_data(src, [t[:3] for t in tables], tables, Path(tmp), 0x200000, 0, [], pads=pads)
                self.assertEqual(any(sec == ".gap_200004" for _, sec, _ in pieces), not pads)
                return pads
        self.assertEqual(found("0, 0, 0"), [(0x200004, 12, 16)])
        self.assertEqual(found("0, 0, 0", align=8), [])                 # 8 would put the object at 0x200008
        self.assertEqual(found("0, 7, 0"), [])                          # not zeros
        self.assertEqual(found("0, 0, D_00200010"), [])                 # a pointer
        self.assertEqual(found("0, 0, 0", label=".global D_00200004\nD_00200004:\n"), [])   # something uses it

    def test_vu1_assembler(self):
        head = ".program p\n.reg pos = vf02\n.reg n = vi03\n.const AT = 1021\n.vif nop\n.mpg 0\n"
        body = ("loop:\n    MULAx.xyzw ACC, vf01, pos.x | LQ.xyzw pos, AT(vi00)\n    [I] NOP | LOI 128.0\n"
                "    NOP | IBNE n, vi00, loop\n    [E] NOP | NOP  ; done\n")
        packet = vu1asm.Source(head + body + "").assemble()
        self.assertEqual(packet[:16].hex(), "0200006000000000" "00000000" "0000044a")
        self.assertEqual(packet[16:48].hex(), "fd03e201bc09e201" "00000043ff020080" "fd070352ff020000" "3c030080ff020040")
        tag = vu1asm.Source(head + "    NOP | NOP\n.unpack AT 0x8000 1 2 3\n.vif nop\n").assemble()
        self.assertEqual(tag[24:44].hex(), "fd03016c" "00800000" "01000000" "02000000" "03000000")
        with self.assertRaises(ValueError):
            vu1asm.Source(head + "    NOP | NOP\n.unpack AT 1 2 3\n").assemble()
        for bad in ("NOP | LQ.xyzw n, 0(vi00)", "NOP | B nowhere", "NOP | LOI 1.0", "NOP | IADDI n, n, 16", "NOP"):
            with self.assertRaises(ValueError):
                vu1asm.Source(head + bad + "\n").assemble()

    def test_gnu_and_mwcc_global_data_renaming(self):
        asm = """.section .data, "aw"
.global first_tbl
.type first_tbl, @object
first_tbl:
    .word 1, 2
.global second_tbl
.type second_tbl, @object
second_tbl:
    .word 3, 4
.section .text.fn, "ax"
.global fn
.type fn, @function
fn:
    jr $31
    nop
"""
        with TemporaryDirectory() as tmp:
            obj = Path(tmp) / "gnu.o"
            build.run_as(Path(tmp, "gnu.s"), obj) if Path(tmp, "gnu.s").write_text(asm) else None
            self.assertEqual(mwo_sections.rename_gnu_data(obj, ".data"), ".data.first_tbl")
            self.assertEqual(mwo_sections.defined_objects(obj, ".data.first_tbl"),
                             [(0, "first_tbl"), (8, "second_tbl")])
            self.assertIn("first_tbl", mwo_sections.non_rodata_symbols(obj))


    def test_mwcc_pointer_table_rodata_pool_attachment(self):
        asm = """.section .rodata, "a"
Lstr1:
    .asciz "alpha"
.section .pool_data, "aw"
.global gPoolNames
.type gPoolNames, @object
gPoolNames:
    .word Lstr1
.section .text, "ax"
.global use_pool
.type use_pool, @function
use_pool:
    jr $31
    nop
"""
        with TemporaryDirectory() as tmp:
            raw = Path(tmp) / "raw.o"
            out = Path(tmp) / "out.o"
            Path(tmp, "raw.s").write_text(asm)
            build.run_as(Path(tmp, "raw.s"), raw)
            build.run([f"{build.CROSS}objcopy", "--redefine-sym=Lstr1=@1", "--rename-section=.pool_data=.data", raw])
            mwo_sections.rename(raw, out)
            secs = [n for n, _ in mwo_sections.sections(out)]
            self.assertIn(".rodata.gPoolNames", secs)
            self.assertIn(".data.gPoolNames", secs)
            self.assertEqual(mwo_sections.data_rodata_offset(out, ".data.gPoolNames", ".rodata.gPoolNames"), 0)



    def test_gnu_data_repoints_text_relocations_and_attaches_rodata_pool(self):
        asm = """.section .rodata, "a"
Lpool:
    .asciz "RC4"
    .align 3
    .asciz "ALL"
.section .data, "aw"
.global gAliases
.type gAliases, @object
gAliases:
    .word Lpool + 8
    .word Lpool
.section .text.get_alias, "ax"
.global get_alias
.type get_alias, @function
get_alias:
    lui $2, %hi(gAliases)
    addiu $2, $2, %lo(gAliases)
    jr $31
    nop
"""
        with TemporaryDirectory() as tmp:
            obj = Path(tmp) / "gnu_pool.o"
            Path(tmp, "gnu_pool.s").write_text(asm)
            build.run_as(Path(tmp, "gnu_pool.s"), obj)
            self.assertEqual(mwo_sections.rename_gnu_data(obj, ".data"), ".data.gAliases")
            self.assertEqual(mwo_sections.rename_gnu_data(obj, ".rodata"), ".rodata.gAliases")
            self.assertEqual(mwo_sections.relocation_symbols(obj, ".text.get_alias"), {"gAliases"})
            self.assertEqual(mwo_sections.data_rodata_offset(obj, ".data.gAliases", ".rodata.gAliases"), 4)




    def test_library_adapt_places_attached_rodata_and_borrowed_func_relocs(self):
        asm = """.section .rodata, "a"
Lpool:
    .asciz "DES"
    .align 3
    .asciz "ALL"
.section .data, "aw"
.global gSuites
.type gSuites, @object
gSuites:
    .word Lpool + 8
    .word Lpool
    .word other_borrowed_fn
.section .text.own_fn, "ax"
.global own_fn
.type own_fn, @function
own_fn:
    jr $31
    nop
"""
        import struct
        with TemporaryDirectory() as tmp:
            obj = Path(tmp) / "lib_obj.o"
            Path(tmp, "lib_obj.s").write_text(asm)
            build.run_as(Path(tmp, "lib_obj.s"), obj)
            mwo_sections.rename_gnu_data(obj, ".data")
            mwo_sections.rename_gnu_data(obj, ".rodata")
            lib = build.Library.__new__(build.Library)
            lib.path = Path(tmp) / "netdnas.lib.txt"
            lib.funcs = {"lib.c": {"own_fn": 0x700000}, "other.c": {"other_borrowed_fn": 0x700100}}
            lib.func_addrs = {"own_fn": 0x700000, "other_borrowed_fn": 0x700100}
            lib.symbols = {"gSuites": 0x750000}
            lib.jumps = {}
            lib.pieces = {0x700000: "func_00700000", 0x700100: "func_00700100"}
            lib.dropped_syms = set()
            lib.others = set()
            orig = bytearray(0x60000)
            struct.pack_into("<III", orig, 0x50000, 0x751008, 0x751000, 0x700100)
            loads = [("data", 0x750000, 0x50000, [(None, ".data", 0)], 0x10000)]
            saved_placed = list(build.DATA_PLACED)
            try:
                build.DATA_PLACED.clear()
                out, drop = lib.adapt("lib.c", obj, orig_bytes=bytes(orig), loads=loads)
                placed = {(sec, addr) for _, sec, addr in build.DATA_PLACED}
            finally:
                build.DATA_PLACED[:] = saved_placed
            self.assertEqual(drop, [])
            self.assertIn((".data.lib__gSuites", 0x750000), placed)
            self.assertIn((".rodata.lib__gSuites", 0x751000), placed)
            self.assertIn("PROVIDE(lib__other_borrowed_fn = 0x700100);", lib.provides())


    def test_rename_gnu_data_splits_multiple_objects_in_pure_data_unit(self):
        asm = """.section .rodata, "a"
.balign 8
.global gFirstStr
.type gFirstStr, @object
.size gFirstStr, 8
gFirstStr:
    .asciz "alpha"
    .byte 0, 0
.balign 8
.global gSecondStr
.type gSecondStr, @object
.size gSecondStr, 12
gSecondStr:
    .asciz "bravo_two"
    .byte 0, 0
.section .data, "aw"
.balign 8
.global gFirstPtr
.type gFirstPtr, @object
.size gFirstPtr, 8
gFirstPtr:
    .word gFirstStr
    .word 7
.balign 8
.global gSecondPtr
.type gSecondPtr, @object
.size gSecondPtr, 8
gSecondPtr:
    .word gSecondStr
    .word 9
"""
        with TemporaryDirectory() as tmp:
            obj = Path(tmp) / "multi_gnu.o"
            src = Path(tmp) / "multi_gnu.s"
            src.write_text(asm)
            build.run_as(src, obj)
            mwo_sections.rename_gnu_data(obj, ".rodata")
            mwo_sections.rename_gnu_data(obj, ".data")
            secs = dict(mwo_sections.sections(obj))
            self.assertEqual(secs[".rodata.gFirstStr"], 8)
            self.assertEqual(secs[".rodata.gSecondStr"], 12)
            self.assertEqual(secs[".data.gFirstPtr"], 8)
            self.assertEqual(secs[".data.gSecondPtr"], 8)
            self.assertEqual(mwo_sections.relocation_symbols(obj, ".data.gFirstPtr"), {"gFirstStr"})
            self.assertEqual(mwo_sections.relocation_symbols(obj, ".data.gSecondPtr"), {"gSecondStr"})

    def test_split_gnu_data_keeps_an_alignment_the_source_asks_for(self):
        asm = """.section .data, "aw"
.balign 16
.global gA
.type gA, @object
.size gA, 8
gA:
    .word 1, 2
.balign %d
.global gB
.type gB, @object
.size gB, 8
gB:
    .word 3, 4
"""
        with TemporaryDirectory() as tmp:
            src, obj = Path(tmp) / "a.s", Path(tmp) / "a.o"
            src.write_text(asm % 16)
            build.run_as(src, obj)
            mwo_sections.rename_gnu_data(obj, ".data", {"gB": 16})
            aligns = mwo_sections.section_alignments(obj)
            self.assertEqual((aligns[".data.gA"], aligns[".data.gB"]), (8, 16))
            src.write_text(asm % 8)
            build.run_as(src, obj)
            with self.assertRaises(SystemExit):   # the compiler put it on 8
                mwo_sections.rename_gnu_data(obj, ".data", {"gB": 16})


    def test_rodata_address_excludes_external_struct_member_offsets(self):
        asm = (
            "/* 26100 00565E00 6D00023C */  lui $v0, %hi(D_006D5C44)\n"
            "/* 26104 00565E04 445C40C4 */  lwc1 $f0, %lo(D_006D5C44)($v0)\n"
            "/* 26108 00565E08 7100033C */  lui $v1, %hi(jtbl_00709980)\n"
            "/* 2610C 00565E0C 8099628C */  lw $v0, %lo(jtbl_00709980)($v1)\n"
        )
        with (patch.object(build.mwo_sections, "undefined_symbols", return_value={"D_006D5C40"}),
              patch.object(build.mwo_sections, "sections", return_value=[(".rodata.MotEvent_Effect", 32)]),
              patch.object(build.mwo_sections, "non_rodata_symbols", return_value=set()),
              patch.object(build.mwo_sections, "defined_objects", return_value=[]),
              patch.object(build.mwo_sections, "text_symbol_offsets", return_value={("D_006D5C40", 4)}),
              patch.object(build.mwo_sections, "relocation_symbols", return_value=set())):
            addr = build.rodata_address("MotEvent_Effect", self.obj, asm, 0x565DA0,
                                        ".rodata.MotEvent_Effect", {"D_006D5C40": 0x6D5C40}, "f1")
            self.assertEqual(addr, 0x709980)

    def test_rodata_address_prefers_jtbl_for_switch_tables_in_f2(self):
        asm = (
            "/* 28200 0056B200 7100023C */  lui $v0, %hi(D_00717DB0)\n"
            "/* 28204 0056B204 B07D40C4 */  lwc1 $f0, %lo(D_00717DB0)($v0)\n"
            "/* 28208 0056B208 7500033C */  lui $v1, %hi(jtbl_007515C0)\n"
            "/* 2820C 0056B20C C015628C */  lw $v0, %lo(jtbl_007515C0)($v1)\n"
        )
        with (patch.object(build.mwo_sections, "undefined_symbols", return_value={"D_006D5C40"}),
              patch.object(build.mwo_sections, "sections", return_value=[(".rodata.MotEvent_Effect", 32)]),
              patch.object(build.mwo_sections, "non_rodata_symbols", return_value=set()),
              patch.object(build.mwo_sections, "defined_objects", return_value=[]),
              patch.object(build.mwo_sections, "text_symbol_offsets", return_value={("D_006D5C40", 0x10)}),
              patch.object(build, "shared_rodata", return_value=None),
              patch.object(build.mwo_sections, "relocation_symbols", return_value={".text.MotEvent_Effect"})):
            addr = build.rodata_address("MotEvent_Effect", self.obj, asm, 0x56B150,
                                        ".rodata.MotEvent_Effect", {"D_006D5C40": 0x717DA0}, "f2")
            self.assertEqual(addr, 0x7515C0)

    def test_rodata_address_skips_a_const_table_in_its_own_section(self):
        asm = (
            "/* 26100 00565E00 7000023C */  lui $v0, %hi(D_00708000)\n"
            "/* 26104 00565E04 0080448C */  lw $a0, %lo(D_00708000)($v0)\n"
            "/* 26108 00565E08 7100033C */  lui $v1, %hi(D_00709980)\n"
            "/* 2610C 00565E0C 8099628C */  lw $v0, %lo(D_00709980)($v1)\n"
        )
        sections = [(".rodata.D_00708000", 16), (".rodata.own_fn", 32)]
        with (patch.object(build.mwo_sections, "undefined_symbols", return_value=set()),
              patch.object(build.mwo_sections, "sections", return_value=sections),
              patch.object(build.mwo_sections, "non_rodata_symbols", return_value=set()),
              patch.object(build.mwo_sections, "defined_objects", return_value=[]),
              patch.object(build.mwo_sections, "text_symbol_offsets", return_value=set())):
            addr = build.rodata_address("own_fn", self.obj, asm, 0x565DA0, ".rodata.own_fn",
                                        {"D_00708000": 0x708000}, "f1")
            self.assertEqual(addr, 0x709980)

    def test_references_to_a_table_of_the_same_file_use_its_name(self):
        asm = """
.section .data.gTable, "aw"
.global gTable
.type gTable, @object
gTable:
    .word 1
.section .data.gUser, "aw"
.global gUser
.type gUser, @object
gUser:
    .word .data.gTable
.section .text.own_fn, "ax"
.global own_fn
.type own_fn, @function
own_fn:
    lui $2, %hi(.data.gTable)
    lw $2, %lo(.data.gTable)($2)
    jr $31
    nop
"""
        with TemporaryDirectory() as tmp:
            src, obj = Path(tmp) / "a.s", Path(tmp) / "a.o"
            src.write_text(asm)
            build.run_as(src, obj)
            self.assertEqual(mwo_sections.relocation_symbols(obj, ".text.own_fn"), {".data.gTable"})
            mwo_sections.name_table_references(obj)
            self.assertEqual(mwo_sections.relocation_symbols(obj, ".text.own_fn"), {"gTable"})
            self.assertEqual(mwo_sections.relocation_symbols(obj, ".data.gUser"), {"gTable"})

    def test_undefine_sends_a_table_and_its_references_elsewhere(self):
        asm = """
.section .data.gTable, "aw"
.global gTable
.type gTable, @object
gTable:
    .word 1
    .word 2
.section .text.own_fn, "ax"
.global own_fn
.type own_fn, @function
own_fn:
    lui $2, %hi(gTable)
    lw $2, %lo(gTable)($2)
    jr $31
    nop
"""
        with TemporaryDirectory() as tmp:
            src, obj = Path(tmp) / "a.s", Path(tmp) / "a.o"
            src.write_text(asm)
            build.run_as(src, obj)
            mwo_sections.name_table_references(obj)
            mwo_sections.undefine(obj, "gTable")
            self.assertIn("gTable", mwo_sections.undefined_symbols(obj))
            self.assertEqual(mwo_sections.relocation_symbols(obj, ".text.own_fn"), {"gTable"})

if __name__ == "__main__":
    unittest.main()
