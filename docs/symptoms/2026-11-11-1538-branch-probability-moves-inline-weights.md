# How an if is written moves the inline weight of calls inside it

Family: calls

**Symptom:** the logging compiler shows a callee's `early` cost the same at two call sites but `weighted` several times
higher at one: `weighted` is `early` scaled by how likely cl thinks the block is (about 2.7x at the top of a function,
4.5x behind one `&&` or inside one `if`, 8x two levels down, 1.5x inside a loop body). A call the original inlines (or
calls) sits on the wrong side of inlT 74.

**Try:** forms of the test that change cl's estimate rather than the nesting, which doesn't: nesting the ifs, early
returns and `== false` left the weights alone. A test kept in a bool local, or a whole `(A && B) == true`, dropped
operator-/*/+ from 84/84/102 to 48 in `CVehicle::BladeColSectorList` (6daf00), which then matched; `(A || B) == true` as
the last test of `CVehicle::DoBoatSplashes` (6dd130) raised operator- and Magnitude from 66 to 92, out of line as in the
original. Both are FAKEMATCH #1691. A callee's own body counts too: `CTrailer::NoSupportRequired` as
`if (x == -1000.0f) return true; return false;` costs early 15 against 18 for `return x == -1000.0f;`, so it inlines in
`CVehicle::UpdateTractorLink` (weighted 67) and not in UpdateTrailerLink (597), as in the original, with the same
out-of-line copy (6d0af0). Swapping the operands of `&&` also moves it, but changes the code.
