#!/usr/bin/env python3
"""Makes a logging copy of VC7 C2.DLL (13.00.9466) or VC6's: usage patch-c2.py <clean C2.DLL> <output C2.DLL>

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

In a section of its own (.c2x87), the x87 stack's allocator (docs/decompiling.md#the-x87-stack): an "x87 colour" line names
the function, an "x87 memory" line gives each floating-point live range left in memory and an "x87 node" line each one
taken off the sorted list, kept on the stack or spilled. And the scheduler (docs/decompiling.md#the-scheduler): a "sched"
line names the function, a "sched region" line starts each region it schedules, a "sched node" line gives each instruction
with its priority, what that's made of and the instructions that depend on it, and a "sched cycle" line each cycle's ready
list and what it issued.

In another section of its own (.c2blk), the block layout's decisions (docs/decompiling.md#the-block-layout): a "blocks"
line for each merge of two copies of the same instructions (cross-jumping), each jump sent to another label and the rule
that did it, each block moved after a jump, each jcc inverted and each block considered for copying in place of a jump to
it, and the order of the labels before the optimiser, after register allocation and before the function is written out.

In a third section of its own (.c2ord), the order of a commutative operation's operands
(docs/decompiling.md#operand-order): a "commute" line each time the optimiser sorts the operands of an add, a multiply,
an and, an or or an xor, with each operand's rank, which decides it, and a "commute ... lower" line each time the float
lowering puts a first operand reached through a pointer last.

In a fourth section of its own (.c2frm), the frame's layout (docs/decompiling.md#the-frame): a "frame ... var" line for
each variable kept in memory as it's given a stack slot, in the order they're taken (size, then references), with the
slots it couldn't share and why and the slot it got, a "frame ... slots" line with the bytes that come to, "again" and
"sort" lines when the slots are made again or sorted, a "frame ... slot" line for each slot's offset followed by a
"frame ... place" line for each variable in it, and a "frame ... size" line for the frame's size.

It takes VC6's C2.DLL (13.00.9044, RenderWare's) too, told apart by its hash: that copy logs the same constants and register
allocator lines, behind /d2db<file> as it has no -Fg, and before the "node" lines a "block" line for each block's weight
with a "uses" or "live" line for each priority it changes. And its own inliner's decisions, which is another than cl 13's
(docs/decompiling.md#vc6s-inliner): an "inline" line for each function with its size and its budget, a "caller" line for
the verdict on each call with the sizes it compares, and a "call" line for what became of it. It has no x87, scheduler,
block layout, operand order or frame lines.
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


# ---- the x87 stack and the scheduler (lgx87) ----------------------------------------------------------------------------
# These hooks have a section of their own, .c2x87, added after the image's last, so they don't need room in the .text cave.
# Each prints with the cave's LOG, and does nothing without a log.
OPCODES = 584               # machine opcodes, which the listing can print; above them are the IL's
LIST_FILE = 0x108707dc      # the listing's FILE*, which its printf (107fba7d) writes to
LIST_SEGMENT = 0x108707e0   # the segment it last wrote: unless it's SEGMENT, the listing starts another
SEGMENT = 0x10870cfc
LIST_COLUMN = 0x1086c674    # the listing's column, for its tabs
LIST_INSTRUCTION = 0x10814955   # eax = a machine instruction, one stack argument: prints it as the listing does
# the x87 stack's allocator (107a4e49, in P2\color.c), which the register allocator calls for the floating-point live
# ranges: they're sorted by priority as the integer ones are (107a4c62), those whose weight isn't positive are left in
# memory (107a425e), and the rest are taken off one at a time and kept on the x87 stack if 107a6041 says they can be,
# or else spilled, and the allocator starts again
X87_CALL = 0x107234e9       # the call, ebp = the function
X87 = 0x107a4e49
X87_MEMORY = 0x107a4296     # esi = a live range left in memory, its weight not being positive
X87_MEMORY_SAME = 0x107a4251    # where the cmp/je there goes
X87_MEMORY_NEXT = 0x107a429c
X87_STACK = 0x107a4ef2      # eax = 107a6041's verdict on the live range edi, nonzero to keep it on the stack
X87_SPILL = 0x107a51bf      # where a zero verdict goes
X87_KEEP = 0x107a4efa


class NearCode(Code):
    """Code whose jumps to labels are all near ones: short_jump's jmp and jcc become their rel32 forms"""

    def __init__(self, va):
        super().__init__(va)
        self.near = []

    def short_jump(self, op, label):
        self.near_jump(0xe9 if op == 0xeb else op + 0x10, label)

    def near_jump(self, op, label):
        self.raw(*((op,) if op == 0xe9 else (0x0f, op)), 0, 0, 0, 0)
        self.near.append((len(self.b), label))

    def finish(self):
        super().finish()
        for at, label in self.near:
            struct.pack_into("<i", self.b, at - 4, self.labels[label] - at)


def x87_sched(c, site, name):
    """The x87 stack's allocator and the scheduler: name is the cave's, which prints a live range's name"""
    newline = c.string("\n")
    while c.here() & 15:
        c.raw(0)

    def log(fmt, arguments):
        c.raw(0x68); c.abs(fmt)                 # push fmt
        c.call(LOG)
        c.raw(0x83, 0xc4, 4 * arguments + 4)    # add esp, ...

    def start(skip):
        c.raw(0x60)                             # pushad
        c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
        c.short_jump(0x74, skip)                # je skip

    # edi = a machine instruction: prints it as the listing would, and a newline, by lending the listing the log's FILE
    site["print"] = c.here()
    c.raw(0xff, 0x35); c.abs(LIST_FILE)         # push [list file]
    c.raw(0xff, 0x35); c.abs(LIST_SEGMENT)      # push [its segment]
    c.raw(0xff, 0x35); c.abs(LIST_COLUMN)       # push [its column]
    c.raw(0xa1); c.abs(FILE)                    # mov eax, [file]
    c.raw(0xa3); c.abs(LIST_FILE)               # mov [list file], eax
    c.raw(0xa1); c.abs(SEGMENT)                 # mov eax, [segment]
    c.raw(0xa3); c.abs(LIST_SEGMENT)            # mov [its segment], eax
    c.raw(0xc7, 0x05); c.abs(LIST_COLUMN); c.raw(0, 0, 0, 0)    # mov [column], 0
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.raw(0x6a, 0x00)                           # push 0
    c.call(LIST_INSTRUCTION)
    log(newline, 0)
    c.raw(0x8f, 0x05); c.abs(LIST_COLUMN)       # pop [column]
    c.raw(0x8f, 0x05); c.abs(LIST_SEGMENT)      # pop [segment]
    c.raw(0x8f, 0x05); c.abs(LIST_FILE)         # pop [list file]
    c.raw(0xc3)                                 # ret

    x87(c, site, name, log, start, newline)
    sched(c, site, log, start, newline)


def x87(c, site, name, log, start, newline):
    fmt_colour = c.string("C2LOG:\tx87 colour %s\n")
    fmt_memory = c.string("C2LOG:\tx87 memory id=%d")
    fmt_weight = c.string(" weight=%d\n")
    fmt_node = c.string("C2LOG:\tx87 node id=%d")
    fmt_numbers = c.string(" prio=%d order=%d weight=%d")
    fmt_stack = c.string(" -> stack\n")
    fmt_spill = c.string(" -> spill\n")

    site["x87"] = c.here()
    start("no_x87")
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x45, 0x00)                     # mov eax, [ebp]        ; the function's symbol
    c.call(SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_colour, 1)
    c.label("no_x87")
    c.raw(0x61)                                 # popad
    c.jmp(X87)

    site["x87_memory"] = c.here()
    start("no_x87_memory")
    c.raw(0xff, 0x76, 0x1c)                     # push [esi+1Ch]        ; the live range's number
    log(fmt_memory, 1)
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(name)
    c.raw(0x8b, 0x74, 0x24, 0x04)               # mov esi, [esp+4]      ; pushad's, in case that changed it
    c.raw(0xff, 0x76, 0x40)                     # push [esi+40h]        ; weight
    log(fmt_weight, 1)
    c.label("no_x87_memory")
    c.raw(0x61)                                 # popad
    c.raw(0x3b, 0x74, 0x24, 0x30)               # what was here: cmp esi, [esp+30h]
    c.raw(0x0f, 0x84); c.rel(X87_MEMORY_SAME)   # je
    c.jmp(X87_MEMORY_NEXT)

    site["x87_stack"] = c.here()
    start("no_x87_stack")
    c.raw(0xff, 0x77, 0x1c)                     # push [edi+1Ch]
    log(fmt_node, 1)
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.call(name)
    c.raw(0x8b, 0x3c, 0x24)                     # mov edi, [esp]        ; pushad's
    c.raw(0xff, 0x77, 0x40)                     # push [edi+40h]        ; weight
    c.raw(0xff, 0x77, 0x44)                     # push [edi+44h]        ; order
    c.raw(0xff, 0x77, 0x0c)                     # push [edi+0Ch]        ; priority
    log(fmt_numbers, 3)
    c.raw(0x83, 0x7c, 0x24, 0x1c, 0x00)         # cmp dword ptr [esp+1Ch], 0   ; pushad's eax, the verdict
    c.short_jump(0x74, "x87_spill")
    log(fmt_stack, 0)
    c.short_jump(0xeb, "no_x87_stack")
    c.label("x87_spill")
    log(fmt_spill, 0)
    c.label("no_x87_stack")
    c.raw(0x61)                                 # popad
    c.raw(0x85, 0xc0)                           # what was here: test eax, eax
    c.raw(0x0f, 0x84); c.rel(X87_SPILL)         # je
    c.jmp(X87_KEEP)


# the scheduler (10760964): per region of a block (1075f2df), 10750f38 builds a dependence graph, 1075f8e0 gives each node
# a priority from its features and a weight table chosen by the target CPU, and 1075f614 issues the nodes cycle by cycle,
# 1075f7be taking them off a ready list sorted by priority, a tie going to the one first in the block
SCHED_CALL = 0x10761317     # the scheduler's call, edi = the function
SCHED = 0x10760964
SCHED_REGION_CALL = 0x1076091a  # the call that issues a region's nodes, eax = the region: its first node and its end
SCHED_ISSUE = 0x1075f614
SCHED_PICK_CALL = 0x1075f6be    # the call that picks the nodes issued in a cycle, one stack argument, the cycle
SCHED_PICK = 0x1075f7be
SCHED_PICKED = 0x108957e0   # the nodes it picked, as many as it returns
SCHED_READY = 0x108957f8    # the ready list, linked through a node's +10h, sorted by priority
SCHED_END = 0x108957d8      # the region's end, which ends the ready list too
SCHED_CYCLE = 0x108957cc
SCHED_WEIGHTS = 0x10895660  # the shifts for each feature of the priority, seven signed words
SCHED_WIDTH = 0x1089566c    # how many it issues in a cycle, a word
# a node: +0 the next, +0Ch its successors (an edge: +0 the next, +0Ch the node, word +14h the latency), +1Ch the
# instruction, word +22h its successors' count, +28h the priority, +2Ch the priority now, +30h the cycle it's ready in,
# word +34h its height (the longest path to the region's end), word +36h its place in the block, byte +3Ch flags


def sched(c, site, log, start, newline):
    fmt_function = c.string("C2LOG:\tsched %s\n")
    fmt_region = c.string("C2LOG:\tsched region weights=%d,%d,%d,%d,%d,%d,%d width=%d\n")
    fmt_node = c.string("C2LOG:\tsched node n=%d prio=%d height=%d succs=%d flags=%x")
    fmt_succ_head = c.string(" succ:")
    fmt_pair = c.string(" %d/%d")
    fmt_number = c.string(" #%d\n")
    fmt_cycle = c.string("C2LOG:\tsched cycle=%d ready:")
    fmt_ready = c.string(" %d/%d@%d")
    fmt_picked_head = c.string(" ->")
    fmt_picked = c.string(" %d")

    # the function being scheduled
    site["sched"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_sched")
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x07)                           # mov eax, [edi]        ; the function's symbol
    c.call(SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_function, 1)
    c.label("no_sched")
    c.raw(0x61)                                 # popad
    c.jmp(SCHED)

    # a region's nodes, with their priorities, before they're issued
    site["sched_region"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_region")
    c.raw(0x8b, 0xd8)                           # mov ebx, eax          ; the region
    c.raw(0x0f, 0xbf, 0x05); c.abs(SCHED_WIDTH) # movsx eax, word ptr [width]
    c.raw(0x50)                                 # push eax
    c.raw(0x8b, 0x0d); c.abs(SCHED_WEIGHTS)     # mov ecx, [weights]
    for i in reversed(range(7)):
        c.raw(0x0f, 0xbf, 0x41, 2 * i)          # movsx eax, word ptr [ecx+2*i]
        c.raw(0x50)                             # push eax
    log(fmt_region, 8)
    c.raw(0x8b, 0x33)                           # mov esi, [ebx]        ; the first node
    c.label("node")
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x74, "no_region")
    c.raw(0x3b, 0x73, 0x04)                     # cmp esi, [ebx+4]
    c.short_jump(0x74, "no_region")
    c.raw(0x0f, 0xb6, 0x46, 0x3c)               # movzx eax, byte ptr [esi+3Ch]   ; flags
    c.raw(0x50)                                 # push eax
    c.raw(0x0f, 0xb7, 0x46, 0x22)               # movzx eax, word ptr [esi+22h]   ; successors
    c.raw(0x50)                                 # push eax
    c.raw(0x0f, 0xb7, 0x46, 0x34)               # movzx eax, word ptr [esi+34h]   ; height
    c.raw(0x50)                                 # push eax
    c.raw(0xff, 0x76, 0x28)                     # push [esi+28h]                  ; priority
    c.raw(0x0f, 0xb7, 0x46, 0x36)               # movzx eax, word ptr [esi+36h]   ; place
    c.raw(0x50)                                 # push eax
    log(fmt_node, 5)
    c.raw(0x8b, 0x7e, 0x0c)                     # mov edi, [esi+0Ch]    ; its successors
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x74, "no_successor")
    log(fmt_succ_head, 0)
    c.label("successor")
    c.raw(0x0f, 0xb7, 0x47, 0x14)               # movzx eax, word ptr [edi+14h]   ; latency
    c.raw(0x50)                                 # push eax
    c.raw(0x8b, 0x47, 0x0c)                     # mov eax, [edi+0Ch]
    c.raw(0x0f, 0xb7, 0x40, 0x36)               # movzx eax, word ptr [eax+36h]   ; its place
    c.raw(0x50)                                 # push eax
    log(fmt_pair, 2)
    c.raw(0x8b, 0x3f)                           # mov edi, [edi]
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x75, "successor")
    c.label("no_successor")
    c.raw(0x8b, 0x7e, 0x1c)                     # mov edi, [esi+1Ch]    ; the instruction
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x74, "no_instruction")
    c.raw(0x8b, 0x47, 0x04)                     # mov eax, [edi+4]
    c.raw(0x3d); c.raw(*struct.pack("<I", OPCODES))  # cmp eax, OPCODES
    c.short_jump(0x73, "opcode")
    c.call(site["print"])
    c.short_jump(0xeb, "next_node")
    c.label("opcode")
    c.raw(0x50)                                 # push eax
    log(fmt_number, 1)
    c.short_jump(0xeb, "next_node")
    c.label("no_instruction")
    log(newline, 0)
    c.label("next_node")
    c.raw(0x8b, 0x36)                           # mov esi, [esi]
    c.short_jump(0xeb, "node")
    c.label("no_region")
    c.raw(0x61)                                 # popad
    c.jmp(SCHED_ISSUE)

    # a cycle: the ready list, by priority, and the nodes picked from it
    site["sched_pick"] = c.here()
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_ready")
    c.raw(0xff, 0x35); c.abs(SCHED_CYCLE)       # push [cycle]
    log(fmt_cycle, 1)
    c.raw(0x8b, 0x35); c.abs(SCHED_READY)       # mov esi, [ready]
    c.label("ready")
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x74, "no_ready")
    c.raw(0x3b, 0x35); c.abs(SCHED_END)         # cmp esi, [end]
    c.short_jump(0x74, "no_ready")
    c.raw(0xff, 0x76, 0x30)                     # push [esi+30h]        ; the cycle it's ready in
    c.raw(0xff, 0x76, 0x2c)                     # push [esi+2Ch]        ; its priority now
    c.raw(0x0f, 0xb7, 0x46, 0x36)               # movzx eax, word ptr [esi+36h]
    c.raw(0x50)                                 # push eax
    log(fmt_ready, 3)
    c.raw(0x8b, 0x76, 0x10)                     # mov esi, [esi+10h]
    c.short_jump(0xeb, "ready")
    c.label("no_ready")
    c.raw(0x61)                                 # popad
    c.raw(0xff, 0x74, 0x24, 0x04)               # push [esp+4]          ; the cycle
    c.call(SCHED_PICK)
    c.raw(0x60)                                 # pushad
    c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00) # cmp [file], 0
    c.short_jump(0x74, "no_picked")
    c.raw(0x8b, 0xd8)                           # mov ebx, eax          ; how many
    log(fmt_picked_head, 0)
    c.raw(0x33, 0xf6)                           # xor esi, esi
    c.label("picked")
    c.raw(0x3b, 0xf3)                           # cmp esi, ebx
    c.short_jump(0x7d, "picked_end")            # jge
    c.raw(0x8b, 0x04, 0xb5); c.abs(SCHED_PICKED)    # mov eax, [picked + esi*4]
    c.raw(0x0f, 0xb7, 0x40, 0x36)               # movzx eax, word ptr [eax+36h]
    c.raw(0x50)                                 # push eax
    log(fmt_picked, 1)
    c.raw(0x46)                                 # inc esi
    c.short_jump(0xeb, "picked")
    c.label("picked_end")
    log(newline, 0)
    c.label("no_picked")
    c.raw(0x61)                                 # popad
    c.raw(0xc2, 0x04, 0x00)                     # ret 4


