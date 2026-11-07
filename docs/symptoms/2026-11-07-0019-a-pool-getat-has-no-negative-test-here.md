# `CPool::GetAt` has no negative test in this binary

Family: classes

**Symptom:** a `GetAt` from Android gives `test ecx, ecx / jl` before it touches the flags, and the original goes straight to `sar`
and a byte compare with the flags. Seen in `CCarGenerator::Process` (`6f3e90`), and `CPools::GetVehicle` (`54fff0`) has the same shape.

**Try:** `if (m_aFlags[index >> 8] == (index & 0xff))` on its own in `Pool.h`. Android's `index >= 0 &&` is its own, from a comment that
was about ARM code, and nothing compiled here had used `GetAt` yet.
