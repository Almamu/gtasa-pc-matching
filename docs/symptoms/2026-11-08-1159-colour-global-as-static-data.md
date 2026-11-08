# A colour global the original holds as static data

Family: data

**Symptom:** `data at 8d37e8 differs: 00000000 against ffffff05` on a `CRGBA` global defined as `CRGBA X(255, 255, 255, 5)`:
CRGBA's constructor is out of line, so cl initialises it at run time and leaves zeros, where the original's `.data` holds
the colour (`CWaterLevel::m_WaterFogCol` and `m_WaterFogInsideCol`, used by `RenderWaterFog`, `6e7760`).

**Try:** declare it `RwRGBA` with a brace initialiser, `RwRGBA X = {255, 255, 255, 5}`: the members read the same, and
`RenderWaterFog` matched.
