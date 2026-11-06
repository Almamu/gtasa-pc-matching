# Decompiling

How a function gets translated and proven, and what's known about making this compiler match. Everything here was seen
on this project. New findings go in [symptoms/](symptoms/), and don't add what you haven't seen happen.

## How it works

The executable is built from `asm/`, one file per function. A function that matches replaces its asm: `cl` compiles
`src/`, and GNU `ld` puts the function at its place through a linker script generated from `config/link.txt`, so asm
leaves one function at a time and the build is the proof. ML and `cl` are the original ones, so the code is what it always
was, and only the linker isn't. It has to be `ld`: Microsoft's has no way to place one function or to give it another name.

Everything lives in `src/`, matching or not. Files go by their unit in `config/functions.csv`: `Game/Core/Entity.cpp` is
`src/Game/Core/Entity.cpp`, and `RenderWare/src/bacamera.cpp` is `src/RenderWare/src/bacamera.c`, as RenderWare is C.

- **Matching** functions are linked into both builds.
- **Drafts** are working code that doesn't match yet, inside `#ifdef NONMATCHING`. Only `build.py --nonmatching` and
  `try-func.py --draft` define it, so the matching build never sees them and keeps their asm. There's no separate folder for
  them: a draft sits in its file, next to the functions that match.
- **Anything else** in a file isn't linked at all, so a half-written function can sit there as long as the file compiles.
  Put it under `#ifdef NONMATCHING` too, or the file has to compile with it.

`config/matched/` says which is which. `config/aliases/` has what compiled code calls what's still in asm, and
`config/labels/` what asm calls what's now compiled. `try-func.py` writes all three, with one file per source file
(`Game/Core/KeyGen.csv` for `src/Game/Core/KeyGen.cpp`), so that work on different ones can't conflict.

## The loop

```sh
python3 tools/build.py                                     # once, for the original's bytes: must end in "matches"
python3 tools/try-func.py src/Game/Core/Entity.cpp         # lists what it compiled to, with their decorated names
python3 tools/try-func.py src/Game/Core/Entity.cpp 403e90 --symbol '?Foo@CEntity@@QAEXXZ'
python3 tools/try-func.py src/Game/Core/Entity.cpp 403e90 --symbol '?Foo@CEntity@@QAEXXZ' --accept   # takes its asm away
python3 tools/try-func.py src/Game/Core/Entity.cpp 403e90 --symbol '?Foo@CEntity@@QAEXXZ' --draft    # or keeps it as a draft
python3 tools/build.py                                     # must still end in "matches"
```

The comparison shows where the code differs, side by side, ours on the left. Bytes have to be the same other than what
the linker fills in, and that's checked too:

- a constant or string has to hold what the original's holds, so `55.0f` can't pass for `56.0f`;
- a function has to go to one address everywhere, and its name has to agree with a named label at that address, so
  calling the wrong function can't pass for the right one, though the bytes are the same;
- the listing at the end shows where each reference went. Read it: a placeholder label like `sub_4087E0` has no name to
  be checked against, so that one is on you.

## Non-matching builds

A function that won't match goes in `#ifdef NONMATCHING`, with a comment saying what differs:

```cpp
#ifdef NONMATCHING
// the original loads m_nFlags before m_nType, and this order swaps two registers
void CEntity::Foo()
{
    ...
}
#endif
```

`--draft` compiles with that defined and records the function. Once it matches, take the `#ifdef` away before `--accept`, as
accepting goes by the matching build: until then it says the function isn't in the file.

```sh
python3 tools/build.py --nonmatching    # build/gta_sa_nonmatching.exe, with the drafts in
python3 tools/check-relocation.py       # proves the game can move, against the original
python3 tools/playtest.py build/gta_sa_nonmatching.exe
```

Sections go wherever they fit here, so drafts can be any size. `--draft` can't tell what a function's references are from
bytes that don't match, so the link stops at what's missing: add those to the source's file in `config/aliases/` by hand, as `name,label`.

Moving code has broken things that a byte comparison can't see, so play a draft and look at what it does. A false pointer
moves just like a real one, and CJ once disappeared with no fault at all. `tools/gen-asm.py` lists the values it refused
to take for pointers in `build/false-pointers.txt`.

## Closing a near miss

Sort what's left of a diff before changing the source, as each kind has its own lever. After about 15 tries at one function
leave it as a draft, saying what differs and what you tried, and move on.

