# A "real" function inside another file's run of copies is a header inline: leave it out of that file's place in `.text`

Family: tools

**Symptom:** a file's earliest matched real function (one our object emits as NODUPLICATES) sits far from the rest of its
code, inside another file's run of inline copies, so the first-emitter rule of
[2026-11-11-2121](2026-11-11-2121-a-copy-belongs-to-the-run-of-the-first-file-that-emits-it.md) puts that file ahead of
files it really follows, and the copies around that function are tied to the wrong file or not at all. Seen with
Camera.cpp's `CCamera::IsSphereVisible(const CVector &, float, const CMatrix *)` at 420c40: it is out of line in our
Camera.cpp, but it sits in carctrl.cpp's run (420820 to 4212e0, between carai.cpp's code and `CCarCtrl::Init`), next to
its two-argument form's copy at 420d40, which #1886 made a Camera.h inline. Camera.cpp's own code starts at 509a30
(`bIsLampPost`), right after its run at 5096c0 to 509a20.

**Try:** leave such a function out when working out where each file's code starts. With 420c40 left out, carctrl.cpp's
run runs on from 420820 past 420c40 to 4212e0, and Camera.cpp's is 5096c0 to 509a20, and both are ordinary: 16 copies
placed, 8 in each (2026-11-12-0157-cp3). The function itself stays as it is (moving it into Camera.h would need Draw.h there, as #1886
found), but it is almost certainly a header inline whose first emitter is carctrl.cpp.

**Also seen:** a still-asm function of 64 bytes in such a run can be a copy too: carctrl.cpp's 420a60 (two `short`s
times a constant into a `CVector` with z 0, called only from `CCarCtrl::GenerateCarCreationCoors2` and
`GenerateOneRandomCar`) is an inline's copy, not real code of Vector.cpp, so it is no gap.
