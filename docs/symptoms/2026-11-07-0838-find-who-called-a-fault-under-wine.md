# Who called the function that faulted, under wine

Family: tools

**Symptom:** `tools/playtest.py` says `Unhandled page fault` with no stack: `wine.log` has `+seh`'s registers and no more, and attaching `winedbg` under wow64 takes the game down.

**Try:** name `eip` from `build/gta_sa_nonmatching.map`, and read the registers against the map too, as one left over can give the caller away. If that's not enough, patch a copy of the exe and give `playtest.py` the copy. `.text`'s raw data runs past its virtual size, so there's room for 100 bytes of code at its end. Put a `jmp` to it over the 5-byte instruction that loads the null. There, do what that instruction did and, if it's still null, go up the stack from `esp`, keep the values in `.text` that come after a call, pop six of them into registers and read `[0x11]`. The next fault's `+seh` lines are the stack. That named `CShadowCamera::DrawOutlineBorder` (705790) in one run: Android's draws four quads with no camera update, where the original updates the camera and draws one polyline.
