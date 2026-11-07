# A float test in an || chain, with the else block laid out first

Family: flow

**Symptom:** a float test with `test ah, 41h; jnp far`, followed by more tests that also jump to `far`, where `far` holds a
short block after the long one. A `>` in Android gives `jne`, and `&&` chains can't get the `jnp`.

**Try:** the condition may be the negated `||`, with the short block as the `if`: `if (CWeather::Rain <= 0.0f ||
CCullZones::PlayerNoRain() || CCullZones::CamNoRain() || CGame::currArea) fNewRainVolume = -100.0f; else { ... }` matched in
`CAEWeatherAudioEntity::Service`, with the `-100.0f` block after the `else`'s. `if (!(CWeather::Rain <= 0.0f) && ...)` with
the blocks the other way gives the same bytes. Android's `fNewRainVolume = -100.0f;` before the test keeps the value in a
stack slot across the calls, which the original doesn't have.