def patch_x87_sched(image, cave_site):
    """adds the x87 stack's and the scheduler's hooks, in a section of their own: returns their relocations"""
    size = 0x1000
    va = add_section(image, b".c2x87", size)
    c = NearCode(va)
    site = {}
    x87_sched(c, site, cave_site["name"])
    c.finish()
    if len(c.b) > size:
        sys.exit("the x87 and scheduler hooks don't fit")
    o = image.offset(va)
    image.data[o:o + len(c.b)] = c.b
    for at, target, name in ((X87_CALL, X87, "x87"), (SCHED_CALL, SCHED, "sched"),
                             (SCHED_REGION_CALL, SCHED_ISSUE, "sched_region"), (SCHED_PICK_CALL, SCHED_PICK, "sched_pick")):
        image.jump(at, 0xe8, site[name], b"\xe8" + struct.pack("<i", target - at - 5))
    image.jump(X87_MEMORY, 0xe9, site["x87_memory"], b"\x3b\x74\x24\x30\x74" + bytes([X87_MEMORY_SAME - X87_MEMORY - 6 & 0xff]))
    image.jump(X87_STACK, 0xe9, site["x87_stack"], b"\x85\xc0\x0f\x84" + struct.pack("<i", X87_SPILL - X87_STACK - 8))
    return c.fix, f"x87 and scheduler hooks {len(c.b):x} bytes at {va:x}"


def add_section(image, name, size):
    """a section for code and data after the image's last, as big as size; returns its address"""
    data = image.data
    headers = image.sections()
    new = headers[-1] + 40
    if any(data[new:new + 40]) or new + 40 > struct.unpack_from("<I", data, image.optional + 60)[0]:
        sys.exit("no room for a section header")
    image_size = struct.unpack_from("<I", data, image.optional + 56)[0]
    file_align = struct.unpack_from("<I", data, image.optional + 36)[0]
    raw = -(-len(data) // file_align) * file_align
    data.extend(bytes(raw + size - len(data)))
    data[new:new + 40] = struct.pack("<8sIIIIIIHHI", name, size, image_size, size, raw, 0, 0, 0, 0, 0xe0000020)
    struct.pack_into("<H", data, image.pe + 6, len(headers) + 1)
    struct.pack_into("<I", data, image.optional + 56, image_size + size)
    return image.base + image_size


# VC6's C2.DLL (13.00.9044, which says 12.00.9044 in its banner), RenderWare's: the same back end two years earlier, with
# the same live range and temporary layouts, at other addresses. It has no -Fg and no PGO log, so the log's path comes in
# its -db option (cl: /d2db<file>), which it parses and never reads, and the hooks print with a vfprintf of their own.
# Its .text has no room, so they go in a section added at the end.
VC6_SHA256 = "6c8e3988a5ccd69a9f9829b5c7512848d71c018b8d24be3928d7b00b5f79f231"
VC6_SECTION = 0x107d6000     # the added section, at the old end of the image
VC6_SECTION_SIZE = 0x2000
VC6_FILE = VC6_SECTION + VC6_SECTION_SIZE - 0x10    # FILE* of the log
VC6_CLASS = VC6_FILE + 4     # the class being coloured
VC6_PATH = 0x107c4824        # -db option value
VC6_FOPEN = 0x107b2068       # IAT
VC6_FFLUSH = 0x107b2094      # IAT
VC6_VFPRINTF = 0x107b20d0    # IAT
VC6_SYM_NAME = 0x1071add9    # ecx = a front end symbol, returns its name, undecorated
VC6_NAME_TEXT = 0x1071af13   # ecx = a front end symbol, returns its text as the listing shows it
VC6_IN_SET = 0x10703306      # ecx = a bit set, edx = a bit: eax nonzero if it's in it
# the constant and address temporaries (P2's 1072e93b makes them, 64 buckets at 107ad868): the call that lets the unused
# ones go, esi = the function, and its loop, esi = one, ebp = its bucket times 4
VC6_CONSTANTS_CALL = 0x1071bf48
VC6_CONSTANTS_RELEASE = 0x1073053e
VC6_CONSTANT_LOOP = 0x10730586
# the register allocator, 1073122d, for each of four classes 3 down to 0; its list sorted by priority is at 107ac5b4
# (10708a6e inserts), and 10709937 gives a live range the register with the lowest score
VC6_COLOUR_START = 0x10731257   # ebp = the function, once there's something to colour
VC6_COLOUR_NODE = 0x107314f7    # esi = the live range just taken off the sorted list, edi = its class
VC6_COLOUR_PICK = 0x10709a8e    # edi = the register chosen, ebp = the live range, ebx = its class
VC6_COLOUR_MEMORY = 0x107314c0  # esi = a live range left in memory
VC6_COLOUR_NONE = 0x107739e9    # esi = a live range with no register free
VC6_COLOUR_LATER = 0x107739d2   # esi = a live range put back in the list
VC6_NO_FREE = 0x107739f7        # what VC6_COLOUR_NONE calls
VC6_NEXT_NODE = 0x107314ca      # where it returns to
VC6_LIST = 0x107ac5b4           # the sorted list
VC6_CLASS_ORDER = 0x107b690c    # per class, the registers it can have, zero-ended, in the order ties go
VC6_REG_SCORE = 0x107ac480      # the score of each register for the live range being given one
VC6_REG_NAME = 0x107bbce8       # the name of each register
# where 10707a0b works out the priorities, block by block: a block's weight is 2 to the power of its loop depth times
# the number of live ranges it refers to, and each live range gains its references there times that, or loses it
VC6_BLOCK = 0x10707b6e          # esi = the number of live ranges, [esp+24h] = 2 to the power of the loop depth
VC6_USES = 0x10708374           # eax = a live range referred to in the block, [eax+18h] = how many times
VC6_USES_AGAIN = 0x10708393     # the same, in the loop over all of them
VC6_LIVE = 0x107083bd           # eax = a live range live through the block, unreferred to
VC6_LIVE_NEXT = 0x107083aa      # the loop it goes back to
# the inliner (P2\inline.c). 10740f87 gives each function a budget, twice its size (the word at +62h of its symbol, which
# the front end worked out and C2 reads from the IL), at least 1000 and at most 35000, and 107388f3 walks its calls in
# order: 107389ac lists the ones that can be expanded at all, 1075cc65 takes each, 1075cdd1 is the verdict and 1075ceda
# charges the budget and walks the callee's copy with what's left divided by the calls still to come
VC6_INLINE_START = 0x10740fba   # mov ecx, esi; call VC6_INLINE_PREPARE: esi = the function, edi = its budget
VC6_INLINE_PREPARE = 0x10741057
VC6_INLINE_VERDICT = 0x1075ccb7 # eax = the verdict, edi = the call, esi = the function it's in, ebp = where the budget is
VC6_INLINE_REFUSED = 0x1075cd30 # where a zero verdict goes
VC6_INLINE_DONE = 0x1073899c    # eax = whether the call was expanded, ebx = the callee, [esp+1Ch] = the budget left
VC6_INLINE_NOT = 0x1073895b     # where it goes if not
VC6_INLINE_TOTAL = 0x107ae364   # the function's size with what's been expanded into it so far
VC6_CALLEE = 0x107413c2         # ecx = a call: returns the symbol it calls


def build_vc6(cave):
    c = Code(cave)
    site = {}

    mode_a = c.string("a")
    fmt_constants = c.string("C2LOG:\tconstants %s\n")
    fmt_constant = c.string("C2LOG:\tconstant bucket=%d id=%d refs=%d kind=%d key=%d %s\n")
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
    fmt_block = c.string("C2LOG:\tblock ranges=%d loop=%d weight=%d\n")
    fmt_uses = c.string("C2LOG:\tuses id=%d")
    fmt_refs = c.string(" refs=%d\n")
    fmt_live = c.string("C2LOG:\tlive id=%d")
    fmt_inline = c.string("C2LOG:\tinline %s size=%d budget=%d\n")
    fmt_caller = c.string("C2LOG:\tcaller %s")
    fmt_verdict = c.string(" callee %s go=%d size=%d budget=%d depth=%d maxdepth=%d left=%d total=%d flags68=%x\n")
    fmt_inlined = c.string("C2LOG:\tcall %s inlined=%d budget=%d total=%d\n")
    empty = c.string("")
    newline = c.string("\n")
    while c.here() & 15:
        c.raw(0)

    # eax = the log, opened on first use if -db gave one, or 0
    site["opened"] = c.here()
    c.raw(0xa1); c.abs(VC6_FILE)                # mov eax, [file]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x75, "opened")                # jne opened
    c.raw(0xa1); c.abs(VC6_PATH)                # mov eax, [path]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "opened")                # je opened
    c.raw(0x68); c.abs(mode_a)                  # push "a"
    c.raw(0x50)                                 # push eax
    c.raw(0xff, 0x15); c.abs(VC6_FOPEN)         # call [fopen]
    c.raw(0x83, 0xc4, 0x08)                     # add esp, 8
    c.raw(0xa3); c.abs(VC6_FILE)                # mov [file], eax
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x75, "opened")                # jne opened
    c.raw(0xa3); c.abs(VC6_PATH)                # mov [path], eax    ; don't try again
    c.label("opened")
    c.raw(0xc3)                                 # ret

    # printf to the log, then flush it: cdecl, does nothing without a log
    site["log"] = c.here()
    c.call(site["opened"])
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "no_log")                # je
    c.raw(0x8d, 0x4c, 0x24, 0x08)               # lea ecx, [esp+8]      ; the arguments
    c.raw(0x51)                                 # push ecx
    c.raw(0xff, 0x74, 0x24, 0x08)               # push [esp+8]          ; the format
    c.raw(0x50)                                 # push eax
    c.raw(0xff, 0x15); c.abs(VC6_VFPRINTF)      # call [vfprintf]
    c.raw(0x83, 0xc4, 0x0c)                     # add esp, 0Ch
    c.raw(0xff, 0x35); c.abs(VC6_FILE)          # push [file]
    c.raw(0xff, 0x15); c.abs(VC6_FFLUSH)        # call [fflush]
    c.raw(0x59)                                 # pop ecx
    c.label("no_log")
    c.raw(0xc3)                                 # ret

    def log(fmt, arguments):
        c.raw(0x68); c.abs(fmt)                 # push fmt
        c.call(site["log"])
        c.raw(0x83, 0xc4, 4 * arguments + 4)    # add esp, ...

    def start(skip):
        c.raw(0x60)                             # pushad
        c.call(site["opened"])
        c.raw(0x85, 0xc0)                       # test eax, eax
        c.short_jump(0x74, skip)                # je skip

    # the function whose temporaries follow, in place of the call that lets them go
    site["constants"] = c.here()
    start("no_constants")
    c.raw(0x8b, 0x0e)                           # mov ecx, [esi]        ; the function's symbol
    c.call(VC6_SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_constants, 1)
    c.label("no_constants")
    c.raw(0x61)                                 # popad
    c.jmp(VC6_CONSTANTS_RELEASE)                # which returns past the call

    # one temporary: esi = it, [esi+28h] = the operand it stands for, [esi+30h] = its id and use count
    site["constant"] = c.here()
    start("no_constant")
    c.raw(0x8b, 0x4e, 0x28)                     # mov ecx, [esi+28h]    ; the operand
    c.raw(0x0f, 0xb6, 0x51, 0x08)               # movzx edx, byte ptr [ecx+8]   ; its kind
    c.raw(0x83, 0xfa, 0x07)                     # cmp edx, 7
    c.short_jump(0x75, "symbol")                # jne symbol
    c.raw(0x68); c.abs(empty)                   # push ""
    c.raw(0xff, 0x71, 0x18)                     # push [ecx+18h]        ; the key is the value
    c.short_jump(0xeb, "print")                 # jmp print
    c.label("symbol")
    c.raw(0x8b, 0x41, 0x14)                     # mov eax, [ecx+14h]
    c.raw(0x83, 0xfa, 0x03)                     # cmp edx, 3
    c.short_jump(0x75, "named")                 # jne named
    c.raw(0x8b, 0x40, 0x08)                     # mov eax, [eax+8]
    c.raw(0x8b, 0x00)                           # mov eax, [eax]
    c.label("named")
    c.raw(0x8b, 0xd8)                           # mov ebx, eax          ; which the name call keeps
    c.raw(0x52)                                 # push edx
    c.raw(0x8b, 0xc8)                           # mov ecx, eax
    c.call(VC6_SYM_NAME)
    c.raw(0x5a)                                 # pop edx
    c.raw(0x50)                                 # push eax              ; the name
    c.raw(0xff, 0x73, 0x28)                     # push [ebx+28h]        ; the key is its symbol number
    c.label("print")
    c.raw(0x52)                                 # push edx              ; kind
    c.raw(0x8b, 0x46, 0x30)                     # mov eax, [esi+30h]
    c.raw(0xff, 0x70, 0x14)                     # push [eax+14h]        ; uses
    c.raw(0xff, 0x30)                           # push [eax]            ; id
    c.raw(0x8b, 0xc5)                           # mov eax, ebp
    c.raw(0xc1, 0xe8, 0x02)                     # shr eax, 2
    c.raw(0x50)                                 # push eax              ; the bucket
    log(fmt_constant, 6)
    c.label("no_constant")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0x46, 0x30)                     # what was here: mov eax, [esi+30h]
    c.raw(0x39, 0x58, 0x14)                     # cmp [eax+14h], ebx
    c.jmp(VC6_CONSTANT_LOOP + 6)

    # eax = a live range: prints its symbol's name, as the listing does, or tv<n> for one of C2's own temporaries
    site["name"] = c.here()
    c.raw(0x8b, 0x00)                           # mov eax, [eax]        ; its symbol
    c.raw(0x8b, 0x48, 0x08)                     # mov ecx, [eax+8]
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "own")                   # je own
    c.raw(0x8b, 0xc1)                           # mov eax, ecx
    c.label("own")
    c.raw(0x8b, 0x08)                           # mov ecx, [eax]        ; the front end's
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "temporary")             # je temporary
    c.call(VC6_NAME_TEXT)
    c.raw(0x50)                                 # push eax
    log(fmt_name, 1)
    c.raw(0xc3)                                 # ret
    c.label("temporary")
    c.raw(0xff, 0x70, 0x1c)                     # push [eax+1Ch]
    log(fmt_tv, 1)
    c.raw(0xc3)                                 # ret

    # esi = a live range, ebx = 0 for the names of its free registers, 1 for their scores, in the class's order
    site["registers"] = c.here()
    c.raw(0xa1); c.abs(VC6_CLASS)               # mov eax, [class]
    c.raw(0x8b, 0x3c, 0x85); c.abs(VC6_CLASS_ORDER)  # mov edi, [order + eax*4]
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x74, "registers_end")         # je
    c.label("register")
    c.raw(0x8b, 0x17)                           # mov edx, [edi]
    c.raw(0x85, 0xd2)                           # test edx, edx
    c.short_jump(0x74, "registers_end")         # je
    c.raw(0x8b, 0x4e, 0x20)                     # mov ecx, [esi+20h]    ; the free set
    c.call(VC6_IN_SET)
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "next_register")         # je
    c.raw(0x8b, 0x17)                           # mov edx, [edi]
    c.raw(0x85, 0xdb)                           # test ebx, ebx
    c.short_jump(0x74, "plain")                 # je
    c.raw(0xff, 0x34, 0x95); c.abs(VC6_REG_SCORE)    # push [score + edx*4]
    c.raw(0xff, 0x34, 0x95); c.abs(VC6_REG_NAME)     # push [name + edx*4]
    log(fmt_score, 2)
    c.short_jump(0xeb, "next_register")
    c.label("plain")
    c.raw(0xff, 0x34, 0x95); c.abs(VC6_REG_NAME)     # push [name + edx*4]
    log(fmt_name, 1)
    c.label("next_register")
    c.raw(0x83, 0xc7, 0x04)                     # add edi, 4
    c.short_jump(0xeb, "register")
    c.label("registers_end")
    c.raw(0xc3)                                 # ret

    site["colour"] = c.here()
    start("no_colour")
    c.raw(0x8b, 0x4d, 0x00)                     # mov ecx, [ebp]        ; the function's symbol
    c.call(VC6_SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_colour, 1)
    c.label("no_colour")
    c.raw(0x61)                                 # popad
    c.raw(0xb9, 0x09, 0x00, 0x00, 0x00)         # what was here: mov ecx, 9
    c.jmp(VC6_COLOUR_START + 5)

    site["node"] = c.here()
    c.raw(0x60)                                 # pushad
    c.call(site["opened"])
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.je(0)                                     # je no_node, placed below
    no_node = len(c.b)
    c.raw(0x89, 0x3d); c.abs(VC6_CLASS)         # mov [class], edi
    c.raw(0xff, 0x76, 0x1c)                     # push [esi+1Ch]        ; the live range's number
    c.raw(0x57)                                 # push edi
    log(fmt_node, 2)
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["name"])
    c.raw(0xff, 0x76, 0x40)                     # push [esi+40h]        ; weight
    c.raw(0xff, 0x76, 0x44)                     # push [esi+44h]        ; order, which breaks a tie in priority
    c.raw(0xff, 0x76, 0x0c)                     # push [esi+0Ch]        ; priority
    log(fmt_numbers, 3)
    c.raw(0x33, 0xdb)                           # xor ebx, ebx
    c.call(site["registers"])
    c.raw(0x8b, 0x7e, 0x38)                     # mov edi, [esi+38h]    ; the registers it would like, and how much
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x74, "no_preference")         # je
    log(fmt_prefer, 0)
    c.label("preference")
    c.raw(0xff, 0x77, 0x08)                     # push [edi+8]
    c.raw(0x8b, 0x47, 0x04)                     # mov eax, [edi+4]      ; a register symbol
    c.raw(0x8b, 0x40, 0x1c)                     # mov eax, [eax+1Ch]    ; its number
    c.raw(0xff, 0x34, 0x85); c.abs(VC6_REG_NAME)     # push [name + eax*4]
    log(fmt_preference, 2)
    c.raw(0x8b, 0x3f)                           # mov edi, [edi]
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x75, "preference")            # jne
    c.label("no_preference")
    log(newline, 0)
    struct.pack_into("<i", c.b, no_node - 4, len(c.b) - no_node)
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0x46, 0x40)                     # what was here: mov eax, [esi+40h]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.jmp(VC6_COLOUR_NODE + 5)

    site["pick"] = c.here()
    start("no_pick")
    c.raw(0x89, 0x1d); c.abs(VC6_CLASS)         # mov [class], ebx
    c.raw(0x8b, 0xf5)                           # mov esi, ebp
    c.raw(0xff, 0x76, 0x1c)                     # push [esi+1Ch]
    log(fmt_pick, 1)
    c.raw(0xbb, 1, 0, 0, 0)                     # mov ebx, 1
    c.call(site["registers"])
    c.raw(0x8b, 0x04, 0x24)                     # mov eax, [esp]        ; the register chosen, pushad's edi
    c.raw(0xff, 0x34, 0x85); c.abs(VC6_REG_NAME)     # push [name + eax*4]
    log(fmt_chosen, 1)
    c.label("no_pick")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0xcf)                           # what was here: mov ecx, edi
    c.raw(0x6b, 0xc9, 0x58)                     # imul ecx, ecx, 58h
    c.jmp(VC6_COLOUR_PICK + 5)

    def outcome(name, fmt):
        site[name] = c.here()
        start("no_" + name)
        c.raw(0xff, 0x76, 0x1c)                 # push [esi+1Ch]
        log(fmt, 1)
        c.label("no_" + name)
        c.raw(0x61)                             # popad

    outcome("memory", fmt_memory)
    c.raw(0x57)                                 # what was here: push edi
    c.raw(0x8b, 0xd5)                           # mov edx, ebp
    c.raw(0x8b, 0xce)                           # mov ecx, esi
    c.jmp(VC6_COLOUR_MEMORY + 5)
    outcome("none", fmt_none)
    c.raw(0x8b, 0xd7)                           # what was here: mov edx, edi
    c.raw(0x8b, 0xce)                           # mov ecx, esi
    c.call(VC6_NO_FREE)
    c.jmp(VC6_NEXT_NODE)
    outcome("later", fmt_later)
    c.raw(0x8b, 0x15); c.abs(VC6_LIST)          # what was here: mov edx, [list]
    c.jmp(VC6_COLOUR_LATER + 6)

    # a block's weight, before the priorities change by it
    site["block"] = c.here()
    start("no_block")
    c.raw(0x8b, 0x44, 0x24, 0x44)               # mov eax, [esp+44h]    ; 2 ** depth: its slot 24h, past pushad
    c.raw(0x8b, 0xc8)                           # mov ecx, eax
    c.raw(0x0f, 0xaf, 0xce)                     # imul ecx, esi
    c.raw(0x51)                                 # push ecx
    c.raw(0x50)                                 # push eax
    c.raw(0x56)                                 # push esi
    log(fmt_block, 3)
    c.label("no_block")
    c.raw(0x61)                                 # popad
    c.raw(0x0f, 0xaf, 0x74, 0x24, 0x24)         # what was here: imul esi, [esp+24h]
    c.jmp(VC6_BLOCK + 5)

    def change(name, fmt, refs):
        """eax = the live range whose priority changes"""
        site[name] = c.here()
        start("no_" + name)
        c.raw(0x8b, 0x44, 0x24, 0x1c)           # mov eax, [esp+1Ch]    ; pushad's eax
        c.raw(0xff, 0x70, 0x1c)                 # push [eax+1Ch]
        log(fmt, 1)
        c.raw(0x8b, 0x44, 0x24, 0x1c)           # mov eax, [esp+1Ch]
        c.call(site["name"])
        c.raw(0x8b, 0x44, 0x24, 0x1c)           # mov eax, [esp+1Ch]
        if refs:
            c.raw(0xff, 0x70, 0x18)             # push [eax+18h]
            log(fmt_refs, 1)
        else:
            log(newline, 0)
        c.label("no_" + name)
        c.raw(0x61)                             # popad

    change("uses", fmt_uses, True)
    c.raw(0x8b, 0x48, 0x18)                     # what was here: mov ecx, [eax+18h]
    c.raw(0x8b, 0x58, 0x0c)                     # mov ebx, [eax+0Ch]
    c.jmp(VC6_USES + 6)
    change("uses_again", fmt_uses, True)
    c.raw(0x8b, 0x78, 0x0c)                     # what was here: mov edi, [eax+0Ch]
    c.raw(0x80, 0xe1, 0xef)                     # and cl, 0EFh
    c.jmp(VC6_USES_AGAIN + 6)
    change("live", fmt_live, False)
    c.raw(0x29, 0x70, 0x0c)                     # what was here: sub [eax+0Ch], esi
    c.jmp(VC6_LIVE_NEXT)                        # where the jmp after it went

    inline_vc6(c, site, log, start, fmt_inline, fmt_caller, fmt_verdict, fmt_inlined)
    c.finish()
    return c, site


