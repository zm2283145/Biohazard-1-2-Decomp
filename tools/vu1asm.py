#!/usr/bin/env python3
"""Assemble the VU1 microprograms in src/ (`.vu` files) for tools/build.py.

    python -I tools/vu1asm.py src/engine/models_and_animation/vu1/scroll.vu     # check it, print its size

VU1 runs two instructions at once, so a line holds a pair: `upper | lower`. Write NOP for an empty half.

    .program NAME           the symbol the game's C uses for the upload packet
    .reg name = vf01        a readable name for a register; it can be given again further down
    .const NAME = 0x3fd     a number: a VU1 data address, or a bit mask
    .mpg 0                  the code that follows is loaded at this VU1 program address
    label:                  a branch target
    [E] / [I]               before the upper half: end of the program / the lower half is a LOI number
    .vif base 12            another VIF command of the packet: nop, stcycl CL WL, offset N, base N
    .unpack 934 0x8000 1 2 0    one quadword (x y z w) that the packet puts at this VU1 data address
    ; ...                   a comment

The packet is one DMA `ret` tag with its VIF commands. Nothing here reads the disc: tools/build.py compares the
result with the original byte for byte. The instruction encoder comes from the vuasm.py of Zach's Syphon Filter: The
Omega Strain decompilation.
"""
import re
import struct
import sys
from pathlib import Path

LANES = "xyzw"
UPPER, LOWER = {}, {}
SLOTS = 2048                    # VU1 program memory, in pairs
MPG_PAIRS = 256                 # the most one MPG command loads


def define(table, names, start, operands, step=1):
    for i, name in enumerate(names.split()):
        table[name] = (start + i * step, operands.split())


def special(index):
    return 0x3C + (index & 3) + ((index >> 2) << 6)


for group, op_name in enumerate("ADD SUB MADD MSUB MAX MINI MUL".split()):
    for lane, letter in enumerate(LANES):
        define(UPPER, op_name + letter, group * 4 + lane, "fd fs ft" + letter)
for code, op_name in enumerate("MULq MAXi MULi MINIi ADDq MADDq ADDi MADDi SUBq MSUBq SUBi MSUBi".split(), 28):
    define(UPPER, op_name, code, "fd fs " + op_name[-1].upper())
define(UPPER, "ADD MADD MUL MAX SUB MSUB OPMSUB MINI", 40, "fd fs ft")
for group, op_name in enumerate("ADDA SUBA MADDA MSUBA".split()):
    for lane, letter in enumerate(LANES):
        define(UPPER, op_name + letter, special(4 * group + lane), "ACC fs ft" + letter)
for code, op_name in enumerate("ITOF0 ITOF4 ITOF12 ITOF15 FTOI0 FTOI4 FTOI12 FTOI15".split(), 16):
    define(UPPER, op_name, special(code), "ft fs")
for lane, letter in enumerate(LANES):
    define(UPPER, "MULA" + letter, special(24 + lane), "ACC fs ft" + letter)
for code, op_name in enumerate("MULAq ABS MULAi CLIPw ADDAq MADDAq ADDAi MADDAi SUBAq MSUBAq SUBAi MSUBAi ADDA MADDA MULA "
                               "- SUBA MSUBA OPMULA NOP".split(), 28):
    if op_name != "-":
        fields = {"ABS": "ft fs", "CLIPw": "fs ft", "NOP": ""}.get(op_name)
        if fields is None:
            fields = "ACC fs " + (op_name[-1].upper() if op_name[-1] in "qi" else "ft")
        define(UPPER, op_name, special(code), fields)

for code, op_name, fields in [
        (0, "LQ", "ft off(is)"), (1, "SQ", "fs off(it)"), (4, "ILW", "it off(is)"), (5, "ISW", "it off(is)"),
        (8, "IADDIU", "it is u15"), (9, "ISUBIU", "it is u15"), (16, "FCEQ FCSET FCAND FCOR", "vi01 u24"),
        (20, "FSEQ", "it u12"), (21, "FSSET", "u12"), (22, "FSAND FSOR", "it u12"), (24, "FMEQ", "it is"),
        (26, "FMAND FMOR", "it is"), (28, "FCGET", "it"), (32, "B", "target"), (33, "BAL", "it target"),
        (36, "JR", "is"), (37, "JALR", "it is"), (40, "IBEQ IBNE", "it is target"),
        (44, "IBLTZ IBGTZ IBLEZ IBGEZ", "is target")]:
    define(LOWER, op_name, code << 25, fields, 1 << 25)
