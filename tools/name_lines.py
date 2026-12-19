#!/usr/bin/env python3
"""Start the comment of a function whose name carries a short form, a tag or a Japanese word with one line that spells the
name out:

    /* sk_pltchange: soft keyboard, change palette.
       Moves the on-screen keyboard to its next board of characters. */

    python3 -I tools/name_lines.py             # lists the parts of names that nothing explains, and counts
    python3 -I tools/name_lines.py --mark      # writes the lines that are missing (a function with no comment gets one)
    python3 -I tools/name_lines.py --check     # changes nothing; fails when a line is missing

Every meaning comes from docs/GLOSSARY.md; add it there first (tools/test_labels.py checks that each word is in it). A name
with a part that is neither a plain word nor in the tables below gets no line: nothing is guessed. A name that reads as
plain words gets none either. A line is 120 columns at most. csource.py and signs.py leave these lines out of
descriptions, by comparing a comment's first words with line() below. tools/game_lines.py writes the last line; the order
the two run in does not matter. Only comments change. Library code is left as it was.
"""
import argparse
import collections
import functools
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402

LONGEST = 120
SHOWN = 10
# what a name starts with: docs/GLOSSARY.md, "Game and engine tags" and "Online and menu tags". yn_ and bs_ are left out:
# each means two different things.
TAGS = {
    "sk_": "soft keyboard", "hk_": "hard keyboard", "cmd_": "Japanese typing command",
    "Ncm_": "layer shared by the network screens", "Bs": "lobby web browser", "To_": "web browser, go to step",
    "Scr_": "room script command", "script_op_": "room script command", "Coll_": "collision", "Nav_": "route nodes",
    "flPS2": "Capcom's PS2 hardware code", "flmat": "matrix maths", "flvec": "vector maths",
    "fl": "Capcom's low-level library", "plmem": "memory allocator", "pl": "Capcom's shared library",
    "mfl": "engine memory allocator", "fms": "frame memory allocator", "Gs_": "graphics chip",
    "Vu1Pkt_": "VU1 drawing packet", "Tex_": "textures", "Pal_": "palettes", "Sdr": "sound driver",
    "McAct": "memory card job", "mc_": "memory card step", "usbkbdm_": "USB keyboard", "UsbKb_": "USB keyboard",
    "Lb_": "lobby code from Monster Hunter", "tagAct_": "web page, handle HTML tag", "cnLBS_": "lobby server request",
    "__cnet_SendReq_": "request to the lobby server", "_cnet_RecvFromLbs_": "message from the lobby server",
    "__cnet_": "lobby client", "_cnet_": "lobby client",
    "Cnet_": "lobby client", "cnetGet_": "lobby client, get", "cnLbc_": "lobby client", "CpInet": "network layer",
    "Ave_": "AVE TCP network module", "CngNet_": "in-game network library", "CCnNetMsg_": "in-game network message",
    "Cng": "in-game network library", "CnInet": "in-game network", "mcsls_": "keeping online players in step",
    "AQ": "online packet queue",
}
# short forms and Japanese words inside a name: docs/GLOSSARY.md. A name with one of these, or a tag, gets a line.
SHORT = {
    "chg": "change", "disp": "draw", "ck": "check", "clr": "clear", "eft": "effect", "se": "sound effect",
    "bgm": "background music", "mot": "motion", "plt": "palette", "pal": "palette", "skb": "soft keyboard",
    "softkbd": "soft keyboard", "pad": "controller", "lbs": "lobby server", "cb": "callback", "pkt": "packet",
    "req": "request", "tbl": "table", "num": "count", "cnet": "lobby client",
    "kana": "kana", "hira": "hiragana", "kata": "katakana", "kanji": "kanji", "roma": "romaji (Latin letters)",
    "moji": "text character", "dakuten": "voicing mark", "handakuten": "half-voicing mark", "maru": "circle mark",
    "daisyo": "big and small", "zenkaku": "full-width", "zen": "full-width", "hankaku": "half-width",
    "han": "half-width", "eisuu": "letters and digits", "kigou": "symbol", "henkan": "kanji conversion",
    "muhenkan": "no conversion", "kouho": "candidate", "kouhogun": "candidate set", "bun": "clause",
    "bunsetsu": "clause", "kakutei": "enter into the text", "reibun": "fixed phrase", "yomi": "word reading",
    "tango": "word", "hinshi": "part of speech", "jiritu": "main word", "josi": "particle",
    "touroku": "add to the dictionary", "suji": "number",
    "amo": "AMO (model file)", "ahi": "AHI (skeleton file)", "aan": "AAN (motion file)", "fcv": "animation curve",
    "dma": "DMA copy", "iop": "second processor (IOP)", "vram": "graphics memory",
    "vif": "vector unit input (VIF)", "sif": "processor link (SIF)", "rpc": "remote call (RPC)", "sema": "semaphore",
    "swizzle": "pixel reordering", "sjis": "Shift-JIS text", "dnas": "online disc check (DNAS)",
    "ppp": "dial-up connection (PPP)", "ndg": "Ethernet (NDG)", "dhcp": "automatic network address (DHCP)",
    "aq": "online packet queue", "pltchange": "change palette",
}
# short words every programmer reads, and names of standards: never a reason for a line, and no reason to leave one out
COMMON = {"init": "set up", "msg": "message", "id": "ID", "max": "maximum", "min": "minimum", "npc": "NPC",
          "tcp": "TCP", "ip": "IP", "dns": "DNS", "url": "URL", "http": "HTTP", "html": "HTML", "usb": "USB",
          "utf": "UTF", "ps2": "PS2", "vu1": "VU1", "hardkeyboard": "hard keyboard", "keybase": "key base",
          "roomlist": "room list", "exec": "run", "kill": "remove", "inp": "input", "anim": "motion"}