def inline_vc6(c, site, log, start, fmt_inline, fmt_caller, fmt_verdict, fmt_inlined):
    """VC6's inliner: an "inline" line for each function it looks for calls in, with its size and budget, a "caller"
    line for each verdict, with the numbers it compares, and a "call" line once the call has or hasn't been expanded,
    after the lines of the calls in its copy, with the budget that leaves."""
    # the function, in place of the call that prepares it: esi = it, edi = its budget
    site["inline"] = c.here()
    start("no_inline")
    c.raw(0x8b, 0x1e)                           # mov ebx, [esi]        ; its symbol
    c.raw(0x57)                                 # push edi
    c.raw(0x0f, 0xb7, 0x43, 0x62)               # movzx eax, word ptr [ebx+62h]
    c.raw(0x50)                                 # push eax              ; its size
    c.raw(0x8b, 0xcb)                           # mov ecx, ebx
    c.call(VC6_SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_inline, 3)
    c.label("no_inline")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0xce)                           # what was here: mov ecx, esi
    c.call(VC6_INLINE_PREPARE)
    c.jmp(VC6_INLINE_START + 7)

    # the verdict on a call: eax = it, edi = the call, esi = the function it's in, ebp = where the budget is, and
    # 1075cc65's arguments: [esp+14h] the depth, [esp+18h] the call's limit on it, [esp+24h] the calls left
    site["verdict"] = c.here()
    start("no_verdict")
    c.raw(0x8b, 0x4f, 0x04)                     # mov ecx, [edi+4]
    c.call(VC6_CALLEE)
    c.raw(0x8b, 0xd8)                           # mov ebx, eax          ; the callee
    c.raw(0x8b, 0x0e)                           # mov ecx, [esi]        ; the caller's symbol
    c.call(VC6_SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_caller, 1)
    c.raw(0xff, 0x73, 0x68)                     # push [ebx+68h]        ; the callee's flags
    c.raw(0xff, 0x35); c.abs(VC6_INLINE_TOTAL)  # push [total]
    c.raw(0xff, 0x74, 0x24, 0x4c)               # push [esp+4Ch]        ; left: its slot 24h, past pushad and two
    c.raw(0xff, 0x74, 0x24, 0x44)               # push [esp+44h]        ; the limit: 18h, past pushad and three
    c.raw(0xff, 0x74, 0x24, 0x44)               # push [esp+44h]        ; the depth: 14h, past pushad and four
    c.raw(0xff, 0x75, 0x00)                     # push [ebp]            ; the budget
    c.raw(0x0f, 0xb7, 0x43, 0x62)               # movzx eax, word ptr [ebx+62h]
    c.raw(0x50)                                 # push eax              ; the callee's size
    c.raw(0xff, 0x74, 0x24, 0x38)               # push [esp+38h]        ; the verdict: pushad's eax, past seven
    c.raw(0x8b, 0xcb)                           # mov ecx, ebx
    c.call(VC6_SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_verdict, 9)
    c.label("no_verdict")
    c.raw(0x61)                                 # popad
    c.raw(0x85, 0xc0)                           # what was here: test eax, eax
    c.je(VC6_INLINE_REFUSED)
    c.raw(0x8b, 0xd6)                           # mov edx, esi
    c.jmp(VC6_INLINE_VERDICT + 6)

    # what became of the call: eax = whether it was expanded, ebx = the callee, [esp+1Ch] = the budget left
    site["inlined"] = c.here()
    start("no_inlined")
    c.raw(0xff, 0x35); c.abs(VC6_INLINE_TOTAL)  # push [total]
    c.raw(0xff, 0x74, 0x24, 0x40)               # push [esp+40h]        ; the budget: its slot 1Ch, past pushad and one
    c.raw(0xff, 0x74, 0x24, 0x24)               # push [esp+24h]        ; pushad's eax, past two
    c.raw(0x8b, 0xcb)                           # mov ecx, ebx
    c.call(VC6_SYM_NAME)
    c.raw(0x50)                                 # push eax
    log(fmt_inlined, 4)
    c.label("no_inlined")
    c.raw(0x61)                                 # popad
    c.raw(0x85, 0xc0)                           # what was here: test eax, eax
    c.raw(0x8b, 0xcb)                           # mov ecx, ebx
    c.je(VC6_INLINE_NOT)
    c.jmp(VC6_INLINE_DONE + 6)


