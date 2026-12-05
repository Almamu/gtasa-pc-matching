# 2026-12-05: the club's light beams no longer cut away the dance marker (GTA_FIXES, lgtA, #4948)

**Done.** #4948 was kept as PC's behaviour, with the user's note "look into a GTA_FIXES fix later". This is that look:
its fix option 1, the narrow one. In the dance club (area 17) the light beams, `Light_box1` (gen_int5.ide's model
18102), cut away the red marker that starts the dance minigame wherever they pass in front of it. Under
`#if defined(GTA_FIXES)`, `CFileLoader::LoadAnimatedClumpObject` gives that model's exact line
`IDE_FLAG_DONT_WRITE_ZBUFFER` (0x40) before `SetClumpModelInfoFlags`, so the beams draw without depth writes.

**Learned.**
- The beams are one instance, from a binary IPL in gta_int.img: (477.27, -18.17, 1001.65), area 17, a
  `CAnimatedBuilding` on the moving list. gen_int5.ide's `anim` line gives it 0x200084: draw last, no shadows, no
  back-face culling, and no 0x40.
- `CVisibilityPlugins::RenderEntity` draws it in the alpha entity list with depth writes on. In an interior the alpha
  test's reference there is 0 for every alpha entity, so the beams' nearly clear pixels and the inside faces of their
  cones write depth too. The marker (a script's `DRAW_SPHERE`, `MARKER3D_CYLINDER2`) is drawn after it, in
  `CSpecialFX::Render`, and fails the depth test behind them. The ceiling's glows behind the beams lost pixels the same
  way.
- Light models that are drawn last without 0x40 are common (floodbeams, `ufo_light02`, `LIGHT_SHARD_*`, lamps). So
  "draw last, no culling, no shadows" is no rule for "a beam": `DONUT_BLINDS2` has the same 0x200084, and it's blinds. The
  fix names the model and needs its exact line, as SilentPatch's peds.ide voice fix (FileLoader_overlay.cpp) does.
  A gen_int5.ide that sets the beams another way keeps its choice.
- Measured in the Linux port (GL ES 2 on llvmpipe, Xvfb, the scene hook plus a scratch test block, not committed): a
  red `CYLINDER2` of radius 1 on the club floor at (479.6, -17.4), the camera at (490, -13.5, 1001.8), the beams'
  animation held at 12 times from 0 to 4.4 s so that both runs draw the same poses. The before frames take PC's flags
  back (the test block clears the flag again). Wherever a beam crossed the marker, the before frames lost a corner or
  a stripe of it (at 3.2, 3.6 and 4.0 s the marker box's mean red was 136, 137 and 125; after the fix, 157, 162 and
  156). After the fix the marker shows through every beam.
- The beams keep their shape, colours and motion. What changes is where they overlap: before, the nearer face hid
  the farther one, with stippled patches inside the big cone and dark seams where beams crossed. After, they blend
  through each other, so those patches and seams are gone and the overlaps are a little brighter. A ceiling glow that
  the clear parts of the beams used to hide shows again. Between 3% and 14% of the frame's pixels differ by more than 24
  levels, almost all of them on the beams.

**Decided.** Option 1 only, as asked. Option 2 (drawing the 3D markers before the alpha entities) would change their
order against glass, fences and trees everywhere. The matching build is unchanged: it doesn't define `GTA_FIXES`.

**Next.** The maintainer decides whether now is "later". The frames are in lgtA's scratch (club-marker-crops.png,
club-before-after.jpg).
