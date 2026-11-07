# `went to` a label of another name clears once the callee is built

Family: tools

**Symptom:** `+12: ?FindGarageForObject@CGarages@@SAHPAVCObject@@@Z went to CGarages__FindGarageForThisDoor` for
`CObject::ProcessGarageDoorBehaviour` (`44a4d0`), with the bytes right. The label on `44a240` was a guess that isn't Android's name
for the function, so a caller's name doesn't agree with it until the callee has left the asm. Accepting the callee isn't enough.

**Try:** accept the callee, run `python3 tools/build.py`, and compare the caller again: `try-func.py` reads the labels from the
build's map, which has them after that. It matched without a change.
