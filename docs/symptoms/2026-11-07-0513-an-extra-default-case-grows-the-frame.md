# A default case that only zeroes a local can be extra

Family: locals

**Symptom:** the frame is 4 bytes bigger than the original's and every slot above some point is off by 4, though the code
is the same (`CMenuManager::DrawControllerSetupScreen`, `0xdc` against `0xd8`), and the original's switch has no code for its
default.

**Try:** drop Android's `default: NewLineSize = 0;`: with the variable left unset in the default, `cl` keeps it in a byte
of the frame it already had, and the whole function matched. Look for the same in the other switches setting a local from
`RedefiningControls` in Frontend_PC.cpp: none of PC's have a default.
