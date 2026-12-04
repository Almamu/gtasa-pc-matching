# 2026-12-04: "Ice Cold Killa"'s birds, and main.scm's own bugs fixed as a mission is read (GTA_FIXES, from SilentPatch, spC, #5007)

**Done.** Two SilentPatch fixes (MIT, by Silent) that together put the birds back in "Ice Cold Killa"'s skylight
cutscene, rewritten as plain source under `GTA_FIXES`: the `CREATE_BIRDS` command's coordinates, and the first of
SilentPatch's main.scm fixes, which brings the way the others will be made.

**Causes, in our source and main.scm.**

- `CREATE_BIRDS` (`CRunningScript::ProcessCommands2100To2199`, script11.cpp) assigns `ScriptParams[0]` to `[5]` to
  its float coordinates directly, so the float bits are converted as integers (SilentPatch's patch turns the six `fild`
  at 471967-4719c7 into `fld`). A coordinate of 28.0 (0x41e00000) becomes about 1.1e9: every bird was made millions of
  units away and `CBirds::Update` removed it.
- main.scm (1.0) has two `CREATE_BIRDS`, both in SYND4 ("Ice Cold Killa", mission 61). The second is made at
  -2616.11 1408.63 6.5. The first is made at 2682.42 1420.24 28.0 and flies to -2630.36 1411.7 28.0: the first X lost its
  sign, so those birds are made in Las Venturas, out of the camera's range, and are removed too.

**The change.**

- `CREATE_BIRDS` takes its six coordinates as floats, as every other command does (`*(float *)&ScriptParams[n]`).
- `CTheScripts::FixMissionScript(MissionIndex)` (script.cpp, declared in script.h under `GTA_FIXES`) is called by
  `LOAD_AND_LAUNCH_MISSION_INTERNAL` after main.scm's mission is read into ScriptSpace and its locals are wiped, before
  `StartNewScript`: where SilentPatch hooks the same `WipeLocalVariableMemoryForMissionScript` call. A fix gives the
  original's bytes and the fixed ones; `ReplaceInMissionScript` changes them only when the original's are in the
  mission's 69000 bytes exactly once, so another main.scm is left alone. Mission packs' scripts aren't touched. For SYND4
  it puts the sign back: `CREATE_BIRDS 2682.42f` becomes `-2682.42f`.

**Checked** against the user's 1.0 main.scm (read in place, never copied): the mission table gives SYND4 at 0x18b2f2,
its `CREATE_BIRDS 2682.42f` bytes are found once in the 69000 bytes read from there, at its offset 3252, and the
two `CREATE_BIRDS` above are main.scm's only ones.

**Next.** The other main.scm fixes on #5007's list, through `FixMissionScript`.
