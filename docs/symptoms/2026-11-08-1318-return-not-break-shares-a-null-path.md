# A `return` instead of a `break` lets two switch cases share their tail

Family: flow

**Symptom:** two cases end alike (`pSequence->AddTask(new X(...)); m_pTaskEventResponse = pSequence;`), and the original
places the shared null-`new` path (`xor eax, eax; push eax; ... call AddTask; mov [ebp+24h], esi; jmp end`) between the
first case and the second, where ours places it after the second case. Seen in
`CEventHandler::ComputeVehicleOnFireResponse` (`4bb2e0`, #88).

**Try:** end the first case with `return;` instead of `break;` (nothing follows the switch): it matched.
`/home/owner/.cache/gtasa-pc/variants.py` found it among three tries.
