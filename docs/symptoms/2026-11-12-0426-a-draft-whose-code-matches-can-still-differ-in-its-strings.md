# A draft whose code matches can still differ in the strings it references

Family: data

**Symptom:** try-func says `DIFFERS` with no `bytes differ` line, only `data at 8e25b8 differs: 436f6e76... against
436f6e76...` (the same first 16 bytes), once for each string the function pushes.

**Try:** read the string from the exe at that address and compare it with the source's. In `_rwD3D9ImageGetFromRaster`
(7ff270, d3d9convrt.c) two of the three `RWERROR` messages have no full stop in the game ("Conversion from rasters to
4bit images is not supported", "Conversion from non palettised rasters to 8bit images is not supported"), where the
draft had one; the third ("... compressed rasters is not supported.") does. With the stops removed it matched. A
message's text can't be guessed from the others in the same function.
