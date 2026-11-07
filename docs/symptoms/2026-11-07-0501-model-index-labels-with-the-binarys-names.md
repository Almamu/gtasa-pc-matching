# Some model indices keep the binary's names

Family: data

**Symptom:** a function that's right fails with `?MI_FIRE_HYDRANT@@3GA went to miFireHydrant`: its label is `_miFireHydrant`, and
`try-func.py` wants the name to be part of the label. `CObject::Init` and `CObject::CanBeUsedToTakeCoverBehind` have ten of these
(`_miLamppost1` is Android's `MI_SINGLESTREETLIGHTS1`, `_miTwrCraneM02` its `MI_CRANETROLLEY`).

**Try:** declare them by the label's name in `ModelIndices.h`, with a comment giving Android's. Renaming the labels would touch
about 70 asm files that other pull requests are deleting.
