#!/usr/bin/env python3
"""Makes a logging copy of VC7 C2.DLL (13.00.9466): usage patch-c2.py <clean C2.DLL> <output C2.DLL>

C2 has a log behind its option -Fg<file> (cl: /d2Fg<file>), but only opens it for profile-guided modes, which need
pogodb70.dll, and its messages are behind PGO-only paths. This opens that file in a normal compile, flushes after each
message, lets the compiler's own eight inline legality reasons print ("ERR: Pogo wants to inline..."), and adds one line of
our own, marked C2LOG, for each verdict of the non-PGO inline heuristic, which has no message. Without /d2Fg no log is written.

It also logs the table behind the "symbol number mod 64" symptoms (docs/decompiling.md#symbol-numbers): before the
register allocator, each constant and each global's address or memory operand that a function uses gets a temporary, kept
in 64 buckets by the constant's value, or the global's symbol number, mod 64. The temporaries no code ended up using are
then let go bucket by bucket, from 0 to 63, and that order is what changes the function's registers and stack slots. A
"constants" line names the function and a "constant" line follows for each temporary, in that order: refs=0 is one let go.
"""
import hashlib
import struct
import sys

SHA256 = "3755d22dd896ca0045b22b0478d6ad56185d0c98845e2aa2e1d2300460289ad0"
BASE = 0x10700000           # this DLL's sections have file offset == RVA
CAVE = 0x14b820             # zeroes at the end of .text
SCORES = 0x10896ff0         # zeroes at the end of .data's last page: three dwords
FILE = 0x10895f54           # FILE* of the log
PATH = 0x108642a4           # -Fg option value
MODE_A = 0x10861934         # "a"
FOPEN = 0x1084c150          # IAT
FFLUSH = 0x1084c0e4         # IAT
INL_S = 0x1086f5a8          # -inlS value
INL_T = 0x1086f5a4          # -inlT value
SYM_NAME = 0x10770d48       # eax = symbol, one stack argument (0), callee cleans
LOG = 0x1082d14b            # printf-like, caller cleans, does nothing without a log
# the constant and address temporaries: the call that lets the unused ones go, esi = the function, and its loop, ebp = one
CONSTANTS_CALL = 0x1071c9bc
CONSTANTS_RELEASE = 0x10721e55
CONSTANT_LOOP = 0x10721eb5
# the eight legality reasons' "if (mode == 2)" guards, all 2-byte jne
REASON_GUARDS = [0x107ca499, 0x107ca4dc, 0x107ca55d, 0x107ca59b, 0x107ca5bb, 0x107ca63f, 0x107ca667, 0x107ca684]


class Code:
    def __init__(self, va):
        self.va, self.b, self.fix, self.labels, self.short = va, bytearray(), [], {}, []

    def here(self):
        return self.va + len(self.b)

    def raw(self, *v):
        self.b += bytes(v)

    def abs(self, v):
        """a 32-bit absolute operand, which needs a relocation"""
        self.fix.append(self.here())
        self.b += struct.pack("<I", v)

    def rel(self, target):
        self.b += struct.pack("<i", target - self.here() - 4)

    def jmp(self, target):
        self.raw(0xe9); self.rel(target)

    def call(self, target):
        self.raw(0xe8); self.rel(target)

    def je(self, target):
        self.raw(0x0f, 0x84); self.rel(target)

    def short_jump(self, op, label):
        self.raw(op, 0)
        self.short.append((len(self.b), label))

    def label(self, name):
        self.labels[name] = len(self.b)

    def string(self, text):
        va = self.here()
        self.b += text.encode() + b"\0"
        return va

    def finish(self):
        for at, label in self.short:
            self.b[at - 1] = struct.pack("<b", self.labels[label] - at)[0]


