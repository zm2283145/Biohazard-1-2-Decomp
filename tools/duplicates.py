#!/usr/bin/env python3
"""Find the types written more than once and the function declarations that disagree.

    python3 -I tools/duplicates.py                 # how many there are, and the worst
    python3 -I tools/duplicates.py --types         # every type with more than one definition, and where they are
    python3 -I tools/duplicates.py --functions     # every function declared in ways that disagree, and where
    python3 -I tools/duplicates.py Thing_Alloc     # one type or function

A declaration that disagrees with the function hides mistakes: the compiler believes it and passes the wrong values.
A type written twice goes out of step as soon as someone fixes one copy. tools/ratchet.py refuses new ones of both.
It needs no disc.
"""
import argparse
import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402

WORST = 10
TYPE = re.compile(r"^(?:typedef[ \t]+)?(?:struct|union|enum)\b[ \t]*(\w*)\s*\{", re.M)
PROTOTYPE = re.compile(r"^(?P<start>[ \t]*extern\b[ \t]*)?(?P<returns>[A-Za-z_][\w \t*]*?[ \t*])(?P<name>\w+)[ \t]*"
                       r"\((?P<params>[^;{}]*)\)\s*;", re.M)
KEYWORDS = {"void", "int", "char", "short", "long", "float", "double", "unsigned", "signed", "struct", "return", "goto"}
DROPPED = re.compile(r"\b(?:extern|static|inline|asm|__asm__|const|volatile|register|__inline__|__inline)\b")
# the same type by other names: C's own, and Sony's and CRI's
SAME_TYPE = [(re.compile(rf"\b(?:{names})\b"), name) for name, names in (
    ("u32", "unsigned int|unsigned(?! char| short| long)|Uint32|u_int|size_t"), ("s32", "signed int|int|Sint32|Bool"),
    ("u16", "unsigned short|Uint16|u_short"), ("s16", "signed short|short|Sint16"),
    ("u8", "unsigned char|Uint8|u_char"), ("s8", "signed char|Sint8"), ("f32", "float|Float32"), ("char", "Char8"))]

Place = collections.namedtuple("Place", "path line says")        # says: the signature, or the type's members


def plain_type(words):
    words = DROPPED.sub(" ", words)
    for pattern, name in SAME_TYPE:
        words = pattern.sub(name, words)
    return re.sub(r"\s*\*\s*", "*", " ".join(words.split()))


def split_params(params):
    out, depth, cur = [], 0, ""
    for ch in params:
        depth += (ch == "(") - (ch == ")")
        if ch == "," and not depth:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    return [*out, cur]


def param_type(param):
    """A parameter without its name: `u8 *name` and `u8 name[4]` are both u8*."""
    if "(" in param:                                             # a pointer to a function
        return plain_type(re.sub(r"\(\s*\*\s*\w*", "(*", param, count=1))
    param, arrays = re.sub(r"\[[^\]]*\]", "", param), param.count("[")
    words = plain_type(param) + "*" * arrays
    m = re.fullmatch(r"((?:struct |union |enum )?\w+(?: \w+)*?\**)(?:(?<=\*)| )(?:\w+)(\**)", words)
    return m[1] + m[2] if m and not re.fullmatch(r"(?:struct|union|enum)", m[1]) else words


def signature(returns, params):
    """(what it returns, (its parameters' types)); None for the parameters when the brackets are empty, which says nothing."""
    listed = None if not params.strip() else tuple(param_type(p) for p in split_params(params))
    return plain_type(returns), listed


def agrees(one, other):
    return one[0] == other[0] and (one[1] == other[1] or None in (one[1], other[1]))


def spoken(sig):
    return f"{sig[0]} ({'' if sig[1] is None else ', '.join(sig[1])})"


def program_of(path):
    """The program a C file is built into; None for a header, which any program can use."""
    return folders.program_of(path) if path.startswith("src/") else None


def prototypes(file):
    """The declarations of functions in a file: (match, signature)."""
    for m in PROTOTYPE.finditer(file.code):
        if m["name"] not in KEYWORDS and not re.match(r"(?:return|typedef|else|goto|static)\b", m["returns"]):
            yield m, signature(m["returns"], m["params"])


def types(file):
    """(name, place in the text, its members) of every struct, union and enum a file defines."""
    for m in TYPE.finditer(file.code):
        end = file.code.find("\n}", m.end())
        line_end = file.code.find("\n", m.end())
        if "}" in file.code[m.end():line_end]:
            end = file.code.index("}", m.end()) - 1
        if end < 0:
            continue
        names = re.match(r"\s*\}[^;\w]*(\w*)", file.code[end:])
        name = names[1] if names and m[0].startswith("typedef") and names[1] else m[1]
        if name:
            yield name, m.start(), " ".join(file.code[m.end():end].split())