# plain English words that stand in names beside the above
PLAIN = frozenset("""
    a abort abs accumulated account across action activate active actor adapter add address adjust advance after agree
    align all allocate allocation along alpha alternate an analog anchor and angle angles animated annex answer any
    append apply appoint area argument arm armed at attach attachment attack attend attribute auxiliary avatar away back
    backspace backup banked banks bank bar base basis battle before begin bill binary bind bit bits blend block blocked
    board body bones boot both boundary bounded browser build burst button by byte bytes cache call callback callbacks
    camera cameras cancel candidate cap capsule card category cell center change changed chat check child children choice
    class classify clay cleanup clear clip clock close code collision color command commit compact compare completion
    complex condition confirmation connect connected connection construct consume context control convert copy core cos
    count counter counts create critical cross current cursor data deactivate debounce debug decide default defaults
    delay delete dependent depth descriptor destroy device dialog difficulty direct direction disable disarm disconnect
    dispatch display dispose distance done door dot double down download drain draw drop duplicate eat echo effect eight
    eighteen else enable enabled end enemy enqueue enter entity entry equals error estimate etc event examine excluded
    execute exit expand explain explanation explicit extended extension extra factor fade falling fast fields file
    filename fill filtered find finish finished first five fixed flag flags flip float floor flush fog follow font footer
    footstep for format forward four fraction frame free from full game gate gated gateway get give global goal gone grid
    group gun half halfword handle handlers hard has head header heading height held help hidden hide hierarchy high
    highlight home horizontal host icon if image in index indexed information initial initialize inner input insert
    instantiate interface interpolate interrupt into inventory invert is item items join joint jump keep key keyboard
    kind last latch lead leave leaver left length letters level levels light lights limits line linear linked list lit
    load lobby local lock log login logout look loop mail main make mapped mapping mark marker mask master match matching
    material matrix member memory memcpy memmove memset menu mesh message mini minus mipmap mix mkdir mode model module
    more moth motion moving mul multiply music mute name nearest neighbour net network new next no node nodes nonzero noop
    nop normal normalize notice notify now number numeric object odd of off offset ok on once one online only open
    operation opponent option optional or order ordering our out outer output over override owner pack packed packet page
    pair paired pairs palette parameter parameters parent parentless parse part partner password patch path pause percent
    permission personal phase phone pick piece ping pixel place plain play player players plaza plus point pointer policy
    poll polling pool pools port pose position post poster posture predicate preparation prepend presence preset presses
    previous primary primitive print printf prioritized probe problem process product program progress projection
    property proxy publish pull purge push put quantity quarter queue quick quit raise random read ready realloc
    reassign reboot receive record records rectangle refused register rejection relative release reload remove render
    repeat replace report request reset resident resolved resource response rest restart restore result retouch retrieve
    return reverse rising room root rotated route routine row rows rule run sample save scalar scale scaled scattered
    scenario scene scheme scissor scratch screen script scripted scroll search second secondary seed seek segment select
    selected selector send sending sequence server service session set sets setting settings setup seven share shared
    shell shift shock shop short shortened shot show shut side signal signed sin single six sixteen size skin skip slash
    sleep slot slots soft sort sound space spatial spawn speaking sphere sprite start started state status step stock
    stop store strided stream stub substate subtract swap switch sync system table tag tags tail take taken tan target
    task telephone temporary ten terminate test text texture textures then thread three through tick ticket time timed
    timer timing title to toggle told tool top toward town traffic transform transition transpose tree triangle triplet
    try twenty two type typed unformat unit units unsigned up update upload upward use user value variant variants vector
    velocity version vertex view viewport visibility visible voice volume wait walk warning warp weight wheel when widget
    width with without word words work world write yaw yield zero zone zones
    dualshock hermite memcard mipmap pingpong strcpy strlen halftype filelist wordlist sqrt scalar unsigned
""".split())
PLURAL_ROOM = ("s", "es", "d", "ed")
# Capcom's noun-then-verb order: the verb goes first. A short verb anywhere; a written-out one in the keyboard's names
SHORT_VERBS = {"chg": "change", "ck": "check", "clr": "clear", "disp": "draw"}
KEYBOARD_VERBS = SHORT_VERBS | {"change": "change", "check": "check", "clear": "clear", "init": "set up",
                                "input": "input", "exec": "run", "kill": "remove", "set": "set"}
