# A load ahead of the branch that needs it

Family: flow

**Symptom:** a global is loaded before a branch, although only one side uses it, as `mov al, ds:[unk_b6f065]` between the `test`
and the `je` in `CDraw::CalculateAspectRatio`. The register is simply overwritten or ignored on the other side. Reading it
into a local first doesn't do it, as `cl` moves the load down again.

**Try:** read it on both sides. `cl` hoists a load both arms have, and if the arms then do the same thing it folds them and
leaves the load behind. Testing the same flag in both arms of the `if` matched at once, even though one of the tests no longer
exists in the code (#391).