# ---- block layout (cl 13): its own section and functions, apart from the cave's hooks above ----
# C2 lays a function's blocks out after register allocation, on its list of machine instructions ("tuples": [0] the
# next, [10h] the previous, byte [8] the kind, 1Bh a label and 12h a jump, byte [9] bit 0 a real instruction, word [14h]
# the line, and for a label [1Ch] its symbol, whose [28h] is the number the listing prints as $L<n>). The back end's
# driver for a function, 107bb222, runs the optimiser (107686ba, 107355ee, 1072d87e), register allocation (1071c796),
# then 10756ee4, which runs the jump optimiser 1075632d(1) with cross-jumping on (10755fcc, up to 17 times), the layout
# pass 10761e35, and 10761bf4, which drops the labels nothing jumps to any more.
BLOCKS_SIZE = 0x1000        # the section these hooks have, added after the image's last
CURRENT_FUNCTION = 0x1086c8d4   # the function being compiled: [0] its symbol, [8] its blocks
SOURCE_LINE = 0x10763457    # edx = an instruction's line, eax = where to put its file: eax = the line in that file
DELETE_RANGE = 0x10753d80   # eax = the first instruction to delete, ebx = the one to stop at
# every cross-jump ends in deleting one copy of the instructions: the calls to DELETE_RANGE, by who calls it
MERGES = [  # (call, rule, where the jump that ends the copy kept is, past the hook's pushad and return, or None)
    (0x10779fd1, "tail", 0xa0),     # 10779cff: two jumps to the same label, the same instructions before each
    (0x10788761, "tail", 0x4c),     # 107885f4: the same, for a label after a jump or return (from 10752342)
    (0x1075373e, "sunk", None),     # 1075353a: a jump and its label preceded by the same instructions, in any order
    (0x1077629f, "hoisted", None),  # 107761fd (from 10752869): the same at the start of two blocks
    (0x107c2d3b, "other", None),    # 1075269c, not worked out
    (0x107c204e, "early", None),    # 1071b56a, before register allocation (from 1072d87e)
]
TAIL_SWAPPED = 0x10779fd1   # in 10779cff: [esp+84h] = its 4th argument, which says the two copies were swapped
# 10761e35's first loop: a jump to a label after it whose block isn't fallen into gets that block right after it
PULL = 0x107621df           # call MOVE_RANGE: ebx = the jump, ebp = its label
MOVE_RANGE = 0x10762672     # eax = first, edx = last: moves them to before esi
INVERT = 0x10761cf0         # call INVERT_JUMP: eax = jcc L1 followed by edi = jmp L2, L1's block to come after it
INVERT_JUMP = 0x1077f51e
# 10761e35's second loop, for each jmp to a label: a block that isn't fallen into is moved after the jump, or else one
# that ends the function soon enough is copied in its place
MOVE = 0x107c3455           # call INSERT_AFTER: ecx = the jump, edx = its label
INSERT_AFTER = 0x10712980
COPY = 0x107623da           # neg eax; sbb eax, eax; and eax, 12h: ebp = the cost, eax = /O2, ebx = 1 if a call
COPY_BACK = 0x107623e1      # (or something else) stops it; [esp+18h] = the label, [esp+10h] = the jump
# the order of the labels: before the optimiser, after register allocation and before the function is written out
ORDER_IL = 0x107bb3bf       # call OPTIMISER
OPTIMISER = 0x107686ba
ORDER_REGS = 0x107bb406     # call FRAME, the first after register allocation
FRAME = 0x1075a093
ORDER_FINAL = 0x107bb47d    # call FINISH, the last before the function is written out
FINISH = 0x10766699
# every jump given a new label goes through RETARGET: [esp+4] = the jump, eax = the label; who calls it says why
RETARGET = 0x10707aa3       # push ebp; mov ebp, [esp+8]
RETARGET_BACK = 0x10707aa8
RETARGETS = [  # return address, rule, flags: 1 logged before register allocation too, 2 only if the code differs
    (0x107089c1, "known", 1),   # 107088de, the optimiser: a jump to a test whose outcome is known on that path goes
                                # to the outcome, often a new label (a flag set and then tested)
    (0x107165aa, "skip", 0),    # 10716506: jcc L1; jmp L2; L1: becomes jncc L2
    (0x107564c7, "flags", 0),   # 1075679e: a jcc to a jcc that the same flags decide goes on to that one's label
    (0x1075686d, "flags", 0),   # the same, through up to four
    (0x1075270f, "thread", 0),  # 10752758: a jump to code that's the same as what's before it goes past it
    (0x10753c91, "over", 0),    # 10753a67: a jcc over one instruction, not worked out further
    (0x1075373a, "sunk", 0),    # the merges, as above
    (0x10779fcd, "tail", 0),
    (0x10788776, "tail", 0),
    (0x10788784, "tail", 0),
    (0x1077f551, "invert", 0),  # INVERT_JUMP
    (0x1077f55b, "invert", 0),
    (0x107411f9, "swap", 0),    # 1074118e: a jcc and the jmp after it swap labels, the condition reversed
    (0x10741205, "swap", 0),
    # MOVE_REFS moves every jump to one label to another, and what calls it says why
    (0x1077a24f, "twin", 0),    # 1077a1a8: a label inside one copy of a tail goes to its twin in the other copy, as
                                # cross-jumping compares them, even if the copies aren't merged after all
    (0x1070c269, "same", 2),    # 1070c23e: two labels at the same place
    (0x107165db, "same", 2),
    (0x107793e1, "same", 2),
]
MOVE_REFS = 0x1070c1f8      # 1070c1d2's call to RETARGET, [esp+10h] = where 1070c1d2 returns to


