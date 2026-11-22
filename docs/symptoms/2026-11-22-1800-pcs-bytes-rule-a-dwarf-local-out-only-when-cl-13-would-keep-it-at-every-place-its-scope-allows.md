# PC's bytes rule a DWARF local out only when cl 13 would keep it at every place its scope allows

Family: locals

**Symptom:** libGTASA's DWARF declares a local our text lacks, Android's text has it, and declaring it at its DWARF
line changes cl 13's bytes. Is it a FAKEMATCH tag (the original had it, cl needs ours without it) or an RV note (PC's
source didn't have it)?

**Try:** ask whether the bytes rule the local out, trying it at every position the DWARF scope allows that doesn't
contradict the declaration line:

- **The bytes rule it out: RV note.** cl 13 keeps an unused CRGBA's four stores wherever it's declared, so if PC's
  source had the local, PC's bytes would have those stores. Where they don't, PC differs from Android's text. nol7
  (#3823) noted six this way, on the coordinator's correction after first tagging them: CExplosion::Update's
  `dummyColor` (DWARF 1024, +14 bytes, Explosion.cpp:149), CPed::ProcessBuoyancy's `dummyColor` (2728, +210,
  Ped.cpp:1622), CPed::PlayFootSteps' `colSand` (4877, +24, Ped.cpp:3065), CAutomobile::UpdateWheelMatrix's
  `rgbaSplashWaterColor` (6917, +72, Automobile.cpp:5617), CPostEffects::Render's `fogcol` (2640, +11,
  PostEffects.cpp:1680) and CWeather::AddRain's `dummyCol` (1208, +3, weather.cpp:678):

  ```cpp
        // RV: libGTASA declares unused CRGBA dummyColor (DWARF line 2728); cl 13 keeps an unused CRGBA's stores, and
        // PC has none, so PC's source didn't have it
  ```

- **The bytes don't rule it out: `FAKEMATCH (#3818)` tag.** A different allocation or schedule, with no code the
  original would have to contain, is what cl does with the original's text. CPickups::DoPickUpEffects' unused
  `bool bDoLightEffect` (DWARF 2147, const 1) moves a spill slot from `[esp+0x10]` to `[esp+0x14]` at all six positions,
  8 bytes from +258 with no store added (nol8, #3825, pickups.cpp:593). SetupLighting's `float LightMult` takes a stack
  slot (nol7, Renderer.cpp:652). And where any position gives PC's bytes, nothing is ruled out either: CWeaponEffects::
  Render's `m_fSpread` (DWARF 385) is 10 bytes off from +a10 at its block's start, but the same bytes after the
  inner if/else or at the block's end, places its declaration line rules out (rct, #3820, WeaponEffects.cpp:214).

It's the same line rct drew for forms
([11-22-1800](2026-11-22-1800-a-kept-form-that-libgtasas-rows-or-dwarf-contradict-gets-a-fakematch-tag-unless-pcs-original-plausibly-differs.md)):
a plain note needs a reason PC's original differs, and "cl gives other bytes" alone isn't one. A CRGBA that PC does
store in place, written as a `CRGBA` constructor call, is the other case: a tag
([11-20-0306](2026-11-20-0306-a-dwarf-crgba-local-where-pc-stores-the-four-bytes-stays-tagged-as-pcs-crgba-constructor-is-out-of-line.md)).
Where older RV notes stand on byte differences alone is still open on
[#3818](https://github.com/Almamu/gtasa-pc-matching/issues/3818).
