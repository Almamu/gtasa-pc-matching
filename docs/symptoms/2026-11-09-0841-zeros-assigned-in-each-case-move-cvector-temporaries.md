# Zeros assigned in each case change how a case's CVector assignments are copied

Family: locals

**Symptom:** each case of a switch sets two CVectors from `CVector(x, y, z)` and six colour bytes. The original builds
both vectors in a temporary and copies them (`mov [esp+20h], imm` / `mov eax, [esp+20h]` / `mov [esp+44h], eax`), and
clears the colour bytes once before the switch; yours stores one vector in place and sets all six bytes in each case.
`CAutomobile::PreRender` (`6aab50`, #273), the siren cases.

**Try:** keep the `= 0` initialisers at the declarations and set only the non-zero colours in each case (drop Android's
`Green1 = 0;`... lines): the four cases' vectors then went through the temporary as the original's do. The colours are
still stored in each case where the original keeps them in registers to two shared tails.
