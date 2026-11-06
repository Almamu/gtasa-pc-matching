# Building natively on Windows

Family: tools

**Symptom:** on Windows, without devenv, the build's tools aren't there, or `build.py`'s link runs for 12 minutes and then
fails with `multiple definition` of every label, each object named once as `build/obj/...` and once as `build\obj\...`.

**Try:** what made `build.py` end in `matches` on Windows 11, with Python 3.12 and Git Bash:

- The linker from MSYS2: `pacman -S mingw-w64-cross-mingw32-binutils` puts `i686-w64-mingw32-ld` in `C:\msys64\opt\bin`.
  It needs `C:\msys64\usr\bin` on the `PATH` too, for `msys-2.0.dll`, or it exits with `0xC0000135`. 2.46.0, the version
  `devenv.lock` pins, and 2.47 both worked. `pip install pefile capstone` for the tools.
- `script_lines` in `build.py` writes the asm objects with `os.path.relpath`, which has backslashes on Windows, while the
  response file has forward slashes, and ld takes them for two files. `.replace(os.sep, "/")` on that path, as the readies
  have, fixes it (#453). With it a link takes about 2 minutes, and a full build with every file to assemble about 12.
- `tools/extract-deps.sh` from Git Bash, with 7-Zip and `msiinfo` from MSYS2 (`mingw-w64-x86_64-7zip`,
  `mingw-w64-x86_64-msitools`): its `7z.exe` works as `7zz` once copied under that name with its `7z.dll`, and
  `extract-psdk.py` runs `7zz` and `msiinfo` from the `PATH`. `compact.rar` isn't needed to build.
- `python3` can be the Microsoft Store's stub, so run `python`. With `C:\msys64\usr\bin` early in PowerShell's `PATH`, `cmd`
  is MSYS2's script, not `C:\Windows\System32\cmd.exe`.
