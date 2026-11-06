# Android's constants can be data here

Family: data

**Symptom:** where Android passes literals, the original loads them from `.data`, with an address that writes could reach, rather than
from the `.rdata` constants or as an immediate. `CAEWaterCannonAudioEntity::Service` loads nine floats from `0x8cc278` to `0x8cc298`, and
works out one more volume and frequency from them (`unk_8cc290 - 6.0f`, `unk_8cc294 * 0.5f`), where Android has `-9.0f` and `0.5f`.

**Try:** declare them `extern "C" float unk_8cc278;` under their placeholder and use them as variables, as they have no name in Android.
They stay in asm's data, and the comparison follows the label.