for code, op_name, fields in [
        (0x30, "IADD ISUB", "id is it"), (0x32, "IADDI", "it is s5"), (0x34, "IAND IOR", "id is it"), (0x33C, "NOP", ""),
        (0x33C, "MOVE MR32", "ft fs"), (0x37C, "LQI", "ft (is++)"), (0x37D, "SQI", "fs (it++)"),
        (0x37E, "LQD", "ft (--is)"), (0x37F, "SQD", "fs (--it)"), (0x3BC, "DIV", "Q fs.l ft.l"), (0x3BD, "SQRT", "Q ft.l"),
        (0x3BE, "RSQRT", "Q fs.l ft.l"), (0x3BF, "WAITQ", ""), (0x3FC, "MTIR", "it fs.l"), (0x3FD, "MFIR", "ft is"),
        (0x3FE, "ILWR ISWR", "it (is)"), (0x43C, "RNEXT RGET", "ft R"), (0x43E, "RINIT RXOR", "R fs.l"),
        (0x67C, "MFP", "ft P"), (0x6BC, "XTOP XITOP", "it"), (0x6FC, "XGKICK", "is"),
        (0x73C, "ESADD ERSADD ELENG ERLENG", "P fs"), (0x77C, "EATANxy EATANxz ESUM", "P fs"),
        (0x7BC, "ESQRT ERSQRT ERCPR", "P fs.l"), (0x7BF, "WAITP", ""), (0x7FC, "ESIN EATAN EEXP", "P fs.l")]:
    define(LOWER, op_name, 0x80000000 | code, fields)

MASKED_LOWER = set("LQ SQ ILW ISW MOVE MR32 LQI SQI LQD SQD MFIR ILWR ISWR RNEXT RGET MFP ELENG ERLENG".split())
VIF = {"nop": (0x00, 0), "stcycl": (0x01, 2), "offset": (0x02, 1), "base": (0x03, 1)}
UNPACK_V4_32 = 0x6C << 24       # quadwords of four words; bits 16-23 hold how many


