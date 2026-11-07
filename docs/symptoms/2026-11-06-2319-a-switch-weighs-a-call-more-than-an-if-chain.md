# A switch weighs a call more than an if chain

Family: calls

**Symptom:** the original inlines a large function at two call sites, and yours only at the second, with the same callee and
arguments. Without `AddAudioEvent(160, ...)` inlined, `CAEDoorAudioEntity::UpdateParameters` kept a `call` and had no `push ebp`.

**Try:** read `weighted` for each call site in the logging compiler. Android's `switch (pSound->GetAudioEvent())` with two cases
gave `weighted=77` for the first call, over `inlT=74`, and the same code as `if (AudioEvent == 159) ... else if (AudioEvent ==
161)` gave `weighted=60`, and matched. `early` was 30 in both.
