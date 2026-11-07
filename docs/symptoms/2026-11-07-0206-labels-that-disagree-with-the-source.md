# A wrong label can be renamed in asm/

Family: tools

**Symptom:** `try-func.py` says `?Terminate3D@@YAXPAX@Z went to ZN5CGame18ShutdownRenderWareEv` or `?FadeRed@CDraw@@2EA went to
fadeColor`, though the bytes match and the function or global is plainly the right one: `AppEventHandler` passes `53d910` its
`param`, as Android's does `Terminate3D`, and `53bb80` is the body of Android's `CGame::ShutdownRenderWare`.

**Try:** rename the label in every file of `asm/` that has it, to the Itanium name of what it really is (here
`_Z11Terminate3DPv` and `_ZN5CDraw7FadeRedE`). Labels don't change the bytes, so `build.py` still has to end in `matches`, and
the check then passes.
