# A second HRESULT test in one local compares with the register holding 0

Family: locals

**Symptom:** `CAEAudioHardware::Initialise` (`4d9930`, #113) tests two HRESULTs for failure. The original has
`test eax, eax` / `jge` for the first (`EAXDirectSoundCreate8`) and `cmp eax, ebx` / `jl` for the second
(`SetCooperativeLevel`), `ebx` being the 0 the function keeps for its null tests. Testing each call's result directly,
`< 0` or `FAILED(...)`, gives `test eax, eax` for both.

**Try:** one `HRESULT hr` for both: `hr = EAXDirectSoundCreate8(...); if (FAILED(hr)) return false;` and later
`hr = field_DA0->SetCooperativeLevel(...); if (FAILED(hr)) return false;`. The second test became `cmp eax, ebx`, and the
function matched.
