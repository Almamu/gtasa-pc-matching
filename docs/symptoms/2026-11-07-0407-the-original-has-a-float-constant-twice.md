# The original has a float constant twice

Family: tools

**Symptom:** `try-func.py --all` ends in `1 failed`, with `__real@3d23d70a goes to 872ce8, and to 858cec from another
function`, though both functions match and `build.py` ends in `matches`. The original has `0.04f` twice: `CWeaponInfo`'s
(WeaponInfo.cpp) at 872ce8 and the one `CFallingGlassPane::Update` (glass.cpp, from `GetRandomNumberInRange(0.02f, 0.06f)`)
and 28 other functions in asm use at 858cec. `--all` exempts strings from its one-address check, not `__real@` constants.
Once a constant has two labels in `config/aliases/`, `build.py` resolves it per file, so a draft in a third file that uses
it (`CSprite2d::DrawBarChart`, `CEscalator::Update`) is an undefined reference in `build.py --nonmatching` until its own file has a row.

**Try:** nothing in the source: both are right. Give the draft's file its row by hand (`__real@3d23d70a,unk_858cec` in
`sprite2d.csv` and `fluff.csv`, after reading which label the draft's asm uses) and say in the pull request why `--all` fails.
