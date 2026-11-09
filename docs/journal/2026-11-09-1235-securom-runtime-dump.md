# 2026-11-09: SecuROM runtime dump — the re-encodings are SecuROM's, not HOODLUM's

**Done**
- Ran the retail GTA SA 1.0 US exe (`gta_sa_retail.exe`, sha256 a9306c67…, 14.4 MB with SecuROM sections) in a Windows 10
  VM and dumped the process with pe-sieve 0.4.1.1 (`/dmode 1 /imp 3`) after SecuROM had decrypted `.text`.
- The dump (`400000.gta_sa.exe`, 9.1 MB) has the original 7-section PE layout: `.text` VSize 0x455C9A (matches the retail
  PE header), entry point at the real OEP (0x824570), no SecuROM sections.
- Compared the decrypted `.text` three ways:
  - dump vs HOODLUM: **28 byte diffs** — 7 resolved IAT entries at 0x401005–0x401020
  - dump vs compact: 61,385 diffs (all in rewritten ranges)
  - HOODLUM vs compact: 61,385 diffs (identical set)
- Built `tools/process-dump.py` (PR #1152) beforehand to validate and process the dump. It confirmed every diff falls
  inside a rewritten function from `config/rewritten.csv`.

**Learned**
- The instruction re-encodings (reverse ModRM `38 D8` for `3A C3`, imm8/imm16 alternatives, swapped SIB base and index,
  short `jcc`, different padding, junk after `ret`) are **SecuROM 7's code morphing**, applied during the protection phase
  before encryption. They are not HOODLUM's doing.
- HOODLUM's crack faithfully decrypted SecuROM's encrypted `.text`. The only HOODLUM artifacts are the 500 `E9` jumps to
  `.HOODLUM` (which compact already reverses) and the call-displacement adjustments. The code bytes themselves are
  SecuROM's morphed output.
- The original `cl` bytes are **destroyed and unrecoverable**: SecuROM transformed the instruction encodings before
  encrypting, and its decryption produces the morphed form, not the original. No runtime dump, static analysis, or
  reverse-engineering of SecuROM can bring them back.

**Decided**
- `try-func.py --equivalent` (PR #1110, merged) is the correct and final solution for the 1,207 rewritten functions.
  It compares normalised instructions, which is exactly what's needed when the byte-level encoding was changed by
  a third party (SecuROM) rather than the compiler.
- `tools/process-dump.py` (PR #1152) remains useful as a validation tool: it confirms a dump's differences match the
  known rewritten set, and could be used if a different retail version surfaces. But for 1.0 US, no dump produces
  bytes different from what compact already has.

**Next**
- Record the remaining ~124 rewritten drafts as `equivalent` where they pass, file by file.