def build(cave):
    c = Code(cave)
    site = {}

    fmt_caller = c.string("C2LOG:\tcaller %s")
    fmt_verdict = c.string(" callee %s go=%d cost78=%d size68=%d flags64=%x final=%d early=%d weighted=%d inlS=%d inlT=%d\n")
    fmt_constants = c.string("C2LOG:\tconstants %s\n")
    fmt_constant = c.string("C2LOG:\tconstant bucket=%d id=%d refs=%d kind=%d key=%d %s\n")
    empty = c.string("")
    while c.here() & 3:
        c.raw(0)

    # open the log, if one was asked for and PGO hasn't
    site["open"] = c.here()
    c.raw(0xa1); c.abs(FILE)                    # mov eax, [file]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x75, "opened")                # jne opened
    c.raw(0xa1); c.abs(PATH)                    # mov eax, [path]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "opened")                # je opened
    c.raw(0x68); c.abs(MODE_A)                  # push "a"
    c.raw(0x50)                                 # push eax
    c.raw(0xff, 0x15); c.abs(FOPEN)             # call [fopen]
    c.raw(0x83, 0xc4, 0x08)                     # add esp, 8
    c.raw(0xa3); c.abs(FILE)                    # mov [file], eax
    c.raw(0xb8, 0xff, 0xff, 0xff, 0xff)         # mov eax, -1
    c.raw(0xa3); c.abs(SCORES)                  # no scores yet
    c.raw(0xa3); c.abs(SCORES + 4)
    c.raw(0xa3); c.abs(SCORES + 8)
    c.label("opened")
    c.jmp(0x107ba654)                           # what was called here

    # flush after each print: the tail of the log function, whose result is in eax
    site["flush"] = c.here()
    c.raw(0x83, 0xc4, 0x0c)                     # add esp, 0Ch
    c.raw(0x50)                                 # push eax
    c.raw(0xff, 0x35); c.abs(FILE)              # push [file]
    c.raw(0xff, 0x15); c.abs(FFLUSH)            # call [fflush]
    c.raw(0x59)                                 # pop ecx
    c.raw(0x58)                                 # pop eax
    c.raw(0x5e)                                 # pop esi
    c.raw(0xc3)                                 # ret

    # the score, as each comparison sees it
    site["early"] = c.here()
    c.raw(0x89, 0x15); c.abs(SCORES + 4)        # mov [early], edx
    c.raw(0xa1); c.abs(INL_S)                   # mov eax, [inlS]
    c.jmp(0x1077178f)

    site["weighted"] = c.here()
    c.raw(0xa3); c.abs(SCORES + 8)              # mov [weighted], eax
    c.raw(0x3b, 0x05); c.abs(INL_T)             # cmp eax, [inlT]
    c.jmp(0x10771822)

    site["final"] = c.here()
    c.raw(0x89, 0x35); c.abs(SCORES)            # mov [final], esi
    c.raw(0x8b, 0x0d); c.abs(INL_S)             # mov ecx, [inlS]
    c.jmp(0x10771a3f)

    # the verdict on a call: eax = verdict, esi = call, ebp = caller
    site["verdict"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x8b, 0x0d); c.abs(FILE)              # mov ecx, [file]
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "skip")                  # je skip
    c.raw(0x8b, 0x46, 0x28)                     # mov eax, [esi+28h]
    c.raw(0x80, 0x78, 0x08, 0x04)               # cmp byte ptr [eax+8], 4
    c.short_jump(0x75, "skip")                  # jne skip
    c.raw(0x8b, 0x58, 0x18)                     # mov ebx, [eax+18h]    ; callee
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x45, 0x00)                     # mov eax, [ebp]        ; caller's symbol
    c.call(SYM_NAME)
    c.raw(0x50)                                 # push eax
    c.raw(0x68); c.abs(fmt_caller)              # push fmt
    c.call(LOG)
    c.raw(0x83, 0xc4, 0x08)                     # add esp, 8
    c.raw(0xff, 0x35); c.abs(INL_T)             # push [inlT]
    c.raw(0xff, 0x35); c.abs(INL_S)             # push [inlS]
    c.raw(0xff, 0x35); c.abs(SCORES + 8)        # push [weighted]
    c.raw(0xff, 0x35); c.abs(SCORES + 4)        # push [early]
    c.raw(0xff, 0x35); c.abs(SCORES)            # push [final]
    c.raw(0xff, 0x73, 0x64)                     # push [ebx+64h]
    c.raw(0x0f, 0xb7, 0x43, 0x68)               # movzx eax, word ptr [ebx+68h]
    c.raw(0x50)                                 # push eax
    c.raw(0xff, 0x73, 0x78)                     # push [ebx+78h]
    c.raw(0xff, 0x74, 0x24, 0x3c)               # push saved eax: pushad's slot 1Ch, past eight pushes
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0xc3)                           # mov eax, ebx
    c.call(SYM_NAME)
    c.raw(0x50)                                 # push eax
    c.raw(0x68); c.abs(fmt_verdict)             # push fmt
    c.call(LOG)
    c.raw(0x83, 0xc4, 0x2c)                     # add esp, 2Ch
    c.raw(0xb8, 0xff, 0xff, 0xff, 0xff)         # mov eax, -1
    c.raw(0xa3); c.abs(SCORES)
    c.raw(0xa3); c.abs(SCORES + 4)
    c.raw(0xa3); c.abs(SCORES + 8)
    c.label("skip")
    c.raw(0x61)                                 # popad
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.je(0x107714e7)
    c.raw(0x56)                                 # push esi
    c.jmp(0x10771555)

    # the function whose temporaries follow
    site["constants"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_constants")          # je
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x06)                           # mov eax, [esi]        ; the function's symbol
    c.call(SYM_NAME)
    c.raw(0x50)                                 # push eax
    c.raw(0x68); c.abs(fmt_constants)           # push fmt
    c.call(LOG)
    c.raw(0x83, 0xc4, 0x08)                     # add esp, 8
    c.label("no_constants")
    c.raw(0x61)                                 # popad
    c.jmp(CONSTANTS_RELEASE)                    # what was called here, which returns past the call

    # one temporary: ebp = it, [ebp+28h] = the operand it stands for, [ebp+34h] = its id and use count
    site["constant"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_constant")           # je
    c.raw(0x8b, 0x4d, 0x28)                     # mov ecx, [ebp+28h]    ; the operand
    c.raw(0x8b, 0x41, 0x18)                     # mov eax, [ecx+18h]    ; a constant's value, or a symbol
    c.raw(0x0f, 0xb6, 0x51, 0x08)               # movzx edx, byte ptr [ecx+8]   ; its kind
    c.raw(0x83, 0xfa, 0x07)                     # cmp edx, 7
    c.short_jump(0x75, "symbol")                # jne symbol
    c.raw(0x68); c.abs(empty)                   # push ""
    c.raw(0x50)                                 # push eax              ; the key is the value
    c.short_jump(0xeb, "print")                 # jmp print
    c.label("symbol")
    c.raw(0x83, 0xfa, 0x03)                     # cmp edx, 3
    c.short_jump(0x75, "named")                 # jne named
    c.raw(0x8b, 0x40, 0x08)                     # mov eax, [eax+8]
    c.raw(0x8b, 0x00)                           # mov eax, [eax]
    c.label("named")
    c.raw(0x8b, 0xd8)                           # mov ebx, eax          ; which the name call keeps
    c.raw(0x52)                                 # push edx
    c.raw(0x6a, 0x00)                           # push 0
    c.call(SYM_NAME)
    c.raw(0x5a)                                 # pop edx
    c.raw(0x50)                                 # push eax              ; the name
    c.raw(0xff, 0x73, 0x28)                     # push [ebx+28h]        ; the key is its symbol number
    c.label("print")
    c.raw(0x52)                                 # push edx              ; kind
    c.raw(0x8b, 0x45, 0x34)                     # mov eax, [ebp+34h]
    c.raw(0xff, 0x70, 0x14)                     # push [eax+14h]        ; uses
    c.raw(0xff, 0x30)                           # push [eax]            ; id
    c.raw(0x8b, 0x44, 0x24, 0x44)               # mov eax, [esp+44h]    ; the bucket's offset: its slot 10h, past pushad and four
    c.raw(0xc1, 0xe8, 0x02)                     # shr eax, 2
    c.raw(0x50)                                 # push eax
    c.raw(0x68); c.abs(fmt_constant)            # push fmt
    c.call(LOG)
    c.raw(0x83, 0xc4, 0x1c)                     # add esp, 1Ch
    c.label("no_constant")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0x45, 0x34)                     # mov eax, [ebp+34h]    ; what was here
    c.raw(0x83, 0x78, 0x14, 0x01)               # cmp dword ptr [eax+14h], 1
    c.jmp(CONSTANT_LOOP + 7)
    c.finish()
    return c, site


