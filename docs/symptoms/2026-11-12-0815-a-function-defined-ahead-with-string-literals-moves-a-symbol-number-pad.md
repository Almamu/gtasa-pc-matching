# A function defined ahead of a padded one moves its pad, through its string literals

Family: tools

**Symptom:** a function whose declaration the header already has, written out in the .cpp ahead of a symbol-number-sensitive
function, flips that function although no header changed. `CStats::GetStatID` (`558de0`, Android's two `sprintf`s of
`"stat_f_%d"` / `"stat_i_%d"` into `gString`) matches, and puts `ConstructStatLine` (`55a780`) one `lea` off: `[edx + ecx]` for
the original's `[ecx + edx]` at `55b031`, 3 bytes. The two literals are new symbols (`??_C@...`), numbered where the function is.

**Try:** count a new function's string literals and floats like header declarations when a file has a pad (Stats.cpp's #1259 `D`
structs): with GetStatID in, counts 0, 1, 3, 4, 6, 11, 12 and 20 give ConstructStatLine's bytes and 2, 5, 7-10, 13-19, 21-23
don't (FindCriminalRatingString matched at all of them); the build matches at 11.
