# A wrong label in the asm can get a second one

Family: tools

**Symptom:** `+5a: ?GetDecisionMakerTypes@CDecisionMakerTypes@@SAPAV1@XZ went to ?getInstance@CDecisionMakerMgr@@SAPAV1@@Z`,
in code that otherwise matches: an old name in `asm/text` that isn't a placeholder, for a function that Android names otherwise.

**Try:** add the right name as a second `public` label in the asm file, next to the old one, and rebuild. The check passes if
any label at the address agrees, so the callers' asm stays as it is. Done for `004684f0`, which 17 asm files call. For a label
naming the wrong class of a function you're matching yourself, accept that function first and rebuild: its compiled name is then
at the address too, which is how `CEventPlayerCommandToGroup`'s constructor got past `CEventPlayerCommand__mC`.
