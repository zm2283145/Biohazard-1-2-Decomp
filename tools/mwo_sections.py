from pathlib import Path
#!/usr/bin/env python3
"""Rename the per-function sections of a Metrowerks PS2 object so GNU ld can place
functions individually: `.text` -> `.text.<func>` (and `.rel.text` -> `.rel.text.<func>`), and a
function's jump tables `.rodata` -> `.rodata.<func>`.

MW already emits one `.text` section per function; it just names them all `.text`.
The new names go into a copy of .shstrtab appended to the file; no contents move.
Also turns MW's processor-specific symbol binding 13 (out-of-line inline copies)
into STB_WEAK so GNU ld accepts it.

Adapted from dmc3-decomp's tools/mwo_sections.py (CC0).

    python -I tools/mwo_sections.py in.o out.o
"""
import struct
import sys

SHT_SYMTAB, SHT_REL, STT_OBJECT, STT_FUNC = 2, 9, 1, 2
DATA_KINDS = (".rodata", ".data", ".sdata", ".bss", ".sbss")
REL_DATA_KINDS = (".rel.text", ".rel.rodata", ".rel.data", ".rel.sdata")


def rename(src, dst):
    d = bytearray(Path(src).read_bytes())
    assert d[:4] == b"\x7fELF" and d[4] == 1 and d[5] == 1, "ELF32 LE only"
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    stro, strsz = shdrs[e_shstrndx][4], shdrs[e_shstrndx][5]
    names = bytes(d[stro:stro + strsz])

    def name(off):
        return names[off:names.index(b"\0", off)].decode()

    owner = {}
    data_owner = {}
    for s in shdrs:
        if s[1] == SHT_SYMTAB:
            symstr = shdrs[s[6]]
            for k in range(s[5] // 16):
                st_name, st_value, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                if st_value == 0 and 0 < st_shndx < e_shnum:
                    o = symstr[4] + st_name
                    sym = bytes(d[o:d.index(b"\0", o)]).decode()
                    if st_info & 0xF == STT_FUNC:
                        owner[st_shndx] = sym
                    elif (st_info & 0xF == STT_OBJECT and st_info >> 4 != 0
                          and not sym.startswith(("@", ".")) and name(shdrs[st_shndx][0]) in DATA_KINDS):
                        data_owner[st_shndx] = sym
                off = s[4] + k * 16 + 12
                if d[off] >> 4 == 13:
                    d[off] = (2 << 4) | (d[off] & 0xF)

    # a function's .rodata/.data comes right before its .text, and an initialized global pointer
    # array's string literals (.rodata) come right before its .data or .sdata section
    for i, s in enumerate(shdrs):
        n = name(s[0])
        if n in (".rodata", ".data") and i not in data_owner:
            j = i + 1
            while j < e_shnum and name(shdrs[j][0]) in (".rodata", ".rel.rodata", ".rel.data") and j not in data_owner:
                j += 1
            if j < e_shnum and j in data_owner:
                owner[i] = data_owner[j]
            elif j < e_shnum and name(shdrs[j][0]) == ".text" and j in owner:
                owner[i] = owner[j]
    owner.update(data_owner)
    new = bytearray(names)
    for i, s in enumerate(shdrs):
        n = name(s[0])
        target = i if n in (".text", *DATA_KINDS) else \
            (s[7] if n in REL_DATA_KINDS and s[1] == SHT_REL else None)
        if target is not None and target in owner:
            s[0] = len(new)
            new += f"{n}.{owner[target]}".encode() + b"\0"
    shdrs[e_shstrndx][4], shdrs[e_shstrndx][5] = len(d), len(new)
    d += new
    for i, s in enumerate(shdrs):
        struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
    Path(dst).write_bytes(d)


def undefined_symbols(path):
    """Names of the symbols an ELF32 LE object uses but doesn't define."""
    d = Path(path).read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, _ = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    out = set()
    for s in sh:
        if s[1] == SHT_SYMTAB:
            so = sh[s[6]][4]
            for k in range(s[5] // 16):
                st_name, _, _, _, _, st_shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                if st_shndx == 0 and st_name:
                    out.add(d[so + st_name:d.index(b"\0", so + st_name)].decode())
    return out


_ELF_META_CACHE = {}


def _elf_meta(path):
    """Cached (sections_list, alignments_dict, defined_objs_by_sec) keyed by (path, mtime_ns, size)."""
    p = Path(path)
    st = p.stat()
    key = (str(p), st.st_mtime_ns, st.st_size)
    cached = _ELF_META_CACHE.get(key)
    if cached is not None:
        return cached
    d = p.read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    so = sh[e_shstrndx][4]
    sec_names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in sh]
    secs = [(nm, s[5]) for nm, s in zip(sec_names, sh)]
    aligns = {}
    for nm, s in zip(sec_names, sh):
        aligns[nm] = max(aligns.get(nm, 1), s[8] or 1)
    defs = {}
    for s in sh:
        if s[1] == SHT_SYMTAB:
            sym_so = sh[s[6]][4]
            for k in range(s[5] // 16):
                st_name, st_val, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                if 0 < st_shndx < e_shnum and (st_info & 0xF) == STT_OBJECT and (st_info >> 4) != 0 and st_name:
                    nm = d[sym_so + st_name:d.index(b"\0", sym_so + st_name)].decode()
                    defs.setdefault(sec_names[st_shndx], []).append((st_val, nm))
    for lst in defs.values():
        lst.sort()
    res = (secs, aligns, defs)
    _ELF_META_CACHE[key] = res
    return res


def sections(path):
    """[(name, size)] of an ELF32 LE object."""
    return list(_elf_meta(path)[0])


if __name__ == "__main__":
    rename(sys.argv[1], sys.argv[2])


def rename_to_symbols(path):
    """In a GNU object built with -ffunction-sections, rename each `.text.<C name>` (and its `.rel.text.<C name>`) to
    `.text.<symbol>` after the function symbol at its start. GCC names the section after the C name, so a function
    given another symbol name with `__asm__("name")` would otherwise be placed by the wrong name. Returns the count."""
    d = bytearray(Path(path).read_bytes())
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    names = bytes(d[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def name(off):
        return names[off:names.index(b"\0", off)].decode()

    owner = {}
    for s in shdrs:
        if s[1] == SHT_SYMTAB:
            symstr = shdrs[s[6]]
            for k in range(s[5] // 16):
                st_name, st_value, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                if st_info & 0xF == STT_FUNC and st_info >> 4 != 0 and st_value == 0 and 0 < st_shndx < e_shnum:
                    o = symstr[4] + st_name
                    owner[st_shndx] = bytes(d[o:d.index(b"\0", o)]).decode()
    new, renamed = bytearray(names), 0
    for i, s in enumerate(shdrs):
        n = name(s[0])
        target = i if n.startswith(".text.") else (s[7] if n.startswith(".rel.text.") and s[1] == SHT_REL else None)
        if target is None or target not in owner:
            continue
        base = ".text." if n.startswith(".text.") else ".rel.text."
        if n != base + owner[target]:
            s[0] = len(new)
            new += f"{base}{owner[target]}".encode() + b"\0"
            renamed += 1
    if renamed:
        shdrs[e_shstrndx][4], shdrs[e_shstrndx][5] = len(d), len(new)
        d += new
        for i, s in enumerate(shdrs):
            struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
        Path(path).write_bytes(d)
    return renamed


LIT_SECTIONS = (".lit4", ".lit8")


def literal_section(symbol):
    """The section name `name_literals` gives the constant a Metrowerks object calls `@7`."""
    return ".lit." + "L" + symbol.lstrip("@")


def name_literals(path):
    """Metrowerks emits each float or double constant as its own `.lit4` / `.lit8` section, named only by a local
    symbol `@<n>` in that section. Rename each to `.lit.L<n>` so the linker can place one by name. A no-op once done.
    Returns the number renamed."""
    d = bytearray(Path(path).read_bytes())
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    names = bytes(d[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def name(off):
        return names[off:names.index(b"\0", off)].decode()

    owner = {}
    for s in shdrs:
        if s[1] == SHT_SYMTAB:
            symstr = shdrs[s[6]]
            for k in range(s[5] // 16):
                st_name, st_value, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                if st_value == 0 and 0 < st_shndx < e_shnum and name(shdrs[st_shndx][0]) in LIT_SECTIONS:
                    o = symstr[4] + st_name
                    sym = bytes(d[o:d.index(b"\0", o)]).decode()
                    if sym.startswith("@"):
                        owner[st_shndx] = sym
    for i, s in enumerate(shdrs):
        if name(s[0]) in LIT_SECTIONS and i not in owner:
            raise SystemExit(f"{path}: a {name(s[0])} section has no @<n> symbol")
    new = bytearray(names)
    for i, sym in owner.items():
        shdrs[i][0] = len(new)
        new += literal_section(sym).encode() + b"\0"
    if owner:
        shdrs[e_shstrndx][4], shdrs[e_shstrndx][5] = len(d), len(new)
        d += new
        for i, s in enumerate(shdrs):
            struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
        Path(path).write_bytes(d)
    return len(owner)


def section_bytes(path, wanted):
    """The contents of the section called `wanted` in an ELF32 LE object."""
    d = Path(path).read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    so = sh[e_shstrndx][4]
    for s in sh:
        if d[so + s[0]:d.index(b"\0", so + s[0])].decode() == wanted:
            return d[s[4]:s[4] + s[5]]
    raise KeyError(wanted)


def rodata_offsets(path):
    """{function: lowest offset into the object's read-only data it loads from} for a GNU object whose functions have
    their own `.text.<function>` sections: the low-half relocations against `.rodata` (or what `name_gnu_rodata`
    renamed it to), read with the addend each instruction holds."""
    d = Path(path).read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    so = sh[e_shstrndx][4]
    names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in sh]
    out = {}
    for i, s in enumerate(sh):
        if s[1] != SHT_REL or not names[i].startswith(".rel.text."):
            continue
        func, text, sym = names[i][len(".rel.text."):], sh[s[7]], sh[s[6]]
        for k in range(s[5] // 8):
            r_offset, r_info = struct.unpack_from("<II", d, s[4] + k * 8)
            if r_info & 0xFF != 6:   # R_MIPS_LO16
                continue
            _, st_value, _, _, _, st_shndx = struct.unpack_from("<IIIBBH", d, sym[4] + (r_info >> 8) * 16)
            if st_shndx >= e_shnum or not names[st_shndx].startswith(".rodata"):
                continue
            imm = struct.unpack_from("<I", d, text[4] + r_offset)[0] & 0xFFFF
            at = st_value + (imm - 0x10000 if imm & 0x8000 else imm)
            out[func] = min(out.get(func, at), at)
    return out


def number_rodata(path):
    """Give duplicate `.rodata.<func>` sections in an ELF32 LE object distinct `.1`, `.2`, ... suffixes so a
    `SUBALIGN(1)` linker script can pin each table at its own aligned address. Idempotent."""
    d = bytearray(Path(path).read_bytes())
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    names = bytes(d[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def name(off):
        return names[off:names.index(b"\0", off)].decode()

    counts = {}
    renames = {}
    for i, s in enumerate(shdrs):
        n = name(s[0])
        if n.startswith(".rodata.") and "." not in n[8:]:
            idx = counts.get(n, 0)
            counts[n] = idx + 1
            if idx:
                renames[i] = f"{n}.{idx}"
    if not renames:
        return 0
    new = bytearray(names)
    for i, s in enumerate(shdrs):
        n = name(s[0])
        if i in renames:
            s[0] = len(new)
            new += renames[i].encode() + b"\0"
        elif s[1] == SHT_REL and n.startswith(".rel.rodata.") and s[7] in renames:
            s[0] = len(new)
            new += (".rel" + renames[s[7]]).encode() + b"\0"
    shdrs[e_shstrndx][4], shdrs[e_shstrndx][5] = len(d), len(new)
    d += new
    for i, s in enumerate(shdrs):
        struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
    Path(path).write_bytes(d)
    return len(renames)


def section_alignments(path):
    """{name: sh_addralign} for an existing ELF32 LE object, or {} when mocked in unit tests."""
    p = Path(path)
    if not p.is_file():
        return {}
    return dict(_elf_meta(p)[1])


# The games' own link script raised objects to 8 bytes (`ALIGNALL(8)` in the Metrowerks linker's language): read-only
# data everywhere, and all data in the overlays. The compiler asks for only 4 when an object has 4 bytes or fewer, or
# holds nothing wider than a short, yet none of the 12,000 or so read-only objects in the two games is at another
# address than a multiple of 8. mwldps2 with that line gives the same layout. The main program's .sdata does not follow
# it: small variables there are packed 4 bytes apart.
GAME_ALIGN = 8
# In every overlay the read-only section, after the data, starts on a multiple of 128.
READ_ONLY_START = 128


def linked_alignment(path, section, overlay=False):
    """The alignment the games' linker gave `section` of a compiled object."""
    align = section_alignments(path).get(section, 1)
    is_mwcc = Path(path).is_file() and b"MW MIPS C Compiler" in Path(path).read_bytes()
    raised = (".rodata", ".data", ".sdata") if overlay else (".rodata",)
    if section.startswith(raised) and is_mwcc:
        align = max(align, GAME_ALIGN)
    elif section.startswith(".sdata") and is_mwcc:
        align = max(align, 4)
    return align


def has_relocations(path, wanted):
    """Whether ELF32 LE object `path` has a non-empty `.rel<wanted>` section."""
    return any(n == ".rel" + wanted and sz > 0 for n, sz in sections(path))


def undefined_symbols(path):
    """The names an object takes from others."""
    d = Path(path).read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum = struct.unpack_from("<HH", d, 0x2E)
    shdrs = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    out = set()
    for sh in shdrs:
        if sh[1] == 2:      # SHT_SYMTAB
            strings = shdrs[sh[6]][4]
            for k in range(1, sh[5] // 16):
                st_name, _, _, _, _, st_shndx = struct.unpack_from("<IIIBBH", d, sh[4] + k * 16)
                if st_name and not st_shndx:
                    out.add(d[strings + st_name:d.index(b"\0", strings + st_name)].decode())
    return out


def relocation_symbols(path, wanted):
    """Symbol names referenced by `.rel<wanted>` in ELF32 LE object `path`."""
    d = Path(path).read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    so = sh[e_shstrndx][4]
    sec_names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in sh]
    if ".rel" + wanted not in sec_names:
        return set()
    rel_sh = sh[sec_names.index(".rel" + wanted)]
    sym_sh = sh[rel_sh[6]]
    str_so = sh[sym_sh[6]][4]
    out = set()
    for k in range(rel_sh[5] // 8):
        _, r_info = struct.unpack_from("<II", d, rel_sh[4] + k * 8)
        st_name, _, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, sym_sh[4] + (r_info >> 8) * 16)
        if st_name:
            out.add(d[str_so + st_name:d.index(b"\0", str_so + st_name)].decode())
        elif (st_info & 0xF) == 3 and 0 < st_shndx < e_shnum:
            out.add(sec_names[st_shndx])
    return out


def splice_data_elf(base_obj, section_name, tables, out_obj, sub_vram, vram, abs_syms, exact=(), pads=None, end_align=0,
                    overlay=False, named=None):
    """Carve live C intervals `tables` = [(c_obj, c_sec, addr, size), ...] out of `section_name` in `base_obj`,
    writing remaining assembly byte ranges and their R_MIPS_32 relocations to `out_obj`.

    With a `pads` list, a gap between two C objects is left out when it is what the linker makes by itself: zeros
    that end exactly where the next object's alignment (`linked_alignment`) puts it, with no symbol or relocation inside.
    `end_align` does the same for the zeros that round up the end of the program. Each is added to `pads` as
    (address, size, alignment), and the caller's link script has to align there. `overlay` goes to `linked_alignment`;
    a label counts as a symbol when it is in `named` or a pointer in the data goes to it (every label without `named`)."""
    from bisect import bisect_right

    d = Path(base_obj).read_bytes()
    assert d[:4] == b"\x7fELF" and d[4] == 1 and d[5] == 1, "ELF32 LE only"
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    so = shdrs[e_shstrndx][4]
    names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in shdrs]
    if section_name not in names:
        raise SystemExit(f"{base_obj}: missing section {section_name}")
    data_idx = names.index(section_name)
    data_sh = shdrs[data_idx]
    raw = d[data_sh[4]:data_sh[4] + data_sh[5]]
    total = len(raw)

    cuts = []
    live_pieces = []
    for idx, (c_obj, c_sec, addr, size) in enumerate(tables):
        start = addr - sub_vram
        end = start + size
        if start < 0 or end > total or size <= 0 or (cuts and start < cuts[-1][1]):
            raise SystemExit(f"{base_obj}: invalid or overlapping data slice {c_sec} at {addr:#x}")
        if idx > 0:
            prev_obj, prev_sec, prev_addr, prev_size = tables[idx - 1]
            prev_end = prev_addr + prev_size - sub_vram
            if prev_obj == c_obj and prev_sec.split(".")[:3] == c_sec.split(".")[:3] and (c_obj, c_sec) not in exact:
                if any(raw[prev_end:start]):
                    raise SystemExit(f"{base_obj}: nonzero alignment after {prev_sec} at {prev_addr:#x}")
                if prev_sec == c_sec:
                    cuts[-1] = (cuts[-1][0], end)
                    continue
        cuts.append((start, end))
        live_pieces.append((c_obj, c_sec, addr - vram))

    gaps = []
    cursor = 0
    for start, end in cuts:
        if cursor < start:
            gaps.append((cursor, start))
        cursor = end
    if cursor < total:
        gaps.append((cursor, total))

    rels = []
    rel_name = ".rel" + section_name
    if rel_name in names:
        rel_sh = shdrs[names.index(rel_name)]
        for k in range(rel_sh[5] // 8):
            rels.append(struct.unpack_from("<II", d, rel_sh[4] + k * 8))

    if pads is not None:
        used = [r_off for r_off, _ in rels]
        pointed = {r_info >> 8 for _, r_info in rels}
        str_off = shdrs[names.index(".strtab")][4]

        def symbol_name(at):
            return d[str_off + at:d.index(b"\0", str_off + at)].decode().removesuffix(".NON_MATCHING")

        sym_sh = shdrs[names.index(".symtab")]
        for k in range(1, sym_sh[5] // 16):
            st_name, st_val, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, sym_sh[4] + k * 16)
            if (st_shndx == data_idx and st_info >> 4
                    and (named is None or k in pointed or symbol_name(st_name) in named)):
                used.append(st_val)
        used.sort()
        follows = {start: linked_alignment(c_obj, c_sec, overlay)
                   for (c_obj, c_sec, _), (start, _) in zip(live_pieces, cuts)}
        after = {end for _, end in cuts}
        # where C data is followed by read-only C data: the start of an overlay's read-only section, if anything is
        starts = {b[0] for (_, sec, _), (_, next_sec, _), b in zip(live_pieces, live_pieces[1:], cuts[1:])
                  if overlay and not sec.startswith(".rodata") and next_sec.startswith(".rodata")}
        kept = []
        for start, end in gaps:
            align = follows.get(end, end_align if end == total else 0)
            if align > 1 and (sub_vram + end) % align:
                align = (sub_vram + end) & -(sub_vram + end)
            if end in starts and end - start == -(sub_vram + start) % READ_ONLY_START:
                align = READ_ONLY_START
            at = bisect_right(used, start - 1)
            if (start in after and align > 1 and end - start == -(sub_vram + start) % align and not any(raw[start:end])
                    and not (at < len(used) and used[at] < end)):
                pads.append((sub_vram + start, end - start, align))
            else:
                kept.append((start, end))
        gaps = kept

    gap_starts = [g[0] for g in gaps]
    cut_starts = [c[0] for c in cuts]
    gap_rels = [[] for _ in gaps]
    for r_off, r_info in rels:
        if (r_info & 0xFF) != 2:
            raise SystemExit(f"{base_obj}: unsupported data relocation type {r_info & 0xFF} at {sub_vram + r_off:#x}")
        gi = bisect_right(gap_starts, r_off) - 1
        if gi >= 0 and gaps[gi][0] <= r_off and r_off + 4 <= gaps[gi][1]:
            gap_rels[gi].append((r_off - gaps[gi][0], r_info))
            continue
        ci = bisect_right(cut_starts, r_off) - 1
        if ci >= 0 and cuts[ci][0] <= r_off and r_off + 4 <= cuts[ci][1]:
            continue
        raise SystemExit(f"{base_obj}: relocation at {sub_vram + r_off:#x} crosses a C data boundary")

    sym_idx = names.index(".symtab")
    str_idx = names.index(".strtab")
    sym_sh = shdrs[sym_idx]
    str_sh = shdrs[str_idx]
    symtab = bytearray(d[sym_sh[4]:sym_sh[4] + sym_sh[5]])
    strtab = d[str_sh[4]:str_sh[4] + str_sh[5]]

    # Build new ELF32 LE object: null, preserved MIPS metadata sections, gap sections (+ rels), symtab, strtab, shstrtab.
    out = bytearray(d[:52])
    new_shdrs = [[0] * 10]
    shstr = bytearray(b"\0")
    old_to_new = {}

    def add_name(nm):
        off = len(shstr)
        shstr.extend(nm.encode() + b"\0")
        return off

    def pad4():
        if len(out) % 4:
            out.extend(b"\0" * (4 - len(out) % 4))

    for old_i, (s, nm) in enumerate(zip(shdrs, names)):
        if nm in (".reginfo", ".MIPS.abiflags", ".gnu.attributes"):
            pad4()
            foff = len(out)
            out.extend(d[s[4]:s[4] + s[5]])
            old_to_new[old_i] = len(new_shdrs)
            new_shdrs.append([add_name(nm), s[1], s[2], 0, foff, s[5], 0, 0, s[8] or 4, s[9]])

    gap_shndx = []
    rel_Fixups = []
    pieces = list(live_pieces)
    for gi, (g_start, g_end) in enumerate(gaps):
        g_name = f".gap_{sub_vram + g_start:x}"
        foff = len(out)
        out.extend(raw[g_start:g_end])
        g_sh = len(new_shdrs)
        gap_shndx.append(g_sh)
        new_shdrs.append([add_name(g_name), 1, data_sh[2], 0, foff, g_end - g_start, 0, 0, 1, 0])
        pieces.append((Path(out_obj), g_name, (sub_vram - vram) + g_start))
        if gap_rels[gi]:
            pad4()
            r_foff = len(out)
            for ro, ri in gap_rels[gi]:
                out.extend(struct.pack("<II", ro, ri))
            rel_Fixups.append(len(new_shdrs))
            new_shdrs.append([add_name(".rel" + g_name), SHT_REL, 0, 0, r_foff, len(gap_rels[gi]) * 8, 0, g_sh, 4, 8])

    for k in range(1, len(symtab) // 16):
        st_name, st_val, st_sz, st_info, st_other, st_shndx = struct.unpack_from("<IIIBBH", symtab, k * 16)
        bind, stype = st_info >> 4, st_info & 0xF
        if st_shndx == data_idx:
            if bind == 0:
                st_info = 0
                st_shndx = 0
                st_val = 0
            else:
                gi = bisect_right(gap_starts, st_val) - 1
                if gi >= 0 and (gaps[gi][0] <= st_val < gaps[gi][1] or (st_val == total and gaps[gi][1] == total)):
                    st_shndx = gap_shndx[gi]
                    st_val = st_val - gaps[gi][0]
                else:
                    nm = strtab[st_name:strtab.index(b"\0", st_name)].decode()
                    abs_syms.append((nm, sub_vram + st_val))
                    st_shndx = 0
                    st_val = 0
                    st_sz = 0
        elif st_shndx in old_to_new:
            st_shndx = old_to_new[st_shndx]
        elif st_shndx < e_shnum and st_shndx != 0:
            st_shndx = 0
            st_val = 0
        struct.pack_into("<IIIBBH", symtab, k * 16, st_name, st_val, st_sz, st_info, st_other, st_shndx)

    pad4()
    sym_foff = len(out)
    out.extend(symtab)
    new_sym_idx = len(new_shdrs)
    new_shdrs.append([add_name(".symtab"), SHT_SYMTAB, 0, 0, sym_foff, len(symtab), 0, sym_sh[7], 4, 16])

    str_foff = len(out)
    out.extend(strtab)
    new_str_idx = len(new_shdrs)
    new_shdrs[new_sym_idx][6] = new_str_idx
    new_shdrs.append([add_name(".strtab"), 3, 0, 0, str_foff, len(strtab), 0, 0, 1, 0])

    for r_idx in rel_Fixups:
        new_shdrs[r_idx][6] = new_sym_idx

    shstr_name_off = add_name(".shstrtab")
    shstr_foff = len(out)
    out.extend(shstr)
    new_shstr_idx = len(new_shdrs)
    new_shdrs.append([shstr_name_off, 3, 0, 0, shstr_foff, len(shstr), 0, 0, 1, 0])

    pad4()
    new_shoff = len(out)
    for s in new_shdrs:
        out.extend(struct.pack("<10I", *s))
    struct.pack_into("<I", out, 0x20, new_shoff)
    struct.pack_into("<HHH", out, 0x2E, 40, len(new_shdrs), new_shstr_idx)
    Path(out_obj).parent.mkdir(parents=True, exist_ok=True)
    Path(out_obj).write_bytes(out)
    return sorted(pieces, key=lambda p: p[2])


def defined_objects(path, wanted):
    """Sorted [(st_value, name)] of global STT_OBJECT symbols defined in section `wanted`."""
    p = Path(path)
    if not p.is_file():
        return []
    return list(_elf_meta(p)[2].get(wanted, ()))


def non_rodata_symbols(path):
    """Names of all symbols defined in non-.rodata sections of `path`."""
    d = Path(path).read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    so = sh[e_shstrndx][4]
    sec_names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in sh]
    out = set()
    for s in sh:
        if s[1] == SHT_SYMTAB:
            sym_so = sh[s[6]][4]
            for k in range(s[5] // 16):
                st_name, _, _, _, _, st_shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                if 0 < st_shndx < e_shnum and st_name and not sec_names[st_shndx].startswith(".rodata"):
                    out.add(d[sym_so + st_name:d.index(b"\0", sym_so + st_name)].decode())
    return out


def _name_duplicate_sections(path, kind):
    d = bytearray(Path(path).read_bytes())
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    names = bytes(d[sh[e_shstrndx][4]:sh[e_shstrndx][4] + sh[e_shstrndx][5]])
    nm = [names[s[0]:names.index(b"\0", s[0])].decode() for s in sh]
    idxs = [i for i, n in enumerate(nm) if n == kind and sh[i][5] > 0]
    if len(idxs) < 2:
        return False
    first = {}
    for s in sh:
        if s[1] == SHT_SYMTAB:
            str_so = sh[s[6]][4]
            for k in range(s[5] // 16):
                st_name, st_val, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                if st_shndx in idxs and st_val == 0 and (st_info & 0xF) == STT_OBJECT and (st_info >> 4) != 0 and st_name:
                    first.setdefault(st_shndx, d[str_so + st_name:d.index(b"\0", str_so + st_name)].decode())
    if any(i not in first for i in idxs):
        return False
    new_names = bytearray(names)
    for i in idxs:
        sh[i][0] = len(new_names)
        new_names.extend(f"{kind}.{first[i]}".encode() + b"\0")
    if len(d) % 4:
        d.extend(b"\0" * (4 - len(d) % 4))
    sh[e_shstrndx][4], sh[e_shstrndx][5] = len(d), len(new_names)
    d.extend(new_names)
    for i, s in enumerate(sh):
        struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
    Path(path).write_bytes(d)
    return True


def rename_gnu_data(path, kind, aligned=None):
    """Rename GNU section `kind` (.data, .sdata, or unreferenced .rodata) to `<kind>.<first_symbol>`,
    or split a pure-data GNU object with multiple global STT_OBJECT symbols into per-symbol sections. The object
    has one alignment for all of them, so a piece gets 8 (4 when small) unless `aligned` = {symbol: alignment} has
    what the C asks for; the compiler's own placement has to agree."""
    if _name_duplicate_sections(path, kind):
        return True
    objs = defined_objects(path, kind)
    if objs and objs[0][0] == 0:
        first = objs[0][1]
    elif kind == ".rodata":
        owners = [nm.split(".", 2)[2] for nm, sz in sections(path)
                  if sz and nm.startswith((".data.", ".sdata.")) and ".rodata" in relocation_symbols(path, nm)]
        if len(owners) != 1:
            return None
        first = owners[0]
    else:
        return None
    d = bytearray(Path(path).read_bytes())
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    names = bytes(d[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def name(off):
        return names[off:names.index(b"\0", off)].decode()

    sec_names = [name(s[0]) for s in shdrs]
    if len(objs) > 1 and not any(n.startswith(".text") and s[5] > 0 for s, n in zip(shdrs, sec_names)) and kind in sec_names and ".symtab" in sec_names:
        from bisect import bisect_right
        target_idx = sec_names.index(kind)
        data_sh = list(shdrs[target_idx])
        sym_idx = sec_names.index(".symtab")
        sym_sh = shdrs[sym_idx]
        str_so = shdrs[sym_sh[6]][4]
        sec_sym = None
        sym_entries = []
        for k in range(sym_sh[5] // 16):
            st_name, st_val, st_sz, st_info, st_other, st_shndx = struct.unpack_from("<IIIBBH", d, sym_sh[4] + k * 16)
            if st_shndx == target_idx:
                if (st_info & 0xF) == 3 and st_val == 0:
                    sec_sym = k
                elif (st_info & 0xF) == STT_OBJECT and (st_info >> 4) != 0 and st_name:
                    nm = d[str_so + st_name:d.index(b"\0", str_so + st_name)].decode()
                    sym_entries.append((st_val, st_sz, nm, k, st_name, st_info, st_other))
        sym_entries.sort(key=lambda x: (x[0], x[3]))
        # Deduplicate aliases at identical st_value (only split on distinct offsets)
        distinct = []
        for entry in sym_entries:
            if not distinct or entry[0] != distinct[-1][0]:
                distinct.append(entry)
        if len(distinct) > 1:
            starts = [e[0] for e in distinct]
            bounds = []
            for idx_e, e in enumerate(distinct):
                nxt_start = distinct[idx_e + 1][0] if idx_e + 1 < len(distinct) else data_sh[5]
                sz = e[1] if 0 < e[1] <= nxt_start - e[0] else (nxt_start - e[0])
                bounds.append((e[0], sz, e[2], e[3]))

            # Rewrite any section-symbol R_MIPS_32 relocations (across all .rel* sections) targeting `target_idx`
            if sec_sym is not None:
                for i, s in enumerate(shdrs):
                    if s[1] == SHT_REL and 0 < s[7] < len(shdrs):
                        t_sh = shdrs[s[7]]
                        for rk in range(s[5] // 8):
                            r_off, r_info = struct.unpack_from("<II", d, s[4] + rk * 8)
                            if (r_info >> 8) == sec_sym and (r_info & 0xFF) == 2:
                                add = struct.unpack_from("<I", d, t_sh[4] + r_off)[0]
                                bi = bisect_right(starts, add) - 1
                                if bi >= 0 and bounds[bi][0] <= add < bounds[bi][0] + bounds[bi][1]:
                                    struct.pack_into("<I", d, t_sh[4] + r_off, add - bounds[bi][0])
                                    struct.pack_into("<II", d, s[4] + rk * 8, r_off, (bounds[bi][3] << 8) | 2)

            rel_name = ".rel" + kind
            orig_rels = []
            rel_idx = sec_names.index(rel_name) if rel_name in sec_names else None
            if rel_idx is not None:
                r_sh = shdrs[rel_idx]
                orig_rels = [struct.unpack_from("<II", d, r_sh[4] + rk * 8) for rk in range(r_sh[5] // 8)]
                shdrs[rel_idx] = [0] * 10

            new_names = bytearray(names)
            def add_nm(s_nm):
                o = len(new_names)
                new_names.extend(s_nm.encode() + b"\0")
                return o

            sec_for_start = {}
            rel_used_slot = False
            for idx_b, (b_start, b_sz, b_nm, _) in enumerate(bounds):
                align = 8 if (b_start % 8 == 0 and b_sz >= 8) else 4
                if (asked := (aligned or {}).get(b_nm, 0)) > align:
                    if b_start % asked or data_sh[8] < asked:
                        raise SystemExit(f"{path}: {b_nm} is not aligned to {asked} in the compiled object")
                    align = asked
                sh_entry = [add_nm(f"{kind}.{b_nm}"), data_sh[1], data_sh[2], 0, data_sh[4] + b_start, b_sz, 0, 0, align, 0]
                if idx_b == 0:
                    shdrs[target_idx] = sh_entry
                    s_idx = target_idx
                else:
                    s_idx = len(shdrs)
                    shdrs.append(sh_entry)
                sec_for_start[b_start] = s_idx

                sub_rels = [(ro - b_start, ri) for ro, ri in orig_rels if b_start <= ro < b_start + b_sz]
                if sub_rels:
                    if len(d) % 4:
                        d.extend(b"\0" * (4 - len(d) % 4))
                    r_foff = len(d)
                    for ro, ri in sub_rels:
                        d.extend(struct.pack("<II", ro, ri))
                    r_entry = [add_nm(f".rel{kind}.{b_nm}"), SHT_REL, 0, 0, r_foff, len(sub_rels) * 8, sym_idx, s_idx, 4, 8]
                    if rel_idx is not None and not rel_used_slot:
                        shdrs[rel_idx] = r_entry
                        rel_used_slot = True
                    else:
                        shdrs.append(r_entry)

            # Update all symbols in target_idx (including aliases) to their split section
            for st_val, st_sz, _, k, st_name, st_info, st_other in sym_entries:
                bi = bisect_right(starts, st_val) - 1
                b_start, _, _, _ = bounds[max(0, bi)]
                struct.pack_into("<IIIBBH", d, sym_sh[4] + k * 16,
                                 st_name, st_val - b_start, st_sz, st_info, st_other, sec_for_start[b_start])
            if sec_sym is not None:
                struct.pack_into("<IIIBBH", d, sym_sh[4] + sec_sym * 16, 0, 0, 0, 0, 0, 0)

            shdrs[e_shstrndx][4], shdrs[e_shstrndx][5] = len(d), len(new_names)
            d.extend(new_names)
            if len(d) % 4:
                d.extend(b"\0" * (4 - len(d) % 4))
            new_shoff = len(d)
            for s in shdrs:
                d.extend(struct.pack("<10I", *s))
            struct.pack_into("<I", d, 0x20, new_shoff)
            struct.pack_into("<HHH", d, 0x2E, 40, len(shdrs), e_shstrndx)
            Path(path).write_bytes(d)
            return f"{kind}.{first}"

    if kind in (".data", ".sdata") and kind in sec_names and ".symtab" in sec_names:
        target_idx = sec_names.index(kind)
        sym_sh = shdrs[sec_names.index(".symtab")]
        str_so = shdrs[sym_sh[6]][4]
        sec_sym = obj_sym = None
        for k in range(sym_sh[5] // 16):
            st_name, st_val, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", d, sym_sh[4] + k * 16)
            if st_shndx == target_idx and st_val == 0:
                if (st_info & 0xF) == 3:
                    sec_sym = k
                elif (st_info & 0xF) == STT_OBJECT and (st_info >> 4) != 0:
                    if d[str_so + st_name:d.index(b"\0", str_so + st_name)].decode() == first:
                        obj_sym = k
        if sec_sym is not None and obj_sym is not None:
            for i, s in enumerate(shdrs):
                if s[1] == SHT_REL and sec_names[i].startswith(".rel.text."):
                    for k in range(s[5] // 8):
                        r_off, r_info = struct.unpack_from("<II", d, s[4] + k * 8)
                        if (r_info >> 8) == sec_sym:
                            struct.pack_into("<II", d, s[4] + k * 8, r_off, (obj_sym << 8) | (r_info & 0xFF))

    new = bytearray(names)
    for s in shdrs:
        n = name(s[0])
        if n in (kind, ".rel" + kind, ".rela" + kind):
            s[0] = len(new)
            new += f"{n}.{first}".encode() + b"\0"
    shdrs[e_shstrndx][4], shdrs[e_shstrndx][5] = len(d), len(new)
    d += new
    for i, s in enumerate(shdrs):
        struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
    Path(path).write_bytes(d)
    return f"{kind}.{first}"


def name_table_references(path):
    """Make every relocation that goes through the section symbol of a variable's own section (`.data.gTable`) go through
    the variable. GCC writes a reference to a table of the same file through its section, while mwcc and GCC's references
    to other files' tables use the name, which is what the regional link (region_objects.py) can place."""
    d = bytearray(Path(path).read_bytes())
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, shstrndx = struct.unpack_from("<HH", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
    symtab = next((s for s in sh if s[1] == 2), None)
    if symtab is None:
        return

    def text(table, at):
        return d[sh[table][4] + at:d.index(0, sh[table][4] + at)].decode()

    names = [text(shstrndx, s[0]) for s in sh]
    syms = [struct.unpack_from("<IIIBBH", d, symtab[4] + k * 16) for k in range(symtab[5] // 16)]
    variable = {s[5]: k for k, s in enumerate(syms) if 0 < s[5] < shnum and s[1] == 0 and s[3] >> 4
                and names[s[5]] in {f"{kind}.{text(symtab[6], s[0])}" for kind in (".data", ".sdata", ".rodata")}}
    changed = False
    for s in sh:
        if s[1] == SHT_REL:
            for at in range(s[4], s[4] + s[5], 8):
                info, = struct.unpack_from("<I", d, at + 4)
                sym = syms[info >> 8]
                if sym[3] & 0xF == 3 and sym[5] in variable:
                    struct.pack_into("<I", d, at + 4, variable[sym[5]] << 8 | info & 0xFF)
                    changed = True
    if changed:
        Path(path).write_bytes(d)


def undefine(path, name):
    """Make the variable `name` undefined in the object, so that the link takes it from elsewhere. Its references have
    to go through the name (name_table_references)."""
    d = bytearray(Path(path).read_bytes())
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, = struct.unpack_from("<H", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
    symtab = next(s for s in sh if s[1] == 2)
    strings = sh[symtab[6]][4]
    for at in range(symtab[4], symtab[4] + symtab[5], 16):
        st_name, value, _, info, _, shndx = struct.unpack_from("<IIIBBH", d, at)
        if shndx and value == 0 and info >> 4 and d[strings + st_name:d.index(0, strings + st_name)] == name.encode():
            struct.pack_into("<IIIBBH", d, at, st_name, 0, 0, info & 0xF0, 0, 0)
            Path(path).write_bytes(d)
            return


def data_rodata_offset(path, data_sec, ro_sec):
    """Byte offset in `data_sec` of the R_MIPS_32 relocation targeting `ro_sec`'s `@<n>` literal."""
    d = Path(path).read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    so = sh[e_shstrndx][4]
    sec_names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in sh]
    rel_name = ".rel" + data_sec
    if ro_sec not in sec_names or rel_name not in sec_names or ".symtab" not in sec_names:
        return None
    ro_idx = sec_names.index(ro_sec)
    data_sh = sh[sec_names.index(data_sec)]
    sym_sh = sh[sec_names.index(".symtab")]
    rel_sh = sh[sec_names.index(rel_name)]
    ro_syms = set()
    for k in range(sym_sh[5] // 16):
        _, st_val, _, _, _, st_shndx = struct.unpack_from("<IIIBBH", d, sym_sh[4] + k * 16)
        if st_shndx == ro_idx and st_val == 0:
            ro_syms.add(k)
    offsets = []
    for k in range(rel_sh[5] // 8):
        r_off, r_info = struct.unpack_from("<II", d, rel_sh[4] + k * 8)
        if (r_info & 0xFF) == 2 and (r_info >> 8) in ro_syms:
            if struct.unpack_from("<I", d, data_sh[4] + r_off)[0] == 0:
                offsets.append(r_off)
    return min(offsets) if offsets else None


def text_symbol_offsets(path, text_sec):
    """{(symbol, addend)} referenced by R_MIPS_HI16/R_MIPS_LO16 pairs in `.rel<text_sec>`."""
    p = Path(path)
    if not p.is_file():
        return set()
    d = p.read_bytes()
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    so = sh[e_shstrndx][4]
    sec_names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in sh]
    rel_name = ".rel" + text_sec
    if text_sec not in sec_names or rel_name not in sec_names or ".symtab" not in sec_names:
        return set()
    t_sh = sh[sec_names.index(text_sec)]
    r_sh = sh[sec_names.index(rel_name)]
    sym_sh = sh[sec_names.index(".symtab")]
    str_so = sh[sym_sh[6]][4]
    pending_hi = {}
    out = set()
    for k in range(r_sh[5] // 8):
        r_off, r_info = struct.unpack_from("<II", d, r_sh[4] + k * 8)
        rtype, sym_i = r_info & 0xFF, r_info >> 8
        if rtype not in (5, 6):
            continue
        st_name, _, _, _, _, _ = struct.unpack_from("<IIIBBH", d, sym_sh[4] + sym_i * 16)
        if not st_name:
            continue
        sym = d[str_so + st_name:d.index(b"\0", str_so + st_name)].decode()
        imm = struct.unpack_from("<I", d, t_sh[4] + r_off)[0] & 0xFFFF
        if rtype == 5:
            pending_hi.setdefault(sym, []).append(imm)
        else:
            s_lo = imm - 0x10000 if imm & 0x8000 else imm
            his = pending_hi.get(sym) or [0]
            for hi in his:
                add = ((hi << 16) + s_lo) & 0xFFFFFFFF
                if add & 0x80000000:
                    add -= 0x100000000
                out.add((sym, add))
            pending_hi[sym] = [his[-1]]
    return out
