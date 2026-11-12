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

And the register allocator's choices (docs/decompiling.md#the-register-allocator): a "colour" line names the function,
a "node" line gives each live range as it's taken off the list sorted by priority, with its free registers, and a "pick"
line the score of each, and the one chosen, or a "memory", "none" or "later" line says why it got none here.
"""
import hashlib
import struct
import sys

SHA256 = "3755d22dd896ca0045b22b0478d6ad56185d0c98845e2aa2e1d2300460289ad0"
BASE = 0x10700000           # this DLL's sections have file offset == RVA
CAVE = 0x14b820             # zeroes at the end of .text
TEXT_END = 0x14c000         # where .rdata starts
SCORES = 0x10896ff0         # zeroes at the end of .data's last page: three dwords
FILE = 0x10895f54           # FILE* of the log
PATH = 0x108642a4           # -Fg option value
MODE_A = 0x10861934         # "a"
FOPEN = 0x1084c150          # IAT
FFLUSH = 0x1084c0e4         # IAT
INL_S = 0x1086f5a8          # -inlS value
INL_T = 0x1086f5a4          # -inlT value
SYM_NAME = 0x10770d48       # eax = symbol, one stack argument (0), callee cleans
NAME_TEXT = 0x1077c653      # esi = a name, returns its text, as the listing shows it
LOG = 0x1082d14b            # printf-like, caller cleans, does nothing without a log
# the constant and address temporaries: the call that lets the unused ones go, esi = the function, and its loop, ebp = one
CONSTANTS_CALL = 0x1071c9bc
CONSTANTS_RELEASE = 0x10721e55
CONSTANT_LOOP = 0x10721eb5
# the register allocator (P2\color.c), 1072311b: for each register class it sorts the live ranges by priority and
# gives each in turn the free register with the lowest score, the class's order breaking ties
COLOUR_START = 0x10723145   # ebp = the function, once there's something to colour
COLOUR_NODE = 0x10723016    # ebp = the live range just taken off the sorted list, [esp+1ch] = its class
COLOUR_PICK = 0x10727f90    # ebx = the register chosen, [esp+20h] = the live range
COLOUR_MEMORY = 0x1072346c  # ebp = a live range left in memory, its weight not being positive
COLOUR_NONE = 0x107234a2    # ebp = a live range with no register free
COLOUR_LATER = 0x10722eff   # ebp = a live range put back in the list
NO_FREE = 0x107ad61d        # what COLOUR_NONE calls
CLASS = 0x10896ffc          # the class being coloured, after SCORES
CLASS_ORDER = 0x10853194    # per class, the registers it can have, zero-ended, in the order ties go
REG_SCORE = 0x1086e28c      # the score of each register for the live range being given one
REG_NAME = 0x1085e920       # the name of each register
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

    colour(c, site)
    c.finish()
    return c, site


def colour(c, site):
    """The register allocator's choices: a "colour" line names the function, a "node" line follows for each live range
    as it's taken off the list sorted by priority, and a "pick" line with the score of each free register, or a line
    saying why it got none."""
    fmt_colour = c.string("C2LOG:\tcolour %s\n")
    fmt_node = c.string("C2LOG:\tnode class=%d id=%d")
    fmt_name = c.string(" %s")
    fmt_tv = c.string(" tv%d")
    fmt_numbers = c.string(" prio=%d order=%d weight=%d free:")
    fmt_prefer = c.string(" prefer:")
    fmt_preference = c.string(" %s:%d")
    fmt_score = c.string(" %s=%d")
    fmt_pick = c.string("C2LOG:\tpick id=%d")
    fmt_chosen = c.string(" -> %s\n")
    fmt_memory = c.string("C2LOG:\tmemory id=%d\n")
    fmt_none = c.string("C2LOG:\tnone id=%d\n")
    fmt_later = c.string("C2LOG:\tlater id=%d\n")
    newline = c.string("\n")
    while c.here() & 3:
        c.raw(0)

    def log(fmt, arguments):
        c.raw(0x68); c.abs(fmt)                 # push fmt
        c.call(LOG)
        c.raw(0x83, 0xc4, 4 * arguments + 4)    # add esp, ...

    # eax = a live range: prints its symbol's name, as the listing does, or tv<n> for one of C2's own temporaries
    site["name"] = c.here()
    c.raw(0x8b, 0x00)                           # mov eax, [eax]        ; its symbol
    c.raw(0x8b, 0x48, 0x08)                     # mov ecx, [eax+8]
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "own")                   # je own
    c.raw(0x8b, 0xc1)                           # mov eax, ecx
    c.label("own")
    c.raw(0x8b, 0x08)                           # mov ecx, [eax]
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "temporary")             # je temporary
    c.raw(0x56)                                 # push esi
    c.raw(0x8b, 0xf1)                           # mov esi, ecx
    c.call(NAME_TEXT)
    c.raw(0x5e)                                 # pop esi
    c.raw(0x50)                                 # push eax
    log(fmt_name, 1)
    c.raw(0xc3)                                 # ret
    c.label("temporary")
    c.raw(0xff, 0x70, 0x1c)                     # push [eax+1Ch]
    log(fmt_tv, 1)
    c.raw(0xc3)                                 # ret

    # esi = a live range, ebx = 0 for the names of its free registers, 1 for their scores, in the class's order
    site["registers"] = c.here()
    c.raw(0xa1); c.abs(CLASS)                   # mov eax, [class]
    c.raw(0x8b, 0x3c, 0x85); c.abs(CLASS_ORDER) # mov edi, [order + eax*4]
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x74, "registers_end")         # je
    c.label("register")
    c.raw(0x8b, 0x17)                           # mov edx, [edi]
    c.raw(0x85, 0xd2)                           # test edx, edx
    c.short_jump(0x74, "registers_end")         # je
    c.raw(0x8b, 0x46, 0x20)                     # mov eax, [esi+20h]    ; the free set, a sorted list of 32-bit words
    c.raw(0x8b, 0x00)                           # mov eax, [eax]
    c.raw(0x8b, 0xca)                           # mov ecx, edx
    c.raw(0x83, 0xe1, 0xe0)                     # and ecx, -32
    c.label("word")
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "next_register")         # je
    c.raw(0x39, 0x08)                           # cmp [eax], ecx
    c.short_jump(0x74, "found")                 # je
    c.short_jump(0x77, "next_register")         # ja
    c.raw(0x8b, 0x40, 0x04)                     # mov eax, [eax+4]
    c.short_jump(0xeb, "word")                  # jmp
    c.label("found")
    c.raw(0x8b, 0x40, 0x08)                     # mov eax, [eax+8]
    c.raw(0x8b, 0xca)                           # mov ecx, edx
    c.raw(0x83, 0xe1, 0x1f)                     # and ecx, 31
    c.raw(0x0f, 0xa3, 0xc8)                     # bt eax, ecx
    c.short_jump(0x73, "next_register")         # jnc
    c.raw(0x85, 0xdb)                           # test ebx, ebx
    c.short_jump(0x74, "plain")                 # je
    c.raw(0xff, 0x34, 0x95); c.abs(REG_SCORE)   # push [score + edx*4]
    c.raw(0xff, 0x34, 0x95); c.abs(REG_NAME)    # push [name + edx*4]
    log(fmt_score, 2)
    c.short_jump(0xeb, "next_register")
    c.label("plain")
    c.raw(0xff, 0x34, 0x95); c.abs(REG_NAME)    # push [name + edx*4]
    log(fmt_name, 1)
    c.label("next_register")
    c.raw(0x83, 0xc7, 0x04)                     # add edi, 4
    c.short_jump(0xeb, "register")
    c.label("registers_end")
    c.raw(0xc3)                                 # ret

    site["colour"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_colour")             # je
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x45, 0x00)                     # mov eax, [ebp]        ; the function's symbol
    c.call(SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_colour, 1)
    c.label("no_colour")
    c.raw(0x61)                                 # popad
    c.raw(0xa1); c.abs(0x1086cb68)              # what was here: mov eax, [1086cb68h]
    c.jmp(COLOUR_START + 5)

    site["node"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.je(0)                                     # je no_node, placed below
    no_node = len(c.b)
    c.raw(0x8b, 0x44, 0x24, 0x3c)               # mov eax, [esp+3Ch]    ; the class: its slot 1Ch, past pushad
    c.raw(0xa3); c.abs(CLASS)                   # mov [class], eax
    c.raw(0xff, 0x75, 0x1c)                     # push [ebp+1Ch]        ; the live range's number
    c.raw(0x50)                                 # push eax
    log(fmt_node, 2)
    c.raw(0x8b, 0xc5)                           # mov eax, ebp
    c.call(site["name"])
    c.raw(0x8b, 0x6c, 0x24, 0x08)               # mov ebp, [esp+8]      ; pushad's, in case that changed it
    c.raw(0xff, 0x75, 0x40)                     # push [ebp+40h]        ; weight
    c.raw(0xff, 0x75, 0x44)                     # push [ebp+44h]        ; order, which breaks a tie in priority
    c.raw(0xff, 0x75, 0x0c)                     # push [ebp+0Ch]        ; priority
    log(fmt_numbers, 3)
    c.raw(0x8b, 0xf5)                           # mov esi, ebp
    c.raw(0x33, 0xdb)                           # xor ebx, ebx
    c.call(site["registers"])
    c.raw(0x8b, 0x75, 0x38)                     # mov esi, [ebp+38h]    ; the registers it would like, and how much
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x74, "no_preference")         # je
    log(fmt_prefer, 0)
    c.label("preference")
    c.raw(0xff, 0x76, 0x08)                     # push [esi+8]
    c.raw(0x8b, 0x46, 0x04)                     # mov eax, [esi+4]      ; a register symbol
    c.raw(0x8b, 0x40, 0x1c)                     # mov eax, [eax+1Ch]    ; its number
    c.raw(0xff, 0x34, 0x85); c.abs(REG_NAME)    # push [name + eax*4]
    log(fmt_preference, 2)
    c.raw(0x8b, 0x36)                           # mov esi, [esi]
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x75, "preference")            # jne
    c.label("no_preference")
    log(newline, 0)
    struct.pack_into("<i", c.b, no_node - 4, len(c.b) - no_node)
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0x45, 0x40)                     # what was here: mov eax, [ebp+40h]
    c.raw(0x3b, 0xc7)                           # cmp eax, edi
    c.jmp(COLOUR_NODE + 5)

    site["pick"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_pick")               # je
    c.raw(0x8b, 0x74, 0x24, 0x40)               # mov esi, [esp+40h]    ; the live range: its slot 20h, past pushad
    c.raw(0xff, 0x76, 0x1c)                     # push [esi+1Ch]
    log(fmt_pick, 1)
    c.raw(0xbb, 1, 0, 0, 0)                     # mov ebx, 1
    c.call(site["registers"])
    c.raw(0x8b, 0x44, 0x24, 0x10)               # mov eax, [esp+10h]    ; the register chosen, pushad's ebx
    c.raw(0xff, 0x34, 0x85); c.abs(REG_NAME)    # push [name + eax*4]
    log(fmt_chosen, 1)
    c.label("no_pick")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0x44, 0x24, 0x20)               # what was here: mov eax, [esp+20h]
    c.raw(0x8b, 0x50, 0x20)                     # mov edx, [eax+20h]
    c.jmp(COLOUR_PICK + 7)

    def outcome(name, fmt):
        site[name] = c.here()
        c.raw(0x60)                             # pushad
        c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00)
        c.short_jump(0x74, "no_" + name)        # je
        c.raw(0xff, 0x75, 0x1c)                 # push [ebp+1Ch]
        log(fmt, 1)
        c.label("no_" + name)
        c.raw(0x61)                             # popad

    outcome("memory", fmt_memory)
    c.raw(0x8b, 0x44, 0x24, 0x24)               # what was here: mov eax, [esp+24h]
    c.raw(0x53)                                 # push ebx
    c.jmp(COLOUR_MEMORY + 5)
    outcome("none", fmt_none)
    c.raw(0x8b, 0xc3)                           # what was here: mov eax, ebx
    c.raw(0x8b, 0xcd)                           # mov ecx, ebp
    c.call(NO_FREE)
    c.jmp(COLOUR_NONE + 9)
    outcome("later", fmt_later)
    c.raw(0x8b, 0x3d); c.abs(0x1086e3c0)        # what was here: mov edi, [1086e3c0h]
    c.jmp(COLOUR_LATER + 6)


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
    if any(data[CAVE:CAVE + len(cave.b)]) or CAVE + len(cave.b) > TEXT_END:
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
    jump(COLOUR_START, 0xe9, site["colour"], b"\xa1" + le(0x1086cb68))
    jump(COLOUR_NODE, 0xe9, site["node"], b"\x8b\x45\x40\x3b\xc7")
    jump(COLOUR_PICK, 0xe9, site["pick"], b"\x8b\x44\x24\x20\x8b\x50\x20")
    jump(COLOUR_MEMORY, 0xe9, site["memory"], b"\x8b\x44\x24\x24\x53")
    jump(COLOUR_NONE, 0xe9, site["none"], b"\x8b\xc3\x8b\xcd\xe8" + struct.pack("<i", NO_FREE - COLOUR_NONE - 9))
    jump(COLOUR_LATER, 0xe9, site["later"], b"\x8b\x3d" + le(0x1086e3c0))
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
