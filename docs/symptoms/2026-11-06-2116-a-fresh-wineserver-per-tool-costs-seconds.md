# A fresh wineserver per tool costs seconds

Family: tools

**Symptom:** under wine, each `cl` or `ML` run takes about 4.6 s whatever it compiles. `build.py --link-only` spent 247 of its
267 s compiling the 53 files of `src/`, one `cl` after another, with only 20 s of CPU in all, and `try-func.py --all` and
`--nonmatching` pay it again. Each run starts the prefix's wineserver and waits for it to shut down.

**Try:** keep the server running between tools: `wineserver -p300`, retried once after `wineserver -w` if a server that's
ending refuses it. Then start wine's background services with `wine cmd /c exit` and nothing to write to. Started by a
tool instead, they hold on to its output pipe for as long as the server lives, and `subprocess.run` never sees the end of it: a
plain `wineserver -p` followed by a `cl` hung that way. With both, a `cl` run took 0.1 s instead of 4.6 s, a full build from a
warm cache 21 s, `try-func.py --all` 1 s and `--nonmatching` 21 s, all on `main` at `2e9ba608`. `tools/vc7.py` does it once per
process. The technique comes from another project's test setup (zsrv's gta-sa-decomp, `tests/conftest.py`).
