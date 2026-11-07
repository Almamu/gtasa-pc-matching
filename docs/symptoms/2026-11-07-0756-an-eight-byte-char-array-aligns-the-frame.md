# An eight-byte char array aligns the frame

Family: locals

**Symptom:** yours starts `push ebp / mov ebp, esp / and esp, 0FFFFFFF8h`, and the original has a plain `sub esp` with no
`double` in sight.

**Try:** a local `char` array of exactly 8 bytes is given 8-byte alignment. In `getDvdGamePath` (`win/osw.cpp`), `char root[8]`
aligned the frame and `char root[5]`, which takes the same slot, didn't.
