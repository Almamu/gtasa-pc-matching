#!/usr/bin/env python3
"""Reads how cl 13 packs a function's stack frame from the logging compiler's log, and tries changes to it
(docs/decompiling.md#the-stack-frame). Nothing here is used by the build.

usage: frame-model.py log SOURCE OUTDIR [--nonmatching] [--flags '...']
           compile SOURCE with the logging compiler and the build's flags: OUTDIR/out.log and OUTDIR/x.asm (/FAs)
       frame-model.py show LOG FUNCTION [--refs]
           the function's list (size, references, who's live with whom) and its slots, lowest first
       frame-model.py check LOG FUNCTION
           pack the list as C2 does and compare with the slots the log has
       frame-model.py whatif LOG FUNCTION ID:DELTA[,ID:DELTA...] ...
           the slots again with those variables' reference counts changed, one line per argument
       frame-model.py moves LOG FUNCTION ID,ID,... [ID,ID,... ...]
           which single moves of a variable within the list put each given set of variables in one slot together
       frame-model.py original LISTING PROC DIFF
           each local's offset in ours and in the original, from our /FAs listing and a `try-func.py --diff` of the
           same compile, lined up by instruction: only for a draft whose instructions are the original's

FUNCTION is as the log names it (CPed::ProcessEntityCollision), PROC the decorated name, ID a `frame var` line's id.

The model, from C2.DLL (10777084, 107785cc, 1079d2c0): arguments keep a slot each; every other variable, in the list's
order, goes into the first argument's slot big enough with nothing live alongside it, or else the newest slot made so
far that has nothing live alongside it and is at least half its size, or else a new one; if the new slots come to more
than 128 bytes they're sorted by references * 1000 / size with a quicksort whose pivot is the middle slot. The list
itself (size, then references, then who got to that count first) is the log's. `whatif` makes it again from the log's
walk of the references, taking a reference more to come right after the variable's last and one fewer to be its last.

Not worked out: when a local may take an argument's slot. Letting any local with nothing live alongside gives the logged
frame for 204 of the 234 functions with one in seven files' logs (train, pathfind, Ped, VehicleModelInfo, Weapon,
WaterLevel, PointLights), letting none gives 13 more, and 17 have some locals in arguments' slots and not others.
`check` says which of the two a function follows, the other commands use that one, and all three say so when neither
gives the log's frame.
"""
import collections
import copy
import difflib
import os
import re
import subprocess
import sys

VAR = re.compile(r"frame var id=(\d+) (\S+) size=(\d+) align=(\d+) refs=(\d+) kind=(\d+) live:(.*)")
SLOT = re.compile(r"frame (packed|slot) (\d+) (?:offset=(-?\d+) )?size=(\d+) refs=(\d+) key=(\d+):(.*)")
MEMBER = re.compile(r"(\S+)\[id=(\d+)")


def load(path, function):
    """the function's variables in list order, its slots as logged, and the walk of its references"""
    variables, slots, refs = [], [], ""
    inside = False
    for line in open(path, errors="replace"):
        if "\tframe " not in line:
            continue
        text = line.rstrip("\n").split("\tframe ", 1)[1]
        if text.startswith("refs "):
            if text.startswith("refs " + function + ":"):
                refs = text[len("refs " + function) + 1:].strip()
            continue
        if not text.startswith(("var ", "packed ", "slot ")):
            inside = text.strip() == function
            if inside:
                variables, slots = [], []
            continue
        if not inside:
            continue
        m = VAR.search(line)
        if m:
            variables.append({"id": int(m[1]), "name": m[2], "size": int(m[3]), "refs": int(m[5]), "kind": int(m[6]),
                              "live": {int(x) for x in m[7].split()}})
            continue
        m = SLOT.search(line)
        if m and m[1] == "slot":
            slots.append({"n": int(m[2]), "offset": int(m[3]), "size": int(m[4]), "refs": int(m[5]), "key": int(m[6]),
                          "members": [int(i) for _, i in MEMBER.findall(m[7])]})
    if not variables:
        sys.exit(f"no frame for {function} in {path}: is the name as the log has it, and has it anything in memory?")
    return variables, slots, refs