class Source:
    """One .vu file: its names, its labels and the packet it assembles to."""

    def __init__(self, text):
        self.regs, self.consts, self.labels, self.name = {}, {}, {}, None
        self.lines = list(self.clean(text))
        self.find_labels()

    @staticmethod
    def clean(text):
        text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m[0].count("\n"), text, flags=re.S)
        for number, raw in enumerate(text.splitlines(), 1):
            if line := raw.partition(";")[0].strip():
                yield number, line

    def find_labels(self):
        pc = 0
        for number, line in self.lines:
            if line.startswith(".mpg"):
                pc = int(line.split()[1], 0)
            elif line.endswith(":"):
                if self.labels.setdefault(line[:-1], pc) != pc:
                    raise ValueError(f"line {number}: label {line[:-1]} is given twice")
            elif not line.startswith("."):
                pc += 1

    def number(self, token, bits, signed=False):
        value = self.consts[token] if token in self.consts else int(token, 0)
        low = -(1 << (bits - 1)) if signed else 0
        # a data address wraps round VU1's 1024 quadwords, so an 11-bit offset takes either form
        if not low <= value < low + (1 << bits):
            raise ValueError(f"{token} does not fit {bits} bits")
        return value & ((1 << bits) - 1)

    def register(self, field, token):
        bank, slot, suffix = field[0], field[1], field[2:]
        name, dot, part = token.partition(".")
        plain = re.fullmatch(r"(v[fi]\d\d)([xyzw]?)", token)
        if plain:
            name, part = plain.groups()
        real = self.regs.get(name, name)
        match = re.fullmatch(r"v([fi])(\d\d)", real)
        if not match or match[1] != bank or int(match[2]) >= (32 if bank == "f" else 16):
            raise ValueError(f"{token} is not a register for {field}")
        word = int(match[2]) << {"s": 11, "t": 16, "d": 6}[slot]
        if suffix == ".l":
            if part not in tuple(LANES):
                raise ValueError(f"{token} needs one lane")
            return word | LANES.index(part) << (21 if slot == "s" else 23)
        if part != suffix:
            raise ValueError(f"{token}: expected lane {suffix or 'none'}")
        return word

    def operand(self, field, token, pc):
        if field in ("ACC", "I", "Q", "P", "R", "vi01"):
            if self.regs.get(token, token) != field:
                raise ValueError(f"expected {field}, got {token}")
            return 0
        if "(" in field:
            offset, form = field.split("(", 1)
            reg = "is" if "is" in form else "it"
            pattern = re.escape("(" + form).replace(reg, r"(\w+)")
            match = re.fullmatch((r"([^()]+)" if offset else "") + pattern, token)
            if not match:
                raise ValueError(f"expected {field}, got {token}")
            return self.register(reg, match.groups()[-1]) | (self.number(match[1], 11, True) if offset else 0)
        if field == "target":
            if token not in self.labels:
                raise ValueError(f"no label {token}")
            return ((self.labels[token] - pc - 1 + SLOTS // 2) % SLOTS - SLOTS // 2) & 0x7FF
        if field == "s5":
            return self.number(token, 5, True) << 6
        if field.startswith("u"):
            value = self.number(token, int(field[1:]))
            return value if field == "u24" else (value & ~0x7FF) << 10 | value & 0x7FF
        return self.register(field, token)

    def operation(self, table, text, pc):
        mnemonic, *tail = text.split(None, 1)
        name, dot, mask = mnemonic.partition(".")
        if name not in table:
            raise ValueError(f"unknown instruction {name}")
        masked = name != "NOP" if table is UPPER else name in MASKED_LOWER
        if bool(dot) != masked or mask != "".join(c for c in LANES if c in mask):
            raise ValueError(f"bad lanes on {mnemonic}")
        word, fields = table[name]
        words = [arg.strip() for arg in tail[0].split(",")] if tail else []
        if len(words) != len(fields):
            raise ValueError(f"{name} takes {len(fields)} operands")
        word |= sum(8 >> i for i, c in enumerate(LANES) if c in mask) << 21
        for field, token in zip(fields, words):
            word |= self.operand(field, token, pc)
        return word

    def pair(self, line, pc):
        halves = [half.strip() for half in line.split("|")]
        if len(halves) != 2 or not all(halves):
            raise ValueError("expected `upper | lower`")
        upper, lower = halves
        flags = ""
        if match := re.fullmatch(r"\[([IE]+)\]\s*(.+)", upper):
            flags, upper = match.groups()
        high = self.operation(UPPER, upper, pc) | sum(1 << (31 - "IE".index(c)) for c in set(flags))
        words = lower.split()
        if (words[0] == "LOI") != ("I" in flags) or (words[0] == "LOI" and len(words) != 2):
            raise ValueError("LOI and [I] go together, with one number")
        low = struct.unpack("<I", struct.pack("<f", float(words[1])))[0] if "I" in flags else self.operation(LOWER, lower, pc)
        return struct.pack("<II", low, high)

    def assemble(self):
        body, pairs, pc = bytearray(), None, 0

        def close():
            if pairs is None:
                return
            count = len(pairs) // 8
            if not 0 < count <= MPG_PAIRS:
                raise ValueError(f"an .mpg block holds 1 to {MPG_PAIRS} pairs, this one {count}")
            body.extend(struct.pack("<I", 0x4A << 24 | (count & 0xFF) << 16 | pc - count) + pairs)

        for number, line in self.lines:
            try:
                word, *args = line.split(None, 1)
                if word == ".program":
                    self.name = args[0]
                elif word in (".reg", ".const"):
                    name, value = (part.strip() for part in args[0].split("="))
                    if word == ".const":
                        self.consts[name] = int(value, 0)
                    else:
                        self.regs[name] = value
                elif word == ".mpg":
                    close()
                    pairs, pc = bytearray(), int(args[0], 0)
                elif word == ".vif":
                    close()
                    pairs = None
                    name, *values = args[0].split()
                    code, count = VIF[name]
                    values = [self.number(v, 10 if count == 1 else 8) for v in values]
                    if len(values) != count:
                        raise ValueError(f".vif {name} takes {count} numbers")
                    body.extend(struct.pack("<I", code << 24 | (values[1] << 8 | values[0] if count == 2 else sum(values))))
                elif word == ".unpack":
                    close()
                    pairs = None
                    address, *values = args[0].split()
                    if len(values) != 4:
                        raise ValueError(".unpack takes an address and four words")
                    body.extend(struct.pack("<5I", UNPACK_V4_32 | 1 << 16 | self.number(address, 10), *(self.number(v, 32) for v in values)))
                elif word.startswith("."):
                    raise ValueError(f"unknown directive {word}")
                elif not line.endswith(":"):
                    if pairs is None:
                        raise ValueError("code outside an .mpg block")
                    pairs += self.pair(line, pc)
                    pc += 1
            except (ValueError, KeyError, IndexError) as error:
                raise ValueError(f"line {number}: {error}") from None
        close()
        if not self.name:
            raise ValueError("no .program line")
        if len(body) % 16 != 8:
            raise ValueError("the packet must end on a quadword; add .vif nop")
        return struct.pack("<II", 0x60000000 | (len(body) - 8) // 16, 0) + bytes(body)


def gas(src):
    """The packet as GNU as input: one aligned data object named after the program."""
    source = Source(Path(src).read_text())
    data = source.assemble()
    words = struct.unpack(f"<{len(data) // 4}I", data)
    rows = "\n".join("    .word " + ", ".join(f"{w:#010x}" for w in words[i:i + 4]) for i in range(0, len(words), 4))
    return (f'.section .data.{source.name}, "aw"\n.align 4\n.globl {source.name}\n.type {source.name}, @object\n'
            f'.size {source.name}, {len(data)}\n{source.name}:\n{rows}\n')


if __name__ == "__main__":
    for arg in sys.argv[1:]:
        packet = Source(Path(arg).read_text()).assemble()
        print(f"{arg}: {len(packet):,} bytes")
