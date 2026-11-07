# A flag that joins two paths lowers a later call's weight

Family: calls

**Symptom:** a call inlines here and is a call in the original, and the logging compiler shows it under the limit by a few points.
`CControllerConfigManager::LoadSettings` (`530530`) had `MakeControllerActionsBlank` at `weighted=67`, with `inlT=74`.

**Try:** take out the `bool` that's set in one `if` and tested in the next, nesting the rest instead. Android's
`if (...) FileIsValid = true; if (FileIsValid) { ... }` scored 67, with nested `if`s or with early returns after it. With no flag it scored 78 and
stayed a call, and the bytes matched. The early part is the same in both (`early=35`), so it's the call site's weight that moves.
It's marked FAKEMATCH (#841), as the original may have had the flag.
