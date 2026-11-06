# 2026-11-06: A wineserver that outlives each tool

**Done:** `tools/vc7.py` keeps the prefix's wineserver running for 300 s after its last client and starts wine's services up
front, once per process, before the first tool.

**Learned:**

- Most of a wine tool run's time was the server's start and stop: about 4.6 s per `cl` against 0.1 s once it lingers. On `main`
  that was 247 of the 267 s of `build.py --link-only`, with 53 files in `src/`, and growing with each one.
- The services wine starts with its first program live as long as the server. Started from inside a tool whose output is
  captured, they keep its pipe open and the call never returns, so they're started first with no output.

**Decided:** only the server, in `vc7.py`, as the smallest change with most of the gain. Compiling `src/` in parallel or caching
its objects by their inputs would help more as `src/` grows, and are left for later.

**Next:** see how much `verify` gains on the runners, where every pull request rebuilds `src/`.
