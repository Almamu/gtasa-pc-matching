# A global object defined above function statics renumbers their guards

Family: data

**Symptom:** after defining a global with a constructor (`CIdleCam gIdleCam;`) near the top of a file, the link fails on
the `$S` guard of every function static with a dynamic initialiser further down (`?$S3@?BC@??ProcessDWBustedCam1...`
became `?$S5@...`): the global's `$E` initialiser and its `$S` take numbers from the same counter, ahead of them, so the
existing alias rows no longer name anything.

**Try:** define the global after the functions whose statics have guards, at the end of the file (`gIdleCam` in
Camera.cpp, #26), and keep a forward `extern` declaration where it's first used. Read the guards' names with
`llvm-objdump -t` on both builds' objects when adding a function static that has one.
