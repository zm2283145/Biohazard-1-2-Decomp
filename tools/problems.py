"""The things that make the code hard to read, and where they are. tools/ratchet.py refuses new ones. docs/CHECKS.md
explains each.

Only what a script can judge is here. Whether a name or a sentence is true takes a reader.
"""
import collections
import re
import sys
from functools import cache
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import duplicates  # noqa: E402
import folders  # noqa: E402
import names  # noqa: E402

ROOT = csource.ROOT
LONGEST_NAME = 40                                            # letters
LONGEST_LINE = 120
TINY = 10                                                    # lines of code

Problem = collections.namedtuple("Problem", "line what instead")     # line: of the pass list in docs/CHECKS.md
PROBLEMS = {
    "names": Problem(2, "name over 40 letters, or a _candidate", "find a short name that says what it does in the game"),
    "undescribed": Problem(3, "function with no description", "say above it, in one sentence, what it does in the game"),
    "stale": Problem(3, "comment naming something that no longer exists", "use the name it has now"),
    "offsets": Problem(4, "raw offset", "add the member to the shared struct and use it"),
    "fields": Problem(5, "unnamed field (unk54)", "name it with evidence; for a newly finished function, use --add"),
    "addresses": Problem(5, "use of data or a function known only by address",
                         "name it with evidence; for a newly finished function, use --add"),
    "decompiler": Problem(6, "name a decompiler made up (temp_v0, var_s1)", "name it for what it holds"),
    "tricks": Problem(7, "pragma or assembly with no `match:` note", "try without it; if it must stay, say what it forces"),
    "hex": Problem(8, "hex for a loop's limit or an array's size", "write it in decimal"),
    "disagree": Problem(9, "declaration that disagrees with its function",
                        "make them agree; tools/duplicates.py FUNCTION shows them"),
    "numbered": Problem(11, "numbered file", "name the file for what is in it"),
    "tiny": Problem(11, "file that holds one tiny function", "put the function in the file of its part"),
    "unopened": Problem(12, "file that does not open with what it holds", "say in a comment at the top how it works"),
    "style": Problem(13, "tab, trailing space or line over 120 characters", "see docs/STYLE.md"),
    "externs": Problem(14, "declaration inside a .c file", "put it in the header of its part, or include the one that has it"),
    "types": Problem(14, "second definition of a type", "use the one in the shared header; tools/duplicates.py TYPE shows them"),
    "unused": Problem(14, "declaration nothing in the file uses", "delete it"),
    "halves": Problem(16, "#if for one game that cuts a block in half", "put whole statements or whole functions in it"),
    "old words": Problem(34, "name with a word the glossary replaces", "use the glossary's word (docs/GLOSSARY.md)"),
    "unsourced": Problem(26, "library file that does not say where it comes from", "name its source and its licence at the top"),
}

# *(s32 *)(p + 84) and (Vec3 *)(p + 0x54), and the macros that hide them. (Curve *)(header + 1) is ordinary C: what comes
# right after a header
CAST = r"\([^()\n]*\*\s*\)\s*"
INSIDE = r"[^()\n]"
for _ in range(3):                                           # brackets in brackets, three deep
    INSIDE = rf"(?:[^()\n]|\({INSIDE}*\))"
SUM = rf"\({INSIDE}*\+\s*"
RAW_OFFSET = re.compile(rf"\b(?:FIELD|CW8|PLU8|PS8|LBS8|FLD8)\w*\(|{CAST}{SUM}0x|\*\s*{CAST}{SUM}\d")
UNNAMED_FIELD = re.compile(r"(?:->|\.)\s*unk_?[0-9A-Fa-f]+\b")
ADDRESS_DATA = re.compile(r"\b(?:f[12]_)?D_[0-9A-Fa-f]{6,8}\b")
ADDRESS_CALL = re.compile(r"\b(?:f[12]_)?func_[0-9A-Fa-f]{6,8}\b")
DECOMPILER = re.compile(r"\b(?:var_[a-z]+\d+\w*|temp_[a-z]+\d+\w*|[iu]Var\d+|param_\d+|sp[0-9A-F]{2,3}|phi_[a-z]+\d+)\b")
# a loop's limit, and the size of a local array. An index such as w[0x13] may be an offset: a reader has to judge it
HEX_COUNT = re.compile(r"\bfor\s*\([^;]*;[^;]*?[<>]=?\s*0x[0-9A-Fa-f]+|"
                       r"^[ \t]+(?!return\b)(?:struct )?\w+[ \t*]+\w+\[0x[0-9A-Fa-f]+\]", re.M)
USES = (("offsets", RAW_OFFSET), ("fields", UNNAMED_FIELD), ("addresses", ADDRESS_DATA), ("addresses", ADDRESS_CALL),
        ("decompiler", DECOMPILER), ("hex", HEX_COUNT))