def pack(variables, share=True):
    """the slots as packed, arguments' first; share says whether a variable may take an argument's slot"""
    slots = []
    for v in variables:
        if v["kind"] == 5:
            slots.append({"members": [v["id"]], "conflict": set(), "size": (v["size"] + 3) & ~3, "refs": 0})
    fixed = len(slots)
    for v in variables:
        if v["kind"] == 5:
            continue
        home = None
        for s in slots[:fixed] if share else []:
            if v["size"] <= s["size"] and v["id"] not in s["conflict"] and not set(s["members"]) & v["live"]:
                home = s
                break
        if home is None:
            for s in reversed(slots[fixed:]):
                if v["size"] > 2 * s["size"] or v["id"] in s["conflict"] or set(s["members"]) & v["live"]:
                    continue
                home = s
                s["refs"] += v["refs"]
                s["size"] = max(s["size"], v["size"])
                break
        if home is None:
            slots.append({"members": [v["id"]], "conflict": set(v["live"]), "size": v["size"], "refs": v["refs"]})
        else:
            home["members"].append(v["id"])
            home["conflict"] |= v["live"]
    return slots, fixed


def key(slot):
    return int(slot["refs"] * 1000 / slot["size"]) if slot["size"] else 0


def quicksort(slots, lo, hi):
    while lo < hi:
        mid = (lo + hi) // 2
        slots[lo], slots[mid] = slots[mid], slots[lo]
        store = lo
        for i in range(lo + 1, hi + 1):
            if key(slots[i]) > key(slots[lo]):
                store += 1
                slots[store], slots[i] = slots[i], slots[store]
        slots[lo], slots[store] = slots[store], slots[lo]
        quicksort(slots, lo, store - 1)
        lo = store + 1


def layout(variables, share=True):
    """the new slots, lowest first"""
    slots, fixed = pack(variables, share)
    slots = list(slots)
    if sum(s["size"] for s in slots[fixed:]) > 0x80:
        quicksort(slots, fixed, len(slots) - 1)
    return slots[fixed:]


def relist(variables, walk):
    """the list as 1075cca1 keeps it, from the walk of the references: a variable goes in after those no bigger than
    it, and each further reference moves it up past those of its size with fewer; None if a name is two variables"""
    by_name = {}
    for v in variables:
        if v["name"] in by_name:
            return None
        by_name[v["name"]] = v
    order, count = [], collections.Counter()
    for name in walk:
        v = by_name.get(name)
        if v is None:
            continue
        count[name] += 1
        if count[name] == 1:
            at = len(order)
            while at > 0 and order[at - 1]["size"] > v["size"]:
                at -= 1
            order.insert(at, v)
            continue
        at = order.index(v)
        while at > 0 and order[at - 1]["size"] == v["size"] and count[order[at - 1]["name"]] < count[name]:
            order[at - 1], order[at] = order[at], order[at - 1]
            at -= 1
    if len(order) != len(variables):
        return None
    return [dict(v, refs=count[v["name"]]) for v in order]


def calibrate(variables, slots):
    """which way of sharing arguments' slots gives the logged frame: True, False, or None when neither does"""
    logged = [sorted(s["members"]) for s in sorted(slots, key=lambda s: s["offset"]) if s["offset"] < 0]
    for share in (True, False):
        if [sorted(s["members"]) for s in layout(copy.deepcopy(variables), share)] == logged:
            return share
    return None


def calibrated(variables, slots):
    share = calibrate(variables, slots)
    if share is None:
        print("note: the model doesn't give this function's logged frame (which locals take an argument's slot isn't fully"
              " worked out), so what follows is a guide only")
        return True
    return share


def short(name):
    return re.sub(r"\$\d*$", "", name).lstrip("_") or name


def line(slots, names):
    return " | ".join("%d/%d %s" % (s["refs"], s["size"], ",".join(short(names[m]) for m in s["members"])) for s in slots)


