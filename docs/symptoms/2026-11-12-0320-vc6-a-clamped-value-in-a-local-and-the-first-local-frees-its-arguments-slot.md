# A value clamped before its store is a local, and the first local declared frees its argument's slot

Family: locals

**Symptom 1:** the original works a value out in a register, `if (a > b) a = b`, and stores it once, after stores the
source has after it; VC6 stores it, compares the stored value and stores again. `D3D9SetPresentParameters`
(d3d9device.c, 7f6cb0) had `Present.MultiSampleQuality = x; if (Present.MultiSampleQuality > y) ... = y;`.

**Try:** the value in a local, clamped, then stored: `DWORD quality = x; if (quality > y) quality = y;
Present.MultiSampleType = ...; Present.MultiSampleQuality = quality;`. It matched with that and the refresh rate as an
if/else of two stores (where the draft stored, compared and stored again). `min()` and the ternary didn't.

**Symptom 2:** a float local kept in an argument's stack slot is in the other argument's slot.
`RwD3D9CameraIsSphereFullyInsideFrustum` (7fad30) stored `-s->radius` over `sphere` where the original stores it over
`camera`.

**Try:** declare the local that takes the argument you're done with first. With `frustumPlane` (from `camera`)
declared before `s` and `negRadius`, VC6 reused camera's slot and the function matched.
