# An SDK object can be another version of the game's file

Family: tools

**Symptom:** the SDK's object for a RenderWare file has the game's bytes for some functions and not for others, with code
the game doesn't have. In `rwcore.lib`'s `babinfrm.obj` (48 build 9044), `_rwFrameListStreamRead` ends with a loop calling
`RwFrameGetRoot` and `RwFrameUpdateObjects` that the game's (`807970`) lacks, while `_rwFrameListInitialize`,
`_rwFrameListStreamGetSize` and `_rwFrameListStreamWrite` are the game's bytes. The game's `_rwFrameListStreamRead` matched
with cl 13 as it was.

**Try:** diff the SDK object against the game's asm, not only against what cl makes (`fdiff.py` compares two objects): a
function whose SDK copy isn't the game's is no evidence that the 9044 compiler built it, so try it as usual.