def command_log(args):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import build
    import vc7
    nonmatching = "--nonmatching" in args
    extra = []
    if "--flags" in args:
        i = args.index("--flags")
        extra = args[i + 1].split()
        del args[i:i + 2]
    args = [a for a in args if a != "--nonmatching"]
    source, out = os.path.abspath(args[0]), os.path.abspath(args[1])
    os.makedirs(out, exist_ok=True)
    toolchain, flags = build.compiler(source)
    flags = flags + (["/DNONMATCHING"] if nonmatching else []) + extra
    includes = [f"/I{vc7.winpath(p)}" for p in build.INCLUDES]
    for name in ("out.log", "x.obj", "x.asm"):
        if os.path.exists(os.path.join(out, name)):
            os.remove(os.path.join(out, name))
    logging = os.path.join(os.path.dirname(os.path.abspath(__file__)), "logging-cl.py")
    result = subprocess.run([sys.executable, logging] + flags + includes +
                            ["/FAs", "/Fax.asm", "/Fox.obj", "/d2Fgout.log", vc7.winpath(source)],
                            cwd=out, capture_output=True, text=True)
    if not os.path.exists(os.path.join(out, "out.log")):
        sys.exit((result.stdout + result.stderr)[-2000:])
    print(os.path.join(out, "out.log"))


def command_show(args):
    variables, slots, refs = load(args[0], args[1])
    names = {v["id"]: v["name"] for v in variables}
    if "--refs" in args:
        print("walk:", refs)
    for v in variables:
        print("%3d %-36s size=%-3d refs=%-3d %s live: %s" % (v["id"], v["name"], v["size"], v["refs"],
              {5: "argument", 4: "local", 3: "temporary"}.get(v["kind"], v["kind"]), " ".join(map(str, sorted(v["live"])))))
    for s in sorted(slots, key=lambda s: s["offset"]):
        print("%6d size=%-3d refs=%-3d key=%-6d %s" % (s["offset"], s["size"], s["refs"], s["key"],
              " ".join(short(names[m]) for m in s["members"])))


def command_check(args):
    variables, slots, _ = load(args[0], args[1])
    names = {v["id"]: v["name"] for v in variables}
    share = calibrate(variables, slots)
    model = [sorted(s["members"]) for s in layout(copy.deepcopy(variables), share is not False)]
    logged = [sorted(s["members"]) for s in sorted(slots, key=lambda s: s["offset"]) if s["offset"] < 0]
    print(len(variables), "variables,", len(model), "new slots in the model,", len(logged), "in the log")
    print("the model's slots and their order are the log's:", model == logged,
          "" if share is not False else "(with no local in an argument's slot)")
    if model != logged:
        for a, b in zip(model, logged):
            if a != b:
                print("  model", [short(names[i]) for i in a], "log", [short(names[i]) for i in b])


def command_whatif(args):
    variables, slots, refs = load(args[0], args[1])
    names = {v["id"]: v["name"] for v in variables}
    share = calibrated(variables, slots)
    print("as logged:", line(layout(copy.deepcopy(variables), share), names))
    walk = refs.split()
    again = relist(variables, walk)
    exact = again is not None and [v["id"] for v in again] == [v["id"] for v in variables]
    if not exact:
        print("note: the walk doesn't give the logged list back, so equal counts keep the log's order here")
    for arg in args[2:]:
        changed = copy.deepcopy(variables)
        tag = []
        new_walk = list(walk)
        for part in arg.split(","):
            vid, delta = (int(x) for x in part.split(":"))
            for v in changed:
                if v["id"] == vid:
                    v["refs"] += delta
            tag.append("%s%+d" % (short(names[vid]), delta))
            # a reference more is taken to come right after the variable's last, one fewer to be its last
            last = len(new_walk) - 1 - new_walk[::-1].index(names[vid]) if names[vid] in new_walk else None
            if last is not None and delta > 0:
                new_walk[last + 1:last + 1] = [names[vid]] * delta
            elif last is not None:
                for _ in range(-delta):
                    if names[vid] in new_walk:
                        del new_walk[len(new_walk) - 1 - new_walk[::-1].index(names[vid])]
        if exact:
            listed = relist(changed, new_walk)
        else:
            order = sorted(range(len(changed)), key=lambda i: (changed[i]["size"], -changed[i]["refs"], i))
            listed = [changed[i] for i in order]
        print(" ".join(tag) + ":", line(layout(listed, share), names))


