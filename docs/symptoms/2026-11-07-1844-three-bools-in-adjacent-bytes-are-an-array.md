# Three bools in adjacent stack bytes are an array

Family: locals

**Symptom:** a function sets one of three `bool`s per `switch` case and compares them after it. The original keeps the
stored one at `[esp + 4]` and, when no case is taken, reads the other two uninitialised from `[esp + 5]` and `[esp + 6]`;
yours has all three at the same byte (`[esp + 7]`, `-1` in `--frame`). `CCollision::PointInPoly` (`415730`), with
Android's `bool b1, b0, b2;`.

**Try:** `bool b[3];`, with `b[0]`, `b[1]` and `b[2]` for `b0`, `b1` and `b2`: that gave the three bytes in index order and
matched, with everything else as Android has it (#17).
