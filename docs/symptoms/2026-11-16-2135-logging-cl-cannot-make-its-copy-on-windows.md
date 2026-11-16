# The logging compiler can't make its copy on Windows

Family: tools

**Symptom:** the first run of `tools/logging-cl.py` in a worktree on Windows stops in `make_copy` with `PermissionError:
[WinError 5] Access is denied` on `build/logging-cl/BIN.partial/C2.DLL`: the copied `C2.DLL` keeps the read-only flag of
`deps/vc7/BIN/C2.DLL`, and `os.remove` refuses it. Every later run fails the same way, as it deletes `BIN.partial` and
copies it again. From Git Bash the `/`-flags are also turned into paths (`/Isrc` becomes `C:/Program Files/Git/Isrc`), so
`rwplcore.h` isn't found.

**Try:** `chmod u+w build/logging-cl/BIN.partial/C2.DLL` and `rm` it, then `python tools/patch-c2.py deps/vc7/BIN/C2.DLL
build/logging-cl/BIN.partial/C2.DLL` and `mv build/logging-cl/BIN.partial build/logging-cl/BIN`; after that the script
runs. Pass the flags with `-` instead of `/` (or set `MSYS_NO_PATHCONV=1`): `python tools/logging-cl.py -nologo -c -O2
-Gy -GX -MT -J -Isrc -Ideps/rw36/RW36/Graphics/rwsdk/include/d3d9 -DNONMATCHING -d2Fgbuild/lg/x.log -Fobuild/lg/x.obj
src/Game/Task/TaskCarUtils.cpp` logged `CTaskUtilityLineUpPedWithCar::ProcessPed`'s colouring and frame (6513a0, #256).