EXTERN = re.compile(r"^[ \t]*extern\b[^;{]*?(\w+)\s*(?:\[[^;]*|\([^;]*)?;", re.M)
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(?:[^\n\\]|\\\n|\\.)*", re.M)
TRICK = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+(?!push|pop|\w+[ \t]+reset|readonly_strings)\w[^\n]*|\b(?:asm|__asm__)\b", re.M)
BAD_STYLE = re.compile(rf"^(?:[^\n]*\t[^\n]*|[^\n]*[ ]|[^\n]{{{LONGEST_LINE + 1},}})$", re.M)
SOURCED = re.compile(r"\bsrc:|\bfrom\b|decomp|licen[cs]e|copyright", re.I)
WORD = re.compile(r"[A-Za-z_]\w*")
# in a comment, what can only be one of our names: an address name, System_Verb, a_very_long_one, a C file (read as a
# file before anything else: pointer_and_keys_f2.c is a file's name, not a long snake_case one)
OUR_NAME = re.compile(r"(?<![\w/.*-])(?:[\w/]+\.[ch]|(?:f[12]_)?(?:func|D)_[0-9A-Fa-f]{6,8}|"
                      r"[A-Z][a-z]+\w*_[A-Z][a-z]\w+|[a-z]+(?:_[a-z0-9]+){3,})\b(?![*(]*\")")
# a comment that names other projects' things, or quotes text
ELSEWHERE = re.compile(r"decomp|\bMH[12]\b|Monster Hunter|LICENSE|\\?\"|likely:|^/[/*]\s*(?:src|cc):", re.I)

# key: what the problem belongs to, a function, a type or a file; it is how code that moved is recognised
Found = collections.namedtuple("Found", "problem folder key path line text")


def glossary_words():
    """{old word: the word to use} from docs/GLOSSARY.md. Words with a note on when they are wrong, such as "object (for
    items)", need a reader, so only plain ones are taken."""
    page = ROOT / "docs" / "GLOSSARY.md"
    out = {}
    for row in page.read_text().splitlines() if page.exists() else []:
        cells = [c.strip() for c in row.strip().strip("|").split("|")]
        if len(cells) == 3 and cells[0] not in ("Word", "---"):
            for old in cells[2].split(","):
                old = old.strip().strip("`")
                if re.fullmatch(r"[A-Za-z]+", old) and old.lower() != cells[0].lower():
                    out[old] = cells[0]
    return out


OLD_WORDS = glossary_words()
# the glossary is about the game; in the engine and online code "mode", "state" and "area" are plain words
GAME_PROGRAMS = ("game", "single")
NAME_PIECE = re.compile(r"[A-Z]+(?![a-z])|[A-Z]?[a-z]+|\d+")


def old_word(name):
    """The first word in a name that the glossary replaces: a piece of the name (Obj in RoomObj_Add, state in set_state),
    or a whole old type name inside it (DrawObjFull)."""
    pieces = {p.lower() for p in NAME_PIECE.findall(name)}
    for old in OLD_WORDS:
        if (old in name) if re.search(r"[a-z][A-Z]", old) else old.lower() in pieces:
            return old
    return None


@cache
def capcom_names():
    return frozenset(names.from_symbol_table())


def poor_name(name):
    """Too long, unless it is Capcom's own name; or a name that was never finished."""
    return "_candidate" in name or (len(name) > LONGEST_NAME and name not in capcom_names())


def home(path):
    """The folder whose limit a finding counts against. Code for one game has its own limit beside the shared code's, so
    that a fix in one cannot pay for a new problem in another: src/game/enemies/zombie:f1."""
    folder, game = path.rsplit("/", 1)[0], folders.owner(path)
    return folder if game == folders.BOTH else f"{folder}:{game}"


def known_names(parsed):
    """Every name a comment can refer to: in the code and in the symbol lists. Only what git keeps counts, so that every
    checkout counts the same."""
    known = {w for f in parsed for w in WORD.findall(f.code)} | {f.path.rsplit("/", 1)[1] for f in parsed}
    for path in (ROOT / "config").glob("*/*symbol_addrs.txt"):
        known.update(re.findall(r"(?m)^(\w+) =", path.read_text()))
    return known


