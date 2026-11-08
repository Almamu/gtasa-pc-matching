# An inclusive upper bound is `jg`, not `jge`

Family: flow

**Symptom:** a range test or a loop compares with one less than Android's bound: `cmp esi, 0x13f / jg` where `x < 320`
gives `cmp esi, 0x140 / jge`, or a strength-reduced loop ends on `jle` at the last element's address where ours has `jl` one
element further. `CCutsceneMgr::CreateCutsceneObject`, `LoadCutsceneData_loading` and `Update_overlay` (#106) test the
cutscene model indices like this, and `LoadCutsceneData_preload`'s loop over them walks `CStreaming::ms_aInfoForModel` up to
`[319]` with `jle`.

**Try:** write the bound inclusive, `x <= 319` and `for (i = 300; i <= 319; i++)`, where Android has `x < 320`. `cl` keeps
the constant as written: it doesn't turn `< 320` into `<= 319` or back. All four places matched with that alone, so the
original probably names the first and last of the 20 cutscene models.

The same holds for a loop counting down: `CPlayerCrossHair::Render`'s (`56ef90`, #50) shift of the old crosshair positions
ends on `cmp edx, &OldTime[2][0] / jge`, and Android's `for (C = 4; C > 0; C--)` gave `cmp edx, &OldTime[2][0] - 4 / jg`.
`for (C = 4; C >= 1; C--)` matched.
