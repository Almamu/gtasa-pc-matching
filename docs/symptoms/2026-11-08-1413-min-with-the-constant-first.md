# MIN with the constant first

Family: floats

**Symptom:** around a `MIN(x, 4.0f)` the original loads the constant and compares it against the value (`fld [4.0]` / `fcomp st(1)`), where ours compares the value with the constant in memory (`fcom [4.0]`), and the two arms of the conditional swap places: 0xc bytes shorter, everything after shifted. Seen in `CPedGeometryAnalyser::CanPedJumpObstacle(ped, entity, normal, pos)` (`5f32d0`, #238), where Android has `vecTestAheadPos *= MIN(2.0f / fHorizontalNormalMag, 4.0f);`.

**Try:** `MIN(4.0f, 2.0f / fHorizontalNormalMag)` matched. `CMaths::Min` in either order, `MAX` and the conditional written out were further off.