def command_moves(args):
    variables, slots, _ = load(args[0], args[1])
    names = {v["id"]: v["name"] for v in variables}
    wanted = [frozenset(int(x) for x in a.split(",")) for a in args[2:]]
    sizes = [v["size"] for v in variables]
    share = calibrated(variables, slots)

    def ok(vs):
        slots, fixed = pack(copy.deepcopy(vs), share)
        sets = [frozenset(s["members"]) for s in slots]
        return all(any(w <= s for s in sets) for w in wanted)

    print("as logged:", ok(variables))
    hits = 0
    for i, v in enumerate(variables):
        for to in range(len(variables)):
            if to == i:
                continue
            moved = variables[:i] + variables[i + 1:]
            moved.insert(to, v)
            if [m["size"] for m in moved] != sizes:
                continue
            if ok(moved):
                hits += 1
                after = moved[to + 1]["name"] if to + 1 < len(moved) else "the end"
                print("  %s (%d references) to just ahead of %s (%d)" % (short(v["name"]), v["refs"], short(after),
                      moved[to + 1]["refs"] if to + 1 < len(moved) else 0))
    print(hits, "single moves do it")


def command_original(args):
    listing, proc, diff = args[:3]
    operand = re.compile(r"(\S+?\$\S*?|\$T\d+|tv\d+)\[esp(?:([+-])(\d+))?\]")
    equate = re.compile(r"^(\S+\$\S*|\$T\d+|tv\d+)\s+= (-?\d+)")
    frame, pending, body, inside = {}, {}, [], False
    for text in open(listing, errors="replace"):
        m = equate.match(text)
        if m:
            pending[m[1]] = int(m[2])
            continue
        if text.startswith(proc + " ") or text.startswith(proc + "\t"):
            if "PROC" in text:
                inside, frame = True, pending
                continue
            if "ENDP" in text:
                break
        if inside and text.startswith("\t") and not text.lstrip().startswith(";"):
            found = [(n, (int(k) if k else 0) * (-1 if s == "-" else 1)) for n, s, k in operand.findall(text)]
            if found:
                body.append(found)
        elif not inside and ("PROC" in text or "ENDP" in text):
            pending = {} if "ENDP" in text else pending
    if not body:
        sys.exit(f"{proc} has no named stack operands in {listing}")
    lines = []
    for text in open(diff, errors="replace"):
        if not (text.startswith("      00") or text.startswith("    > 00")):
            continue
        left, _, right = text[6:].partition(" | ")
        lm, rm = re.match(r"(\S+)\s+\S+\s+(.*)", left), re.match(r"(\S+)\s+\S+\s+(.*)", right)
        if not lm or not rm:
            continue
        ours = [int(x, 0) for x in re.findall(r"\[esp \+ (0x[0-9a-f]+|\d+)\]", lm[2])] + ([0] if "[esp]" in lm[2] else [])
        theirs = [int(x, 0) for x in re.findall(r"\[esp \+ (0x[0-9a-f]+|\d+)\]", rm[2])] + ([0] if "[esp]" in rm[2] else [])
        if ours:
            lines.append((ours, theirs))
    # a listing's operand is name[esp+n], n being the frame's size and what's pushed: its esp offset is the name's + n
    a = [frame.get(ops[0][0], 10 ** 6) + ops[0][1] for ops in body]
    b = [ours[0] for ours, _ in lines]
    original = collections.defaultdict(collections.Counter)
    count = 0
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag != "equal":
            continue
        for i, j in zip(range(i1, i2), range(j1, j2)):
            name, k = body[i][0]
            theirs = lines[j][1]
            if theirs and name in frame:
                original[name][theirs[0] - k] += 1
                count += 1
    print(len(body), "instructions with a named stack operand,", len(lines), "in the diff,", count, "lined up")
    for name in sorted(original, key=lambda n: frame[n]):
        seen = dict(original[name])
        print("%6d %-36s original %s%s" % (frame[name], name, seen, "" if list(seen) == [frame[name]] else "   <--"))


COMMANDS = {"log": command_log, "show": command_show, "check": command_check, "whatif": command_whatif,
            "moves": command_moves, "original": command_original}

if __name__ == "__main__":
    if len(sys.argv) < 4 or sys.argv[1] not in COMMANDS:
        sys.exit(__doc__)
    COMMANDS[sys.argv[1]](sys.argv[2:])