| What the diff shows | What it is | Lever |
|---|---|---|
| Instructions one side has and the other doesn't | Source structure | Find the missing statement, local, call or block |
| Another frame size, or other `[esp+N]` slots | Frame layout | `try-func.py ... --frame` lists the slots, so you can see which is extra |
| The same instructions with other registers | Register allocation | Definition order, what's used where, how blocks are split |
| The same registers in another order | Scheduling | Usually leave it, and look for a missing or extra statement nearby |
| One block where the other has two copies | Tail merging | Often a register difference: copies only merge when they came out the same |
| A call where the other side inlines, or the reverse | Inlining | `--flags '/d2inlS100'` or `/d2inlT200` try other limits on one function |

When a call inlines on one side only, [the logging compiler](#the-logging-compiler) says why. `--flags` tries any compiler flags on one function and records nothing. `/d2inlT<n>` and `/d2inlS<n>` are the inliner's cost
limits. `/FAs` is the listing behind `--frame`. `/Bd` and `/Bt` show the compiler's passes and timing, and
`/d1reportAllClassLayout` doesn't exist in this version.

## The logging compiler

`cl` can't report what its optimiser decides: the messages in `C2.DLL` only work for profile-guided builds, and no switch or
environment variable turns on the rest. So there's a patched copy of `C2.DLL` that logs each decision of the normal inliner,
with the scores behind it. `tools/patch-c2.py` makes that copy from `deps/`, and `tools/logging-cl.py` makes it in `build/logging-cl`
on first use and runs it. Its output for ordinary compiles was the same as the stock compiler's in 32 test builds without debug
info, but it's only for finding things out: the build never uses it, and a result has to come from `try-func.py`.

Run it with your file and its flags. The log path is relative to where you run it, and it's added to, so delete it between runs:

```sh
python3 tools/logging-cl.py /nologo /c /O2 /d2Fgout.log file.cpp
```

For RenderWare, use `/O2 /G5 /d2inlS100`. Each decision is a line:

```
C2LOG: caller test1 callee add1 go=1 cost78=2 size68=17 flags64=106a final=-1 early=-11 weighted=-1 inlS=9 inlT=74
C2LOG: caller test1 callee big go=0 cost78=156 size68=144 flags64=18ea final=-1 early=153 weighted=268 inlS=9 inlT=74
```

- At `/O2` a callee inlines if `early < inlS + 5`, or else if `weighted < inlT`. `/O1` compares `final < inlS` instead.
- `weighted` depends on the call site, so one function can inline in one place and not in another. That's what to look at when
  two callers disagree.
- `__forceinline` skips the scoring, so its scores stay `-1`.
- `/d2inlS<n>` and `/d2inlT<n>` move the limits, so a `C2LOG:` line says how far a call is from the other outcome.
- No line at all means it was turned down before scoring, as with SEH, classes passed by value and varargs.
- `go=1` doesn't promise it was inlined: a later step can still refuse, and an `ERR:` line can say so. Check the asm.
- A nested inline can show up several times, as it's looked at again. The field names are ours, worked out from behaviour.

It doesn't cover register allocation or block layout, which have no trace to turn on. It hasn't been tried on game code yet, so
say what you find in `docs/symptoms/`.

The patched DLL and its logs stay out of the repository, which `build/` sees to. What belongs here is the behaviour it shows,
written up like anything else that's been seen.

## Workarounds

Code that matches but probably isn't what the original said is a FAKEMATCH: it's the right bytes for the wrong reason, and
a later reader would take it for what the developers wrote. The big candidates:

- Pointer arithmetic or casts to reach something that should be a member or an array element.
- `__asm` blocks, and macros hiding them.
- An extra local, an odd copy or a `goto` that's only there to change the output.
- A statement or declaration order that only matches one way and makes no sense to read.
- Anything that contradicts what Android's source does for no reason the asm shows.

Each one gets a comment and a `cleanup` issue, saying what the workaround is, what the original does and what's been tried:

```cpp
// FAKEMATCH (#123): the original reads m_nFlags here, and only the cast through char* gets this register
```

They're accepted like any other function and count as matching, as the issue keeps the debt visible. `git grep -n FAKEMATCH
src` lists them. They come in families, so one finding often closes several. This isn't a way around a function that doesn't
match: that's a [draft](#non-matching-builds).

## Compiler

VS.NET 2002: `cl` 13.00.9466, with `/O2 /Gy /GX /MT`, which `try-func.py` passes for you.

- The game's code matches at `/O2`. `/G5` matched only 4 of 15 test functions, against 14 of 15 without it.
- RenderWare's C needs `/O2 /G5 /d2inlS100`: 0 of 4 matched with the default scheduling, and its compiler inlines further than
  `cl` does by default. `try-func.py` adds them for `src/RenderWare/`.
- `/Gy` gives each function a section of its own, and hasn't been seen changing code.
- RenderWare wasn't built with `/GF`: its strings are in writable `.data` in the original, where `/O2` puts them in `.rdata`.
  `/Ox` or `/O2 /GF-` give that, and neither changes any code.
- Most RenderWare objects in the SDK libraries are stamped with an unidentified tool, 48 build 9044, so some of it may
  never match with this compiler. Stop and say so rather than bending C around it.

## Declarations

- Only what the function needs has to be declared. `char pad[0x4e]` before the one member you use is fine while a class
  is being worked out, and the headers fill in as more of it is translated.
- Sizes and offsets come from this binary. Android's DWARF has the names and most of the shapes, but it's a different
  ABI and build: check every offset against the asm. A `CPed` isn't the same size on every platform.
- Other functions can stay declared only, as the tool follows references to where the original's go. Globals can be
  defined, as long as their initial value is the original's.

## Names

`asm/` has labels from the Android symbols (`_ZN10CStreaming12RequestModelEii`) or placeholders (`sub_7A71CB`), while
`cl` decorates as `?RequestModel@CStreaming@@SAXHH@Z`. `try-func.py` lists the decorated ones. Nothing has to be renamed
for a comparison, as it goes by address.

## Exception handling

A function with a `try`, or a local with a destructor, comes with funclets in `.text$x` and a table in `.xdata$x`, which
the executable keeps far from the function. `try-func.py` compares all three and the build places the funclets. The table
stays in `asm/rdata`, as it's mixed with other data, and the funclets are pointed at it. `new` is enough to get all this:
the compiler has to free the memory if the constructor throws.

## Globals

Define them in `src/` like any other code: `bool CStreaming::ms_bLoad = true;`, `static int count;`, or a plain `int g;` in
C. What's linked is still the asm's, at its original address, so moving code around never moves data. The compiled copy is
thrown away and the linker script gives its name to the asm's label, which is what `--accept` records in
`config/aliases/`. A `static` works the same way, under a name of its own, `__local_<file>_<name>`.

The definition isn't ignored: its initial value has to be what the original has, and references in data are followed
like those in code, so each entry of a vtable has to go to the right function, by name.

A global that doesn't exist in the original has nowhere to go yet, as there's no asm for it to stand in for, and a draft
can't use one.

## What can't be checked yet

- **The end of a vtable.** Entries are followed as far as the class declares them, so a class with fewer virtuals than the
  original passes. Declare them all.
- **Order.** Each function is placed on its own, so the order of functions in a file doesn't matter here.
- **Globals only a draft refers to.** Their initial value is checked once the function is accepted, not before.

## Things that look like bugs and aren't

- `python3 tools/playtest.py` can stick on a loading screen on any build, the original too. It's the game's own race:
  `CdStreamSync` tests `sectors` and then sets `waiting`, while `StreamReaderThread` clears `sectors` and then tests
  `waiting`. The main thread in `CdStreamSync` and the reader in its semaphore wait mean that's what happened.
- Wine sometimes fails to start `cl` right as another of its programs ends, with `ShellExecuteEx failed`. `build.py`
  tries again.
- `ML.EXE` starts a process per file at once, so what `tools/vc7.py` runs is `BATCH * JOBS` processes of about 9 MB each.
  Raise those and it'll run out of memory on the runners, which have 8 GB.

## Symptoms

What's been seen and what worked, one table per family. New findings go in [symptoms/](symptoms/) first, one file each
with a `Family:` line naming the table they belong to (see its README), and `tools/foldsymptoms.py` folds them in here from
time to time. Search both: `grep -ri <word> docs/decompiling.md docs/symptoms`.

### Conditions, switches and branch layout (`flow`)

| Symptom | Try |
|---|---|

### Statement and expression order (`order`)

| Symptom | Try |
|---|---|

### Calls and inlining (`calls`)

| Symptom | Try |
|---|---|

### Loops (`loops`)

| Symptom | Try |
|---|---|

### Floats (`floats`)

| Symptom | Try |
|---|---|

### Registers, locals and the stack frame (`locals`)

| Symptom | Try |
|---|---|

### Classes, vtables and exception handling (`classes`)

| Symptom | Try |
|---|---|

### Globals and constants (`data`)

| Symptom | Try |
|---|---|

### What the code does (`game`)

| Symptom | Try |
|---|---|

### The build, the tools and the toolchain (`tools`)

| Symptom | Try |
|---|---|

## Sources

Code and data may only be copied from the Android decompilation and its migrated IDA database. Everything else comes
from reversing this binary. Don't look at other GTA decompilations or reimplementations, in any form, however useful
they'd be.
