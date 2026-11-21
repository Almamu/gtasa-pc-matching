# A one-line inline just above a header function fools a brace-balance end search, so map both ends through the diff

Family: tools

**Symptom:** a dump pass over header inlines, relocated to a newer tree, reports a function's locals as LOCAL-MISSING,
or compares almost nothing of it. Its range is one line long.

**Try:** map the range's end through `git diff -U0` as well as its start, and don't trust a brace count from the start
line. rsw3 (#3680) relocated dmp's `jobs.json` with `dkit/mkjobs3.py`: header starts mapped through the diff from
dmp's base, ends by brace balance from the start line:

```python
def brace_end(L, i):
    d = 0; seen = False
    for j in range(i, len(L)):
        d += L[j].count('{') - L[j].count('}'); seen = seen or '{' in L[j]
        if seen and d <= 0: return j
```

Headers are full of one-line inlines (`virtual bool IsSimpleTask() const { return false; }` right above
`CTaskComplex::MakeAbortable` in Task.h). When the start line lands on such a one-liner, the count opens and closes on it,
and the range ends there. 54 header ranges were cut short this way. `dkit/fixhdr.py` re-mapped both of dmp's ends
through the same diff mapping, and all 10,040 jobs then relocated. The diff mapping is the one `kit/remap.py` uses for
the rewrite tables
([11-20-2202](2026-11-20-2202-after-a-wave-of-merges-a-re-sweep-mostly-finds-what-earlier-fixes-left-behind-and-rsws-delta-missed-csweeps-dead-stores.md)).
