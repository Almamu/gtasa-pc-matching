# Copying a vector's components to locals fixes a mirrored x/y

Family: floats

**Symptom:** a function that's otherwise exact has its x and y mirrored: two float locals (`DeltaX`, `DeltaY`) in each
other's stack slots, a `Sqrt(v.x * v.x + v.y * v.y)` loading `v.y` before `v.x`, and dot products summing their terms the
other way round. Declaration order, unused locals, extra declarations ahead of the function, `Magnitude2D()` and every
order of the terms in the source changed nothing. Seen in `CCarAI::MakeWayForCarWithSiren` (`41d660`), 15 bytes off.

**Try:** Android's `CarSpeedX = pVehicle->m_vecMoveSpeed.x; CarSpeedY = pVehicle->m_vecMoveSpeed.y;` ahead of
`Sqrt(CarSpeedX * CarSpeedX + CarSpeedY * CarSpeedY)`, used only there, with the later dot products reading
`m_vecMoveSpeed` directly. It matched, with the `Delta` slots right too. Using the copies in the later dot products as
well, as Android does, spills them to the frame (0x3de bytes against 0x3d0).
