# A vector constructor's arguments reference y before x, which turns a later sum round

Family: floats

**Symptom:** a later `(a.x - c.x) * (a.x - c.x) + (a.y - c.y) * (a.y - c.y)` computes its x side first where the original
computes y first, whatever order the terms are written in, and the only earlier use of `c`'s components is a constructor
call such as `CVector v(c.x + ..., c.y + ..., z);`. cl evaluates call (and constructor) arguments right to left, so that
call references `c.y` before `c.x`; by docs/symptoms/2026-11-12-1732 (5) the side whose leaves were first referenced later
(here x) is computed first.

**Try:** an earlier reference of the components in the other order, as the original must have had: the vector stored one
component at a time (`v.x = c.x + ...; v.y = c.y + ...; v.z = z;`) instead of constructed. In `CBirds::Update` (712330)
that let Android's inline range test replace two `DiffY`/`DiffX` locals declared y first (FAKEMATCH #691); with
Android's constructor kept it's 2 bytes off. A `const CVector &` for the camera position there instead of a copy is 954.