PAIRS = (("full-width half-width", "full-width and half-width"), ("katakana hiragana", "katakana and hiragana"),
         ("hiragana katakana", "hiragana and katakana"))
PARTS = re.compile(r"(?<![A-Za-z])\d+[a-f]\d+(?![A-Za-z])|[A-Z]+\d*(?=[A-Z][a-z]|_|$)|(?:vu|ps)\d(?![a-z])|[A-Z]?[a-z]+\d*|[A-Z]+\d*|\d+[A-Z]?")
NUMBERED = re.compile(r"([a-z]+?)(\d+)")


def tag_of(name):
    """The tag a name starts with: the longest that fits, and a new word has to follow it."""
    for tag in sorted(TAGS, key=len, reverse=True):
        rest = name[len(tag):]
        if name.startswith(tag) and rest and (tag.endswith("_") or rest[0] == "_" or rest[0].isupper()
                                              or rest[0].isdigit()):
            return tag
    return ""


def words_of(rest, tag):
    """([(word, says)] of the parts of a name after its tag, whether one is a short form, the first part nobody
    explains)."""
    out, short = [], False
    for part in PARTS.findall(rest):
        word = part.lower()
        number = ""
        if word not in SHORT and word not in COMMON and (split := NUMBERED.fullmatch(word)):
            word, number = split[1], f" {split[2]}"
        if word in SHORT:
            says, short = SHORT[word], True
        elif word in COMMON:
            says = COMMON[word]
        elif word in PLAIN or any(word.endswith(end) and word[:-len(end)] in PLAIN for end in PLURAL_ROOM):
            says = word
        elif word == "f" and number and tag == "hk_":
            out.append((word, f"F{number.strip()}" + ("" if out and out[-1][0] == "key" else " key")))
            continue
        elif word.isdigit() and tag:
            says = word
        else:
            return out, short, part
        out.append((word, says + number))
    return out, short, None


def spell(name):
    """(the name in plain words, None); (None, the part nobody explains); (None, None) when it reads as plain words."""
    if csource.ADDRESS_NAME.fullmatch(name) or name.startswith("D_"):
        return None, None
    tag = tag_of(name)
    words, short, unknown = words_of(name[len(tag):].removesuffix("_candidate"), tag)      # an old ending: GLOSSARY.md
    if not tag and not short:
        return None, None
    if unknown:
        return None, unknown
    if name.startswith(("yn_", "Yn_", "bs_")):
        return None, name.split("_")[0] + "_"
    verbs = KEYBOARD_VERBS if tag in ("sk_", "hk_") else SHORT_VERBS
    if len(words) > 1 and words[-1][0] in verbs and words[0][0] not in verbs:
        words = [(words[-1][0], verbs[words[-1][0]]), *words[:-1]]
    words = [w for i, w in enumerate(words) if not i or w[1] != words[i - 1][1]]          # fcv, fcurve: said once
    said = " ".join(says for _, says in words)
    system, underscore, _ = name.partition("_")
    heads = words_of(system, "")[0]
    if not tag and underscore and len(heads) > 1 and len(words) > len(heads):     # LobbyReq_ChatData: a comma
        first = " ".join(says for _, says in heads)
        if said.startswith(first + " "):
            said = f"{first}, {said[len(first) + 1:]}"
    if tag == "Bs":
        said = re.sub(r"\bwork move\b", "run one step", said)
    for plain, joined in PAIRS:
        said = said.replace(plain, joined)
    head = TAGS.get(tag, "")
    if head and head in said:                              # sk_skb_kill: the tag and a word say the same thing
        head = ""
    if tag in ("cnetGet_", "To_", "tagAct_", "Scr_"):      # these end in the word the rest follows
        out = f"{head} {said}".strip()
    else:
        out = ", ".join(filter(None, (head, said)))
    if out.lower().replace(" ", "") == name.lower().replace("_", ""):    # nothing was spelt out
        return None, None
    return out, None


