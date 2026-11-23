# Cite libGTASA's rows by their absolute line, and a DWARF local by the function that holds it

Family: tools

**Symptom:** a cite in a comment, a symptom file or a result file names a libGTASA row or DWARF line that isn't where
the cite says. `tools/lines.py --cols` has nothing at that line, or the DWARF local at that line is in another function
with the same name. Two passes copied such numbers on:

- fin2's result file and PR body gave `CPhysical::ProcessCollision`'s three cast stores as rows 358:47, 363:41 and
  368:44. lines.py has them at Physical.cpp:1495:47, 1500:41 and 1505:44 (aud28, #3888), so 1137 lower, numbered
  from some point of fin2's own. cst's result file gives `CBike::ProcessRiderAnims`' CBmx store as 43:39. That is
  Bike.cpp:5628:39, counted from the function's first row (5585:0), as cst's `kit/spl.py` prints it.
- RealTimeShadow.cpp's two RV notes on `bgColor` (ool, #3846) cited the wrong DWARF line for each overload of
  `CShadowCamera::Update` (aud27, #3872). libGTASA has two `bgColor` locals: DWARF line 259 is in
  `_ZN13CShadowCamera6UpdateEP7RpClumpbP4CPed`, mobile's `Update(RpClump *, bool, CPed *)`, and 356 is in
  `_ZN13CShadowCamera6UpdateEP8RpAtomic`. The notes said 356 for the RpClump one, and called 356 the RpClump overload's in
  the RpAtomic one. aud27 fixed both comments (RealTimeShadow.cpp:180 and :217).

**Try:** cite what `python3 tools/lines.py lib/armeabi-v7a/libGTASA.so <mangled> --cols` prints in ../gtasa-android:
the file, the absolute line and the column. When a tool or another agent's file gives a short number for a big file,
check it against lines.py before copying it. A splice tool's output can be counted from the function's start, and
Android's text has 4-space levels where libGTASA has one tab each, so its columns differ too. For a DWARF local, find the
subprogram that holds it first. In `llvm-dwarfdump` output that is the `DW_TAG_subprogram` it is nested under (its
lexical blocks and inlined calls sit in between). That DIE's `DW_AT_specification` or `DW_AT_abstract_origin` gives the
mangled name, which tells the overloads apart. Do that before
citing the local's `decl_line` for a function whose name is overloaded.
