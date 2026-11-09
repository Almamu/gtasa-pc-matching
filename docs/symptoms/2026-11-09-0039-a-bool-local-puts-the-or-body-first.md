# A bool local puts an || condition's body first

Family: flow

**Symptom:** after `cmp ecx, 0x16; je` and `cmp ecx, 5; jne`, the original lays out the then block (with its own `ret`)
right after the tests and the else block after it; `if (a == X || a == Y) {...} else {...}` gives the else block first,
and so did the `switch`, `!=`/`&&` and early-`return` forms. `CIdleCam::GetLookAtPositionOnTarget` (50eae0), #26.

**Try:** the condition in a local first: `bool bFemale = pPed->GetPedType() == PEDTYPE_PROSTITUTE ||
pPed->GetPedType() == PEDTYPE_CIVFEMALE; if (bFemale) ... else ...;` matched.
