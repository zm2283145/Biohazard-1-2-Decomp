"""Read the project's C files: which functions are in them, what is written above each, and which are only drafts.

Used by the tools that count things in the source (ratchet.py, readable.py, duplicates.py, todo.py). It reads the text; it
does not run the compiler, so it needs no disc.
"""
import bisect
import re
import subprocess
from functools import cache, cached_property
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FOLDERS = ("src", "include", "libraries")                    # where C is; libraries/ is other companies' code
NOT_FUNCTIONS = {"if", "for", "while", "switch", "return", "sizeof"}
ADDRESS_NAME = re.compile(r"(?:f[12]_)?(?:func|sub|fn|FUN)_[0-9A-Fa-f]{6,8}\w*")

COMMENT_OR_TEXT = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
HEAD = re.compile(r"^(?P<returns>(?!typedef\b|else\b)[A-Za-z_][\w \t*]*?[ \t*])(?P<name>\w+)[ \t]*"
                  r"\((?P<params>[^;{}]*)\)\s*\{", re.M)
DIRECTIVE = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b([^\n]*)", re.M)
# what the build defines, so that a script can tell which game a line is for and whether it is only a draft
GAMES = {"f1": "VERSION_F1", "f2": "VERSION_F2"}
DRAFT = ("NON_MATCHING", "NON_EQUIVALENT")
KNOWN = {*GAMES.values(), *DRAFT}
# comments for the tools or about the compiler: they do not say what a function does
FOR_TOOLS = re.compile(r"\s*(?:(?:FILE [12] ONLY|BOTH GAMES) \||NOT USED BY FILE [12]\b|src:|cc:|match:|likely:)")
MATCH_NOTE = re.compile(r"\s*match:")
# the last line of a function's comment says which games build it (tools/game_lines.py); it is not a description
GAME_SAYS = {("f1", "f2"): "Both games.", ("f1",): "File 1 only.", ("f2",): "File 2 only."}
GAME_LINE = re.compile(rf"\s*(?:{'|'.join(re.escape(says) for says in GAME_SAYS.values())})\s*$")


def is_library(path):
    """Whether a file (its path in the project) is other companies' code the games were built with."""
    parts = path.split("/")
    return len(parts) > 2 if parts[0] == "include" else "libraries" in parts


def project_files():
    """{path: text} of the project's .c and .h files as they are on disk, less the ones git ignores."""
    listed = subprocess.run(["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard", *FOLDERS],
                            cwd=ROOT, capture_output=True, check=True).stdout.decode().split("\0")
    return {p: (ROOT / p).read_text(errors="replace") for p in sorted(set(listed))
            if p.endswith((".c", ".h")) and (ROOT / p).is_file()}


def without_comments(text):
    """The text with comments and strings blanked out. Every character keeps its place."""
    return COMMENT_OR_TEXT.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)


class Function:
    """One function of a C file. start, body and end are places in the file's text."""

    def __init__(self, file, head, end):
        self.file, self.name, self.start, self.body, self.end = file, head["name"], head.start(), head.end(), end
        self.returns, self.params = head["returns"], head["params"]
        self.draft = file.is_draft(self.start)

    @property
    def code(self):
        return self.file.code[self.body:self.end]

    @property
    def line(self):
        return self.file.line_at(self.start)

    @cached_property
    def description(self):
        """What the comment right above the function says it does; "" when nothing does."""
        return description_above(self.file.text[:self.start], "inline" in self.returns, self.name)


def without_labels(words, name=None):
    """The words of a comment less the two lines tools write: the game line at its end and, when the function's name is
    given, the line at its start that spells the name out (tools/name_lines.py), if it is that line and not a sentence
    that happens to begin with the name."""
    words = GAME_LINE.sub("", words)
    if name:
        import name_lines                                    # only here: name_lines needs this file
        spelt = name_lines.line(name)
        if spelt and words.startswith(spelt):
            words = words[len(spelt):].lstrip()
    return words


