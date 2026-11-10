# A wrong alias links to another function without an error

Family: tools

**Symptom:** `try-func.py --accept` reports 0 failed, but the next `build.py` doesn't match, and `try-func.py --all` can't say why, as it needs a matching build to compare against. The exe differs from a matching one in a single `call`'s four bytes. Seen after accepting `CTaskSimpleJetPack::ProcessControlInput` (`67e7b0`, #261): the accept added `?Min@CMaths@@SAMMM@Z,max`, from IDA's `_max` in the asm, and `max` resolved to something else, while the function at `404330` is labelled `_ZN6CMaths3MinEff` (16 other files alias it so).

**Try:** keep a copy of the last matching exe, or build one by checking the previous commit's files out, rebuilding (only the changed file recompiles) and restoring them; then `cmp -l` the two exes, map the offset to an address, and check the alias for whatever is called there. Grep `config/aliases` for how other files spell the same symbol's label before trusting one an accept adds.

Seen again with `CPedDamageResponseCalculator::AccountForPedDamageStats` (`4ad430`, #36): the same `max` alias, the same
four bytes (`4ad537`, file offset `0xac937`).

**Fixed:** the `max` row came from the label mix-up in `2026-11-08-0210-accept-drops-the-underscore-of-a-label.md`,
which `try-func.py` no longer makes. The way to find a wrong alias above still holds for any other.