@functools.cache
def line(name):
    """The line that spells a name out, or None."""
    said = spell(name)[0]
    text = f"{name}: {said}."
    return text if said and "." not in said and len(text) <= LONGEST - 8 else None


def reads(block):
    """The words of a comment's lines, without the comment marks."""
    return "\n".join(re.sub(r"^[ \t]*(?:/\*[!*]?|\*(?!/)|//)[ \t]?", "", text).removesuffix("*/").rstrip()
                     for text in block).lstrip()


def added(block, text):
    """The lines of a comment with `text` as its first words."""
    indent = block[0][:len(block[0]) - len(block[0].lstrip())]
    first = block[0].lstrip()
    if first.startswith("//"):
        return [f"{indent}// {text}", *block]
    after = first[2:].lstrip("!*").strip()
    star = len(block) > 1 and block[1].lstrip().startswith("*") and not block[1].lstrip().startswith("*/")
    lead = indent + (" * " if star else "   ")
    opened = first[:len(first) - len(first[2:].lstrip("!*"))]
    if not after:                                        # the opening /* stands on its own line
        return [block[0], f"{indent} * {text}" if star else lead + text, *block[1:]]
    return [f"{indent}{opened} {text}", lead + after, *block[1:]]


def marked(text, functions, stats=None):
    """The file's text with a line at the start of the comment of each function that needs one; a function with no
    comment gets one. stats counts the `new` comments and the lines `added` to comments."""
    import game_lines                                        # only here: game_lines needs the whole project
    lines = text.split("\n")
    stats = collections.Counter() if stats is None else stats
    edits = {}                                               # first line -> (last line or None for a new comment, line)
    for fn in functions:
        said = line(fn.name)
        if not said:
            continue
        at = text.count("\n", 0, fn.start)
        block = game_lines.comment_above(lines, at, fn.name)
        if not block:
            edits[game_lines.start_of_new_comment(lines, at)] = (None, said)
        elif not reads(lines[block[0]:block[1] + 1]).startswith(said):
            edits[block[0]] = (block[1], said)
    for first, (last, said) in sorted(edits.items(), reverse=True):
        if last is None:
            code = lines[first]
            lines.insert(first, f"{code[:len(code) - len(code.lstrip())]}/* {said} */")
        else:
            lines[first:last + 1] = added(lines[first:last + 1], said)
        stats["new" if last is None else "added"] += 1
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = ap.add_mutually_exclusive_group()
    what.add_argument("--mark", action="store_true")
    what.add_argument("--check", action="store_true")
    args = ap.parse_args()
    unknown, old, stats, said_by = collections.defaultdict(set), [], collections.Counter(), {}
    for path in csource.project_files():
        if csource.is_library(path):
            continue
        text = (csource.ROOT / path).read_text(encoding="utf-8", errors="surrogateescape")
        functions = csource.parse(path, text).functions
        for fn in functions:
            said, part = spell(fn.name)
            if said:
                said_by[fn.name] = said
            elif part:
                unknown[part.lower()].add(fn.name)
        new = marked(text, functions, stats)
        if new != text:
            old.append(path)
            if args.mark:
                (csource.ROOT / path).write_text(new, encoding="utf-8", errors="surrogateescape")
    todo_now = f"{stats['new']:,} functions have no comment, {stats['added']:,} comments lack the line"
    if args.check and old:
        sys.exit(f"name_lines: {todo_now}, in {len(old)} files; run tools/name_lines.py --mark:\n" +
                 "\n".join(old[:SHOWN]))
    if not args.mark and not args.check:
        for part, names in sorted(unknown.items(), key=lambda x: -len(x[1])):
            print(f"nothing explains '{part}': {', '.join(sorted(names)[:4])} ({len(names)})")
    print(f"name_lines: {len(set(said_by)):,} names are spelt out, {len(set().union(*unknown.values())):,} are left "
          f"without a line because a part of them is explained nowhere; {todo_now}; {len(old)} files "
          f"{'written' if args.mark else 'would change'}")


if __name__ == "__main__":
    main()
