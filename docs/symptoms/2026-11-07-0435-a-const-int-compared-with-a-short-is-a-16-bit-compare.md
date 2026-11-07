# A const int compared with a short is a 16-bit compare

Family: flow

**Symptom:** the original sign-extends a `short` and compares it 32 bits wide (`movsx eax, dx` / `cmp eax, 12h` / `je`,
then `cmp eax, 11h`...), and ours compares the 16-bit register (`cmp dx, 12h`). `CWeather::Update`'s heat haze test (#87),
with Android's `const Int32 hhw01 = WEATHER_SUNNY_DESERT;` ... `if (OldWeatherType == hhw01 || ...)`.

**Try:** drop the `const`: `Int32 hhw01 = WEATHER_SUNNY_DESERT;` gave the `movsx` and the 32-bit compares. The same
function's `IsSunny`-style inline tests, which compare with the enum directly, stay 16-bit in both.