class Collector:
    """The problems of one file."""

    def __init__(self, file, known):
        self.file, self.known, self.out = file, known, []
        self.lines = file.text.split("\n")

    def add(self, problem, at, key):
        line = self.file.line_at(at)
        self.out.append(Found(problem, home(self.file.path), key, self.file.path, line,
                              " ".join(self.lines[line - 1].split())))

    def add_file(self, problem):
        path = self.file.path
        self.out.append(Found(problem, home(path), path.rsplit("/", 1)[1], path, 1, path.rsplit("/", 1)[1]))

    def read(self):
        """Everything one file shows by itself."""
        f = self.file
        defines = list(DEFINE.finditer(f.code))
        pieces = [(fn.name, fn.body, fn.end) for fn in f.functions]
        pieces += [(" ".join(m[0].split()), m.start(), m.end()) for m in defines]
        for key, start, end in pieces:
            for problem, pattern in USES:
                for m in pattern.finditer(f.code, start, end):
                    self.add(problem, m.start(), key)
        types = duplicates.types(f)
        game_code = f.path.startswith("src/") and folders.program_of(f.path) in GAME_PROGRAMS
        named = [(fn.name, fn.start) for fn in f.functions] + [(n, at) for n, at, _ in types]
        named += [(m[1], m.start()) for m in defines]
        for name, at in named:
            if poor_name(name):
                self.add("names", at, name)
            if game_code and old_word(name):
                self.add("old words", at, name)
        for m in BAD_STYLE.finditer(f.text):
            self.add("style", m.start(), f.path.rsplit("/", 1)[1])
        if re.search(r"_\d+(?:_f[12])?\.[ch]$", f.path):
            self.add_file("numbered")
        self.comments()
        self.halves()
        if f.path.endswith(".c"):
            self.c_file(types, defines)
        return self.out

    def c_file(self, types, defines):
        f = self.file
        here = {fn.name for fn in f.functions}
        outside = {m.start(1): m[1] for m in EXTERN.finditer(f.code)}
        prototypes = {m.start("name"): m["name"] for m, _ in duplicates.prototypes(f)}
        outside |= {at: name for at, name in prototypes.items() if name not in here}
        for at, name in outside.items():
            self.add("externs", at, name)
        used = collections.Counter(WORD.findall(f.code))
        declared = [(n, at) for at, n in outside.items()] + [(n, at) for n, at, _ in types]
        for name, at in declared + [(m[1], m.start()) for m in defines]:
            if used[name] == 1:
                self.add("unused", at, name)
        for fn in f.functions:
            if not fn.description:
                self.add("undescribed", fn.start, fn.name)
        if len(f.functions) == 1 and sum(1 for line in f.functions[0].code.split("\n") if line.strip()) <= TINY:
            self.add("tiny", f.functions[0].start, f.functions[0].name)
        first_code = re.search(r"\S", f.code)
        if not csource.description_above(f.text[:first_code.start()] if first_code else f.text):
            self.add_file("unopened")
        self.tricks()

    def tricks(self):
        """A note counts when it is in the function, or between it and the function before."""
        f = self.file
        ends = [0, *(fn.end for fn in f.functions), len(f.text)]
        for m in TRICK.finditer(f.code):
            after = next(i for i, end in enumerate(ends) if end >= m.start())
            if "match:" not in f.text[ends[after - 1] if after else 0:ends[after]]:
                key = f.functions[after - 1].name if 0 < after <= len(f.functions) else f.path.rsplit("/", 1)[1]
                self.add("tricks", m.start(), key)

    def comments(self):
        for m in csource.COMMENT_OR_TEXT.finditer(self.file.text):
            if m[0].startswith("/") and not ELSEWHERE.search(m[0]) and not csource.FOR_TOOLS.match(m[0][2:]):
                for name in OUR_NAME.finditer(m[0]):
                    if name[0].rsplit("/", 1)[-1] not in self.known:
                        self.add("stale", m.start() + name.start(), name[0])

    def halves(self):
        """Each branch of an #if VERSION_F2 has to open and close the same number of blocks."""
        f, open_ifs = self.file, []
        for m in csource.DIRECTIVE.finditer(f.code):
            if not m[1].startswith("if") and open_ifs:
                start, branch, games, cut = open_ifs.pop()
                inside = f.code[branch:m.start()]
                cut = cut or inside.count("{") != inside.count("}")
                if m[1] != "endif":
                    open_ifs.append((start, m.end(), games, cut))
                elif games and cut:
                    self.add("halves", start, f.path.rsplit("/", 1)[1])
            elif m[1].startswith("if"):
                open_ifs.append((m.start(), m.end(), "VERSION_F" in m[2], False))


def find(files):
    """Every problem in the games' own code, and the library files with no source. files: {path: text} of the project."""
    parsed = [csource.parse(p, t) for p, t in files.items()]
    known, out = known_names(parsed), []
    for f in parsed:
        one = Collector(f, known)
        if not csource.is_library(f.path):
            out += one.read()
        elif f.path.endswith(".c") and not SOURCED.search(f.text):
            one.add_file("unsourced")
            out += one.out
    index = duplicates.Index(parsed)
    for problem, places in (("types", index.repeated_types()), ("disagree", index.disagreeing())):
        for name, found in places.items():
            out += [Found(problem, home(p.path), name, p.path, p.line, name) for p in found]
    return out
