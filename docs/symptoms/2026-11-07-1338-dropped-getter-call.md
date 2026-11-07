# An out-of-line getter called twice in a row

Family: calls

**Symptom:** two calls in a row to the same out-of-line getter that returns a `CVector` by value, both into the same stack
slot, and only the second result is used: `CPlaceable::GetForward` (`41ccb0`) in `CTaskSimpleCarAlign::FixHeading`
(`645cb0`), where Android writes `CVector vPed = pPed->GetForward(); const float alpha = DotProduct(vPed, vCar);`. Ours made
one call and read the copy.

**Try:** `CVector vPed = pPed->GetForward();` left unused, then `DotProduct(vCar, pPed->GetForward())`. cl drops the dead
local but keeps the call, as the getter isn't inlined, and the second call reuses the dead local's slot. It matched at once.
