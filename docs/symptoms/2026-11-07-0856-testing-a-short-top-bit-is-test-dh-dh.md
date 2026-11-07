# Testing a short's top bit is `test dh, dh`

Family: flow

**Symptom:** the original tests a 16-bit value with `test dh, dh / jns`, and ours has `cmp dx, 0x8000 / jb`. Android's
`if (!(ArrayInfo < 0x8000))` gives that compare in `CRunningScript::ReadArrayInformation`.

**Try:** `if (ArrayInfo & 0x8000)`. The original also reads the global case straight into a local and only goes through
a pointer in the other arm, so `mov edx, [edx + ScriptSpace]` stays one instruction, where a pointer shared by both arms
gives `add` and a `mov` after they join.
