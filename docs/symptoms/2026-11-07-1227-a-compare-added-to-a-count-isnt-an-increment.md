# A compare added to a count isn't an increment

Family: flow

**Symptom:** a loop counts with `mov eax, 1; jmp; xor eax, eax; add ebp, eax` after a float compare (`fcomp; fnstsw;
test ah, 5; jp`), where Android's `if (f < 0.125f) nPassengers++;` gives `jp` over an `inc`, and the registers around it
come out different too. Seen in `CCarCtrl::SetUpDriverAndPassengersForVehicle` (`4217c0`).

**Try:** add the comparison's result, `nPassengers += CGeneral::GetRandomNumberInRange(0.0f, 1.0f) < 0.125f;`, which
matched the whole function at once.