def build_blocks(va):
    """The block layout's decisions: a "blocks" line for each merge of two copies of a tail, move, inversion or copy of
    a block, and the order of the blocks' labels before cross-jumping and before the function is written out."""
    c = Code(va)
    site = {}
    fmt_merge = c.string("C2LOG:\tblocks %s merge %s n=%d lines %d-%d at@%d ->")
    fmt_swapped = c.string(" swapped=%d")
    fmt_pull = c.string("C2LOG:\tblocks %s pull")
    fmt_move = c.string("C2LOG:\tblocks %s move")
    fmt_after = c.string(" after jmp@%d\n")
    fmt_invert = c.string("C2LOG:\tblocks %s invert jcc@%d")
    fmt_to = c.string(" to")
    fmt_copy = c.string("C2LOG:\tblocks %s copy")
    fmt_cost = c.string(" for jmp@%d cost=%d limit=%d call=%d -> %s\n")
    yes = c.string("copied")
    no = c.string("kept")
    fmt_order = c.string("C2LOG:\tblocks %s order %s:")
    regs = c.string("regs")
    il = c.string("il")
    unknown = c.string("?")
    final = c.string("final")
    fmt_block = c.string(" L%d@%d")
    fmt_none = c.string(" -")
    newline = c.string("\n")
    names = {rule: c.string(rule) for _, rule, _ in MERGES}
    fmt_kept = c.string(" kept jmp@%d")
    fmt_retarget = c.string("C2LOG:\tblocks %s retarget %s jmp@%d")
    fmt_caller = c.string("C2LOG:\tblocks %s retarget %x jmp@%d")
    fmt_arrow = c.string(" ->")
    rules = {rule: c.string(rule) for _, rule, _ in RETARGETS}
    while c.here() & 3:
        c.raw(0)
    callers = c.here()
    for ret, rule, early in RETARGETS:
        c.raw(*struct.pack("<I", ret)); c.abs(rules[rule]); c.raw(early, 0, 0, 0)
    c.raw(0, 0, 0, 0)
    saved = c.here()
    c.raw(0, 0, 0, 0)                           # ORDER_FINAL's return
    laying_out = c.here()
    c.raw(0, 0, 0, 0)                           # 1 from ORDER_IL, 2 from ORDER_REGS, 0 from ORDER_FINAL
    chosen = c.here()
    c.raw(0, 0, 0, 0)                           # the retarget line's format
    while c.here() & 3:
        c.raw(0)

    def log(fmt, arguments):
        c.raw(0x68); c.abs(fmt)                 # push fmt
        c.call(LOG)
        c.raw(0x83, 0xc4, 4 * arguments + 4)    # add esp, ...

    def function_name():
        """eax = the name of the function being compiled"""
        c.call(site["function_name"])

    site["function_name"] = c.here()
    c.raw(0xa1); c.abs(CURRENT_FUNCTION)        # mov eax, [function]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x75, "named_function")        # jne
    c.raw(0xb8); c.abs(unknown)                 # mov eax, "?"
    c.raw(0xc3)                                 # ret
    c.label("named_function")
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x00)                           # mov eax, [eax]        ; its symbol
    c.call(SYM_NAME)
    c.raw(0xc3)                                 # ret

    def head(fmt):
        """the line's start, with the function's name: what follows is logged under a log"""
        function_name()
        c.raw(0x50)                             # push eax
        log(fmt, 1)

    def skip_without_log(label):
        c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00)     # cmp [file], 0
        c.je(0)
        site.setdefault("fix", []).append((len(c.b), label))

    # eax = an instruction's line, which counts in a table of the files' lines: eax = the line in its file, or 0
    site["source"] = c.here()
    c.raw(0x51)                                 # push ecx
    c.raw(0x52)                                 # push edx
    c.raw(0x8b, 0xd0)                           # mov edx, eax
    c.raw(0x85, 0xd2)                           # test edx, edx
    c.short_jump(0x74, "source_none")           # je
    c.raw(0x50)                                 # push eax              ; room for the file
    c.raw(0x8b, 0xc4)                           # mov eax, esp
    c.call(SOURCE_LINE)
    c.raw(0x59)                                 # pop ecx
    c.label("source_none")
    c.raw(0x5a)                                 # pop edx
    c.raw(0x59)                                 # pop ecx
    c.raw(0xc3)                                 # ret

    # eax = an instruction: eax = the source line of it or the first one after it that has one, or 0
    site["line"] = c.here()
    c.label("line_loop")
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "line_end")              # je
    c.raw(0x0f, 0xb7, 0x48, 0x14)               # movzx ecx, word ptr [eax+14h]
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x75, "line_found")            # jne
    c.raw(0x8b, 0x00)                           # mov eax, [eax]
    c.short_jump(0xeb, "line_loop")
    c.label("line_found")
    c.raw(0x8b, 0xc1)                           # mov eax, ecx
    c.jmp(site["source"])
    c.label("line_end")
    c.raw(0xc3)                                 # ret

    # eax = a jump: eax = the label it goes to, or 0
    site["target"] = c.here()
    c.raw(0x80, 0x78, 0x08, 0x12)               # cmp byte ptr [eax+8], 12h
    c.short_jump(0x75, "no_target")             # jne
    c.raw(0x8b, 0x40, 0x28)                     # mov eax, [eax+28h]    ; the operand
    c.raw(0x80, 0x78, 0x08, 0x04)               # cmp byte ptr [eax+8], 4
    c.short_jump(0x75, "no_target")             # jne
    c.raw(0x8b, 0x40, 0x18)                     # mov eax, [eax+18h]    ; its symbol
    c.raw(0x80, 0x78, 0x30, 0x03)               # cmp byte ptr [eax+30h], 3
    c.short_jump(0x75, "no_target")             # jne
    c.raw(0x8b, 0x40, 0x33)                     # mov eax, [eax+33h]    ; the label
    c.raw(0xc3)                                 # ret
    c.label("no_target")
    c.raw(0x33, 0xc0)                           # xor eax, eax
    c.raw(0xc3)                                 # ret

    # eax = a label: prints " L<n>@<line>", or " -" for none
    site["block"] = c.here()
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "no_block")              # je
    c.raw(0x80, 0x78, 0x08, 0x1b)               # cmp byte ptr [eax+8], 1Bh
    c.short_jump(0x75, "no_block")              # jne
    c.raw(0x56)                                 # push esi
    c.raw(0x8b, 0xf0)                           # mov esi, eax
    c.raw(0x8b, 0x00)                           # mov eax, [eax]        ; from the instruction after it
    c.call(site["line"])
    c.raw(0x50)                                 # push eax              ; its first line
    c.raw(0x8b, 0x46, 0x1c)                     # mov eax, [esi+1Ch]
    c.raw(0xff, 0x70, 0x28)                     # push [eax+28h]        ; its number
    log(fmt_block, 2)
    c.raw(0x5e)                                 # pop esi
    c.raw(0xc3)                                 # ret
    c.label("no_block")
    log(fmt_none, 0)
    c.raw(0xc3)                                 # ret

    # eax = a label: eax = the first instruction after it
    site["first"] = c.here()
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "first_end")             # je
    c.label("first_loop")
    c.raw(0x8b, 0x00)                           # mov eax, [eax]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "first_end")             # je
    c.raw(0xf6, 0x40, 0x09, 0x01)               # test byte ptr [eax+9], 1
    c.short_jump(0x74, "first_loop")            # je
    c.label("first_end")
    c.raw(0xc3)                                 # ret

    # eax = a jump: prints the block it goes to
    site["to"] = c.here()
    c.call(site["target"])
    c.jmp(site["block"])

    # the labels in the order they are, [esp+4] = il, regs or final
    site["order"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("order_done")
    function_name()
    c.raw(0xff, 0x74, 0x24, 0x24)               # push [esp+24h]        ; il, regs or final: past pushad and ret
    c.raw(0x50)                                 # push eax
    log(fmt_order, 2)
    c.raw(0xa1); c.abs(CURRENT_FUNCTION)        # mov eax, [function]
    c.raw(0x8b, 0x40, 0x08)                     # mov eax, [eax+8]
    c.raw(0x8b, 0x48, 0x04)                     # mov ecx, [eax+4]
    c.raw(0x8b, 0x79, 0x20)                     # mov edi, [ecx+20h]    ; the exit
    c.raw(0x8b, 0x00)                           # mov eax, [eax]
    c.raw(0x8b, 0x58, 0x1c)                     # mov ebx, [eax+1Ch]    ; the entry
    c.label("order_loop")
    c.raw(0x85, 0xdb)                           # test ebx, ebx
    c.short_jump(0x74, "order_end")             # je
    c.raw(0x80, 0x7b, 0x08, 0x1b)               # cmp byte ptr [ebx+8], 1Bh
    c.short_jump(0x75, "order_next")            # jne
    c.raw(0x8b, 0xc3)                           # mov eax, ebx
    c.call(site["block"])
    c.label("order_next")
    c.raw(0x3b, 0xdf)                           # cmp ebx, edi
    c.short_jump(0x74, "order_end")             # je
    c.raw(0x8b, 0x1b)                           # mov ebx, [ebx]
    c.short_jump(0xeb, "order_loop")
    c.label("order_end")
    log(newline, 0)
    c.label("order_done")
    c.raw(0x61)                                 # popad
    c.raw(0xc2, 0x04, 0x00)                     # ret 4

    site["order_il"] = c.here()
    c.raw(0x68); c.abs(il)                      # push "il"
    c.call(site["order"])
    c.raw(0xc7, 0x05); c.abs(laying_out); c.raw(1, 0, 0, 0)    # mov [laying_out], 1
    c.jmp(OPTIMISER)
    site["order_regs"] = c.here()
    c.raw(0x68); c.abs(regs)                    # push "regs"
    c.call(site["order"])
    c.raw(0xc7, 0x05); c.abs(laying_out); c.raw(2, 0, 0, 0)    # mov [laying_out], 2
    c.jmp(FRAME)
    site["order_final"] = c.here()
    c.raw(0x8f, 0x05); c.abs(saved)             # pop [saved]
    c.call(FINISH)
    c.raw(0xff, 0x35); c.abs(saved)             # push [saved]
    c.raw(0xc7, 0x05); c.abs(laying_out); c.raw(0, 0, 0, 0)    # mov [laying_out], 0
    c.raw(0x68); c.abs(final)                   # push "final"
    c.call(site["order"])
    c.raw(0xc3)                                 # ret

    # ebp = a label, edi = another: ZF if the same instruction follows both (eax and ecx kept)
    site["moved"] = c.here()
    c.raw(0x50)                                 # push eax
    c.raw(0x51)                                 # push ecx
    c.raw(0x8b, 0xc5)                           # mov eax, ebp
    c.call(site["first"])
    c.raw(0x8b, 0xc8)                           # mov ecx, eax
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.call(site["first"])
    c.raw(0x3b, 0xc1)                           # cmp eax, ecx
    c.raw(0x59)                                 # pop ecx
    c.raw(0x58)                                 # pop eax
    c.raw(0xc3)                                 # ret

    # retarget: [esp] = who calls, [esp+4] = a jump, eax = the label it's to go to
    site["retarget"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("retarget_done")
    c.raw(0x83, 0x3d); c.abs(laying_out); c.raw(0x00)  # cmp [laying_out], 0
    c.je(0)
    site["fix"].append((len(c.b), "retarget_done"))
    c.raw(0x80, 0x78, 0x08, 0x1b)               # cmp byte ptr [eax+8], 1Bh
    c.je(0)
    site["fix"].append((len(c.b), "retarget_label"))
    c.jmp(0)
    site.setdefault("fix", []).append((len(c.b), "retarget_done"))
    c.label("retarget_label")
    c.raw(0x8b, 0xf8)                           # mov edi, eax          ; the new label
    c.raw(0x8b, 0x74, 0x24, 0x24)               # mov esi, [esp+24h]    ; the jump
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["target"])
    c.raw(0x3b, 0xc7)                           # cmp eax, edi
    c.je(0)
    site["fix"].append((len(c.b), "retarget_done"))
    c.raw(0x8b, 0xe8)                           # mov ebp, eax          ; the old label
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["line"])
    c.raw(0x50)                                 # push eax
    c.raw(0x8b, 0x44, 0x24, 0x24)               # mov eax, [esp+24h]    ; who calls: past pushad and one
    c.raw(0x3d); c.raw(*struct.pack("<I", MOVE_REFS))  # cmp eax, MOVE_REFS
    c.short_jump(0x75, "retarget_caller")       # jne
    c.raw(0x8b, 0x44, 0x24, 0x34)               # mov eax, [esp+34h]    ; who called that
    c.label("retarget_caller")
    c.raw(0xbb); c.abs(callers)                 # mov ebx, callers
    c.label("retarget_find")
    c.raw(0x8b, 0x0b)                           # mov ecx, [ebx]
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "retarget_unknown")      # je
    c.raw(0x3b, 0xc8)                           # cmp ecx, eax
    c.short_jump(0x74, "retarget_known")        # je
    c.raw(0x83, 0xc3, 0x0c)                     # add ebx, 0Ch
    c.short_jump(0xeb, "retarget_find")
    c.label("retarget_known")
    c.raw(0xf6, 0x43, 0x08, 0x02)               # test byte ptr [ebx+8], 2
    c.short_jump(0x74, "retarget_moves")        # je
    c.call(site["moved"])
    c.short_jump(0x74, "retarget_skip")         # je: the same code
    c.label("retarget_moves")
    c.raw(0x83, 0x3d); c.abs(laying_out); c.raw(0x01)  # cmp [laying_out], 1
    c.short_jump(0x75, "retarget_now")          # jne
    c.raw(0xf6, 0x43, 0x08, 0x01)               # test byte ptr [ebx+8], 1
    c.short_jump(0x75, "retarget_now")          # jne
    c.label("retarget_skip")
    c.raw(0x58)                                 # pop eax               ; the line
    c.jmp(0)
    site["fix"].append((len(c.b), "retarget_done"))
    c.label("retarget_now")
    c.raw(0xff, 0x73, 0x04)                     # push [ebx+4]
    c.raw(0xbb); c.abs(fmt_retarget)            # mov ebx, fmt
    c.short_jump(0xeb, "retarget_print")
    c.label("retarget_unknown")
    c.call(site["moved"])
    c.short_jump(0x74, "retarget_skip")         # je: the same code
    c.raw(0x83, 0x3d); c.abs(laying_out); c.raw(0x01)  # cmp [laying_out], 1
    c.short_jump(0x75, "retarget_unnamed")      # jne
    c.raw(0x58)                                 # pop eax               ; the line
    c.jmp(0)
    site["fix"].append((len(c.b), "retarget_done"))
    c.label("retarget_unnamed")
    c.raw(0x50)                                 # push eax
    c.raw(0xbb); c.abs(fmt_caller)              # mov ebx, fmt
    c.label("retarget_print")
    c.raw(0x89, 0x1d); c.abs(chosen)            # mov [chosen], ebx
    function_name()
    c.raw(0x50)                                 # push eax
    c.raw(0xff, 0x35); c.abs(chosen)            # push [chosen]
    c.call(LOG)
    c.raw(0x83, 0xc4, 0x10)                     # add esp, 10h
    c.raw(0x8b, 0xc5)                           # mov eax, ebp
    c.call(site["block"])
    log(fmt_arrow, 0)
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.call(site["block"])
    log(newline, 0)
    c.label("retarget_done")
    c.raw(0x61)                                 # popad
    c.raw(0x55)                                 # what was here: push ebp
    c.raw(0x8b, 0x6c, 0x24, 0x08)               # mov ebp, [esp+8]
    c.jmp(RETARGET_BACK)

    # a merge: [esp+4] = the rule, then pushad's registers: eax = the first instruction deleted, ebx = the one after
    # the last, which is kept (in a tail, the jump, which now goes to the other copy)
    site["merge"] = c.here()
    skip_without_log("merge_done")
    c.raw(0x8b, 0x74, 0x24, 0x24)               # mov esi, [esp+24h]    ; pushad's eax
    c.raw(0x8b, 0x7c, 0x24, 0x18)               # mov edi, [esp+18h]    ; pushad's ebx
    c.raw(0x33, 0xed)                           # xor ebp, ebp          ; how many instructions
    c.raw(0x33, 0xdb)                           # xor ebx, ebx          ; the first line
    c.raw(0x33, 0xd2)                           # xor edx, edx          ; the last
    c.label("merge_loop")
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x74, "merge_counted")         # je
    c.raw(0x3b, 0xf7)                           # cmp esi, edi
    c.short_jump(0x74, "merge_counted")         # je
    c.raw(0xf6, 0x46, 0x09, 0x01)               # test byte ptr [esi+9], 1   ; an instruction
    c.short_jump(0x74, "merge_lines")           # je
    c.raw(0x45)                                 # inc ebp
    c.label("merge_lines")
    c.raw(0x0f, 0xb7, 0x46, 0x14)               # movzx eax, word ptr [esi+14h]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "merge_next")            # je
    c.raw(0x85, 0xdb)                           # test ebx, ebx
    c.short_jump(0x75, "merge_last")            # jne
    c.raw(0x8b, 0xd8)                           # mov ebx, eax
    c.label("merge_last")
    c.raw(0x8b, 0xd0)                           # mov edx, eax
    c.label("merge_next")
    c.raw(0x8b, 0x36)                           # mov esi, [esi]
    c.short_jump(0xeb, "merge_loop")
    c.label("merge_counted")
    c.raw(0x8b, 0xc3)                           # mov eax, ebx
    c.call(site["source"])
    c.raw(0x8b, 0xd8)                           # mov ebx, eax
    c.raw(0x8b, 0xc2)                           # mov eax, edx
    c.call(site["source"])
    c.raw(0x8b, 0xd0)                           # mov edx, eax
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.call(site["line"])
    c.raw(0x50)                                 # push eax              ; the kept instruction's line
    c.raw(0x52)                                 # push edx
    c.raw(0x53)                                 # push ebx
    c.raw(0x55)                                 # push ebp
    c.raw(0xff, 0x74, 0x24, 0x14)               # push [esp+14h]        ; the rule: ret, then four
    function_name()
    c.raw(0x50)                                 # push eax
    log(fmt_merge, 6)
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.call(site["to"])
    c.label("merge_done")
    c.raw(0xc3)                                 # ret

    for at, rule, kept in MERGES:
        site["merge", at] = c.here()
        c.raw(0x60)                             # pushad
        c.raw(0x68); c.abs(names[rule])         # push rule
        c.call(site["merge"])
        c.raw(0x83, 0xc4, 0x04)                 # add esp, 4
        if kept:
            skip_without_log("kept_" + hex(at))
            c.raw(0x8b, 0x84, 0x24); c.raw(*struct.pack("<I", kept))  # mov eax, [esp+kept]
            c.call(site["line"])
            c.raw(0x50)                         # push eax
            log(fmt_kept, 1)
            c.label("kept_" + hex(at))
        if at == TAIL_SWAPPED:
            skip_without_log("swapped_" + hex(at))
            c.raw(0x8b, 0x84, 0x24, 0xa8, 0, 0, 0)  # mov eax, [esp+0A8h]   ; the 4th argument: pushad, ret, 84h
            c.raw(0xff, 0x30)                   # push [eax]
            log(fmt_swapped, 1)
            c.label("swapped_" + hex(at))
        skip_without_log("merged_" + hex(at))
        log(newline, 0)
        c.label("merged_" + hex(at))
        c.raw(0x61)                             # popad
        c.jmp(DELETE_RANGE)

    # pull: ebx = a jmp, ebp = its label, whose block comes after the jmp, which goes
    site["pull"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("pull_done")
    head(fmt_pull)
    c.raw(0x8b, 0xc5)                           # mov eax, ebp
    c.call(site["block"])
    c.raw(0x8b, 0xc3)                           # mov eax, ebx
    c.call(site["line"])
    c.raw(0x50)                                 # push eax
    log(fmt_after, 1)
    c.label("pull_done")
    c.raw(0x61)                                 # popad
    c.jmp(MOVE_RANGE)

    # invert: eax = jcc L1, edi = the jmp L2 after it: jcc becomes the opposite to L2 and the jmp goes to L1
    site["invert"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("invert_done")
    c.raw(0x8b, 0xd8)                           # mov ebx, eax
    c.call(site["line"])
    c.raw(0x50)                                 # push eax
    function_name()
    c.raw(0x50)                                 # push eax
    log(fmt_invert, 2)
    c.raw(0x8b, 0xc3)                           # mov eax, ebx
    c.call(site["to"])
    log(fmt_to, 0)
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.call(site["to"])
    log(newline, 0)
    c.label("invert_done")
    c.raw(0x61)                                 # popad
    c.jmp(INVERT_JUMP)

    # move: ecx = a jmp, edx = its label, whose block is put after it
    site["move"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("move_done")
    c.raw(0x8b, 0xf1)                           # mov esi, ecx
    c.raw(0x8b, 0xfa)                           # mov edi, edx
    head(fmt_move)
    c.raw(0x8b, 0xc7)                           # mov eax, edi
    c.call(site["block"])
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["line"])
    c.raw(0x50)                                 # push eax
    log(fmt_after, 1)
    c.label("move_done")
    c.raw(0x61)                                 # popad
    c.jmp(INSERT_AFTER)

    # copy: ebp = the cost of the block, eax = /O2, ebx = whether something else stops it, [esp+18h] = its label and
    # [esp+10h] the jmp to it
    site["copy"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("copy_done")
    head(fmt_copy)
    c.raw(0x8b, 0x44, 0x24, 0x38)               # mov eax, [esp+38h]    ; the label, past pushad
    c.call(site["block"])
    c.raw(0x8b, 0x44, 0x24, 0x1c)               # mov eax, [esp+1Ch]    ; pushad's eax: /O2
    c.raw(0xf7, 0xd8)                           # neg eax
    c.raw(0x1b, 0xc0)                           # sbb eax, eax
    c.raw(0x83, 0xe0, 0x12)                     # and eax, 12h
    c.raw(0x83, 0xc0, 0x02)                     # add eax, 2            ; the limit: 20, or 2
    c.raw(0xb9); c.abs(yes)                     # mov ecx, "copied"
    c.raw(0x8b, 0x54, 0x24, 0x08)               # mov edx, [esp+8]      ; pushad's ebp: the cost
    c.raw(0x3b, 0xd0)                           # cmp edx, eax
    c.short_jump(0x7e, "copy_cheap")            # jle
    c.raw(0xb9); c.abs(no)                      # mov ecx, "kept"
    c.label("copy_cheap")
    c.raw(0x83, 0x7c, 0x24, 0x10, 0x00)         # cmp dword ptr [esp+10h], 0   ; pushad's ebx
    c.short_jump(0x74, "copy_free")             # je
    c.raw(0xb9); c.abs(no)                      # mov ecx, "kept"
    c.label("copy_free")
    c.raw(0x51)                                 # push ecx
    c.raw(0xff, 0x74, 0x24, 0x14)               # push [esp+14h]        ; pushad's ebx, past one
    c.raw(0x50)                                 # push eax
    c.raw(0x52)                                 # push edx
    c.raw(0x8b, 0x44, 0x24, 0x40)               # mov eax, [esp+40h]    ; the jmp: 30h past pushad, past four
    c.call(site["line"])
    c.raw(0x50)                                 # push eax
    log(fmt_cost, 5)
    c.label("copy_done")
    c.raw(0x61)                                 # popad
    c.raw(0xf7, 0xd8)                           # what was here: neg eax
    c.raw(0x1b, 0xc0)                           # sbb eax, eax
    c.raw(0x83, 0xe0, 0x12)                     # and eax, 12h
    c.jmp(COPY_BACK)

    for at, label in site.pop("fix"):
        struct.pack_into("<i", c.b, at - 4, c.labels[label] - at)
    c.finish()
    return c, site


def patch_blocks(image):
    """The block layout's hooks, in a section of their own, apart from the cave's and the x87 ones: says where."""
    va = add_section(image, b".c2blk", BLOCKS_SIZE)
    blocks, at = build_blocks(va)
    if len(blocks.b) > BLOCKS_SIZE:
        sys.exit("the block layout hooks don't fit")
    o = image.offset(va)
    image.data[o:o + len(blocks.b)] = blocks.b

    def call(va, target, hook):
        image.jump(va, 0xe8, hook, b"\xe8" + struct.pack("<i", target - va - 5))

    for merge, _, _ in MERGES:
        call(merge, DELETE_RANGE, at["merge", merge])
    call(PULL, MOVE_RANGE, at["pull"])
    call(INVERT, INVERT_JUMP, at["invert"])
    call(MOVE, INSERT_AFTER, at["move"])
    call(ORDER_IL, OPTIMISER, at["order_il"])
    call(ORDER_REGS, FRAME, at["order_regs"])
    call(ORDER_FINAL, FINISH, at["order_final"])
    image.jump(RETARGET, 0xe9, at["retarget"], b"\x55\x8b\x6c\x24\x08")
    image.jump(COPY, 0xe9, at["copy"], b"\xf7\xd8\x1b\xc0\x83\xe0\x12")
    image.add_relocations(blocks.fix)
    return f"block layout hooks {len(blocks.b):x} bytes at {va:x}"


# ---- operand order (lgil): its own section and functions, apart from the others ------------------------------------
# Which operand of a commutative operation comes first is settled while the optimiser turns the function's tuples into
# expression trees (10714bd5 -> 10710f06 -> 1070e839, from 107686ba and again from 107355ee; other passes call 1070e839
# too): 1070f18b flattens a chain of the same associative operation into one tuple with a list of operands, and
# 1070eea3 gives every operand a rank, at its +10h, and sorts the list of an add, a multiply, an and, an or, an xor and
# two others (opcodes 630, 632, 635-637, 647, 648) by it, highest first (1071115b, a stable merge sort, comparing with
# 10711241). 1070e8a4 rebuilds binary tuples in that order, and the code generator loads the first operand and uses the
# second as the memory one, except that the float lowering (107a24e3) moves a first operand reached through a pointer
# behind a second that isn't (a variable, a temporary, an address).
# A rank (1070e30b) has in its high word 0 for a constant and 1 for any other leaf; for a tree, a register count (as
# Sethi and Ullman count, 7 more for a call) times 256 plus its size, so a tree always comes before a leaf and a constant
# last. Its low word is a hash (1070e346): for a variable, its symbol's number (+1Ch) times 32, 16 bits of it, xored
# with the number >> 11; for an address, the number's halves xored; for a temporary set once, its definition's hash;
# through a pointer, the offset + (the leaf's opcode - 584) + 256 times the base's hash; for a tree, the sum of its
# operands' hashes shifted left by their place (0 to 7) + its opcode - 584, all 16 bits. The numbers are C2's own, per
# function (10767fdd, 10701d20, 10702052): symbols come from pools of 32, numbered as each pool is made, parameters,
# locals and the front end's temporaries from 1 to 31 (the last parameter first), globals and statics from 32 to 63,
# C2's own temporaries from 64 to 95, later pools from 128 up in the order they're needed, and a symbol let go keeps its
# number for the next one taken.
ORDER_SIZE = 0x1000         # the section these hooks have, added after the image's last
CURRENT_LINE = 0x1086c8cc   # word: the line of the tuple being worked on, which 10714bd5 sets
ORDER_SORT_CALL = 0x1070ef5b    # 1070eea3's call of the sort: eax = the operand list, ebp = the tuple
ORDER_SORT = 0x1071115b     # eax = a list, one stack argument (the comparison), callee cleans: eax = the list sorted
ORDER_LOWER = 0x107e71d5    # 107a24e3's call that takes the first operand out, to put it back last
ORDER_UNLINK = 0x107129b9   # ecx = a tuple, edx = one of its operands: takes it out of the list
# an operand ("leaf"): byte +8 its kind: 1 a temporary, 2 a variable, 3 an address, 4 a label or function, 5 and 6 a
# reference through a pointer (+30h the offset, +34h the base, +38h the index), 7 to 9 constants (+18h the value), 13 and
# up a tuple, whose operands are listed from +28h through +0; +18h a variable's symbol: +8 the whole variable (another
# symbol for a member of a split one, at +24h in it), +14h the tuple that sets it if only one does, +1Ch its number
ORDER_OPS = [(612, "cvt"), (614, "neg"), (615, "paren"), (630, "add"), (631, "sub"), (632, "mul"), (635, "and"),
             (636, "or"), (637, "xor")]


def build_order(va):
    """The order of a commutative operation's operands: a "commute" line for each list of operands sorted, with each
    operand and its rank before and the order after, and a "commute ... lower" line for each first operand the float
    lowering puts last."""
    c = NearCode(va)
    site = {}
    fmt_head = c.string("C2LOG:\tcommute %s line %d ")
    fmt_rank = c.string(" %x.%04x")
    fmt_arrow = c.string(" ->")
    fmt_lower = c.string(" lower ")
    fmt_space = c.string(" ")
    fmt_s = c.string("%s")
    fmt_tv = c.string("tv%d")
    fmt_member = c.string("+%d")
    fmt_number = c.string("$%d")
    fmt_const = c.string("#%d")
    fmt_kind = c.string("?%d")
    fmt_amp = c.string("&")
    fmt_open = c.string("[")
    fmt_close = c.string("%+d]")
    fmt_label = c.string("label")
    fmt_paren = c.string("(")
    fmt_end = c.string(")")
    fmt_more = c.string("(...)")
    fmt_none = c.string("-")
    fmt_op = c.string("op%d")
    unknown = c.string("?")
    newline = c.string("\n")
    names = [(op, c.string(name)) for op, name in ORDER_OPS]
    while c.here() & 3:
        c.raw(0)
    depth = c.here()
    c.raw(0, 0, 0, 0)
    while c.here() & 15:
        c.raw(0)

    def log(fmt, arguments):
        c.raw(0x68); c.abs(fmt)                 # push fmt
        c.call(LOG)
        c.raw(0x83, 0xc4, 4 * arguments + 4)    # add esp, ...

    def skip_without_log(label):
        c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00)     # cmp [file], 0
        c.short_jump(0x74, label)               # je

    # eax = an opcode: prints its name
    site["opname"] = c.here()
    for op, name in names:
        c.raw(0x3d); c.raw(*struct.pack("<I", op))      # cmp eax, op
        c.short_jump(0x75, f"not_{op}")         # jne
        c.raw(0x68); c.abs(name)                # push name
        c.short_jump(0xeb, "opname_print")
        c.label(f"not_{op}")
    c.raw(0x50)                                 # push eax
    log(fmt_op, 1)
    c.raw(0xc3)                                 # ret
    c.label("opname_print")
    log(fmt_s, 1)
    c.raw(0xc3)                                 # ret

    # esi = a symbol: prints its name, or tv<n> for one of C2's own, with +<offset> for a member of a split variable,
    # and $<n>, the number its hash comes from
    site["symbol"] = c.here()
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.raw(0x8b, 0x48, 0x08)                     # mov ecx, [eax+8]      ; the whole variable
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "symbol_own")            # je
    c.raw(0x8b, 0xc1)                           # mov eax, ecx
    c.label("symbol_own")
    c.raw(0x50)                                 # push eax
    c.raw(0x8b, 0x08)                           # mov ecx, [eax]        ; its name
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "symbol_temporary")      # je
    c.raw(0x56)                                 # push esi
    c.raw(0x8b, 0xf1)                           # mov esi, ecx
    c.call(NAME_TEXT)
    c.raw(0x5e)                                 # pop esi
    c.raw(0x50)                                 # push eax
    log(fmt_s, 1)
    c.short_jump(0xeb, "symbol_member")
    c.label("symbol_temporary")
    c.raw(0xff, 0x70, 0x1c)                     # push [eax+1Ch]
    log(fmt_tv, 1)
    c.label("symbol_member")
    c.raw(0x58)                                 # pop eax
    c.raw(0x3b, 0xc6)                           # cmp eax, esi
    c.short_jump(0x74, "symbol_number")         # je
    c.raw(0xff, 0x76, 0x24)                     # push [esi+24h]        ; its offset in the whole
    log(fmt_member, 1)
    c.label("symbol_number")
    c.raw(0xff, 0x76, 0x1c)                     # push [esi+1Ch]
    log(fmt_number, 1)
    c.raw(0xc3)                                 # ret

    # eax = an operand: prints it, a tree as (op operands...) three levels deep
    site["describe"] = c.here()
    c.raw(0x53)                                 # push ebx
    c.raw(0x56)                                 # push esi
    c.raw(0x57)                                 # push edi
    c.raw(0x8b, 0xf8)                           # mov edi, eax
    c.raw(0x85, 0xff)                           # test edi, edi
    c.short_jump(0x75, "describe_some")         # jne
    log(fmt_none, 0)
    c.short_jump(0xeb, "describe_end")
    c.label("describe_some")
    c.raw(0x0f, 0xb6, 0x5f, 0x08)               # movzx ebx, byte ptr [edi+8]   ; its kind
    c.raw(0x83, 0xfb, 0x0d)                     # cmp ebx, 13
    c.short_jump(0x73, "describe_tree")         # jae
    c.raw(0x83, 0xfb, 0x07)                     # cmp ebx, 7
    c.short_jump(0x72, "describe_variable")     # jb
    c.raw(0x83, 0xfb, 0x09)                     # cmp ebx, 9
    c.short_jump(0x77, "describe_other")        # ja
    c.raw(0xff, 0x77, 0x18)                     # push [edi+18h]        ; a constant's value
    log(fmt_const, 1)
    c.short_jump(0xeb, "describe_end")
    c.label("describe_other")
    c.raw(0x53)                                 # push ebx
    log(fmt_kind, 1)
    c.short_jump(0xeb, "describe_end")
    c.label("describe_variable")
    c.raw(0x83, 0xfb, 0x04)                     # cmp ebx, 4
    c.short_jump(0x74, "describe_label")        # je
    c.short_jump(0x77, "describe_pointer")      # ja: 5 or 6
    c.raw(0x8b, 0x77, 0x18)                     # mov esi, [edi+18h]    ; the symbol
    c.raw(0x83, 0xfb, 0x03)                     # cmp ebx, 3
    c.short_jump(0x75, "describe_value")        # jne
    log(fmt_amp, 0)
    c.short_jump(0xeb, "describe_symbol")
    c.label("describe_value")
    c.raw(0x8b, 0x46, 0x14)                     # mov eax, [esi+14h]    ; the tuple that sets it, if only one does
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "describe_symbol")       # je
    c.call(site["describe"])
    c.short_jump(0xeb, "describe_end")
    c.label("describe_symbol")
    c.call(site["symbol"])
    c.short_jump(0xeb, "describe_end")
    c.label("describe_label")
    log(fmt_label, 0)
    c.short_jump(0xeb, "describe_end")
    c.label("describe_pointer")
    log(fmt_open, 0)
    c.raw(0x8b, 0x47, 0x34)                     # mov eax, [edi+34h]    ; the base
    c.call(site["describe"])
    c.raw(0x8b, 0x47, 0x38)                     # mov eax, [edi+38h]    ; the index
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x74, "describe_offset")       # je
    c.raw(0x50)                                 # push eax
    log(fmt_space, 0)
    c.raw(0x58)                                 # pop eax
    c.call(site["describe"])
    c.label("describe_offset")
    c.raw(0xff, 0x77, 0x30)                     # push [edi+30h]        ; the offset
    log(fmt_close, 1)
    c.short_jump(0xeb, "describe_end")
    c.label("describe_tree")
    c.raw(0x83, 0x3d); c.abs(depth); c.raw(0x03)    # cmp [depth], 3
    c.short_jump(0x72, "describe_deeper")       # jb
    log(fmt_more, 0)
    c.short_jump(0xeb, "describe_end")
    c.label("describe_deeper")
    c.raw(0xff, 0x05); c.abs(depth)             # inc [depth]
    log(fmt_paren, 0)
    c.raw(0x8b, 0x47, 0x04)                     # mov eax, [edi+4]
    c.call(site["opname"])
    c.raw(0x8b, 0x77, 0x28)                     # mov esi, [edi+28h]    ; its operands
    c.label("describe_operand")
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x74, "describe_close")        # je
    log(fmt_space, 0)
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["describe"])
    c.raw(0x8b, 0x36)                           # mov esi, [esi]
    c.short_jump(0xeb, "describe_operand")
    c.label("describe_close")
    log(fmt_end, 0)
    c.raw(0xff, 0x0d); c.abs(depth)             # dec [depth]
    c.label("describe_end")
    c.raw(0x5f)                                 # pop edi
    c.raw(0x5e)                                 # pop esi
    c.raw(0x5b)                                 # pop ebx
    c.raw(0xc3)                                 # ret

    # esi = a list of operands: prints each with its rank, high word and low word
    site["ranks"] = c.here()
    c.label("ranks_loop")
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x74, "ranks_end")             # je
    log(fmt_space, 0)
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["describe"])
    c.raw(0x0f, 0xb7, 0x46, 0x10)               # movzx eax, word ptr [esi+10h]
    c.raw(0x50)                                 # push eax
    c.raw(0x0f, 0xb7, 0x46, 0x12)               # movzx eax, word ptr [esi+12h]
    c.raw(0x50)                                 # push eax
    log(fmt_rank, 2)
    c.raw(0x8b, 0x36)                           # mov esi, [esi]
    c.short_jump(0xeb, "ranks_loop")
    c.label("ranks_end")
    c.raw(0xc3)                                 # ret

    # ebx = a tuple: the line's start, its function, line and operation
    site["head"] = c.here()
    c.raw(0x8b, 0x43, 0x04)                     # mov eax, [ebx+4]
    c.raw(0x0f, 0xb7, 0x15); c.abs(CURRENT_LINE)    # movzx edx, word ptr [line]
    c.raw(0x85, 0xd2)                           # test edx, edx
    c.short_jump(0x74, "head_line")             # je
    c.raw(0x50)                                 # push eax              ; room for the file
    c.raw(0x8b, 0xc4)                           # mov eax, esp
    c.call(SOURCE_LINE)
    c.raw(0x59)                                 # pop ecx
    c.raw(0x8b, 0xd0)                           # mov edx, eax
    c.label("head_line")
    c.raw(0x52)                                 # push edx              ; the line
    c.raw(0xa1); c.abs(CURRENT_FUNCTION)        # mov eax, [function]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x75, "head_named")            # jne
    c.raw(0xb8); c.abs(unknown)                 # mov eax, "?"
    c.short_jump(0xeb, "head_print")
    c.label("head_named")
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x00)                           # mov eax, [eax]        ; its symbol
    c.call(SYM_NAME)
    c.label("head_print")
    c.raw(0x5a)                                 # pop edx
    c.raw(0x52)                                 # push edx
    c.raw(0x50)                                 # push eax
    log(fmt_head, 2)
    c.raw(0x8b, 0x43, 0x04)                     # mov eax, [ebx+4]
    c.jmp(site["opname"])

    # the sort: eax = the operand list, ebp = the tuple; [esp+4] the comparison, as the sort takes it
    site["sort"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("sort_before")
    c.raw(0x8b, 0xdd)                           # mov ebx, ebp
    c.call(site["head"])
    c.raw(0x8b, 0x74, 0x24, 0x1c)               # mov esi, [esp+1Ch]    ; pushad's eax, the list
    c.call(site["ranks"])
    log(fmt_arrow, 0)
    c.label("sort_before")
    c.raw(0x61)                                 # popad
    c.raw(0xff, 0x74, 0x24, 0x04)               # push [esp+4]          ; the comparison
    c.call(ORDER_SORT)
    c.raw(0x60)                                 # pushad
    skip_without_log("sort_after")
    c.raw(0x8b, 0xf0)                           # mov esi, eax          ; the list sorted
    c.label("sort_operand")
    c.raw(0x85, 0xf6)                           # test esi, esi
    c.short_jump(0x74, "sort_done")             # je
    log(fmt_space, 0)
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["describe"])
    c.raw(0x8b, 0x36)                           # mov esi, [esi]
    c.short_jump(0xeb, "sort_operand")
    c.label("sort_done")
    log(newline, 0)
    c.label("sort_after")
    c.raw(0x61)                                 # popad
    c.raw(0xc2, 0x04, 0x00)                     # ret 4

    # the float lowering (107a24e3): for an add, a multiply and the others, a first operand reached through a pointer
    # goes after a second that isn't (a variable, a temporary, an address): ebp = the tuple, esi = the first operand
    site["lower"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("lower_done")
    c.raw(0x8b, 0xdd)                           # mov ebx, ebp
    c.call(site["head"])
    log(fmt_lower, 0)
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["describe"])
    log(fmt_space, 0)
    c.raw(0x8b, 0x06)                           # mov eax, [esi]
    c.call(site["describe"])
    log(fmt_arrow, 0)
    log(fmt_space, 0)
    c.raw(0x8b, 0x06)                           # mov eax, [esi]
    c.call(site["describe"])
    log(fmt_space, 0)
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.call(site["describe"])
    log(newline, 0)
    c.label("lower_done")
    c.raw(0x61)                                 # popad
    c.jmp(ORDER_UNLINK)
    c.finish()
    return c, site


