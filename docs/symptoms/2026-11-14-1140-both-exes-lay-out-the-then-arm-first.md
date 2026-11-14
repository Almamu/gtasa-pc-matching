# Both exes lay out an if's then-arm first

Family: flow

**Symptom:** an `if (x == 0) A; else B;` compiles with A first in ours, and both 1.0 (`test al, al; je` to A) and
Steam's VC10 build have B first. `CAEScriptAudioEntity::ProcessMissionAudioEvent` (4eccf0), the mesh gate cases
1100 and 1101: both exes put the 69 (WIRE_FENCE1) call first, Android's text has `m_nMeshGateTriggerCount == 0` with
the 70 call first. Both exes also lay case 1131 out ahead of 1145, where Android's text has it after 1101.

**Try:** swap the arms and invert the test (`!= 0` or the bare member compile the same); move a case block to where
both exes put it. Together: cl 13 433 -> 367 masked instructions, and VC10's layout of those cases becomes Steam's.
When a draft is a SecuROM-rewritten function with a certain Steam pair, VC10's block order against Steam's tells the
source's arm and case order where cl 13's cross-jumping hides it.
