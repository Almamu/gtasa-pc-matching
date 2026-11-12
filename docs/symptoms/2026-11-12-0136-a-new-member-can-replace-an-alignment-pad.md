# A new member can take the place of a redundant alignment pad

Family: classes

**Symptom:** declaring a member a function needs (CAutoPilot::FramesFloating at 0x51, for CCarCtrl::DragCarToPoint)
flips the count-fragile functions (CStats::ConstructStatLine 55a780, PedGroup.cpp's AllocateDefaultTasks 5f8180), and
no split of the `_padNN` after it brings them back.

**Try:** remove a `_padNN` the compiler inserts anyway, such as two bytes between an Int16 at 0x88 and a pointer at 0x8c
(`_pad8a` in CAutoPilot), so the class keeps its count of declared symbols. The layout is unchanged and both functions
matched again without re-tuning a pad.
