# A negated || puts return true inline

Family: flow

**Symptom:** the original ends a `bool` function's last test by falling into `mov al, 1` (`jnp false; pop edi; mov al, 1; ...; ret`), with the `return false` blocks after it. `if (dt < 2000 || f2 < 1.0f) return false; return true;` gave `jp true` and the `return true` block last. Seen in `CEventAcquaintancePedHateBadlyLit::AffectsPed` (`4afa90`, #36). Android has `const bool b = CEventAcquaintancePed::AffectsPed(pPed); ... return b;`, and the original returns constants.

**Try:** `if (!(dt < 2000 || f2 < 1.0f)) return true; return false;`, with the base-class call as the `if` around the rest and `return false` after it, matched. `if (dt >= 2000 && f2 >= 1.0f) return true;` came within 5 lines, and `return dt >= 2000 && f2 >= 1.0f;` was further off.