def patch_order(image):
    """The operand order's hooks, in a section of their own (.c2ord), apart from the others: says where."""
    va = add_section(image, b".c2ord", ORDER_SIZE)
    c, site = build_order(va)
    if len(c.b) > ORDER_SIZE:
        sys.exit("the operand order hooks don't fit")
    o = image.offset(va)
    image.data[o:o + len(c.b)] = c.b
    image.jump(ORDER_SORT_CALL, 0xe8, site["sort"], b"\xe8" + struct.pack("<i", ORDER_SORT - ORDER_SORT_CALL - 5))
    image.jump(ORDER_LOWER, 0xe8, site["lower"], b"\xe8" + struct.pack("<i", ORDER_UNLINK - ORDER_LOWER - 5))
    image.add_relocations(c.fix)
    return f"operand order hooks {len(c.b):x} bytes at {va:x}"


# ---- the frame (lgslot): its own section and functions, apart from the others --------------------------------------
# After register allocation (FRAME, 1075a093), 1075c033 lays out the stack frame (P2\stack.c). 1075bdb7 walks every
# instruction and 1075cca1 puts each variable referred to in memory (C2 symbols: kind 3 one of C2's own temporaries, 4 a
# local, 5 a parameter) in a list (10895210, linked through +30h), sorted by size (+20h) ascending, and within a size by
# references (+38h, one per operand) descending: a variable met again moves ahead of those of its size with fewer, a new
# one goes after the last of its size. 10776561 works out which are live at the same time (dataflow liveness over the
# memory variables), one set per variable (10895200, by its index +3Ch); one whose +6 has 4 (an address taken) is live
# with all of them. 10777084 then packs them into slots (108951fc, 24 bytes each: +0 the variables in it, +4 those they're
# live with, +8 the size, +0Ch the references, +10h a parameter's offset, +14h the alignment): a slot for each parameter
# first (as many as 10895208), then for each other variable in the list's order, a parameter's slot it fits (no bigger)
# and isn't live with, or else (107785cc) the LAST slot made that it fits (no more than twice its size) and isn't live
# with, or a new slot. With parameters shared and 112 bytes of other slots or more, it starts again without the
# parameters' slots. With more than 128 bytes of slots, 1079d2c0 sorts them (an unstable quicksort) by references per
# byte, most first. Then it gives the slots offsets from the last to the first, each below the one before (1086c93c),
# so the first slot ends up nearest esp; a local's offset goes in its front end symbol's +18h, another's in its +28h. The
# frame's size, 1086c93c rounded to 1086c904, goes in the function's symbol's +74h (1075a1e2).
FRAME_SIZE = 0x1000         # the section these hooks have, added after the image's last
FRAME_SLOTS = 0x108951fc    # the slots, 24 bytes each
FRAME_COUNT = 0x108951f8    # how many slots
FRAME_PARAMS = 0x10895208   # how many of them are parameters'
FRAME_LOW = 0x1086c93c      # the frame's lowest offset so far
FRAME_ALIGN = 0x1086c904
FRAME_PACK = 0x107785cc     # a variable, the bytes so far, the first slot it may share: returns the bytes after
FRAME_SORT = 0x1079d2c0     # ecx, edx = the first and last slot to sort
FRAME_HEAD = 0x10777143     # edx = a variable that isn't a parameter, looked at in the list's order
FRAME_PARAM_SHARED = 0x107773bf # the variable goes in the parameter's slot ebx
FRAME_PACK_CALLS = [0x107771eb, 0x107775dd]
FRAME_PACK_NEXT = 0x10778640    # the slot before esi, the variable being too big for it or live with what's in it
FRAME_PACK_SHARED = 0x10778790  # the variable goes in the slot esi
FRAME_SUMMARY = 0x1077720d      # every variable has a slot: [esp+1Ch] the bytes, [esp+20h] how many shared a parameter's
FRAME_REDO = 0x107774d9         # starting again without the parameters' slots
FRAME_SORT_CALL = 0x10776eff
FRAME_SLOT = 0x107772e9         # ebp = a slot times 24, [esp+1Ch] its number, [esp+40h] its offset
FRAME_PLACE = 0x10777350        # esi = a variable in that slot, ecx = its offset
FRAME_DONE = 0x1075a1dc         # ecx = the frame's size, ebx = its lowest offset
# Without optimisation (as under #pragma optimize("", off)) and for a few other functions, 1075b9f3 calls 107b0812
# instead of 1075c033: no packing and no shared slots, each variable keeping an offset of its own (1071615e takes the
# next one down from 1086c93c). That isn't logged.


