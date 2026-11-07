# A draft that a matching function needs stays out of NONMATCHING

Family: tools

**Symptom:** a static function that takes an argument in a register, or is only emitted for its caller, won't match once
another function in the file goes in `#ifdef NONMATCHING`: `sub_745cc0` calls `Resolutions` with its window in `ebx`, and
`CommandLineToArgv` disappears without `WinMain`.

**Try:** leave the draft outside the `#ifdef`, with a comment saying why. `--draft` records it all the same, and as it's not
accepted the matching build compiles it and links the asm's. `Resolutions`, `MainWndProc`, `WinMain` and four more in
`win/osw.cpp` are like this. A function whose name changes after `--accept` needs its row in `config/matched/` edited by hand.