def description_above(above, helper=False, name=None):
    """The words of the comment that ends `above`. helper: a small inline function that exists to get the original's
    bytes, where the `match:` note is what there is to say. name: the function's, so that its spelt-out line is left out."""
    said = []
    while True:
        above = above.rstrip()
        last = above[above.rfind("\n") + 1:]
        start = above.rfind("/*")
        if above.endswith("*/") and re.match(r"\s*#\s*if", above[above.rfind("\n", 0, start) + 1:start]):
            above = above[:above.rfind("\n", 0, start) + 1]   # a guard's note, over more than one line
            continue
        if above.endswith("*/") and not last.lstrip().startswith("#"):
            words = re.sub(r"\s*\n[ \t]*\*?[ \t]*", " ", above[start + 2:-2]).strip(" *")
        elif last.startswith("//"):
            start, words = len(above) - len(last), last[2:].strip()
        elif re.match(r"\s*#\s*if", last):             # the guard of a draft, or of one game's version
            above = above[:len(above) - len(last)]
            continue
        else:
            return " ".join(said)
        words = without_labels(words, name)
        if re.search(r"\w", words) and (not FOR_TOOLS.match(words) or helper and MATCH_NOTE.match(words)):
            said.insert(0, words)
        above = above[:start]
        if said and above.endswith("\n\n"):            # a comment further up is about something else
            return " ".join(said)


def holds(directive, words, defined):
    """Whether the #if, #ifdef or #ifndef is true when `defined` is what is defined of KNOWN; None when it asks for more."""
    if directive != "if":
        name = words.split()[0] if words.split() else ""
        return None if name not in KNOWN else (name in defined) == (directive == "ifdef")
    words = re.sub(r"\bdefined\s*\(?\s*(\w+)\s*\)?", lambda m: str(m[1] in defined) if m[1] in KNOWN else m[0], words)
    words = words.replace("&&", " and ").replace("||", " or ").replace("!", " not ")
    if not words.strip() or re.sub(r"\b(?:True|False|and|or|not|0|1)\b|[()\s]", "", words):
        return None
    return bool(eval(words, {"__builtins__": {}}))           # only the words above are left in it


def left_out(code, defined):
    """[(start, end)] of the stretches the compiler does not see when `defined` is what is defined."""
    open_ifs, out = [], []
    for m in DIRECTIVE.finditer(code):
        if m[1].startswith("if"):
            open_ifs.append((m.end(), holds(m[1], m[2], defined)))
        elif open_ifs:
            start, held = open_ifs.pop()
            if held is False:
                out.append((start, m.start()))
            if m[1] != "endif":
                open_ifs.append((m.end(), None if held is None or m[1] == "elif" else not held))
    return out


def inside(stretches, at):
    return any(a <= at < b for a, b in stretches)


class CFile:
    """One C file or header; as one game builds it when `game` (f1 or f2) is given."""

    def __init__(self, path, text, game=None):
        self.path, self.text, self.code = path, text, without_comments(text)
        self.games = [game] if game else list(GAMES)
        self.without = [left_out(self.code, {GAMES[g]}) for g in self.games]               # as the build compiles it
        self.with_drafts = [left_out(self.code, {GAMES[g], *DRAFT}) for g in self.games]

    @cached_property
    def _line_ends(self):
        return [m.start() for m in re.finditer("\n", self.text)]

    def line_at(self, at):
        return bisect.bisect_left(self._line_ends, at) + 1

    def is_draft(self, at):
        """Whether what is at this place is compiled only with NON_MATCHING: written, but not the game's bytes yet."""
        return all(inside(s, at) for s in self.without)

    @cached_property
    def drafts(self):
        """[(start, end)] of the stretches that are only drafts."""
        return [s for s in self.without[0] if self.is_draft(s[0]) and not all(inside(w, s[0]) for w in self.with_drafts)]

    @cached_property
    def functions(self):
        out = []
        for m in HEAD.finditer(self.code):
            if m["name"] in NOT_FUNCTIONS or all(inside(s, m.start()) for s in self.with_drafts):    # no game has it
                continue
            line_end = self.code.find("\n", m.end())
            one_line = self.code[m.end():line_end].rstrip().endswith("}")
            end = line_end if one_line else self.code.find("\n}", m.end())
            if end >= 0:
                out.append(Function(self, m, end))
        return out


@cache
def parse(path, text, game=None):
    """CFile(path, text, game), read once however many tools ask."""
    return CFile(path, text, game)