def main():
    src, dst = sys.argv[1:3]
    data = bytearray(open(src, "rb").read())
    have = hashlib.sha256(data).hexdigest()
    if have != SHA256:
        sys.exit(f"unexpected C2.DLL: {have}, wanted {SHA256}")
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    sections = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
    directory = pe + 24 + 96 + 5 * 8
    reloc_rva, reloc_size = struct.unpack_from("<II", data, directory)

    cave, site = build(BASE + CAVE)
    if any(data[CAVE:CAVE + len(cave.b)]):
        sys.exit("the cave isn't free")
    data[CAVE:CAVE + len(cave.b)] = cave.b

    def relocation_off(rva):
        at = reloc_rva
        while at < reloc_rva + reloc_size:
            page, size = struct.unpack_from("<II", data, at)
            for item in range(at + 8, at + size, 2):
                entry = struct.unpack_from("<H", data, item)[0]
                if entry >> 12 == 3 and page + (entry & 0xfff) == rva:
                    struct.pack_into("<H", data, item, 0)
                    return
            at += size

    def jump(va, op, target, expect):
        o = va - BASE
        if bytes(data[o:o + len(expect)]) != expect:
            sys.exit(f"bytes at {va:x} aren't what's expected")
        for rva in range(o + 1, o + len(expect) - 3):
            relocation_off(rva)
        data[o:o + len(expect)] = (bytes([op]) + struct.pack("<i", target - va - 5)).ljust(len(expect), b"\x90")

    def le(v):
        return struct.pack("<I", v)

    jump(0x107ba628, 0xe8, site["open"], b"\xe8\x27\x00\x00\x00")
    jump(0x1082d1cb, 0xe9, site["flush"], b"\x83\xc4\x0c\x5e\xc3")
    jump(0x1077178a, 0xe9, site["early"], b"\xa1" + le(INL_S))
    jump(0x1077181c, 0xe9, site["weighted"], b"\x3b\x05" + le(INL_T))
    jump(0x10771a39, 0xe9, site["final"], b"\x8b\x0d" + le(INL_S))
    jump(0x10771550, 0xe9, site["verdict"], b"\x85\xc0\x74\x93\x56")
    jump(CONSTANTS_CALL, 0xe8, site["constants"], b"\xe8" + struct.pack("<i", CONSTANTS_RELEASE - CONSTANTS_CALL - 5))
    jump(CONSTANT_LOOP, 0xe9, site["constant"], b"\x8b\x45\x34\x83\x78\x14\x01")
    for va in REASON_GUARDS:
        o = va - BASE
        if data[o] != 0x75:
            sys.exit(f"{va:x} isn't a jne")
        data[o:o + 2] = b"\x90\x90"

    # the mapped sizes have to cover what's been added
    for i in range(8):
        header = sections + i * 40
        name = data[header:header + 8].rstrip(b"\0")
        if name == b".text":
            struct.pack_into("<I", data, header + 8, 0x14b000)
        elif name == b".data":
            struct.pack_into("<I", data, header + 8, 0x33000)

    # relocations for the cave, in case the DLL's not loaded at its preferred base
    pages = sorted({(v - BASE) & ~0xfff for v in cave.fix})
    at = reloc_rva + reloc_size
    for page in pages:
        items = [0x3000 | ((v - BASE) & 0xfff) for v in cave.fix if (v - BASE) & ~0xfff == page]
        if len(items) & 1:
            items.append(0)
        block = struct.pack("<II", page, 8 + 2 * len(items)) + struct.pack(f"<{len(items)}H", *items)
        data[at:at + len(block)] = block
        at += len(block)
    struct.pack_into("<I", data, directory + 4, at - reloc_rva)
    for i in range(8):
        header = sections + i * 40
        if data[header:header + 8].rstrip(b"\0") == b".reloc":
            struct.pack_into("<I", data, header + 8, max(struct.unpack_from("<I", data, header + 8)[0], at - reloc_rva))

    open(dst, "wb").write(data)
    print(f"{dst}: sha256 {hashlib.sha256(data).hexdigest()}, cave ends at {cave.here():x}")


main()
