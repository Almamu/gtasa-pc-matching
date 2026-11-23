# 2026-11-23: cpy2, inline copies the original lacks under LINK 7.0 (#3751, #3901, #2968)

**Job:** the copies under `link7.py --emulate-order` that move .text after 460630, each an inline (or a library
function) LINK keeps from our objects that the original has no copy of: write each call site so that no copy is
emitted, keeping the bytes. lnk6's drift list (journal 2026-11-23-2018-lnk6-*) is the starting point.

## Notes as I go

- *sprite2d.cpp's Sin/CosTabelInTableUnits (#2968).* DrawCircleAtNearClip (727d60) with the table read written out
  at its eight sites, `CMaths::ms_SinTable[(Int32)AngleWeAreAt & 0xff]` and `[(Int32)(AngleWeAreAt +
  SIN_TABLE_SIZE / 4) & 0xff]`, is the same bytes at once. Both helpers and their FAKEMATCH tag go.
- *WaterLevel.cpp's CosTabelUnbracketed (#2968).* Written out the same way, CalculateWavesForCoordinate (6e6ef0) is 42
  bytes off from +c3: the constant factor is loaded first and the table read is multiplied onto it, where the
  original loads the table entry and multiplies the factors onto it, as for an inlined call's result. A bracket
  round the read, `* (CMaths::ms_SinTable[...])`, gives that back: same bytes. The helper and its tag go.
- *png_mmx_support (7d34f0).* The original's png.obj ends with `png_access_version_number` (7d34e0, `mov eax,
  271ch; ret`) and pngerror.obj's `png_error` follows at 7d34f0, so RenderWare's png.c had no `png_mmx_support`. Every
  upstream switch that drops it (`PNG_USE_PNGGCCRD`, `PNG_USE_PNGVCRD`) also drops pngrutil.c's C filters, which the
  original keeps, so it's a patch of png.c (`thirdparty/patches/libpng-1.0.12/png.c.patch`).
- *CAEDataStream::GetID.* The three decoders' GetStreamID read `m_pStream->m_ID`; `m_ID` is public for them.
  Same bytes.
- *const CMatrix::GetRight.* The 6 sites (fmp's list): through `m_pMat` (non-const pointer, so the non-const GetRight
  the original has a copy of at 41bd00) in IsOnItsSide, GetNearestCarDoor, TaskCarUtils.cpp:646, ComputeMoveDir and
  KillPedWithCar's ProcessPed, all the same bytes. ProcessHarvester's two need `mat` itself non-const (`CMatrix &mat
  = GetMatrix();`): `m_pMat->GetRight()` or `GetMatrix().GetRight()` there with the const `mat` moves its frame (1155
  bytes). libGTASA's DWARF has `const CMatrix &` (6618), the one form here against it.
- *DotProductUnbracketed (#1985).* The roll test written out (three orders, `xx`/`yx`/`zx`, bracketed terms) is 13
  bytes off at +873; the forward speed written out with the roll test on the header's DotProduct, 918 from +b. Left.

## Done (PR 1)

- sprite2d.cpp and WaterLevel.cpp read the sine table at their sites; Maths.h's note says so. #2968's three helpers
  and their FAKEMATCH tags are gone (ms_SinTable's public tag stays: both files still read it).
- `CAEDataStream::m_ID` public, read by the three GetStreamID.
- The six const GetRight sites through the non-const GetRight.
- `thirdparty/patches/libpng-1.0.12/png.c.patch`, and VENDOR.md says why.

## Measured

`link7.py --emulate-order --compare`, origin/main d2eb199e5's objects / this branch:

| | main | branch |
|-|-|-|
| .text in place | 0x60469 bytes (9.02%), first drift 460630 | 0x61fdd (9.18%), first drift 460630 |
| drift points (lnk6's drifts.py, all rows) | 20 | 16 |
| COMDATs from another object | 2 | 2 |
| functions out of place | 611 (138 objects) | the same |

Gone: 502720 (GetID), 652ed0 (const GetRight), 6f00d0 (CosTabelUnbracketed), 728a90 (Sin/CosTabelInTableUnits),
7d34f0 (png_mmx_support). One row is new, 7bb77c (x3d_quat.obj, +0xb0 to +0x80): an aligned input absorbing part of
the running shift, like the LIBCMT rows at 835932-8370d0, not a copy.

## Learned

- try-func compares against build/'s exe, not config's: after a build.py that failed, every try-func of that unit
  compares against the broken function, and a right form reads as wrong (ProcessHarvester did here). Rebuild a
  matching exe before trusting try-func again.
- An inlined call's result is a factor of its own in a product: written out, a bracket round the read gives the same
  order (WaterLevel.cpp's cosines).
