# An unsigned byte tested with `> 0` gives `jbe`

Family: flow

**Symptom:** `test al, al` followed by `jbe` where the compiled code has `je`, one byte different and nothing else moved.
`CDummyObject::UpdateFromObject` (#204) tests `pObject->GetIplIndex()`, a `uint8`, this way, and Android writes it as
`if (pObject->GetIplIndex() && CIplStore::IsIgnored(...))`.

**Try:** `GetIplIndex() > 0`. For an unsigned value `cl` keeps the `>` as `jbe` after the `test`, though it can only
differ from `!= 0` in form, while a plain truth test or `!= 0` gives `je`.