def build_frame(va):
    """The frame's layout: a "frame ... var" line for each variable in memory as it's given a slot, with the slots it
    couldn't share and why, a "frame ... slot" line for each slot's offset and a "frame ... place" line for each
    variable in it, and the frame's size."""
    c = NearCode(va)
    site = {}
    fmt_var = c.string("C2LOG:\tframe %s var ")
    fmt_numbers = c.string(" size=%d align=%d refs=%d alone=%d")
    fmt_too_big = c.string(" size:%d")
    fmt_live = c.string(" live:%d")
    fmt_param = c.string(" -> param slot %d\n")
    fmt_new = c.string(" -> slot %d new\n")
    fmt_shared = c.string(" -> slot %d shared size=%d\n")
    fmt_summary = c.string("C2LOG:\tframe %s slots=%d params=%d bytes=%d paramshared=%d start=%d\n")
    fmt_redo = c.string("C2LOG:\tframe %s again without the parameters' slots\n")
    fmt_sort = c.string("C2LOG:\tframe %s sort slots %d-%d by refs per byte\n")
    fmt_slot = c.string("C2LOG:\tframe %s slot %d offset=%d size=%d align=%d refs=%d\n")
    fmt_place = c.string("C2LOG:\tframe %s place ")
    fmt_where = c.string(" slot=%d offset=%d\n")
    fmt_size = c.string("C2LOG:\tframe %s size=%d low=%d align=%d\n")
    fmt_s = c.string("%s")
    fmt_tv = c.string("tv%d")
    fmt_member = c.string("+%d")
    fmt_number = c.string("$%d")
    unknown = c.string("?")
    while c.here() & 3:
        c.raw(0)
    started = c.here()                          # a var line has been started
    c.raw(0, 0, 0, 0)
    before = c.here()                           # the slots there were before the variable
    c.raw(0, 0, 0, 0)
    shared = c.here()                           # the slot it shared, or -1
    c.raw(0, 0, 0, 0)
    while c.here() & 15:
        c.raw(0)

    def log(fmt, arguments):
        c.raw(0x68); c.abs(fmt)                 # push fmt
        c.call(LOG)
        c.raw(0x83, 0xc4, 4 * arguments + 4)    # add esp, ...

    def skip_without_log(label):
        c.raw(0x83, 0x3d); c.abs(FILE); c.raw(0x00)     # cmp [file], 0
        c.short_jump(0x74, label)               # je

    # eax = the name of the function being compiled
    site["function"] = c.here()
    c.raw(0xa1); c.abs(CURRENT_FUNCTION)        # mov eax, [function]
    c.raw(0x85, 0xc0)                           # test eax, eax
    c.short_jump(0x75, "function_named")        # jne
    c.raw(0xb8); c.abs(unknown)                 # mov eax, "?"
    c.raw(0xc3)                                 # ret
    c.label("function_named")
    c.raw(0x6a, 0x00)                           # push 0
    c.raw(0x8b, 0x00)                           # mov eax, [eax]        ; its symbol
    c.call(SYM_NAME)
    c.raw(0xc3)                                 # ret

    def head(fmt, arguments=0):
        """the line's start, the function's name after the arguments already pushed"""
        c.call(site["function"])
        c.raw(0x50)                             # push eax
        log(fmt, arguments + 1)

    # esi = a symbol: its name, or tv<n> for one of C2's own, +<offset> for a member of a split variable, and $<n>
    site["symbol"] = c.here()
    c.raw(0x8b, 0xc6)                           # mov eax, esi
    c.raw(0x8b, 0x48, 0x08)                     # mov ecx, [eax+8]      ; the whole variable
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "symbol_own")            # je
    c.raw(0x8b, 0xc1)                           # mov eax, ecx
    c.label("symbol_own")
    c.raw(0x50)                                 # push eax
    c.raw(0x8b, 0x08)                           # mov ecx, [eax]        ; its name
    c.raw(0x85, 0xc9)                           # test ecx, ecx
    c.short_jump(0x74, "symbol_temporary")      # je
    c.raw(0x56)                                 # push esi
    c.raw(0x8b, 0xf1)                           # mov esi, ecx
    c.call(NAME_TEXT)
    c.raw(0x5e)                                 # pop esi
    c.raw(0x50)                                 # push eax
    log(fmt_s, 1)
    c.short_jump(0xeb, "symbol_member")
    c.label("symbol_temporary")
    c.raw(0xff, 0x70, 0x1c)                     # push [eax+1Ch]
    log(fmt_tv, 1)
    c.label("symbol_member")
    c.raw(0x58)                                 # pop eax
    c.raw(0x3b, 0xc6)                           # cmp eax, esi
    c.short_jump(0x74, "symbol_number")         # je
    c.raw(0xff, 0x76, 0x24)                     # push [esi+24h]        ; its offset in the whole
    log(fmt_member, 1)
    c.label("symbol_number")
    c.raw(0xff, 0x76, 0x1c)                     # push [esi+1Ch]
    log(fmt_number, 1)
    c.raw(0xc3)                                 # ret

    # esi = a variable: the var line's start, its size, alignment, references and whether it's live with all
    site["var"] = c.here()
    head(fmt_var)
    c.call(site["symbol"])
    c.raw(0x0f, 0xb6, 0x46, 0x06)               # movzx eax, byte ptr [esi+6]
    c.raw(0xc1, 0xe8, 0x02)                     # shr eax, 2
    c.raw(0x83, 0xe0, 0x01)                     # and eax, 1
    c.raw(0x50)                                 # push eax              ; alone
    c.raw(0xff, 0x76, 0x38)                     # push [esi+38h]        ; references
    c.raw(0x0f, 0xb6, 0x4e, 0x2c)               # movzx ecx, byte ptr [esi+2Ch]
    c.raw(0x49)                                 # dec ecx
    c.raw(0xb8, 1, 0, 0, 0)                     # mov eax, 1
    c.raw(0xd3, 0xe0)                           # shl eax, cl
    c.raw(0x50)                                 # push eax              ; alignment
    c.raw(0xff, 0x76, 0x20)                     # push [esi+20h]        ; size
    log(fmt_numbers, 4)
    c.raw(0xc7, 0x05); c.abs(started); c.raw(1, 0, 0, 0)    # mov [started], 1
    c.raw(0xc3)                                 # ret

    # FRAME_HEAD: edx = the next variable that isn't a parameter
    site["head"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("head_done")
    c.raw(0x8b, 0xf2)                           # mov esi, edx
    c.call(site["var"])
    c.label("head_done")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0xc2)                           # mov eax, edx
    c.raw(0xf6, 0x40, 0x06, 0x04)               # test byte ptr [eax+6], 4
    c.jmp(FRAME_HEAD + 6)

    def refused(name, size, slot):
        """a slot the variable can't share: size:<n> if it's too small for it, else live:<n>, as the variable is live
        with what's in it. size is the variable's size, after pushad, and slot the slot's address + 4 and its number
        as pushad left them (an esp-relative operand byte)"""
        site[name] = c.here()
        c.raw(0x60)                             # pushad
        skip_without_log(f"{name}_done")
        c.raw(0x8b, 0x44, 0x24, size)           # mov eax, [esp+size]   ; the variable's size
        c.raw(0x8b, 0x4c, 0x24, slot[0])        # mov ecx, [esp+..]     ; pushad's, the slot's +4
        c.raw(0x8b, 0x49, 0x04)                 # mov ecx, [ecx+4]      ; its size
        if slot[2]:
            c.raw(0x03, 0xc9)                   # add ecx, ecx          ; no more than twice it
        c.raw(0xff, 0x74, 0x24, slot[1])        # push [esp+..]         ; pushad's, its number
        c.raw(0xba); c.abs(fmt_live)            # mov edx, fmt_live
        c.raw(0x3b, 0xc1)                       # cmp eax, ecx
        c.short_jump(0x7e, f"{name}_print")     # jle
        c.raw(0xba); c.abs(fmt_too_big)         # mov edx, fmt_too_big
        c.label(f"{name}_print")
        c.raw(0x52)                             # push edx
        c.call(LOG)
        c.raw(0x83, 0xc4, 0x08)                 # add esp, 8
        c.label(f"{name}_done")
        c.raw(0x61)                             # popad

    # FRAME_PACK_NEXT: mov eax, [esp+20h]; dec esi; sub ebx, 18h: esi = the slot, ebx its +4, [esp+18h] the variable,
    # whose size has to be no more than twice the slot's
    site["pack_next"] = c.here()
    c.raw(0x8b, 0x44, 0x24, 0x18)               # mov eax, [esp+18h]    ; the variable
    c.raw(0xff, 0x70, 0x20)                     # push [eax+20h]        ; its size
    refused("pack_refused", 0x20, (0x10, 0x04, True))
    c.raw(0x83, 0xc4, 0x04)                     # add esp, 4
    c.raw(0x8b, 0x44, 0x24, 0x20)               # mov eax, [esp+20h]
    c.raw(0x4e)                                 # dec esi
    c.raw(0x83, 0xeb, 0x18)                     # sub ebx, 18h
    c.jmp(FRAME_PACK_NEXT + 8)

    # FRAME_PARAM_SHARED: ebx = the parameter's slot the variable goes in
    site["param_shared"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("param_shared_done")
    c.raw(0x53)                                 # push ebx
    log(fmt_param, 1)
    c.raw(0xc7, 0x05); c.abs(started); c.raw(0, 0, 0, 0)    # mov [started], 0
    c.label("param_shared_done")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0x0d); c.abs(FRAME_SLOTS)       # mov ecx, [slots]
    c.jmp(FRAME_PARAM_SHARED + 6)

    # FRAME_PACK_SHARED: esi = the slot the variable goes in
    site["pack_shared"] = c.here()
    c.raw(0x89, 0x35); c.abs(shared)            # mov [shared], esi
    c.raw(0xa1); c.abs(FRAME_SLOTS)             # mov eax, [slots]
    c.jmp(FRAME_PACK_SHARED + 5)

    # in place of a call of FRAME_PACK: the variable, the bytes so far, the first slot it may share
    site["pack"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("pack_before")
    c.raw(0x83, 0x3d); c.abs(started); c.raw(0x00)  # cmp [started], 0
    c.short_jump(0x75, "pack_started")          # jne
    c.raw(0x8b, 0x74, 0x24, 0x24)               # mov esi, [esp+24h]    ; the variable
    c.call(site["var"])
    c.label("pack_started")
    c.raw(0xa1); c.abs(FRAME_COUNT)             # mov eax, [count]
    c.raw(0xa3); c.abs(before)                  # mov [before], eax
    c.raw(0xc7, 0x05); c.abs(shared); c.raw(0xff, 0xff, 0xff, 0xff)     # mov [shared], -1
    c.label("pack_before")
    c.raw(0x61)                                 # popad
    for _ in range(3):
        c.raw(0xff, 0x74, 0x24, 0x0c)           # push [esp+0Ch]
    c.call(FRAME_PACK)
    c.raw(0x60)                                 # pushad
    skip_without_log("pack_after")
    c.raw(0xa1); c.abs(shared)                  # mov eax, [shared]
    c.raw(0x83, 0xf8, 0xff)                     # cmp eax, -1
    c.short_jump(0x74, "pack_new")              # je
    c.raw(0x8d, 0x0c, 0x40)                     # lea ecx, [eax+eax*2]
    c.raw(0x8b, 0x15); c.abs(FRAME_SLOTS)       # mov edx, [slots]
    c.raw(0xff, 0x74, 0xca, 0x08)               # push [edx+ecx*8+8]    ; its size now
    c.raw(0x50)                                 # push eax
    log(fmt_shared, 2)
    c.short_jump(0xeb, "pack_logged")
    c.label("pack_new")
    c.raw(0xff, 0x35); c.abs(before)            # push [before]
    log(fmt_new, 1)
    c.label("pack_logged")
    c.raw(0xc7, 0x05); c.abs(started); c.raw(0, 0, 0, 0)    # mov [started], 0
    c.label("pack_after")
    c.raw(0x61)                                 # popad
    c.raw(0xc2, 0x0c, 0x00)                     # ret 0Ch

    # FRAME_SUMMARY: every variable has its slot
    site["summary"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("summary_done")
    c.raw(0x8b, 0x44, 0x24, 0x40)               # mov eax, [esp+40h]    ; how many shared a parameter's slot
    c.raw(0x8b, 0x4c, 0x24, 0x3c)               # mov ecx, [esp+3Ch]    ; the bytes of the slots
    c.raw(0xff, 0x35); c.abs(FRAME_LOW)         # push [low]
    c.raw(0x50)                                 # push eax
    c.raw(0x51)                                 # push ecx
    c.raw(0xff, 0x35); c.abs(FRAME_PARAMS)      # push [params]
    c.raw(0xff, 0x35); c.abs(FRAME_COUNT)       # push [count]
    head(fmt_summary, 5)
    c.label("summary_done")
    c.raw(0x61)                                 # popad
    c.raw(0x8b, 0x6c, 0x24, 0x24)               # mov ebp, [esp+24h]
    c.raw(0x33, 0xdb)                           # xor ebx, ebx
    c.jmp(FRAME_SUMMARY + 6)

    # FRAME_REDO: cmp esi, ebx; jle 107775b0
    site["redo"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("redo_done")
    head(fmt_redo)
    c.label("redo_done")
    c.raw(0x61)                                 # popad
    c.raw(0x3b, 0xf3)                           # cmp esi, ebx
    c.raw(0x0f, 0x8e); c.rel(FRAME_REDO + 8 + 0xcf)     # jle
    c.jmp(FRAME_REDO + 8)

    # in place of FRAME_SORT_CALL: ecx, edx = the first and last slot
    site["sort"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("sort_done")
    c.raw(0x52)                                 # push edx
    c.raw(0x51)                                 # push ecx
    head(fmt_sort, 2)
    c.label("sort_done")
    c.raw(0x61)                                 # popad
    c.jmp(FRAME_SORT)

    # FRAME_SLOT: mov ecx, 14h; xor eax, eax
    site["slot"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("slot_done")
    c.raw(0xa1); c.abs(FRAME_SLOTS)             # mov eax, [slots]
    c.raw(0x03, 0xc5)                           # add eax, ebp
    c.raw(0xff, 0x70, 0x0c)                     # push [eax+0Ch]        ; references
    c.raw(0xff, 0x70, 0x14)                     # push [eax+14h]        ; alignment
    c.raw(0xff, 0x70, 0x08)                     # push [eax+8]          ; size
    c.raw(0xff, 0x74, 0x24, 0x6c)               # push [esp+6Ch]        ; its offset: 40h + 20h + 0Ch
    c.raw(0xff, 0x74, 0x24, 0x4c)               # push [esp+4Ch]        ; its number: 1Ch + 20h + 10h
    head(fmt_slot, 5)
    c.label("slot_done")
    c.raw(0x61)                                 # popad
    c.raw(0xb9, 0x14, 0, 0, 0)                  # mov ecx, 14h
    c.raw(0x33, 0xc0)                           # xor eax, eax
    c.jmp(FRAME_SLOT + 7)

    # FRAME_PLACE: cmp byte ptr [esi+4], 4; jne 107773ba
    site["place"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("place_done")
    head(fmt_place)
    c.call(site["symbol"])
    c.raw(0xff, 0x74, 0x24, 0x18)               # push [esp+18h]        ; pushad's ecx, the offset
    c.raw(0xff, 0x74, 0x24, 0x40)               # push [esp+40h]        ; the slot's number: 1Ch + 20h + 4
    log(fmt_where, 2)
    c.label("place_done")
    c.raw(0x61)                                 # popad
    c.raw(0x80, 0x7e, 0x04, 0x04)               # cmp byte ptr [esi+4], 4
    c.raw(0x0f, 0x85); c.rel(FRAME_PLACE + 6 + 0x64)    # jne
    c.jmp(FRAME_PLACE + 6)

    # FRAME_DONE: the frame's size
    site["done"] = c.here()
    c.raw(0x60)                                 # pushad
    skip_without_log("done_done")
    c.raw(0xff, 0x35); c.abs(FRAME_ALIGN)       # push [align]
    c.raw(0x53)                                 # push ebx
    c.raw(0x51)                                 # push ecx
    head(fmt_size, 3)
    c.label("done_done")
    c.raw(0x61)                                 # popad
    c.raw(0x39, 0x3d); c.abs(0x10864164)        # cmp [10864164h], edi
    c.raw(0x89, 0x4a, 0x74)                     # mov [edx+74h], ecx
    c.jmp(FRAME_DONE + 9)
    c.finish()
    return c, site


def patch_frame(image):
    """The frame's hooks, in a section of their own (.c2frm), apart from the others: says where."""
    va = add_section(image, b".c2frm", FRAME_SIZE)
    c, site = build_frame(va)
    if len(c.b) > FRAME_SIZE:
        sys.exit("the frame hooks don't fit")
    o = image.offset(va)
    image.data[o:o + len(c.b)] = c.b

    def call(at, target, hook):
        image.jump(at, 0xe8, hook, b"\xe8" + struct.pack("<i", target - at - 5))

    def le(v):
        return struct.pack("<I", v)

    image.jump(FRAME_HEAD, 0xe9, site["head"], b"\x8b\xc2\xf6\x40\x06\x04")
    image.jump(FRAME_PARAM_SHARED, 0xe9, site["param_shared"], b"\x8b\x0d" + le(FRAME_SLOTS))
    for at in FRAME_PACK_CALLS:
        call(at, FRAME_PACK, site["pack"])
    image.jump(FRAME_PACK_NEXT, 0xe9, site["pack_next"], b"\x8b\x44\x24\x20\x4e\x83\xeb\x18")
    image.jump(FRAME_PACK_SHARED, 0xe9, site["pack_shared"], b"\xa1" + le(FRAME_SLOTS))
    image.jump(FRAME_SUMMARY, 0xe9, site["summary"], b"\x8b\x6c\x24\x24\x33\xdb")
    image.jump(FRAME_REDO, 0xe9, site["redo"], b"\x3b\xf3\x0f\x8e\xcf\x00\x00\x00")
    call(FRAME_SORT_CALL, FRAME_SORT, site["sort"])
    image.jump(FRAME_SLOT, 0xe9, site["slot"], b"\xb9\x14\x00\x00\x00\x33\xc0")
    image.jump(FRAME_PLACE, 0xe9, site["place"], b"\x80\x7e\x04\x04\x75\x64")
    image.jump(FRAME_DONE, 0xe9, site["done"], b"\x39\x3d" + le(0x10864164) + b"\x89\x4a\x74")
    image.add_relocations(c.fix)
    return f"frame hooks {len(c.b):x} bytes at {va:x}"


class Image:
    """A DLL being patched: its sections, and its relocations, which a patched instruction's operands lose and the
    added code needs."""

    def __init__(self, data):
        self.data = data
        self.pe = struct.unpack_from("<I", data, 0x3c)[0]
        self.optional = self.pe + 24
        self.base = struct.unpack_from("<I", data, self.optional + 28)[0]
        self.directory = self.optional + 96 + 5 * 8

    def sections(self):
        count = struct.unpack_from("<H", self.data, self.pe + 6)[0]
        first = self.optional + struct.unpack_from("<H", self.data, self.pe + 20)[0]
        return [first + i * 40 for i in range(count)]

    def section(self, name):
        for header in self.sections():
            if self.data[header:header + 8].rstrip(b"\0") == name:
                return header

    def offset(self, va):
        rva = va - self.base
        for header in self.sections():
            size, start, raw_size, raw = struct.unpack_from("<IIII", self.data, header + 8)
            if start <= rva < start + raw_size:
                return rva - start + raw
        sys.exit(f"{va:x} isn't in the file")

    def relocation_off(self, va):
        reloc_rva, reloc_size = struct.unpack_from("<II", self.data, self.directory)
        at = self.offset(self.base + reloc_rva)
        end = at + reloc_size
        while at < end:
            page, size = struct.unpack_from("<II", self.data, at)
            for item in range(at + 8, at + size, 2):
                entry = struct.unpack_from("<H", self.data, item)[0]
                if entry >> 12 == 3 and self.base + page + (entry & 0xfff) == va:
                    struct.pack_into("<H", self.data, item, 0)
                    return
            at += size

    def jump(self, va, op, target, expect):
        o = self.offset(va)
        if bytes(self.data[o:o + len(expect)]) != expect:
            sys.exit(f"bytes at {va:x} aren't what's expected")
        for at in range(va + 1, va + len(expect) - 3):
            self.relocation_off(at)
        self.data[o:o + len(expect)] = (bytes([op]) + struct.pack("<i", target - va - 5)).ljust(len(expect), b"\x90")

    def add_relocations(self, fixes):
        """relocations for the added code, in case the DLL isn't loaded at its preferred base: in .reloc's slack"""
        reloc_rva, reloc_size = struct.unpack_from("<II", self.data, self.directory)
        header = self.section(b".reloc")
        raw_size = struct.unpack_from("<I", self.data, header + 16)[0]
        pages = sorted({(v - self.base) & ~0xfff for v in fixes})
        at = self.offset(self.base + reloc_rva) + reloc_size
        start = at - reloc_size
        for page in pages:
            items = [0x3000 | ((v - self.base) & 0xfff) for v in fixes if (v - self.base) & ~0xfff == page]
            if len(items) & 1:
                items.append(0)
            block = struct.pack("<II", page, 8 + 2 * len(items)) + struct.pack(f"<{len(items)}H", *items)
            if at + len(block) - start > raw_size:
                sys.exit(".reloc has no room")
            self.data[at:at + len(block)] = block
            at += len(block)
        struct.pack_into("<I", self.data, self.directory + 4, at - start)
        size = struct.unpack_from("<I", self.data, header + 8)[0]
        struct.pack_into("<I", self.data, header + 8, max(size, at - start))


def patch_vc7(data):
    image = Image(data)
    cave, site = build(BASE + CAVE)
    if any(data[CAVE:CAVE + len(cave.b)]) or CAVE + len(cave.b) > TEXT_END:
        sys.exit("the cave isn't free")
    data[CAVE:CAVE + len(cave.b)] = cave.b

    def le(v):
        return struct.pack("<I", v)

    jump = image.jump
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
    for header in image.sections():
        name = data[header:header + 8].rstrip(b"\0")
        if name == b".text":
            struct.pack_into("<I", data, header + 8, 0x14b000)
        elif name == b".data":
            struct.pack_into("<I", data, header + 8, 0x33000)
    x87_fix, x87_done = patch_x87_sched(image, site)
    image.add_relocations(cave.fix + x87_fix)
    blocks_done = patch_blocks(image)
    order_done = patch_order(image)
    frame_done = patch_frame(image)
    return f"cave ends at {cave.here():x}, {x87_done}, {blocks_done}, {order_done}, {frame_done}"


def patch_vc6(data):
    image = Image(data)
    # a section for the hooks, code and data, after the last
    headers = image.sections()
    last = headers[-1]
    new = last + 40
    if any(data[new:new + 40]) or new + 40 > struct.unpack_from("<I", data, image.optional + 60)[0]:
        sys.exit("no room for a section header")
    image_size = struct.unpack_from("<I", data, image.optional + 56)[0]
    if image.base + image_size != VC6_SECTION:
        sys.exit("the image doesn't end where it should")
    file_align = struct.unpack_from("<I", data, image.optional + 36)[0]
    raw = -(-len(data) // file_align) * file_align
    cave, site = build_vc6(VC6_SECTION)
    if len(cave.b) > VC6_FILE - VC6_SECTION:
        sys.exit("the hooks don't fit")
    data.extend(bytes(raw + VC6_SECTION_SIZE - len(data)))
    data[raw:raw + len(cave.b)] = cave.b
    data[new:new + 40] = struct.pack("<8sIIIIIIHHI", b".c2log", VC6_SECTION_SIZE, VC6_SECTION - image.base,
                                     VC6_SECTION_SIZE, raw, 0, 0, 0, 0, 0xe0000020)
    struct.pack_into("<H", data, image.pe + 6, len(headers) + 1)
    struct.pack_into("<I", data, image.optional + 56, image_size + VC6_SECTION_SIZE)

    def le(v):
        return struct.pack("<I", v)

    jump = image.jump
    jump(VC6_CONSTANTS_CALL, 0xe8, site["constants"],
         b"\xe8" + struct.pack("<i", VC6_CONSTANTS_RELEASE - VC6_CONSTANTS_CALL - 5))
    jump(VC6_CONSTANT_LOOP, 0xe9, site["constant"], b"\x8b\x46\x30\x39\x58\x14")
    jump(VC6_COLOUR_START, 0xe9, site["colour"], b"\xb9\x09\x00\x00\x00")
    jump(VC6_COLOUR_NODE, 0xe9, site["node"], b"\x8b\x46\x40\x85\xc0")
    jump(VC6_COLOUR_PICK, 0xe9, site["pick"], b"\x8b\xcf\x6b\xc9\x58")
    jump(VC6_COLOUR_MEMORY, 0xe9, site["memory"], b"\x57\x8b\xd5\x8b\xce")
    jump(VC6_COLOUR_NONE, 0xe9, site["none"],
         b"\x8b\xd7\x8b\xce\xe8" + struct.pack("<i", VC6_NO_FREE - VC6_COLOUR_NONE - 9))
    jump(VC6_COLOUR_LATER, 0xe9, site["later"], b"\x8b\x15" + le(VC6_LIST))
    jump(VC6_BLOCK, 0xe9, site["block"], b"\x0f\xaf\x74\x24\x24")
    jump(VC6_USES, 0xe9, site["uses"], b"\x8b\x48\x18\x8b\x58\x0c")
    jump(VC6_USES_AGAIN, 0xe9, site["uses_again"], b"\x8b\x78\x0c\x80\xe1\xef")
    jump(VC6_LIVE, 0xe9, site["live"], b"\x29\x70\x0c\xeb\xe8")
    jump(VC6_INLINE_START, 0xe9, site["inline"],
         b"\x8b\xce\xe8" + struct.pack("<i", VC6_INLINE_PREPARE - VC6_INLINE_START - 7))
    jump(VC6_INLINE_VERDICT, 0xe9, site["verdict"], b"\x85\xc0\x74\x75\x8b\xd6")
    jump(VC6_INLINE_DONE, 0xe9, site["inlined"], b"\x85\xc0\x8b\xcb\x74\xb9")
    image.add_relocations(cave.fix)
    return f"{len(cave.b):x} bytes of hooks at {VC6_SECTION:x}"


def main():
    src, dst = sys.argv[1:3]
    data = bytearray(open(src, "rb").read())
    have = hashlib.sha256(data).hexdigest()
    if have == SHA256:
        done = patch_vc7(data)
    elif have == VC6_SHA256:
        done = patch_vc6(data)
    else:
        sys.exit(f"unexpected C2.DLL: {have}, wanted VC7's {SHA256} or VC6's {VC6_SHA256}")
    open(dst, "wb").write(data)
    print(f"{dst}: sha256 {hashlib.sha256(data).hexdigest()}, {done}")


main()
