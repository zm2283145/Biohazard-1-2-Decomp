"""Read retail executable code locally. Never write disc contents to a report."""
import hashlib
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSIONS = json.loads((ROOT / "config/bytematch.json").read_text())


def unpack(data):
    """File 1's US and PAL overlays use lz_decompress_halfwords from shared/main."""
    if data.startswith(b"MWo3"):
        return data
    if len(data) % 2 or data[2:6] != b"MWo3":
        raise ValueError("unrecognized overlay")
    words = (w for w, in struct.iter_unpack("<H", data))
    output = bytearray()
    for flags in words:
        for shift in reversed(range(16)):
            word = next(words)
            if not flags & (1 << shift):
                output.extend(word.to_bytes(2, "little"))
                continue
            count = word >> 11 or next(words)
            distance = (word & 2047) * 2
            if not count and not distance:
                return bytes(output)
            if distance > len(output) or not count or len(output) + 2 * count > 0x800000:
                raise ValueError("bad overlay run")
            if distance:
                # Copies may overlap with the destination.
                pattern = output[-distance:][:count * 2]
                output.extend((pattern * (1 + 2 * count // distance))[:2 * count])
            else:
                output.extend(bytes(2 * count))
    raise ValueError("missing overlay terminator")


def loaded_sections(version):
    """Read each executable's loaded text and initialized data bytes, excluding header, BSS and tail."""
    spec = VERSIONS[version]
    result = {}
    for path, digest in spec["files"].items():
        raw = (ROOT / "orig" / version / path).read_bytes()
        if hashlib.sha1(raw).hexdigest() != digest:
            raise ValueError(f"wrong disc or revision: {version}/{path}")
        if raw.startswith(b"\x7fELF"):
            phoff = struct.unpack_from("<I", raw, 28)[0]
            kind, offset, address, _, size = struct.unpack_from("<5I", raw, phoff)
            end = spec["main_end"]
            if kind != 1 or not offset < end < offset + size <= len(raw):
                raise ValueError(f"{version}: invalid load segment")
            name, text, data = "main", raw[offset:end], raw[end:offset + size]
        else:
            raw = unpack(raw)
            load, size, data_len = struct.unpack_from("<III", raw, 8)
            if len(raw) != 64 + size + data_len:
                raise ValueError(f"{path}: header disagrees with overlay length")
            address, text = load + 64, raw[64:64 + size]
            data = raw[64 + size:64 + size + data_len]
            name = raw[32:64].split(b"\0")[0].decode("ascii").lower().removesuffix(".bin")
        if not name or name in result or len(text) % 4:
            raise ValueError(f"{version}: invalid module {name!r}")
        result[name] = (address, text, data)
    return result


def sections(version):
    """Read each executable's loaded text and initialized data byte count."""
    return {name: (address, text, len(data)) for name, (address, text, data) in loaded_sections(version).items()}


def modules(version):
    return {name: (address, text) for name, (address, text, _) in sections(version).items()}


def split(address, code):
    """Provisional boundaries for discs without a splat configuration."""
    import rabbitizer
    import spimdisasm as sp

    sp.common.GlobalConfig.ENDIAN = sp.common.InputEndian.LITTLE
    sp.common.GlobalConfig.COMPILER = sp.common.Compiler.MWCCPS2
    context = sp.common.Context()
    context.changeGlobalSegmentRanges(0, len(code), address, address + len(code))
    section = sp.mips.sections.SectionText(context, 0, len(code), address, "text", code, 0, None)
    section.instrCat = rabbitizer.InstrCategory.R5900
    section.analyze()
    starts = sorted({0, len(code), *(s.vram - address for s in section.symbolList)})
    return [(address + a, code[a:b]) for a, b in zip(starts, starts[1:])]
