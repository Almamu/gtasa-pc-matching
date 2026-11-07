# A build killed from its own shell can keep running

Family: tools

**Symptom:** after stopping a `build.py` with `pkill -f`, a later one ended in `link failed` with `error adding symbols: bad
value`, then `cannot find build/obj/...`, a different object each time, and `rm -rf build/obj` said `Directory not empty`. The
first `build.py` had lost its parent but was still assembling into `build/obj`, and it was the pkill's shell that had died, as its
own command line matched the pattern.

**Try:** `pgrep -fa tools/build.py`, check `/proc/<pid>/cwd` for your own, `kill` that pid, then delete `build/obj` and build again.
A wrong `PATH` or a missing `GTASA_OBJ_CACHE` is what makes a first build slow enough for this to come up.
