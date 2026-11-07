# specialfx.cpp's inline copies sit at the end of skidmarks.cpp's range

Family: data

**Symptom:** a run of tiny placeholders between `CSkidmarks`' last function and `C3dMarkers::User3dMarkerFindFirstFreeSlot`
(`720f00`-`720fa0`, filed under skidmarks.cpp): one `lea eax, [ecx + 0xa4c]; ... call CCamera__IsSphereVisible_Internal;
setne al`, six `mov eax, ecx; ret`, one that zeroes `[eax + 0x40]` and `[eax + 0x44]`, and a `jmp` to `CMatrix::~CMatrix`.

**Try:** they're specialfx.cpp's: `CCamera::IsSphereVisible2d`'s out-of-line copy (it uses `m_matInverse` at `0xa4c`), the implicit
constructors of the classes whose arrays the file defines (`CBulletTrace`, `CRegisteredMotionBlurStreak`, `CBrightLight`,
`CShinyText`, `CCheckpoint`, `C3dMarkers::user3dMarkers`, whose `CVector` members have `CVector() {}`), and `C3dMarker`'s
constructor and destructor (only `CMatrix`'s). `C3dMarkers::directionArrows`' constructor, defined right before
`DirectionArrowsInit`, is at `7210f0` inside the chunk and matched. Placement of each is unconfirmed: compile the file and read
the order with `llvm-objdump -t`.
