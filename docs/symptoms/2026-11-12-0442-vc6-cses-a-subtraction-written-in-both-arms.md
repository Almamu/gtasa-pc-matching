# VC6 hoists a subtraction written in both arms itself; a local for it keeps it on the x87 stack

Family: floats

**Symptom:** the original computes `far - near` once before a branch and divides straight from it in each arm
(`fdivr [1.0f]` / `fdivr [ebx + 0x84]`), then stores the result once after the join. With the difference in a local
(`zRange = farPlane - nearPlane;`, Android-style), VC6 loads the dividend in each arm and shares one `fdiv st(1)` /
`fstp st(0)` at the join. Seen in `_rwD3D9CameraBeginUpdate` (7f8f20, d3d9device.c): `_33 = 1.0f / zRange` and
`_33 = farPlane / zRange`.

**Try:** write the subtraction out in both arms, `1.0f / (camera->farPlane - camera->nearPlane)` and
`camera->farPlane / (camera->farPlane - camera->nearPlane)`: VC6 hoists it above the test itself. In the same
function, the y products `viewOffset.y * recipViewWindow.y` came out with recipViewWindow.y loaded first in both
statements; swapping the operands did nothing (as #1862 says), but brackets round the x product of the statement before,
`_31 = (camera->viewOffset.x * camera->recipViewWindow.x);`, gave the original's order for y.
