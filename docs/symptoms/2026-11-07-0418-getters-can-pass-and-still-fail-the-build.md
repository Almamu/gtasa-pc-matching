# A getter can pass try-func on its address and still fail the build

Family: tools

**Symptom:** `try-func.py` says `matches` and `--accept` takes it, but `build.py` differs by one byte per getter, in the
displacement of a member.

**Try:** Check which member the asm reads, as the label can name its neighbour, and only the sum of a global and its offset is
checked. In `TimeCycle.cpp` the labels at `560390`, `5603a0` and `5603b0` say Green, Blue and Red `_BeforeBrightness`, and they
read `+0x18`, `+0x1c` and `+0x20`, which `CalcColoursForPoint` fills from red, green and blue. So they're the file's order, red
first. Accepting by label compared clean and put three bytes wrong in the executable. Changing the symbol in the file in
`config/matched/` to the function that reads that member fixes it, and the label in `asm/` can stay as it is.
