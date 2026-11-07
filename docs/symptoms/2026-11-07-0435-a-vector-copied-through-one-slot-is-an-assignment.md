# A vector copied through one stack slot is an assignment

Family: locals

**Symptom:** each component of a `CVector` result goes through the same 4-byte slot before it reaches the variable
(`fmul [25.0f]` / `fstp [esp+20h]` / `mov eax, [esp+20h]` / `mov [esp+2ch], eax`, three times), where ours stores the
products straight into the variable. `CWeather::AddSandStormParticles` and the end of `CWeather::AddRain` (#87) do this for
Android's `CVector vel = WindDir * 25.0f;`.

**Try:** declare the vector earlier and assign it: `CVector RoughPos, Pos, vel;` ... `vel = WindDir * 25.0f;`. Copy
initialisation builds the result in place; assignment builds `operator*`'s temporary and copies it with the implicit
`operator=`. In `AddRain` the vector had to be declared in the inner block too (`CVector vel;` before `RoughPos`): a
function-scope one made the frame 12 bytes bigger.
