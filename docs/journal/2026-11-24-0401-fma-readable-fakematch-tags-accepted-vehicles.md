# 2026-11-24: FAKEMATCH tags accepted as readable, Game/Vehicles (fma)

**Done.** The maintainer's 2026-11-24 ruling (step 1, see the RenderWare entry of the same morning) for
`src/Game/Vehicles`, comments only.

Accepted (22 sites): declaration orders (Automobile.cpp, WaterLevel.cpp; sa_modern#3818), orien[] set element by element
(sa_modern#1640), DotProduct written out (sa_modern#1985), plain locals, a block counter, an initialiser and a `while` (Bike.cpp,
Vehicle.cpp, train.cpp; sa_modern#3489), a split declaration (sa_modern#2443), brackets (Planes.cpp sa_modern#2371, Vehicle.cpp gtasa-windows-matching#12 and sa_modern#1766),
m_pMat for GetMatrix() (sa_modern#1162), a test in a local and `== true` (sa_modern#1691), an argument order (sa_modern#3487), a declaration place
and a written-out operator* (sa_modern#2933, sa_modern#2524), the alpha local (sa_modern#2165), OneMinusAlongX (sa_modern#2503), fabsf (sa_modern#3464) and door.cpp's
fAngle (sa_modern#2396). Vehicle.cpp's FlyingControl note now says which of its two parts is still tagged.

Kept (unreadable): the unused-local pads of Bike.cpp (sa_modern#2345), Heli.cpp (sa_modern#2518), Planes.cpp (sa_modern#2371) and train.cpp
(sa_modern#2101); FlyingControl's dead statement (gtasa-windows-matching#12); WaterLevel.cpp's dead Shad1/Shad2 stores (sa_modern#3489).
