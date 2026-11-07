# A nested min stored to a global needs a local to stay on the x87 stack

Family: floats

**Symptom:** the original keeps `Min(Min(g, a), b)` on the x87 stack to one `fstp g` (`fstp st(0); fld b; fstp g` on b's
arm), where `g = CMaths::Min(CMaths::Min(g, a), b)` stores in each arm and copies b with `mov eax, b; mov g, eax`, and
Android's two statements store `g` twice. `COccluder::ProcessLineSegment`'s four on-screen bounds.

**Try:** `float Val; Val = CMaths::Min(CMaths::Min(g, a), b); g = Val;`, as in `*a-local-keeps-the-fld-fstp-of-a-max*`.
It matched, as a FAKEMATCH (#695). The macros, other argument orders and a const-reference Min didn't.
