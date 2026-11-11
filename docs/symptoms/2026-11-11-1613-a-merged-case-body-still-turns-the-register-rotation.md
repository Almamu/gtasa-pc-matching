# A case body that cl merges away still turns the scratch-register rotation

Family: locals

**Symptom:** a big `switch` whose case bodies each load the same three arguments (`mov ecx, [esp+10h]; mov edx, [esi+0D4h];
mov eax, [esp+14h]`) matches up to one case, and from there every case loads them one register further round the
`eax`/`ecx`/`edx` rotation than the original, to the end of the function (stores after the switch included). Nothing in the
case before it accounts for it: putting a dummy load after that case's call fixes every register after it.

**Try:** a case the original wrote as its own copy of a body that another case has too. In `CCam::Process` (`526fc0`, #26)
the table sends `MODE_SNIPER` to the same body as `MODE_M16_1STPERSON`, `MODE_HELICANNON_1STPERSON` and `MODE_CAMERA`, but
written as Android groups them the rocket cases' registers were one step off. `case MODE_SNIPER:
Process_M16_1stPerson(...); break;` written on its own between the follow-ped and rocket cases, with the other three
further down, matched the whole function: cl merges the two identical bodies (one copy survives, at the later place), but the
four loads of the copy it drops still count in the rotation (4 is one step round three registers).