class Index:
    """Every definition and declaration in the project."""

    def __init__(self, files):
        """files: [csource.CFile], the libraries' too: our code must agree with their headers."""
        self.types, self.defined, self.declared = (collections.defaultdict(list) for _ in range(3))
        for f in files:
            for name, at, members in types(f):
                self.types[name].append(Place(f.path, f.line_at(at), members))
            for fn in f.functions:
                self.defined[fn.name].append(Place(f.path, fn.line, signature(fn.returns, fn.params)))
            for m, sig in prototypes(f):
                self.declared[m["name"]].append(Place(f.path, f.line_at(m.start("name")), sig))

    def repeated_types(self):
        """{name: [the copies]} of types with more than one home. The only header that has a type is its home, so it is
        not a copy; without one, every place is."""
        out = {}
        for name, places in self.types.items():
            if len({p.path for p in places}) < 2:
                continue
            headers = {p.path for p in places if p.path.endswith(".h")}
            copies = [p for p in places if not csource.is_library(p.path) and (len(headers) != 1 or p.path not in headers)]
            if copies:
                out[name] = copies
        return out

    def right(self, name, program):
        """The places that say what a function really looks like: its definitions (this program's when it has any), else
        the headers, else the declarations that the most files agree on. [] when two forms tie: then nobody can say."""
        found = self.defined.get(name, [])
        here = [p for p in found if program and program_of(p.path) == program]
        declared = self.declared.get(name, [])
        return here or found or [p for p in declared if p.path.endswith(".h")] or most_agreed(declared)

    def tied(self):
        """[names declared only in .c files, in two or more forms that as many files use each]"""
        return sorted(n for n, places in self.declared.items() if places and not self.right(n, None))

    def disagreeing(self):
        """{name: [the declarations that do not agree with the function]}"""
        out = {}
        for name, places in self.declared.items():
            if not self.right(name, None):
                continue                                         # a tie: tied() names it
            wrong = [p for p in places if not csource.is_library(p.path) and
                     not any(agrees(p.says, r.says) for r in self.right(name, program_of(p.path)))]
            if wrong:
                out[name] = wrong
        return out


def show_type(index, name, copies):
    print(f"{name}:")
    every = index.types[name]
    bodies = collections.Counter(p.says for p in every)
    for p in every:
        mark = "copy" if p in copies else "home"
        print(f"  {mark}  {p.path}:{p.line}" + ("" if len(bodies) == 1 else f"  (version {list(bodies).index(p.says) + 1})"))


def most_agreed(declared):
    """The declarations in the form the most files use, or [] when two forms tie."""
    files = collections.defaultdict(set)
    for p in declared:
        files[p.says].add(p.path)
    ranked = sorted(files.values(), key=len, reverse=True)
    if len(ranked) > 1 and len(ranked[0]) == len(ranked[1]):
        return []
    return [p for p in declared if p.path in ranked[0] and files[p.says] is ranked[0]]


def show_function(index, name, wrong):
    right = {(r.path, r.line): r for p in wrong for r in index.right(name, program_of(p.path))}
    print(f"{name}:")
    for r in right.values():
        print(f"  is   {spoken(r.says)}  {r.path}:{r.line}")
    for p in wrong:
        print(f"  not  {spoken(p.says)}  {p.path}:{p.line}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", nargs="?", help="a type or a function")
    ap.add_argument("--types", action="store_true")
    ap.add_argument("--functions", action="store_true")
    args = ap.parse_args()
    index = Index([csource.parse(p, t) for p, t in csource.project_files().items()])
    repeated, wrong = index.repeated_types(), index.disagreeing()
    if args.name:
        if args.name in index.tied():
            print(f"{args.name}: declared in two forms by as many files each, and never defined in C, so neither is "
                  "counted as wrong; settle it from the assembly:")
            for p in index.declared[args.name]:
                print(f"       {spoken(p.says)}  {p.path}:{p.line}")
        if args.name not in repeated and args.name not in wrong:
            sys.exit(f"{args.name}: no second definition and no declaration that disagrees")
        repeated = {n: p for n, p in repeated.items() if n == args.name}
        wrong = {n: p for n, p in wrong.items() if n == args.name}
    if args.types or args.name:
        for name in sorted(repeated):
            show_type(index, name, repeated[name])
    if args.functions or args.name:
        for name in sorted(wrong):
            show_function(index, name, wrong[name])
    if args.name:
        return
    if index.tied():
        print(f"{len(index.tied()):,} functions are declared in two forms by as many files each (tools/duplicates.py NAME)")
    for what, found in (("types are defined in more than one file", repeated),
                        ("functions have a declaration that disagrees with them", wrong)):
        print(f"{len(found):,} {what} ({sum(map(len, found.values())):,} places)")
        if not args.types and not args.functions:
            for name, places in sorted(found.items(), key=lambda e: (-len(e[1]), e[0]))[:WORST]:
                print(f"  {len(places):4}  {name}")


if __name__ == "__main__":
    main()
